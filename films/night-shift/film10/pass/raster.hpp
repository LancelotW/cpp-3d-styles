#pragma once
#include "pass.hpp"
#include "axles.hpp"
namespace photography {
inline V refl(V d,V n){return d-n*(2.f*dot(d,n));}
inline float peak(V a){return std::max({a.x,a.y,a.z});}
inline float luma(V a){return .231f*a.x+.685f*a.y+.084f*a.z;}
inline V atLeast(V a,float v=0){return V(std::max(v,a.x),std::max(v,a.y),std::max(v,a.z));}
inline V maxV(V a,V b){return V(std::max(a.x,b.x),std::max(a.y,b.y),std::max(a.z,b.z));}
inline V minV(V a,V b){return V(std::min(a.x,b.x),std::min(a.y,b.y),std::min(a.z,b.z));}
inline float fifth(float q){return sq(sq(q))*q;}
inline float cube(float x){return x*x*x;}
inline int clampIx(int x,int w){return std::max(0,std::min(w-1,x));}
inline float bell(float t){return 1.f/sq(1.f+t*t);}
struct Layer {
 int w=0,h=0;std::vector<V> pixel;
 void size(int W,int H){w=W;h=H;pixel.resize(w*h);}
 V sample(float x,float y)const{
  x=std::clamp(x,0.f,w-1.001f);y=std::clamp(y,0.f,h-1.001f);
  int i=int(y)*w+int(x);float dx=x-int(x),dy=y-int(y);
  return mix(mix(pixel[i],pixel[i+1],dx),mix(pixel[i+w],pixel[i+w+1],dx),dy);
 }
 void shrink(const Layer& a){
  size(std::max(2,a.w/2),std::max(2,a.h/2));
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int k=std::min(2*y,a.h-2)*a.w+std::min(2*x,a.w-2);
   pixel[y*w+x]=(a.pixel[k]+a.pixel[k+1]+a.pixel[k+a.w]+a.pixel[k+a.w+1])*.25f;
  }
 }
};
struct Fragment {V n;Mat m;float station=0,x=0;int object=0;};
struct Vertex {V p,n,uv;};
struct Film {
 Camera cam;
 int w=0,h=0;bool mirror=false,depthOnly=false;V plane,N;
 std::vector<float> inv;
 std::vector<Fragment> g;
 size_t ntri=0,drawn=0;
 void init(Camera c,int width,int height,bool mirrored,V p,V n){
  cam=c;w=width;h=height;mirror=mirrored;plane=p;N=n;
  cam.focal=c.focal*w/c.w;cam.w=w;cam.h=h;
  if(mirror){cam.p=p+refl(c.p-p,n);cam.r=refl(c.r,n);cam.u=refl(c.u,n);cam.f=refl(c.f,n);}
  inv.resize(w*h);if(!depthOnly)g.resize(w*h);
 }
 inline Vertex cut(Vertex a,Vertex b)const{
  float t=(cam.nearZ-a.p.z)/(b.p.z-a.p.z);
  Vertex k{mix(a.p,b.p,t),mix(a.n,b.n,t),mix(a.uv,b.uv,t)};k.p.z=cam.nearZ;return k;
 }
 void draw(Vertex a,Vertex b,Vertex c,const Mat& m,int variant,int obj){
  float ia=1/a.p.z,ib=1/b.p.z,ic=1/c.p.z;
  float ax=.5f*(w-1)+cam.focal*a.p.x*ia,ay=.5f*(h-1)-cam.focal*a.p.y*ia;
  float bx=.5f*(w-1)+cam.focal*b.p.x*ib,by=.5f*(h-1)-cam.focal*b.p.y*ib;
  float cx=.5f*(w-1)+cam.focal*c.p.x*ic,cy=.5f*(h-1)-cam.focal*c.p.y*ic;
  float x0=std::min({ax,bx,cx}),x1=std::max({ax,bx,cx}),y0=std::min({ay,by,cy}),y1=std::max({ay,by,cy});
  if(x1<0||x0>w-1||y1<0||y0>h-1)return;
  int L=std::max(0,int(ceilf(x0))),R=std::min(w-1,int(floorf(x1))),T=std::max(0,int(ceilf(y0))),B=std::min(h-1,int(floorf(y1)));
  if(L>R||T>B)return;
  float x10=bx-ax,x20=cx-ax,y10=by-ay,y20=cy-ay;
  float det=x10*y20-x20*y10;if(fabsf(det)<1.e-8f)return;
  float id=1/det,du=y20*id,dv=-y10*id,eu=-x20*id,ev=x10*id;
  float duv=0;
  if(variant>=0){
   V q=(b.uv-a.uv)*du+(c.uv-a.uv)*dv,v=(b.uv-a.uv)*eu+(c.uv-a.uv)*ev;
   duv=sqrtf(std::max(dot(q,q),dot(v,v)));
  }
  drawn++;
  bool scan=(R-L>9&&B-T>1);
  float k0=y10!=0?x10/y10:0,k1=cy!=by?(cx-bx)/(cy-by):0,k2=y20!=0?x20/y20:0;
  float zz=0,zu=0,zv=0;
  if(mirror){zz=a.uv.z*ia;zu=b.uv.z*ib;zv=c.uv.z*ic;}
  for(int y=T;y<=B;y++){
   int lo=L,hi=R;
   if(scan){
    float low=x1,high=x0;
    auto side=[&](float px,float py,float qy,float slope){
     if((y>=py&&y<=qy)||(y<=py&&y>=qy)){float x=px+(y-py)*slope;low=std::min(low,x);high=std::max(high,x);}
    };
    side(ax,ay,by,k0);side(bx,by,cy,k1);side(ax,ay,cy,k2);
    lo=std::max(lo,int(floorf(low)) );hi=std::min(hi,int(ceilf(high)));
   }
   float ayk=(y-ay)*eu,byk=(y-ay)*ev;
   int ix=y*w+lo;
   for(int x=lo;x<=hi;x++,ix++){
    float u=(x-ax)*du+ayk,v=(x-ax)*dv+byk,wn=1-u-v;
    if(u<-.000024f||v<-.000024f||wn<-.000024f)continue;
    float d=ia*wn+ib*u+ic*v;
    if(d<=inv[ix])continue;
    if(mirror&&zz*wn+zu*u+zv*v<-.0018f*d)continue;
    if(depthOnly){inv[ix]=d;continue;}
    float depth=1/d;V weights(ia*wn*depth,ib*u*depth,ic*v*depth);
    V n=a.n*weights.x+b.n*weights.y+c.n*weights.z;
    V uv;Mat mat=m;
    if(variant!=-1){
     uv=a.uv*weights.x+b.uv*weights.y+c.uv*weights.z;
     if(variant>=0&&!forest::cutout(variant,uv.x,uv.y,duv,mat,n))continue;
    }
    inv[ix]=d;g[ix]={n,mat,uv.x,uv.y,obj};
   }
  }
 }
 inline void raster(const Tri& q,int obj){
  ntri++;if(mirror&&q.m.kind==K_ROAD)return;
  V a=cam.local(q.a),b=cam.local(q.b),c=cam.local(q.c);
  float zn=cam.nearZ;
  if(a.z<zn&&b.z<zn&&c.z<zn)return;
  float xr=.5f*w/cam.focal,yr=.5f*h/cam.focal;
  if((a.x>a.z*xr&&b.x>b.z*xr&&c.x>c.z*xr)||(a.x<-a.z*xr&&b.x<-b.z*xr&&c.x<-c.z*xr)||
     (a.y>a.z*yr&&b.y>b.z*yr&&c.y>c.z*yr)||(a.y<-a.z*yr&&b.y<-b.z*yr&&c.y<-c.z*yr))return;
  Vertex A{a,q.na,q.ua},B{b,q.nb,q.ub},C{c,q.nc,q.uc};
  if(mirror){
   A.uv.z=dot(q.a-plane,N);B.uv.z=dot(q.b-plane,N);C.uv.z=dot(q.c-plane,N);
   if(std::max({A.uv.z,B.uv.z,C.uv.z})<-.002f)return;
  }
  if(a.z>=zn&&b.z>=zn&&c.z>=zn)draw(A,B,C,q.m,q.variant,obj);
  else{
   Vertex v[]={A,B,C},z[5];int k=0;
   for(int i=0;i<3;i++){Vertex l=v[i],r=v[(i+1)%3];
    if(l.p.z>=zn)z[k++]=l;
    if((l.p.z>=zn)!=(r.p.z>=zn))z[k++]=cut(l,r);}
   for(int i=2;i<k;i++)draw(z[0],z[i-1],z[i],q.m,q.variant,obj);
  }
 }
};
#include "probe.hpp"
#include "shadow.hpp"
struct Motion {float dx=0,dy=0,dof=0;};
struct Practical;
struct Stage {
 // The wet negative is addressed in 32-pixel blocks. Each owns a complete
 // five-level pyramid, so sparse off-axis patches need no approximation.
 static constexpr int tileBits=5, tileSize=1<<tileBits;
 using Develop=void(*)(Stage&,const Scene&,int,int);
 Develop develop=nullptr;
 const Practical* rig=nullptr;
 int across=0,developed=0;
 std::vector<unsigned char> ready;
 inline void request(const Scene& s,int x,int y){
  auto& r=ready[y*across+x];
  if(!r){r=1;developed++;develop(*this,s,x,y);}
 }
 inline void expose(const Scene& s,const Layer& map,int level,float x,float y){
  int l=std::clamp(int(x),0,map.w-2),u=std::clamp(int(y),0,map.h-2),bits=tileBits-level;
  int tx=l>>bits,ty=u>>bits,bx=(l+1)>>bits,by=(u+1)>>bits;
  request(s,tx,ty);
  if(bx!=tx)request(s,bx,ty);
  if(by!=ty){request(s,tx,by);if(tx!=bx)request(s,bx,by);}
 }
 inline V mirrorSample(const Scene& s,int level,float u,float v){
  const auto& a=reflections[level];float x=u*a.w-.5f,y=v*a.h-.5f;
  if(develop)expose(s,a,level,x,y);
  return a.sample(x,y);
 }

 Film main,mirror; Layer reflections[6]; V ground;
 AxleSeats axles,priorAxles;
 Probe probe[2];bool probes=false; RigShadows shadows;
 bool reflect=true;
 std::vector<Motion> motion;
 void prepare(Scene& s){
  axles.measure(s.car);priorAxles.measure(s.prevCar);
  probes=!(s.shot=="bridges"||s.shot=="jump"||s.shot=="visitor"||s.shot=="bend")&&!std::getenv("PASS_NO_CUBE");
  if(probes){
   int size=std::clamp(int(s.w*.088f),96,160);
   for(int i=0;i<2;i++)probe[i].prepare(s,i,size);
   s.extras=17.f;
  }
  Road roadCenter=road(.5f*(s.car[0].station+s.car[1].station));ground=roadCenter.p;
  main.init(s.cam,s.w,s.h,false,ground,roadCenter.u);
  float fraction=s.shot=="visitor"||s.shot=="jump"?.67f:.50f;
  if(s.shot=="bridges"||s.shot=="bend"||s.shot=="outside")fraction=.34f;
  mirror.init(s.cam,std::max(12,int(s.w*fraction+.5f)),std::max(8,int(s.h*fraction+.5f)),true,ground,roadCenter.u);
  motion.resize(s.w*s.h);s.depth.resize(s.w*s.h);s.image.resize(s.w*s.h);
  s.renderData=this;
  s.submit=[](Scene& s,const Tri& tri){
   Stage& stage=*(Stage*)s.renderData;
   auto submit=[&](const Tri& face){
    stage.main.raster(face,s.object);
    if(stage.reflect)stage.mirror.raster(face,s.object);
    stage.shadows.raster(face,s.object);
    if(stage.probes&&s.object<3){
     if(s.object!=1)stage.probe[0].submit(face,s.object);
     if(s.object!=2)stage.probe[1].submit(face,s.object);
    }
   };
   if((s.object==1||s.object==2)&&garage::wheelMat(tri.m)){
    int id=s.object-1;V offset=stage.axles.at(id,s.car[id].local(tri.a));
    Tri face=tri;face.a+=offset;face.b+=offset;face.c+=offset;submit(face);
   }else submit(tri);
  };
  s.lookup=[](const Scene& s,const Hit& h,float dx,float dy,float blur){
   auto& stage=*(Stage*)s.renderData;
   float u=(h.px+.5f+dx)/s.w,v=(h.py+.5f+dy)/s.h;
   float width=blur*(float(stage.mirror.w)/s.w);
   int lev=0;while(width>1.45f&&lev<4){width*=.5f;lev++;}
   V color=stage.mirrorSample(s,lev,u,v);
   if(width>.64f)color=mix(color,stage.mirrorSample(s,lev+1,u,v),sat((width-.64f)*1.24f));
   return color;
  };
 }
};
}
