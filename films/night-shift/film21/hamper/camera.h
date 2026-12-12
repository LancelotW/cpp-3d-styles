#pragma once
#include "metric.h"
#include "press/press.h"
enum Kind{
 UNUSED,REED,STAKE,CORE,RIM,RIBBON,STITCH,BRASS,LEATHER,
 COVER,SHEET,CUT,ROSSO,ORO,BLU,PILE,CORD,
 ENAMEL,TEAK,WATER,PENNANT,SHADOWONLY
};
struct Vertex {
 V p, color, n, uv;
 float luster=.04f,ao=1;
 Vertex(){}
 Vertex(V q,V c,float s=.04f,float o=1,V at=V()):p(q),color(c),uv(at),luster(s),ao(o){}
};

struct Surface {

 int nx,ny; Kind mat;
 vector<Vertex> v;


 Surface(int x,int y,Kind m):nx(x),ny(y),mat(m),v((x+1)*(y+1)){}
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
struct Fragment{V p,n,col,uv;float spec=0,ao=0,dep=1e6f;Kind mat=UNUSED;};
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
 float visible(V p,V n,float bias,float radius)const;
};

struct World {
 int W=0,H=0,w=0,h=0,N=0;
 bool first=false,last=false,fine=false,draft=false;
 unsigned fixed=0;
 vector<Surface> meshes;
 stella::Press print;
 V sun=V(-.51f,-.36f,.78f).unit(),fill=V(.67f,.71f,1.28f).unit();
 float f=0,t=0,start=0,wind=0;
 float focus=0,blur=0,diopter=0,swing=0;
 V intercept;
 vector<float> mapSun,mapSky;
 template<class F> Surface& grid(int nx,int ny,Kind kind,F fun,bool inv=false){
  auto&m=meshes.emplace_back(nx,ny,kind);
  for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
   Vertex &v=m.v[j*(nx+1)+i];v=fun(float(i)/nx,float(j)/ny);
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
  // Long tapered reeds and bindings are often oblique. Clip their scan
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
 Depth key,sky,gull;
 vector<float> caustic;
 struct Threadlet{V p,n,across,dye;float height,shade;};
 vector<Threadlet> loops;
 void nap(const Surface&m,int id,float direction,int length,int end);
 void fibres(vector<V>&lit) const;
 void sunflecks();
 void shadowPlay();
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
     f.uv=A.uv*u+B.uv*v+C.uv*t;
     f.col=A.color*u+B.color*v+C.color*t;f.ao=A.ao*u+B.ao*v+C.ao*t;
     f.spec=A.luster*u+B.luster*v+C.luster*t;f.mat=m.mat;
    }
   });
  };

  for(int j=0;j<m.ny;j++)for(int i=0;i<m.nx;i++){int a=i+(m.nx+1)*j,b=a+m.nx+1;tf(a,a+1,b);tf(b,a+1,b+1);}
 }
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
 // Three-quarter rolled edge of a folded metal or moulded rubber body.
 void block(V p,float w,float h,float depth,float corner,float bevel,int c,Kind mat,float spec=.11f,float rot=0){
  corner=max(.06f,min({corner,w*.495f,h*.495f}));bevel=min({bevel,corner*.92f,depth*.72f});
  int n=corner>4?15:6;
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
 void apply(int first,Pose p){
  for(int i=first;i<(int)meshes.size();i++)for(auto&v:meshes[i].v){
   v.p=p.op(v.p);v.n=p.dir(v.n);
  }
 }
 void apply(int first,V offset,V angles){
  Pose p;p.x=angles.x*deg;p.y=angles.y*deg;p.z=angles.z*deg;p.shift=offset;apply(first,p);
 }


 void load(string name,int width,int height,int total);
 void frame(int frame);
 void expose();
 void mirror(Depth&z,V light,int n,float extent);
 V shade(const Fragment&f,int x,int y)const;
 void camera();
 void bench();
 void paper();
 V paperPoint(float u,float v,float leaf=0)const;
 void rigging();
 void hamper();
 void floor();
 void basket();
 void handle(float side);
 void trim();
 void rolls();
 void bath(int number);
 void water();
 void webbing();
 float glimmer(V p,float freq=1)const;
 float shadePass(V p)const;
 float contact(int x,int y,V p,V n)const;
 V textiles(V n,const Fragment&f,V light,float direct,float rim,float fill)const;
 V paperStock(V p,V n,const Fragment&f,V light,float direct)const;

};
