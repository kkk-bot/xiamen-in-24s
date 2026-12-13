#include "motion.h"
#include <dispatch/dispatch.h>
namespace cast{
inline F cl(F a){return min(1.f,max(a,0.f));}
V blend3(V a,V b,F t){return a+(b-a)*t;}
V core(V p){return {clamp(p.x,-box,box),clamp(p.y,-box,box),clamp(p.z,-box,box)};}
const V eye{0,0,19},key=V{-.58f,.63f,1}.unit(),fill=V{.65f,-.4f,.5f}.unit();
int faces[6][3];
void init(State last){
 int hero[6]={4,2,4,5,4,6};
 for(int i=0;i<6;i++){
 V top=last.b[i].R.local({0,0,1});int idx=0;
 for(int j=1;j<3;j++)if(abs(top[j])>abs(top[idx]))idx=j;
 int u=top[idx]>0?hero[i]:7-hero[i];
 int* f=faces[i]; f[idx]=u;
 int m=min(u,7-u);
 f[(idx+1)%3]=1+m%3;f[(idx+2)%3]=1+(m+1)%3;
 if(u>3)f[(idx+2)%3]=7-f[(idx+2)%3];
 if(i%2){f[(idx+1)%3]=7-f[(idx+1)%3];f[(idx+2)%3]=7-f[(idx+2)%3];}
 }}
F intersect(V o,V d,V&pos,V&norm){
 F st=-100,en=100;
 for(int k=0;k<3;k++){
 F inv=1/(d[k]+1e-11f),a=-o[k]*inv,b=.5f*abs(inv);
 st=max(st,a-b);en=min(en,a+b);}
 if(st>en)return 100;
 V n;
 for(int i=0;i<12;i++){
 pos=o+d*st;n=pos-core(pos);F len=n.len(),q=len-rad;
 if(q<.0002f){norm=n*(1/len);return st;}
 F slope=dot(n,d);if(slope>=0)break;st-=q*len/slope;
 if(st>en)break;}return 100;
}
F pip(V p,int m,int a,V&N){
 int j=(a+1)%3,k=(a+2)%3;F x=p[j],y=p[k];
 F dx=x,dy=y;
 if(m>=2){
 int i=x<0?-1:1,h=y<0?-1:1;
 if(m<=3){i=(x+y<0?-1:1);h=i;}
 if(m==6&&abs(y)<.121f)h=0;
 F u=x-i*.242f,v=y-h*.242f;
 if(m%2==0||u*u+v*v<x*x+y*y){dx=u;dy=v;}}
 F size=m==1?.126f:m==4?.085f:.077f;
 F d=(dx*dx+dy*dy)/(size*size);if(d>1.14f)return -1;
 F k1=(d>1.0f?.16f:-.63f)/size;
 N[j]+=k1*dx;N[k]+=k1*dy;N=N.unit();return d;
}
F rectangle(V dir,V center,V horizontal,F w,F h,F soft){
 V right=cross(horizontal,center).unit();
 F a=dot(dir,center);if(a<.44)return 0;
 F x=abs(dot(dir,right))/a,y=abs(dot(dir,cross(center,right)))/a;
 return cl((w-x)/soft)*cl((h-y)/soft);
}
V surface(const State&s,int i,V p,V n,V ray){
 const Body &b=s.b[i];int a=abs(n.x)>abs(n.y)?0:1;if(abs(n[a])<abs(n.z))a=2;
 int m=faces[i][a];if(n[a]<0)m=7-m;
 F d=pip(p,m,a,n);
 V xyz=b.R.world(p)+b.p;
 n=b.R.world(n);
 V r=ray-n*(2*dot(ray,n));
 F occ=1;
 for(int k=0;k<6;k++)if(i!=k){
 V del=s.b[k].p-xyz;
 F l=del.len2();if(l<2.5f)occ-=.26f*max(0.f,dot(n,del)+.13f)/(l+.12f);}
 F gap=xyz.z-floorZ(hypotf(xyz.x,xyz.y));
 occ=cl(occ)*(.44f+.56f*cl(gap*3));
 F softkey=cl(.24f+.76f*dot(n,key)),softfill=cl(.12f+.88f*dot(n,fill));
 F lighting=.46f+.355f*softkey+.14f*softfill+.067f*n.z;
 V body{250,244,231};
 if(d>=0&&d<1.01f){
 body=(m==1||m==4)?V{189,19,14}:V{19,22,33};
 lighting*=.82f+.14f*d;
 }else if(d>=1.01f)lighting*=.86;
 lighting*=1+.042f*p.y-.042f*p.x+.025f*(.5f-b.p.y); V val=body*(lighting*occ);
 F fres=powf(cl(1+dot(n,ray)),3);
 F sp=rectangle(r,key,{.25f,1,0},.23,.52,.12)*.80f+
 rectangle(r,fill,{1,.15f,0},.085,.75,.074)*.62f+
 rectangle(r,V{-.22f,-.86f,.44f}.unit(),{0,0,1},.5,.14,.09)*.42f;
 val=val+V{99,108,126}*((sp+.42f*fres)*occ);
 val=val+V{32,19,6}*(cl(-n.z+.14f)*occ);
 return val;
}
struct Shot{
 State s; V origins[6]; F px[6],py[6],z[6];
};
const int scale=122;
Shot make(const State&s){
 Shot q;q.s=s;
 for(int k=0;k<6;k++){
 const auto &b=s.b[k];q.origins[k]=b.R.local(eye-b.p);
 q.z[k]=18.5f/(19-b.p.z);
 q.px[k]=q.z[k]*b.p.x;q.py[k]=q.z[k]*b.p.y;}
 return q;}
V trace(const Shot&q,F x,F y,V bg){
 V ray{x/18.5f,y/18.5f,-1},hit,norm;
 F best=100;int index=-1;
 F density=0,umbra=0,ref=0;
 for(int i=0;i<6;i++){
 const Body &b=q.s.b[i];
 F dx=x-q.px[i],dy=y-q.py[i];
 F rr=dx*dx+dy*dy;
 if(rr<.86f*q.z[i]*q.z[i]){
 V p,n;
 F t=intersect(q.origins[i],b.R.local(ray),p,n);
 if(t<best){hit=p;norm=n;index=i;best=t;}}
 if(index>=0)continue;
 F alt=max(.0f,b.p.z-.50f-floorZ(hypotf(b.p.x,b.p.y)));
 F w=.135f+.32f*alt;
 if(rr<2.1f){
 V local=b.R.local(V{dx,dy,0});V proj=local-core(local);
 F edge=proj.len()-.105f;
 F ao=cl(1.00f-edge/(w+.09f));
 density+=ao*ao*.97f/(1+alt*6)+.13f*cl(1-rr/1.1f)/(1+alt*4);
 ref+=cl(1-rr/.98f)/(1+alt*3);}
 F xx=dx-.30f*(alt+.55f),yy=dy+.32f*(alt+.55f);
 F d=xx*xx+yy*yy,sz=.65f+alt*.64f;
 if(d<sz*sz*2.3f){
 F dark=cl(1-d/(sz*sz*2.3f));
 umbra+=.64f*dark*dark/(1+alt*.63f);}
 }
 if(index>=0)return surface(q.s,index,hit,norm,ray.unit());
 F sh=cl(1-expf(-density-umbra));
 return bg.mul({1-.83f*sh,1-.91f*sh,1-.97f*sh})+V{12,8,4}*ref;
}
void run(float t){
 const int seed=getenv("TAKE")?atoi(getenv("TAKE")):762;
 static auto path=sim(seed);init(path.back());
 F zoom=1+.022f*t;
 int frame=int(t*24);int samples=frame<9?10:frame<15?6:4;
 if(getenv("QUICK"))samples=1;
 Shot q[12];
 for(int i=0;i<samples;i++){
 int off=roundf(((i+.5f)/samples-.5f)*sub*.29f);
 q[i]=make(path[int((frame*sub+sub/2+off)*.71f)]);}
 auto ptr=q;
 dispatch_apply(48,dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0),^(size_t block){
 for(int j=48+block*58;j<48+(block+1)*58;j++){
 F y=((j*.5f-727)/zoom+727-633)/scale;
 for(int i=0;i<W;i++){
 F x=(i*.5f-540)/zoom/scale;
 bool skip=true;
 for(int k=0;k<6;k++){
 F dx=x-ptr[samples/2].px[k],dy=y-ptr[samples/2].py[k];
 if(dx*dx+dy*dy<4.5f+ptr[samples/2].s.b[k].p.z*4){skip=false;break;}}
 if(skip)continue;
 auto c=out[j][i];V bg{F(c[0]),F(c[1]),F(c[2])},sum;
 for(int k=0;k<samples;k++){
 F xx=x+((k*3)%samples-.5f*samples+.5f)/samples/scale*.5f;
 F yy=y+(k-.5f*samples+.5f)/samples/scale*.5f;
 sum=sum+trace(ptr[k],xx,yy,bg);}
 sum=sum*(1.f/samples);
 unsigned u=(i*1129341u+j*891889u)^435839u;u^=u>>11;u*=0x79cb9635u;
 F grain=F((u>>16)%256)/128-1;
 for(int k=0;k<3;k++)c[k]=sat(sum[k]+grain+.5f);
 }}});
}
}
