#pragma once
// Concerto for Cellophane. Box camera unit.
// All distances in millimetres. X screen right, Y towards the lap, Z towards the lens.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <array>
#include <vector>
#include <string>
#include <initializer_list>
#include <cassert>
#include <chrono>
using namespace std;
constexpr float pi=3.141592654f,deg=pi/180;
inline float sq(float a){return a*a;}
inline float sat(float f){return min(max(0.f,f),1.f);}
inline float smooth(float a){a=sat(a);return a*a*(3-2*a);}
inline float ss(float a,float b,float v){return smooth((v-a)/(b-a));}
inline float band(float a,float b,float e,float v){return ss(a-e,a+e,v)*ss(b+e,b-e,v);}
inline float frac(float v){return v-floorf(v);}
template<class T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
struct V {
 float x,y,z;
 V():x(0),y(0),z(0){}
 V(float f):x(f),y(f),z(f){}
 constexpr V(float a,float b,float c=0):x(a),y(b),z(c){}
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator*(float f)const{return {x*f,y*f,z*f};}
 V operator/(float f)const{return *this*(1.f/f);}
 V &operator+=(V a){return *this=*this+a;}
 V &operator*=(float a){return *this=*this*a;}
 float dot(V a)const{return x*a.x+y*a.y+z*a.z;}
 float len()const{return sqrtf(dot(*this));}
 V unit()const{return *this/sqrtf(dot(*this)+1e-15f);}
 V rot(float a)const{return {x*cosf(a)-y*sinf(a),x*sinf(a)+y*cosf(a),z};}
 V rotx(float a)const{return {x,y*cosf(a)-z*sinf(a),y*sinf(a)+z*cosf(a)};}
 V xy()const{return {x,y};}
 V cross(V a)const{return {y*a.z-z*a.y,z*a.x-x*a.z,x*a.y-y*a.x};}
};
inline V operator*(float a,V b){return b*a;}
inline float len(float x,float y){return sqrtf(x*x+y*y);}
V rgb(int r,int g,int b){V v=V(r,g,b)/255;return v*v;}
V hex(int color){return rgb((color>>16)&255,(color>>8)&255,color&255);}
inline uint32_t hash32(uint32_t n){n^=n>>16;n*=0x7feb352d;n^=n>>15;n*=0x846ca68b;n^=n>>16;return n;}
inline float grainHash(int i,int j=0){return (hash32(uint32_t(i)*34789u+uint32_t(j)*239849u)>>8)*(1.f/16777216.f);}
struct Rng{
 uint32_t seed;
 Rng(uint32_t s):seed(s){}
 float operator()(){return (hash32(++seed)>>8)*(1.f/16777216.f);}
 float operator()(float a,float b){return mix(a,b,(*this)());}
};
inline float nse(float x,float y){
 int i=floorf(x),j=floorf(y); float u=smooth(x-i),v=smooth(y-j);
 return mix(mix(grainHash(i,j),grainHash(i+1,j),u),mix(grainHash(i,j+1),grainHash(i+1,j+1),u),v);
}
inline float noise(float x,float y){return nse(x,y)-.5f;}
inline float nm(float x,float y,float f){return noise(x*f,y*f);}
inline float fb(float x,float y){
 return noise(x,y)*.58f+noise(2.1f*x+9,2.1f*y)*.25f+noise(x*4.32f+5,y*4.32f)*.12f+noise(x*9.2f,y*9.2f-5)*.05f;
}
inline float rid(float x){return 1-fabsf(x*2-1);}
inline float sdrect(float x,float y,float width,float height,float rad){
 float a=fabsf(x)-width+rad,b=fabsf(y)-height+rad;
 return min(max(a,b),0.f)+len(max(a,0.f),max(b,0.f))-rad;
}
inline float lineDist(V p,V a,V b){V d=b-a;return (p-a-d*sat((p-a).dot(d)/(d.dot(d)+1e-10f))).len();}
#include <CoreText/CoreText.h>
#include <CoreGraphics/CoreGraphics.h>
#include <map>
inline float gauss(float x){return expf(-x*x);}
inline float pow5(float x){return x*x*x*x*x;}
V yaw(V p,float a){return V(p.x*cosf(a)+p.z*sinf(a),p.y,-p.x*sinf(a)+p.z*cosf(a));}
struct Pose{
 V a,shift; float x=0,y=0,z=0;
 V dir(V n)const{return yaw(n.rotx(x),y).rot(z);}
 V op(V p)const{return a+dir(p-a)+shift;}
};

enum Kind{UNUSED,FOIL,TOFFEE,CRISPS,GLOVE,EBONY,SEAM,BRASS,PEARL,WOOL,VELVET,MOIRE,SATIN,LAMP,BRAID,WOOD,FLOOR,STAGE};
struct Vertex {
 V p, color, n, rest,warp;
 float luster=.04f,ao=1;
 Vertex(){}
 Vertex(V q,V c,float s=.04f,float o=1):p(q),color(c),luster(s),ao(o){}
};

struct Surface {

 int nx,ny; Kind mat;
 vector<Vertex> v;
 vector<array<int,3>> index;
 int group=0;
 Surface(int x,int y,Kind m,int hinged):nx(x),ny(y),mat(m),v((x+1)*(y+1)),group(hinged){}
 void normals(bool inv=false){
  for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
   int k=j*(nx+1)+i;
   V X=v[k+(i<nx)].p-v[k-(i>0)].p,Y=v[k+(j<ny)*(nx+1)].p-v[k-(j>0)*(nx+1)].p;
   v[k].n=(inv?Y.cross(X):X.cross(Y)).unit();
  }
 }
};
struct View{
 V center,eye,x,y,z;float f,scale,w,h;
 void set(int W,int H,V target,float width,float tilt,float yaw,float dist,float roll=0){
  z=::yaw(V(0,0,1).rotx(tilt*deg),yaw*deg);x=::yaw(V(1,0),yaw*deg);y=z.cross(x);
  V right=x*cosf(roll*deg)+y*sinf(roll*deg);
  y=z.cross(right);x=right;
  eye=target+z*dist;center=target;w=W;h=H;
  scale=W/width;f=scale*dist;
 }
 V project(V p)const{
  V q=p-eye; float d=-z.dot(q);return {w*.5f-.5f+x.dot(q)*(f/d),h*.5f-.5f+y.dot(q)*(f/d),d};
 }
};
struct Fragment{V p,n,col,rest,warp;float spec=0,ao=0,dep=1e6f;Kind mat=UNUSED;};
struct Depth{
 int w,h;float scale,distance=0;V x,y,dir,offset;
 vector<float> d;
 void setup(V light,int W,int H,float range,V center){
  dir=light.unit();x=V(0,1,0).cross(dir).unit();y=dir.cross(x);
  offset=center;w=W;h=H;scale=W/range;
  d.resize(w*h);fill(d.begin(),d.end(),-10000);
 }
 V project(V p)const{
  V q=p-offset;float d=dir.dot(q);
  float z=distance>0 ? scale*distance/max(1.f,distance-d) : scale;
  return {x.dot(q)*z+.5f*w,y.dot(q)*z+.5f*h,d};
 }
 float visible(V p,float bias,float radius, int count=12)const{
  V q=project(p);
  static const V pts[20]={{.13,.01},{-.3,.27},{.04,-.47},{.34,.4},{-.56,-.112},{.52,-.33},{-.17,.65},{-.36,-.61},{.69,.25},{-.72,.34},{.35,-.76},{.32,.79},{-.79,-.43},{.91,-.2},{-.53,.8},{-.08,-.97},{.67,.72},{-.94,-.01},{.04,.2},{.103,-.31}};
  float acc=0;
  for(int k=0;k<count;k++){
   int u=int(q.x+pts[k].x*radius+.5f),v=int(q.y+pts[k].y*radius+.5f);
   if((unsigned)u>=w||(unsigned)v>=h){acc+=1;continue;}
   float dz=d[v*w+u]-q.z;
   acc+=ss(bias+.17f,bias,dz);
  }
  return acc/count;
 }
};


#include "caustic.h"
struct World;
#include "foil/pose.h"
struct Glove;
// A physical shutter and iris. The centre is specified on the sweet's
// plane. The beam grows on its journey down to the seats and velvet.
struct FollowSpot {
 V aim,source,axis;
 float radius=0,altitude=0,level=0,catchlight=0,rise=0,tracking=0,filament=0;
 float radial(V p)const{
   V u=p-aim;float a=u.dot(axis);
   float dist2=max(0.f,u.dot(u)-a*a);
   return sqrtf(dist2)*altitude/(max(1.f,altitude-a)*radius);
 }
 float edge(float d)const{
   return ss(1.045f,.956f,d)*(.92f+.08f*ss(1.f,.45f,d));
 }
};
struct World {
 int N=0,W=0,H=0;
 std::string name;
 bool offence=false,chance=false,dictate=false,who=false,solo=false,release=false,encore=false;
 float phase=0,framef=0,t=0,focus=0,blur=0,grain=0;
 V exposureTarget,hero,gripPoint[2],keyDir=V(-.85f,-1.f,.75f).unit(),fillDir=V(.5f,.08f,1.f).unit();
 struct Lamp {V p,energy;float radius;};
 vector<Lamp> houseLights;
 void bulbs(vector<V>&color,const vector<float>&depth,int w,int h);
 SugarLight sugar;
 float shadowRange=252.f;
 vector<Surface> meshes;
 int group=0,staticCount=0;
 template<class F> Surface& grid(int nx,int ny,Kind kind,F fun,bool inv=false){
  auto&m=meshes.emplace_back(nx,ny,kind,group);
  for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
   Vertex &v=m.v[j*(nx+1)+i];v=fun(float(i)/nx,float(j)/ny);v.rest=v.p;
  }
  m.normals(inv);return m;
 }
 template<bool zpass,typename F> static void tri(V a,V b,V c,int w,int h,F draw){
  float minx=min(a.x,min(b.x,c.x)),maxx=max(a.x,max(b.x,c.x));
  float miny=min(a.y,min(b.y,c.y)),maxy=max(a.y,max(b.y,c.y));
  if(minx>w-1||miny>h-1||maxx<0||maxy<0)return;
  int x0=max(0,int(ceilf(minx))),y0=max(0,int(ceilf(miny))),x1=min(w-1,int(floorf(maxx))),y1=min(h-1,int(floorf(maxy)));
  if(x0>x1||y0>y1)return;
  V p=b-a,q=c-a;
  float det=p.x*q.y-p.y*q.x;if(fabsf(det)<1e-10f)return;
  float ix=q.y/det,iy=-q.x/det,jx=-p.y/det,jy=p.x/det;
  // The fillets and nail rails are long and oblique. Clip their scan
  // lines to the three edge inequalities before visiting sample centres.
  bool longEdge=x1-x0>48&&(x1-x0)*(y1-y0)>840;
  for(int y=y0;y<=y1;y++){
   float f=(x0-a.x)*ix+(y-a.y)*iy,g=(x0-a.x)*jx+(y-a.y)*jy;
   int start=x0,end=x1;
   if(longEdge){
    float left=0.f,right=x1-x0;
    auto crop=[&](float a,float b){
      if(b>1.e-10f)left=max(left,(-.00021f-a)/b);
      else if(b< -1.e-10f)right=min(right,(-.00021f-a)/b);
      else if(a<-.00021f)left=1.e8f;
    };
    crop(f,ix);crop(g,jx);crop(1.f-f-g,-ix-jx);
    if(left>right+1.f)continue;
    start=x0+max(0,int(left)-1);end=min(x1,x0+int(right)+1);
    f+=ix*(start-x0);g+=jx*(start-x0);
   }
   for(int x=start;x<=end;x++,f+=ix,g+=jx){
    if(f>-.00006f&&g>-.00006f&&f+g<1.00006f)draw(y*w+x,a.z+f*p.z+g*q.z,f,g);
   }
  }
 }
 vector<V> buf;
 vector<Fragment> sample;
 Depth key,fillDepth,beamDepth;
 FollowSpot spot;
 View cam;
 template<bool zpass>void raster(Surface&m,Depth&z){
  int w=zpass?z.w:int(cam.w),h=zpass?z.h:int(cam.h);
  if(buf.size()<m.v.size())buf.resize(m.v.size());
  float minx=w,maxx=0,miny=h,maxy=0;
  for(int i=0;i<(int)m.v.size();i++){
   V p=m.v[i].p;
   V t=buf[i]=(zpass?z.project(p):cam.project(p));
   minx=min(minx,t.x);maxx=max(maxx,t.x);miny=min(miny,t.y);maxy=max(maxy,t.y);
  }
  if(minx>=w||miny>=h||maxx<0||maxy<0)return;
  auto tf=[&](int i,int j,int k){
   V a=buf[i],b=buf[j],c=buf[k];
   if constexpr(!zpass){if(min({a.z,b.z,c.z})<2.f)return;}
   tri<zpass>(a,b,c,w,h,[&](int l,float dep,float v,float t){
    if constexpr(zpass)z.d[l]=max(z.d[l],dep);
    else{
     Fragment &f=sample[l];if(dep<0)return;
     auto &A=m.v[i],&B=m.v[j],&C=m.v[k];
     float u=1-v-t; float id=1.f/(u/a.z+v/b.z+t/c.z);if(id>=f.dep)return;
     u*=id/a.z;v*=id/b.z;t*=id/c.z;f.dep=id;
     f.p=A.p*u+B.p*v+C.p*t;f.n=A.n*u+B.n*v+C.n*t;
     f.rest=A.rest*u+B.rest*v+C.rest*t;f.warp=A.warp*u+B.warp*v+C.warp*t;
     f.col=A.color*u+B.color*v+C.color*t;f.ao=A.ao*u+B.ao*v+C.ao*t;
     f.spec=A.luster*u+B.luster*v+C.luster*t;f.mat=m.mat;
    }
   });
  };
  if(!m.index.empty()){for(auto&idx:m.index)tf(idx[0],idx[1],idx[2]);return;}
  for(int j=0;j<m.ny;j++)for(int i=0;i<m.nx;i++){int a=i+(m.nx+1)*j,b=a+m.nx+1;tf(a,a+1,b);tf(b,a+1,b+1);}
 }
 void shadow(Depth&z,V L,int size,float range,V center,bool lid=true){
  z.setup(L,size,size*7/8,range,center);
  for(auto&m:meshes)if(m.mat!=FLOOR)raster<true>(m,z);
 }

 // Physical sweeps. Circumferential profile rings include rolled edges and plating wear.
 void turn(V p,initializer_list<V> profile,int tint,Kind mat,float spec=.28f,int n=100,float teeth=0,int flute=0){
  vector<V> a(profile);
  grid(n,int(a.size())-1,mat,[&](float u,float v){
   int ix=lrintf(v*(a.size()-1));V h=a[ix];
   float angle=2*pi*u;
   float rr=max(.001f,h.x)*(flute?1.f/cosf(fmodf(angle+pi/flute,2*pi/flute)-pi/flute):1.f);
   if(teeth)rr+=.087f*cosf(angle*teeth);
   V point=p+V(cosf(angle)*rr,sinf(angle)*rr,h.y);
   float scuff=(.3f+ss(-.16f,.23f,noise(point.x*1.9f,point.y*1.7f)))*h.z;
   return Vertex(point,mix(hex(tint),hex(0xb1a48c),sat(scuff)),spec,.98f);
  });
 }
 void disc(V p,float r,float h,int c,Kind m,float spec=.18f,float b=.31f,int n=84,int flute=0){
  b=min({b,h*.49f,r*.38f});
  turn(p,{{r-b,0},{r-b*.23f,b*.16f},{r,b},{r,h-b},{r-b*.26f,h-b*.23f},{r-b,h},{r-1.2f*b,h},{.001f,h}},c,m,spec,n,0,flute);
 }
 void ring(V p,float r,float tube,int c,Kind m,float spec=.39f,int n=116){
  grid(n,12,m,[&](float u,float v){float a=2*pi*u,e=2*pi*v,R=r+tube*cosf(e);return Vertex(p+V(R*cosf(a),R*sinf(a),tube*sinf(e)),hex(c),spec);});
 }
 // Three-quarter rolled edge of a folded metal or moulded rubber body.
 void block(V p,float w,float h,float depth,float corner,float bevel,int c,Kind mat,float spec=.11f,float rot=0){
  corner=max(.06f,min({corner,w*.495f,h*.495f}));bevel=min({bevel,corner*.92f,depth*.72f});
  int n=corner>4?18:8;
  int e=n+1;
  grid(4*e,8,mat,[&](float u,float v){
   int i=lrintf(u*4*e),k=i/e;float a=(k+(i%e)/float(n))*.5f*pi;
   V cornerCenter=V((w*.5f-corner)*((k+1)%4<2?1:-1),(h*.5f-corner)*(k%4<2?1:-1));
   float z=depth,q=corner;
   int j=lrintf(v*8);
   if(j==0)z=0;
   else if(j<=6){float phi=(j-1)*.1f*pi;z=depth-bevel+bevel*sinf(phi);q=corner-bevel+bevel*cosf(phi);}
   else q=corner-bevel;
   V pos=cornerCenter+V(q*cosf(a),q*sinf(a));
   if(j==7)pos*=.96f;
   if(j==8)pos=V(0);
   float erode=j>1&&j<7?.11f:0;
   return Vertex(p+V(pos.x,pos.y,z).rot(rot),mix(hex(c),hex(0xaa956d),erode*ss(-.1f,.31f,noise(pos.x*1.2f,pos.y))),spec);
  });
 }
 template<class F> void wire(int count,int n,F point,float radius,int tint,Kind mat,float spec=.21f){
  V t0=(point(1.f/count)-point(0.f)).unit();
  V b=(abs(t0.z)>.91f?V(1,0,0):V(0,0,1)).cross(t0).unit();
  vector<V> q(count+1),x(count+1),y(count+1);
  for(int j=0;j<=count;j++){
   float s=j/float(count);
   V a=(point(min(1.f,s+.33f/count))-point(max(.0f,s-.33f/count))).unit();
   b=(b-a*a.dot(b)).unit();q[j]=point(s);x[j]=b;y[j]=a.cross(b);
  }
  grid(n,count,mat,[&](float u,float v){
   int j=lrintf(v*count);
   return Vertex(q[j]+(x[j]*cosf(2*pi*u)+y[j]*sinf(2*pi*u))*radius,hex(tint),spec);
  });
 }
 void rod(V a,V b,float r,int col,Kind mat,float spec=.14f,int n=12){
  wire(1,n,[&](float t){return mix(a,b,t);},r,col,mat,spec);
 }

 void apply(int first,Pose p){
  for(int i=first;i<(int)meshes.size();i++)for(auto&v:meshes[i].v){
   v.p=p.op(v.p);v.n=p.dir(v.n);v.warp=p.dir(v.warp);
  }
 }
 void apply(int first,V offset,V angles){
  Pose p;p.x=angles.x*deg;p.y=angles.y*deg;p.z=angles.z*deg;p.shift=offset;apply(first,p);
 }

 void pearl(V p,V radii, int tint,Kind mat,float bright=.39f,int n=28,int levels=19);
 void props();
 V ground(const Fragment&f,V n,V v,float sun,float sky);
 void theatre();
 void proscenium();
 void lightPlot(float f);
 void setting(float frame);
 V optTarget; float exposure=1;
 float lightSwing=0,head=0;
 V look[4];
 void build(std::string shot,int width,int h,int total);
 void frame(int w,int h,int n);
 void scene(float f);
 V shade(const Fragment& f,int i,int j);
 V under(const Fragment& f,int i,int j);
 void hand(const Glove&g);
};
