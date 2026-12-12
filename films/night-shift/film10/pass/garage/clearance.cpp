// Independent geometric verification. No scene renderer required.
// clang++ -std=c++20 -O3 -ffast-math clearance.cpp -o clearance && ./clearance
// Each mesh is projected onto the road plane in 6.25 mm longitudinal bins.
// The gap between the two lateral envelopes is a lower bound on plan clearance.
// Ignoring height is conservative. World pitch, roll, yaw and steering remain live.
#include "garage.hpp"
#include <cstdio>
using namespace garage;
struct Facet{V a,b,c;bool wheel;};
struct Mesh{
 std::vector<Facet> tri;
 void generate(int id){
  Scene s;s.w=2112;s.h=880;s.cam.w=s.w;s.cam.h=s.h;s.cam.focal=2100;
  s.cam.p=V(0,.62f,-4.8f);s.cam.f=oz;s.cam.r=ox;s.cam.u=oy;
  s.car[id].red=id;s.object=id+1;s.time=42.f;
  s.renderData=this;
  s.submit=[](Scene& s,const Tri& a){
    Mesh& m=*(Mesh*)s.renderData;
    bool wheel=wheelMat(a.m);
    m.tri.push_back({a.a,a.b,a.c,wheel});
  };
  Coach g(s,s.car[id]);g.px=1300;g.near=g.hero=true;g.far=g.remote=false;g.finish();
 }
};
struct Profile{
 static constexpr int N=2048;
 float edge[N];
 void load(const Mesh& m,const Car& c,const Basis& mid,int side){
  V d=mid.local(c.p);
  V X=mid.localDir(c.dir(bodyDirection(c,ox))),Y=mid.localDir(c.dir(bodyDirection(c,oy))),Z=mid.localDir(c.dir(bodyDirection(c,oz)));
  V XX=mid.localDir(c.r),YY=mid.localDir(c.u),ZZ=mid.localDir(c.f);
  auto project=[&](V p,bool wheel){
    if(wheel){
       V a={sign1(p.x)*(c.red?.758f:.747f),c.red?.315f:.305f,sign1(p.z)*(c.red?1.22f:1.2f)};
       p=Ry(p-a,p.z>0?c.steer:0)+a;
       return d+XX*p.x+YY*p.y+ZZ*p.z;
    }
    return d+X*p.x+Y*p.y+Z*p.z;
  };
  for(float& v:edge)v=-999.f;
  auto segment=[&](V a,V b){
    if(b.z<a.z)std::swap(a,b);
    float u=a.z*160+N*.5f,v=b.z*160+N*.5f;
    int lo=max(0,int(std::floor(u))),hi=min(N-1,int(std::floor(v)));
    float top=max(side*a.x,side*b.x);
    if(lo>hi)return;
    if(lo==hi){edge[lo]=max(top,edge[lo]);return;}
    float k=(b.x-a.x)/(v-u);
    for(int i=lo;i<=hi;i++){
        float begin=max(float(i),u),end=min(float(i+1),v);
        float x=side*(a.x+k*((side*k>0?end:begin)-u));
        edge[i]=max(edge[i],x);
    }
  };
  for(auto f:m.tri){
    V a=project(f.a,f.wheel),b=project(f.b,f.wheel),c=project(f.c,f.wheel);
    segment(a,b);segment(b,c);segment(c,a);
  }
 }
};
struct Gap{
 float d=9999,t=0;
 void take(float q,float when){if(q<d){d=q;t=when;}}
};
struct Window{
 float start,end;
 Gap lateral,distance;
 bool check(float t)const{return t>=start&&t<=end;}
};
int main(){
 Mesh m[2];
 for(int i=0;i<2;i++){
  m[i].generate(i);printf("%d %zu facets\n",i,m[i].tri.size());
 }
 Window test[]={{20.5f,25.f},{39.f,45.f},{46.5f,51.f},{51.f,58.f}};
 Gap best,nearest;
 int count=0;
 for(int j=0;j<96*58;j++){
  float t=j/96.f;
  if(j%4 && !(test[0].check(t)||test[1].check(t)||test[2].check(t)))continue;
  Car w=drive(t,0),r=drive(t,1);
  V offset=r.p-w.p;
  if(dot(offset,offset)>36.f)continue;
  Road mid=road(.5f*(r.station+w.station));
  int sign=dot(offset,mid.r)>0?1:-1;
  Profile a,b;a.load(m[0],w,mid,sign);b.load(m[1],r,mid,-sign);
  float cur=9999;
  for(int i=0;i<Profile::N;i++)if(a.edge[i]>-998&&b.edge[i]>-998)
      cur=min(cur,-a.edge[i]-b.edge[i]);
  float straight=min(6.f,max(0.f,cur));
  for(int i=0;i<Profile::N;i++)if(a.edge[i]>-998){
    int n=int(straight*160)+2,lo=max(0,i-n),hi=min(Profile::N-1,i+n);
    for(int k=lo;k<=hi;k++){
      float dx=max(0.f,-a.edge[i]-b.edge[k]);if(dx>=straight)continue;
      float dz=max(0,abs(i-k)-1)/160.f;
      if(dx*dx+dz*dz<straight*straight)straight=sqrt(dx*dx+dz*dz);
    }
  }
  count++;best.take(cur,t);nearest.take(straight,t);
  for(auto& win:test)if(win.check(t)){win.lateral.take(cur,t);win.distance.take(straight,t);}
  if(j==int(23.70*96+.5)||j==int(43.09*96+.5)||j==int(49.80*96+.5))
     printf("sample %.4f s   nearest %.4f m   centre offset %.3f m longitudinal, %.3f m lateral\n",t,straight,dot(offset,mid.f),dot(offset,mid.r));
  if(cur<0)printf("POSSIBLE at %.4f %.4f m dz=%.3f dx=%.3f\n",t,cur,r.station-w.station,r.x-w.x);
 }
 printf("closest lateral %.4f m at %.4f s, nearest %.4f m at %.4f s. %d close poses checked\n",best.d,best.t,nearest.d,nearest.t,count);
 for(auto& win:test){
   printf("%.1f to %.1f: lateral %.4f m at %.4f s, nearest %.4f m at %.4f s\n",win.start,win.end,win.lateral.d,win.lateral.t,win.distance.d,win.distance.t);
 }
 for(int i=0;i<2;i++){
  float low=10,when=0;
  for(int j=0;j<24*58;j++){
   float t=j/24.f;Car c=drive(t,i);
   if(c.pitch>-.013f)continue;
   for(auto f:m[i].tri)if(!f.wheel)for(V p:{f.a,f.b,f.c})if(p.y<.20f){
    float clearance=bodyDirection(c,p).y;
    if(clearance<low){low=clearance;when=t;}
   }
  }
  printf("ground %d %.4f m at %.4f\n",i,low,when);
 }
}
