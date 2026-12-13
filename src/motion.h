#pragma once
#include <cmath>
#include <algorithm>
#include <random>
#include <cstdio>
#include <vector>
using namespace std;
using F=float;
struct V {
 F x=0,y=0,z=0;
 F& operator[](int i){return (&x)[i];}
 V operator+(V v)const{return {x+v.x,y+v.y,z+v.z};}
 V operator-(V v)const{return {x-v.x,y-v.y,z-v.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(F s)const{return {x*s,y*s,z*s};}
 V mul(V v)const{return {x*v.x,y*v.y,z*v.z};}
 F len2()const{return x*x+y*y+z*z;}
 F len()const{return sqrtf(len2());}
 V unit()const{return *this*(1/max(1.e-9f,len()));}
};
F dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
struct Axis{
 V b[3]={{1,0,0},{0,1,0},{0,0,1}};
 V world(V v)const{return b[0]*v.x+b[1]*v.y+b[2]*v.z;}
 V local(V v)const{return {dot(v,b[0]),dot(v,b[1]),dot(v,b[2])};}
 void spin(V w){
 F a=w.len();if(a<1.e-8f)return;
 V n=w.unit();F c=cosf(a),s=sinf(a);
 for(auto &v:b)v=v*c+cross(n,v)*s+n*(dot(n,v)*(1-c));}
};
struct Body{V p,v,w;Axis R;};
struct State{Body b[6];};
constexpr float rad=.123f,box=.5f-rad;
V vert(int k){return {(k&1)?box:-box,(k&2)?box:-box,(k&4)?box:-box};}
float floorZ(float r){float u=max(0.f,r-1.95f);return .009f*r*r+.31f*u*u+.018f*u*u*u;}
V normal(V p){F r=sqrtf(p.x*p.x+p.y*p.y),u=max(0.f,r-1.95f),m=.018f+(.62f*u+.054f*u*u)/max(.01f,r);return V{-p.x*m,-p.y*m,1}.unit();}
void collide(Body&a,Body*b,V at,V n,F depth){
 V ra=at-a.p,rb=b?at-b->p:V{};
 V rel=a.v+cross(a.w,ra)-(b?b->v+cross(b->w,rb):V{});
 F vn=dot(rel,n);if(vn>0)return;
 F mass=b?2:1;
 F e=vn<-2.2?(b?.39:.48):0;
 F j=(-(1+e)*vn+min(1.3f,depth*41))/(mass+6.35f*(cross(ra,n).len2()+cross(rb,n).len2()));
 V tang=rel-n*vn,f=tang.unit();
 F friction=min(j*.295f,tang.len()/(mass+6.35f*(cross(ra,f).len2()+cross(rb,f).len2())));
 V impulse=n*j-f*friction;
 a.v=a.v+impulse;a.w=a.w+cross(ra,impulse)*6.35f;
 if(b){b->v=b->v-impulse;b->w=b->w-cross(rb,impulse)*6.35f;}
}
void pairTest(Body&a,Body&b){
 V d=a.p-b.p;if(d.len2()>2.7f)return;
 V n;F depth=10;
 auto axis=[&](V u){F l=u.len();if(l<.0001f)return true;u=u*(1/l);
 F pen=2*rad-abs(dot(u,d));
 for(int i=0;i<3;i++)pen+=box*(abs(dot(u,a.R.b[i]))+abs(dot(u,b.R.b[i])));
 if(pen<0)return false;
 if(pen<depth){depth=pen;n=dot(u,d)>0?u:-u;}return true;};
 for(int i=0;i<3;i++){
 if(!axis(a.R.b[i])||!axis(b.R.b[i]))return;
 for(int j=0;j<3;j++)if(!axis(cross(a.R.b[i],b.R.b[j])))return;}
 V pa=a.p,pb=b.p;
 for(int k=0;k<3;k++){
 F da=dot(a.R.b[k],n),db=dot(b.R.b[k],n);
 if(abs(da)>.001)pa=pa-a.R.b[k]*copysignf(box,da);
 if(abs(db)>.001)pb=pb+b.R.b[k]*copysignf(box,db);}
 collide(a,&b,(pa+pb)*.5f,n,depth);
 a.p=a.p+n*(depth*.44f);b.p=b.p-n*(depth*.44f);
}
constexpr int sub=32;
constexpr F dt=1.f/(24*sub);
void tick(State&s){
 for(auto &a:s.b){
 a.v.z-=312*dt;a.p=a.p+a.v*dt;a.R.spin(a.w*dt);a.w=a.w*.9982f;
 for(int k=0;k<8;k++){
 V x=a.p+a.R.world(vert(k));F r=hypotf(x.x,x.y);V n=normal(x);
 F depth=(floorZ(r)-x.z)*n.z+rad;
 if(depth>0){a.p=a.p+n*(depth*.62f);
 collide(a,nullptr,x-n*rad,n,depth);a.w=a.w*.994f;}}}
 for(int i=0;i<6;i++)for(int j=0;j<i;j++)pairTest(s.b[i],s.b[j]);
}
vector<State> sim(int seed){
 mt19937 gen(seed);uniform_real_distribution<F> rnd(-1,1);
 auto r=[&](){return rnd(gen);};
 State s;
 for(int k=0;k<6;k++){
 auto &b=s.b[k];F x=(k%3-1)*1.46f;
 b.p={x+r()*.08f,1.6f+(k/3)*1.42f+r()*.09f,4.8f+r()*1.35f};
 b.v={x*1.8f+r()*4.2f,-10.4f+r()*6.5f,-4+r()*4};
 b.w={r()*24,r()*26,r()*31}; b.R.spin({r()*3,r()*3,r()*3});}
 vector<State> out;out.reserve(769);out.push_back(s);
 for(int t=0;t<24*sub;t++){tick(s);out.push_back(s);}return out;
}
F score(vector<State>const&a){
 F v=0;for(int t=0;t<24;t++){
 auto&s=a[t*sub+16];F mult=t<6?.14f:t<14?.48f:1;
 for(int i=0;i<6;i++){
 auto b=s.b[i];F z=18.5f/(19-b.p.z),x=b.p.x*z,y=b.p.y*z;
 F r=hypotf(x,y);
 v+=max(0.f,r-3.55f)*(t<2?10:85);
 v+=max(0.f,1.14f-abs(y-.09f))*max(0.f,2.25f-abs(x))*mult*5;
 if(t>=18)v+=abs(r-1.85f)+max(0.f,r-2.8f)*6+max(0.f,b.p.z-.89f)*3;
 if(t>=21)v+=b.v.len()*.36+b.w.len()*.19;
 for(int j=0;j<i;j++){
 V p=s.b[j].p*(18.5f/(19-s.b[j].p.z));v+=max(0.f,1.27f-hypotf(x-p.x,y-p.y))*mult*4;}}
 }return v;
}
