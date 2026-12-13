#include "data.h"
#include "render.h"
unsigned char words[5][H][W];
float sq(float x){return x*x;}
float clip(float x){return clamp(x,0.f,1.f);}
void blend(int i,int j,float a,float r,float g,float b){
 if(i<0||j<0||i>=W||j>=H)return;
 auto c=out[j][i];a=clip(a);
 c[0]=sat(c[0]+a*(r-c[0]));c[1]=sat(c[1]+a*(g-c[1]));c[2]=sat(c[2]+a*(b-c[2]));
}
void line(float x,float y,float ex,float ey,float width,float lum,float r,float g,float b){
 x*=2;y*=2;ex*=2;ey*=2;width*=2;float dx=ex-x,dy=ey-y;int steps=int(1+max(abs(dx),abs(dy)));
 for(int q=0;q<=steps;q++){
 float a=x+q*dx/steps,h=y+q*dy/steps;
 for(int j=int(h-width-1);j<h+width+1;j++)for(int i=int(a-width-1);i<a+width+1;i++)
 blend(i,j,lum*clip(width+.5f-sqrt(sq(i-a)+sq(j-h))),r,g,b);}}
void flock(float t,int s){
 for(int k=0;k<5;k++){
 float x=-80+t*1180-65*k,y=(s==12?550:520)+k*13+37*cos(t*4+k*.11);
 float a=(t*(s==12?32:52)+k*4.7),sz=(s==12?15:22)-k*1.4;
 for(int sign:{-1,1}){
 float u=x+sign*sz*.52,v=y-sz*(.24+.45*sin(a));
 line(x,y,u,v,1.5,.85,65,62,56);line(u,v,x+sign*sz,y-sz*.91*sin(a-.7),.91,.83,62,60,54);}}}
void stick(int n){
 float end=739-min(580.f,abs(n-378)*94.f);
 for(int side:{-1,1}){
 float x=540+side*143;
 line(540+side*610,end-441,x,end-20,13,1,120,52,24);
 line(540+side*610,end-449,x,end-28,7,.9,220,157,77);
 for(int j=2*end-116;j<2*end+4;j++)for(int i=2*x-62;i<2*x+62;i++){
 float l=1-sqrt(sq(i*.5f-x)+sq(j*.5f-end+29))/29;
 if(l>0)blend(i,j,1,125+99*l,12+56*l,12+31*l);}}}
void effects(int s,int n,float t){
 if(s==36)cast::run(t);
 if(s==12||s==9)flock(t,s);
 if(s==6)stick(n);
 if(s==41){
 for(int k=-29;k<=29;k++){
 float x=540+k*43;line(720+k*6,-5,x,727+sq(x-540)*.00027,1.2,.48,155,177,191);}
 for(int k=0;k<47;k++){
 float x=fmod(k*338.f+t*1700,1450.f)-250,y=738+k%6*8+sq(x-540)*.00027;
 for(int j=0;j<200;j++){float xx=x-j;glow(xx,y+.00027*(sq(xx-540)-sq(x-540)),3.4,(1-j*.005)*18,(1-j*.005)*(k%3?4:14),k%3?.8:11);}}}
 if(s==40){
 for(int i=0;i<W;i++){
 float x=i*.5f-540,base=732+sq(x)*.00037;
 float end=(t*1.36+.09)*1080;
 for(int j=int(base*2-36);j<base*2+260;j++){
 float w=clip((end-i*.5f)/24),a=(j*.5f-base)/100;
 float v=sin(i*.0105+j*.0025)*8+sin(i*.047)*1.8;
 float g=(a+v*.005)*52;
 if(a+v*.004>0&&g<46+v)blend(i,j,w*(.81+.17*sin(g*17+i*.0115)),13,18,24);}}}
 if(s==42){
 for(int k=0;k<460;k++)glow((k*713)%1080,(k*859)%715,1.6,115,119,133);
 glow(357+t*325,736,180,168,99,47);}
}
void lettering(int n,int s){
 int k=n<55?0:n<279?-1:n<328?1:n<376?2:n<477?3:4;if(k<0)return;
 float q=k==1?(n-279)/49.f:k==2?(n-328)/48.f:(n-376)/101.f;
 float zoom=k==1?.51+.095*q:k==2?.51+.11*q:.54+.36*q;
 bool flat=k==0||k==4,dark=flat||s==36||s==24||s==40||n<322&&n>=316||s==20||s==28||s==30;
 float a=s==22?.00037:s==26?.00026:.00035;
 for(int pass=0;pass<=1;pass++)for(int j=flat?368:780;j<(flat?1060:1684);j++)for(int i=0;i<W;i++){
 float dx=i*.5f-540;
 float yy=flat?j:1376+(j-1382-2*a*dx*dx)/zoom,xx=flat?i:1080+2*dx*(1+2*a*(j*.5f-691-a*dx*dx))/zoom;
 if(xx<0||xx>=2159||yy<0||yy>=2879)continue;
 int x=xx,y=yy;float u=xx-x,v=yy-y;
 auto &f=words[k];float alpha=((1-v)*((1-u)*f[y][x]+u*f[y][x+1])+v*((1-u)*f[y+1][x]+u*f[y+1][x+1]))/255;
 if(alpha<=0)continue;
 if(!pass&&!flat&&(s==6||s==8||s==18||s==17||s==33||s==34||s==29))
 for(int h=-8;h<=8;h+=4)for(int w=-8;w<=8;w+=4)blend(i+w,j+h,alpha*.12,19,11,9);
 if(!pass&&!flat)blend(i+2,j+6,alpha*.52,dark?255:11,dark?235:6,dark?197:2);
 if(pass)blend(i,j,alpha,dark?40:255,dark?28:249,dark?26:231);}}
