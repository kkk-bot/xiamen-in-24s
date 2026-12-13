#include <cmath>
#include <cstdio>
#include <algorithm>
#include <random>
using namespace std;
const int W=2160,H=2880;
unsigned char im[H][W][3],out[H][W][3],title[H][W];
unsigned char sat(float a){return min(255.f,max(0.f,a));}
void glow(float x,float y,float r,float b,float g,float v){x*=2;y*=2;r*=2;
 for(int j=max(0,int(y-r));j<min(H,int(y+r+1));j++)for(int i=max(0,int(x-r));i<min(W,int(x+r+1));i++){
 float w=max(0.f,1-((i-x)*(i-x)+(j-y)*(j-y))/(r*r));w*=w;
 auto c=out[j][i];c[0]=sat(c[0]+b*w);c[1]=sat(c[1]+g*w);c[2]=sat(c[2]+v*w);}}
#include "effects.h"
#include <dispatch/dispatch.h>
#include <cstdlib>
unsigned char label[384][1280][4];
inline float rand01(unsigned& seed){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return float(seed&65535)/65536.f;}

int main(int argc,char**argv){
 FILE *type=fopen("words2","rb");fread(words,1,sizeof words,type);
 FILE *lbl=fopen("labels","rb");uniform_real_distribution<float> rnd;
 int first=atoi(argv[1]),last=atoi(argv[2]);
 fseek(lbl,first*sizeof label,SEEK_SET);
 for(int ix=first;ix<=last;ix++){
 if(fread(label,1,sizeof label,lbl)!=sizeof label)return 2;
 int s=seq[ix];
 if(s<40&&s!=5&&s!=8&&fread(im,1,sizeof im,stdin)!=sizeof im)return 1;
 for(int n=cut[ix];n<cut[ix+1];n++){
 if(argc>3&&n!=atoi(argv[3])+279)continue;
 int len=cut[ix+1]-cut[ix];
 float t=(n-cut[ix]+.5f)/len, z=1+(s==9?.061*(1-t):s==12?.075*t:s==0?.045*t:s==36?.022*t:s==25?.025*(n-316)/12.f:len<8?.026*t:len<16?.056*t:.088*t);
 if(s==6)z+=.033*exp(-sq(n-379)*.25);
 float rot=(s==24||s==26||s==25||s==4)?((s==25?(n-316)/12.f:t)-.5)*.18:0;
 if(s==25||s==26||s==4)z+=.13;
 float co=cos(rot),si=sin(rot);
 dispatch_apply(12,dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0),^(size_t tile){
 unsigned seed=1109+tile*34517+n*913333;
 for(int jj=tile*240;jj<(tile+1)*240;jj++){
 float j=jj*.5f;
 float y0=727+(j-727)*co/z;
 float w=s==0?clamp((j-730)/340.f,0.f,1.f):0;
 float drift=w*(4*sin(j*.12+n*.23)+2*sin(j*.38-n*.19));
 y0+=w*1.6*sin(j*.08+n*.18);
 for(int ii=0;ii<W;ii++){float i=ii*.5f;
 float x=540+((i-540)*co+(j-727)*si)/z+drift;
 float y=y0-(i-540)*si/z;
 if(s==10&&j>836)x+=sin(j*.124+t*6)*3*(j-836)/604;
 if(s==3&&j<520)x+=sin(j*.028+t*6)*9*max(0.f,1-j/520.f);
 if(s==6)y+=sin((j-700)*.027-(n-378)*1.7)*exp(-abs(n-378)*.41)*7;
 if(s==12||s==9)x+=sin(t*3.14)*sin(j*.003)*4;
 if(s==16&&j>550&&j<900)y+=2*sin(j*.16+15*t);
 if(s==1)x+=(t-.5)*11;
 if(s>=40){
 float h=j-727-sq(i-540)*.00027;
 float g=exp(-abs(h)*.006f);
 auto c=out[jj][ii];
 if(s==40){c[0]=238+int(rand01(seed)*9)-4;c[1]=224+int(rand01(seed)*9)-4;c[2]=197+int(rand01(seed)*9)-4;}
 if(s==41){c[0]=sat(10+g*35);c[1]=sat(29+g*60);c[2]=sat(54+g*86);}
 if(s==42){
 float l=h<0?exp(h*.04):exp(-h*.016)*(.5+.25*cos(i*.03+h*.01)+.08*sin(h*.08));
 c[0]=sat(3+115*l);c[1]=sat(6+175*l);c[2]=sat(13+240*l);}
 continue;}
 if((s==3||s==13||s==14||s==15)&&j<520)x+=sin(j*.014+t*4)*7*sin(i*.00291)*(520-j)/520;
 x=clamp(2*x,0.f,2158.99f);y=clamp(2*y,0.f,2878.99f);
 int a=x,b=y;float u=x-a,v=y-b;
 float grain=(rand01(seed)-.5)*4;
 if(s==5||s==8){
 float dx=i-540,h=j-727-dx*dx*.00037;
 float light=exp(-abs(h)*.009f);
 float l=0;
 if(s==5){
 float f=dx*1.0/(1+max(0.f,h)*.00055f)+t*145+900;
 int k=int(f/86)%7;float d=fmod(f,86);
 l=h<0?9+light*40:h<14?160:215-h*.11-90*(d<3);
 if(h>10&&h<310&&d<45&&k!=2&&k!=6)l=16+24*(d<4||h>300);
 l*=.56+.44*exp(-dx*dx/160000);}
 else l=5+80*light*exp(-dx*dx/240000)*(1-t);
 auto c=out[jj][ii];c[0]=sat(l*1.07+grain);c[1]=sat(l*(s==5?.98:.48)+grain);c[2]=sat(l*(s==5?.83:.16)+7+grain);continue;}
 
 for(int k=0;k<3;k++){
 float l=((1-u)*im[b][a][k]+u*im[b][a+1][k])*(1-v)+((1-u)*im[b+1][a][k]+u*im[b+1][a+1][k])*v;
 if(s==7)l*=1+.095*sin(t*5);
 if(n>=316&&n<322){
 float edge=abs(im[b][a][k]-im[min(b+6,H-1)][min(a+6,W-1)][k]);
 l=238-10*k-min(185.f,edge*3.3f);}
 if(n>=279&&n<477&&s!=40){
 float m=clip(1-abs(j-625.f)/226)*clip(1.4f-abs(i-540.f)/608);
 if(s==36||s==24||n>=316&&n<322||s==20||s==28||s==30)l+=m*(246-l)*.48;
 else l*=1-.59*m;}
 if(s==4&&j>732+sq(i-540)*.00035){
 float e=clip((t*1680-160-i+.18f*(j-732)+20*sin(j*.08)+10*sin(i*.17))/105);
 float col=im[b][a][2]-im[b][a][0];
 l+=(1-e)*clip(col/34)*(.92f*(228-l));}
 if(s==32||s==35||s==33||s==18||s==20)l+=max(0.f,1-abs((i-j*.13f)/550.f-2.8f*t+.46f))*22;
 if(s==9||s==12)l+=5*sinf(t*3.14f)*expf(-sq((j-560.f)/150));

 out[jj][ii][k]=sat(l+grain);}}}});
 effects(s,n,t);
 mt19937 rg(8);
 if(s==8)for(int m=0;m<2450;m++){
 float angle=rnd(rg)*3.14159,speed=90+rnd(rg)*910,tt=t*.76+.17,dx=cos(angle)*speed,dy=sin(angle)*speed;
 float bright=(1-t*.8)*rnd(rg)*270;
 for(int l=0;l<11;l++){
 float q=tt*(1-l*.014);glow(540+dx*q,727-dy*q+300*q*q,3.8,bright,bright*.58,bright*.17);bright*=.88;}}
 if(s==6||s==7||s==1||s==18)for(int m=0;m<90;m++){
 float x=rnd(rg)*1080,y=rnd(rg)*1540-t*190,r=1+rnd(rg)*5;
 glow(x+t*60,y,r,125,72,22);}
 lettering(n,s);
 for(int y=0;y<384;y++)for(int x=0;x<1280;x++){
 auto c=label[y][x];if(c[3])blend(440+x,2240+y,c[3]/255.f,c[0],c[1],c[2]);}
 fwrite(out,1,sizeof out,stdout);
 }}}
