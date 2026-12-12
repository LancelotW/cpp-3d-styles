// BORROWED LIGHT // Dispatch. A parked Land Rover in the second exterior unit’s blackout. X right, Y down, Z out of the panel in millimetres.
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
 V(float a,float b,float c=0):x(a),y(b),z(c){}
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
enum Kind {TYPE,PANEL, BADGE, GLASS, NICKEL, BRASS, RUBBER, BAKELITE, LENS, FACE, SKIN, WELT, STITCH, WOOL, RUST, BULB, WINDOW, CAB, TAPE, LED, MATTE};
struct Vertex {
 V p, color, n, rest;
 float luster=.04f,ao=1;
 Vertex(){}
 Vertex(V q,V c,float s=.04f,float o=1):p(q),color(c),luster(s),ao(o){}
};
struct Lettering;
struct Surface {
 Lettering *stamp=nullptr;
 int nx,ny; Kind mat;
 vector<Vertex> v;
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
  V q=p-eye; float d=-z.dot(q);return {w*.5f+x.dot(q)*(f/d),h*.5f+y.dot(q)*(f/d),d};
 }
};
struct Fragment{V p,n,col,rest;V velocity;bool actor=false;float spec=0,ao=0,dep=1e6f;Kind mat=PANEL;};
struct Depth{
 int w,h;float scale;V x,y,dir,offset;
 vector<float> d;
 void setup(V light,int W,int H,float range,V center){
  dir=light.unit();x=V(0,1,0).cross(dir).unit();y=dir.cross(x);
  offset=center;w=W;h=H;scale=W/range;
  d.resize(w*h);fill(d.begin(),d.end(),-10000);
 }
 V project(V p)const{
  V q=p-offset;return {x.dot(q)*scale+.5f*w,y.dot(q)*scale+.5f*h,dir.dot(q)};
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

// Foundry lettering, printed on etched and embossed nameplates.
struct Lettering {
 int w,h;
 vector<unsigned char> px;
 Lettering(string str,string font){
  auto fc=CFStringCreateWithCString(NULL,font.c_str(),kCFStringEncodingUTF8);
  CTFontRef face=CTFontCreateWithName(fc,128,NULL); CFRelease(fc);
  const void *keys[]={kCTFontAttributeName,kCTForegroundColorFromContextAttributeName};
  const void *values[]={face,kCFBooleanTrue};
  auto d=CFDictionaryCreate(NULL,keys,values,2,&kCFTypeDictionaryKeyCallBacks,&kCFTypeDictionaryValueCallBacks);
  auto ss=CFStringCreateWithCString(NULL,str.c_str(),kCFStringEncodingUTF8);
  auto s=CFAttributedStringCreate(NULL,ss,d);
  auto line=CTLineCreateWithAttributedString(s);
  auto box=CTLineGetBoundsWithOptions(line,kCTLineBoundsUseGlyphPathBounds);
  w=ceil(box.size.width)+2;h=ceil(box.size.height)+2;
  px.resize(w*h);
  auto cs=CGColorSpaceCreateDeviceGray();
  auto c=CGBitmapContextCreate(px.data(),w,h,8,w,cs,kCGImageAlphaNone);
  CGContextSetGrayFillColor(c,1,1);
  CGContextSetTextPosition(c,1-box.origin.x,1-box.origin.y);
  CTLineDraw(line,c);
  CGContextRelease(c);CGColorSpaceRelease(cs);CFRelease(line);CFRelease(s);CFRelease(ss);CFRelease(d);CFRelease(face);
 }
 float get(float x,float y){
  int i=clamp(int(x*w),0,w-1),j=clamp(int(y*h),0,h-1);
  return px[i+j*w]*(1.f/255);
 }
};
map<string,Lettering> filmType;
struct World {
 vector<Surface> meshes;
 int group=0;
 bool radio=false;
 float t=0,head=1;
 V cowl;
 Pose toggle,mic;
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
  for(int y=y0;y<=y1;y++){
   float f=(x0-a.x)*ix+(y-a.y)*iy,g=(x0-a.x)*jx+(y-a.y)*jy;
   for(int x=x0;x<=x1;x++,f+=ix,g+=jx){
    if(f>-.00006f&&g>-.00006f&&f+g<1.00006f)draw(y*w+x,a.z+f*p.z+g*q.z,f,g);
   }
  }
 }
 vector<V> buf;
 vector<Fragment> sample,back;
 vector<vector<V>> advance;
 bool moving=false;
 V *trajectory=nullptr;
 void exposure(vector<V>&lit,vector<float>&coc,int w,int h,float ev);
 Depth key,fillDepth;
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
   tri<zpass>(a,b,c,w,h,[&](int l,float dep,float v,float t){
    if constexpr(zpass)z.d[l]=max(z.d[l],dep);
    else{
     Fragment &f=sample[l];if(dep<0)return;
     auto &A=m.v[i],&B=m.v[j],&C=m.v[k];
     float u=1-v-t; float id=1.f/(u/a.z+v/b.z+t/c.z);if(id>=f.dep)return;u*=id/a.z;v*=id/b.z;t*=id/c.z;if(m.stamp && m.stamp->get(A.luster*u+B.luster*v+C.luster*t,A.ao*u+B.ao*v+C.ao*t)<.50f)return;f.dep=id;
     f.p=A.p*u+B.p*v+C.p*t;f.n=A.n*u+B.n*v+C.n*t;
     f.rest=A.rest*u+B.rest*v+C.rest*t;
     f.actor=trajectory;
     if(trajectory){
      V dest=trajectory[i]*u+trajectory[j]*v+trajectory[k]*t;
      V a=cam.project(f.p),b=cam.project(dest);
      f.velocity=(b-a).xy();
     }
     f.col=A.color*u+B.color*v+C.color*t;f.ao=A.ao*u+B.ao*v+C.ao*t;
     f.spec=A.luster*u+B.luster*v+C.luster*t;f.mat=m.mat;if(m.stamp){f.spec=.016f;f.ao=1;}
    }
   });
  };
  for(int j=0;j<m.ny;j++)for(int i=0;i<m.nx;i++){int a=i+(m.nx+1)*j,b=a+m.nx+1;tf(a,a+1,b);tf(b,a+1,b+1);}
 }
 void shadow(Depth&z,V L,int size,float range,V center,bool lid=true){
  z.setup(L,size,size*7/8,range,center);
  for(auto&m:meshes)if(m.mat!=WINDOW&&m.mat!=TYPE)raster<true>(m,z);
 }

 void label(V p,string s,float wd,float ht,int tint,float rot=0,string font="HelveticaNeue-CondensedBold"){
  string k=s+font;
  auto it=filmType.try_emplace(k,s,font).first;
  auto&m=grid(3,1,TYPE,[&](float u,float v){return Vertex(p+V((u-.5f)*wd,(v-.5f)*ht).rot(rot),hex(tint),u,v);});
  m.stamp=&it->second;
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
 void screw(V p,float sc,float angle){
  float r=sc*2.5f;
  disc(p,r*1.33f,.47f*sc,0x343e3d,RUBBER);
  turn(p,{{r,.22f*sc},{r,.64f*sc},{r*.89f,1.11f*sc},{r*.57f,1.46f*sc},{.01f,1.52f*sc}},0x968b77,NICKEL,.64f,45);
  block(p+V(0,0,1.33f*sc),4.24f*sc,.64f*sc,.22f*sc,.12f,.036f,0x181515,MATTE,.03f,angle);
  block(p+V(0,0,1.51f*sc)+V(.3f,.28f).rot(angle)*sc,3.21f*sc,.11f*sc,.06f*sc,.052f,.021f,0xb2b4ab,NICKEL,.89f,angle);
 }
 void pilot(V p,bool red){
  disc(p,13.4f,1.4f,0x151a19,RUBBER,.12f);
  ring(p+V(0,0,1.23f),11.92f,.72f,0x9c8c6d,BRASS,.48f);
  turn(p,{{12.3f,1.3f},{12.2f,2.3f},{11.8f,3.9f,.10f},{11.62f,6.7f},{11.39f,7.14f,.19f},{10.82f,7.6f},{9.62f,7.67f},{9.33f,7.45f,.13f},{8.72f,6.8f},{8.62f,5.9f}},0x353832,BAKELITE,.27f,256,72.f);
  ring(p+V(0,0,7.13f),9.23f,.27f,0x908575,NICKEL,.51f);
  int c=red?0x711e14:0x0c4738;
  grid(136,80,LENS,[&](float u,float v){float r=.003f+8.93f*v,a=u*2*pi;
   float w=sinf(a*40)*.31f+cosf(4.1f*r);
   float z=9.77f-.028f*r*r-.025f*powf(v,22.f)-.5f*powf(v,13.f);
   return Vertex(p+V(r*cosf(a),r*sinf(a),z),hex(c)*(.65f+.25f*w+.57f*expf(-r*.8f)),.58f);
  });
 }
 void instrument(V p,float r,bool volt){
  auto pos=[&](float x,float y,float z){return p+V(x*r,y*r,z);};
  int ink=volt?0x241e18:0xdcc595,base=volt?0xe7d9b7:0x131613;
  disc(p,r*1.1f,3,0x151616,RUBBER,.12f,1.1f,144);
  disc(pos(0,0,2),r*1.04f,5.3f,0x222322,BAKELITE,.27f,1.1f,132);
  disc(pos(0,0,7),r*.949f,.32f,base,FACE,.035f,.04f,180);
  turn(p,{{1.06f*r,2},{1.07f*r,6},{1.057f*r,8.4f,.24f},{1.024f*r,10.3f,.11f},{r,10.8f},{.952f*r,10.62f,.12f},{.938f*r,9.84f},{.931f*r,8.14f},{.914f*r,7.48f}},0x34342f,BAKELITE,.3f,164);
  ring(pos(0,0,9.7f),r*1.017f,.8f,0x9c9986,NICKEL,.59f,180);
  ring(pos(0,0,8.05f),r*.93f,.63f,0x867c68,BRASS,.48f,180);
  int cnt=volt?50:60;
  float arc=volt?2.15f:4.38f;
  V o=pos(0,volt?.38f:.0f,7.72f);
  for(int i=0;i<=cnt;i++){
   float a=arc*(i/float(cnt)-.5f);
   V dir=V(sinf(a),-cosf(a));
   float ext=volt?1.111f-.308f*powf(abs(i*2.f/cnt-1.f),1.93f):.843f;
   float d=i%10==0?.159f:i%5==0?.112f:.072f;
   int ink2=(!volt&&i>50)?0xc45829:ink;
   rod(o+dir*(ext*r),o+dir*((ext-d)*r),i%5==0?.35f:.16f,ink2,MATTE,.021f,6);
   if(i%10==0){string s=to_string(i*(volt?5:2));V pt=o+dir*((ext-d-.104f)*r);
    label(pt,s,.075f*r*s.size(),.109f*r,ink2,0,"HelveticaNeue-Bold");
   }
   if(i&&volt){
    float ap=arc*((i-1)/float(cnt)-.5f),prev=volt?1.111f-.308f*powf(abs((i-1)*2.f/cnt-1.f),1.93f):.843f;
    rod(o+dir*ext*r,o+V(sinf(ap),-cosf(ap))*prev*r,.135f,ink,MATTE,.01f,5);
   }
  }
  if(volt){
   label(pos(0,.022f,7.64f),"V",.17f*r,.204f*r,ink,0,"HelveticaNeue-Bold");
   label(pos(0,.722f,7.64f),"MOVING IRON",r*.52f,r*.054f,0x71624e);
   label(pos(-.5f,.453f,7.64f),"~",r*.12f,r*.05f,ink);
  }else{
   label(pos(0,-.259f,7.64f),"km/h",r*.33f,r*.089f,0xdab473);
   block(pos(0,.27f,7.4f),.94f*r,.21f*r,.52f,.49f,.16f,0x090807,RUBBER);
   for(int i=0;i<6;i++){V q=pos((i-2.5f)*.141f,.271f,8);
    block(q,r*.123f,r*.18f,.19f,.4f,.09f,i==5?0xd9a357:0x2b251c,MATTE);
    label(q+V(0,0,.26f),string(1,"184267"[i]),r*.072f,r*.112f,i==5?0x261c11:0xe7d4a4);
   }
   label(pos(0,.542f,8),"SMITHS",.45f*r,.086f*r,0xc9ab7b);
  }
  float ang=volt?-1.071f:-2.19f;
  V d=V(sinf(ang),-cosf(ang));V hub=o+V(0,0,.86f);
  rod(hub-d*(.174f*r),hub+d*(r*(volt?.845f:.79f)),volt?.37f:.79f,volt?0x17120f:0xe88240,MATTE,.025f);
  disc(hub,r*.112f,1.34f,0x2a271f,BAKELITE,.19f);
  disc(hub+V(0,0,1.39f),r*.042f,.28f,0xb5a794,NICKEL,.57f);
  if(volt){screw(pos(-.49f,.641f,7.4f),.54f,.17f);screw(pos(.49f,.641f,7.4f),.54f,-.8f);}
 }


 // Steel mounting bushing, anti-rotation tang and a chipped original red phenolic key.
 void lever(V o,bool main){
  disc(o,17.2f,1.4f,0x1d2523,RUBBER,.081f);
  disc(o+V(0,0,1.2f),15.7f,1.8f,0x76694e,BRASS,.52f,.3f);
  turn(o,{{14.73f,3},{14.9f,3.33f},{14.96f,4.1f},{14.34f,4.47f},{11.6f,4.49f},{11.2f,4.02f},{11.07f,3.12f}},0x9f9a83,NICKEL,.52f);
  disc(o+V(0,0,4.26f),10.81f,4.42f,0x7b7665,NICKEL,.69f,.46f,120,6);
  for(int i=0;i<5;i++)ring(o+V(0,0,8.69f+.7f*i),8.45f,.39f,0x929389,NICKEL,.71f);
  turn(o,{{8.64f,11.62f},{8.41f,12.1f},{7.44f,12.42f},{6.71f,12.35f},{6.03f,11.73f},{6.f,9.7f}},0xa79e89,NICKEL,.65f);
  disc(o+V(0,0,10),6.24f,1.21f,0x151719,RUBBER,.035f);
  group=main?1:0;
  V base=o+V(0,0,11.38f);
  turn(base,{{5.29f,-1.7f},{5.38f,.56f},{5.04f,2.07f},{4.12f,3.53f},{3.21f,4.34f},{2.94f,5.12f},{2.95f,15.7f},{3.34f,16.16f},{3.65f,17.3f}},0xa9a597,NICKEL,.82f,92);
  turn(base,{{3.5f,15.3f},{4.3f,15.5f},{4.78f,16.13f},{5.25f,18.3f},{6.26f,24.17f,.086f},{6.54f,28.3f,.12f},{6.62f,31.8f},{6.32f,34.1f,.14f},{5.64f,35.2f,.22f},{4.31f,36.28f},{3.15f,36.75f},{1.48f,37.17f},{.001f,37.18f}},
      main?0xb03820:0x262422,BAKELITE,.23f,116);
  ring(base+V(0,0,16.83f),4.92f,.47f,0x988a70,NICKEL,.67f);
  group=0;
 }
 V sw={-6,9,0},meter={-81,-.7f,.1f};
 void mount(){
  block({0,0,-21},556,265,18,8,2,0x222829,PANEL,.12f);
  block({-23,1,-8.22f},291,193,8,10,3.3f,0x52605e,PANEL,.142f);
  block({-23,1,-4.83f},288,190,4.86f,8,1.4f,0x485757,PANEL,.136f);
  for(int i:{-1,1})for(int j:{-1,1})screw({-23+i*135.f,1+j*84.f,0},1.57f,i+j*.44f);
  // Raised engraved strip; lopsided relabelling for the lamps.
  V b(-6,-37,.1f);
  block(b,102.6f,16.8f,1.93f,2.18f,.51f,0x161f1e,BADGE,.13f,-.018f);
  label(b+V(0,0,2.12f),"RUNWAY LIGHTS",77.5f,7.3f,0xe3daba,-.018f,"HelveticaNeue-Bold");
  for(int j:{-1,1})screw(b+V(46.61f*j,-j*.81f,1.99f),.69f,j+.23f);
  instrument(meter,35.33f,true);
  for(int i:{-1,1})for(int j:{-1,1})screw(meter+V(i*32.4f,j*32.4f,0),1.01f,1.27f*i+.72f*j);
  lever(sw,true);
  label(sw+V(-13.8f,-19.35f,.19f),"ON",9.11f,4.53f,0xd2cfb3);
  label(sw+V(-13.8f,19.59f,.19f),"OFF",12.7f,4.53f,0xd2cfb3);
  for(int f:{0,1}){
   V pos=V(37.7f,-8.3f+f*37.9f,.2f);
   pilot(pos,f);
   label(pos+V(0,17.79f,.23f),f?"FAULT":"MAINS",16.9f,3.7f,0xcec9ad);
  }
  // Twin knurled fuse holder, and the next bank of toggles at the limits of frame.
  for(int i=-1;i<2;i++){
   V p(88.6f,i*44.22f,.12f);
   disc(p,17.4f,1.83f,0x2b3030,RUBBER,.061f);
   disc(p+V(0,0,1.7f),13.92f,4.41f,0x908265,BRASS,.49f,.66f,96,6);
   turn(p,{{12.5f,5.2f},{13.67f,6},{13.64f,13.9f},{12.71f,15.8f,.15f},{12.17f,16.11f},{11.72f,16.54f},{.001f,16.69f}},0x2a2821,BAKELITE,.148f,256,55);
   label(p+V(0,-4.64f,16.83f),"FUSE",13.6f,4.21f,0xd2c5a4);
   block(p+V(0,2.86f,16.72f),17.41f,2.23f,.3f,.2f,.08f,0x0d1012,MATTE,.02f,-.07f);
  }
  for(int j:{-1,1}){
   float x=j==1?62.2f:-36.7f;
   block({x,22,.091f},.32f,95.1f,.12f,.21f,.02f,0x9c9c86,BADGE,.03f);
   block({x-1.11f,22,.085f},.24f,95.1f,.11f,.21f,.02f,0x333739,BADGE,.03f);
  }
  b=V(-80,48,.11f);
  block(b,51.71f,10.63f,1.07f,.8f,.26f,0x181f20,TAPE,.17f,.029f);
  label(b+V(0,0,1.17f),"240 V   50 Hz",34.6f,4.32f,0xc9c5aa,.029f,"Menlo-Bold");
  block({-9,66,0},271,1.3f,1.34f,.6f,.25f,0x242c29,RUBBER);
  for(int j=0;j<9;j++){
   V p={-120+j*29.f,-71.85f,0};
   disc(p,10,3,0x1f2423,RUBBER,.24f);ring(p+V(0,0,3),9.42f,.67f,0xb4a98c,NICKEL);
   disc(p+V(0,0,3),6.9f,3,j%4?0x22190f:0x430d0a,LENS,.27f);
  }
 }


 // Cotton-bound split cowhide. The welt is built into the silhouette; short visible
 // saddle stitches pass from one side of the raised seam to the other.
 template<class Traj> void digit(Traj path,float size,float end,int seed,bool thumb=false,float roll=0){
  int nu=int(end*(radio?2.52f:3.49f)),nv=radio?104:156;
  if(thumb)size*=1.16f;
  vector<V> center(nu+1),Y(nu+1),Z(nu+1);
  V forwards=V(0,0,1);
  for(int i=0;i<=nu;i++){
   float d=i*end/nu;
   V tangent=(path(d+.43f)-path(d-.43f)).unit();
   forwards=(forwards-tangent*forwards.dot(tangent)).unit();
   V side=forwards.cross(tangent).unit();
   center[i]=path(d);
   Y[i]=side*cosf(roll)+forwards*sinf(roll);
   Z[i]=forwards*cosf(roll)-side*sinf(roll);
  }
  auto surface=[&](float s,float a,float lift=0){
   float f=clamp(s*nu/end,0.f,nu-.001f);int j=f;
   V y=mix(Y[j],Y[j+1],f-j),z=mix(Z[j],Z[j+1],f-j),c=mix(center[j],center[j+1],f-j);
   float d=s/size,q=a*10.8f,kw=q+seed*31.f;
   float p=noise(d*1.3f,kw*1.24f),dd=noise(d*.24f,kw*.36f);
   float seamAngle=.495f+.072f*sinf(.18f*d+.21f*seed)+.024f*noise(d*.72f,seed*3.72f);
   float seamDist=(sinf(a)-seamAngle)*10.88f;
   float welt=gauss(seamDist/.58f),weltDip=gauss((seamDist-1.27f)/.48f);
   float shear=d+.19f*q+1.427f*sinf(.29f*q+seed)+.49f*dd+.12f*p;
   float folds=0,crimp=0;
   for(int k=0;k<8;k++){
    float spacing=17.98f+3.34f*k+.49f*sinf(3.4f*k+seed)+(k>=4?11.85f:0);
    float wave=shear-spacing+1.29f*sinf(q*.17f+k*5.36f)+1.41f*noise(q*.16f+seed,1.21f*k);
    float amt=.21f+.69f*ss(-.19f,.31f,noise(k*3.f+.19f,kw*.097f));
    float part=gauss(wave/(.57f+.11f*cosf(k+q*.11f)))*amt;
    folds-=part*.73f;
    folds+=gauss((wave+.98f)/1.05f)*amt*.59f;
    crimp+=part;
   }
   float turn=ss(6.f,17.f,d);
   float halfTip=powf(max(.000001f,1.f-sq(max(0.f,1.f-d/10.73f))),.419f);
   if(radio)halfTip*=sqrtf(max(.0001f,1.f-sq(ss(end-13.f,end,s))));
   float bag=gauss((d-24.f)/5.93f)+.9f*gauss((d-47.74f)/6.81f);
   float pad2=ss(3.f,10.f,d)*ss(28,14,d);
   float ellipse=1.f+.037f*sinf(2*a+.3f*d)+.039f*noise(q*.18f,d*.18f);
   float ridges=noise(.64f*shear,.36f*kw)*.32f+.44f*noise(.34f*d-.082f*kw,.29f*kw);
   float tucks=noise(d*.42f+q*.16f+seed,.2f*q);
   float micro=.085f*noise(2.29f*d,kw*1.95f)+.051f*noise(d*4.2f,kw*3.2f);
   float edge=welt*1.11f-weltDip*.54f-.38f*gauss((seamDist+1.01f)/.45f);
   float puck=.207f*cosf(d*1.91f)*gauss((seamDist-1.54f)/2.44f);
   float rad=(folds*turn+edge+micro+.13f*p+.33f*dd+ridges+puck+tucks+.75f*bag+.43f*pad2)*size;
   float growth=thumb?ss(25,59,d)*3.85f:ss(41,84,d)*1.77f;
   float ay=(size*(10.9f+growth)*ellipse+rad)*halfTip+lift;
   float az=(size*(10.72f+growth*.69f)*ellipse+rad)*halfTip+lift;
   V pt=c+y*(cosf(a)*ay)+z*(sinf(a)*az);
   // Grease at the pad, dark seam shadow, compression across both joints.
   float dirt=ss(.05f,.57f,.72f*noise(d*.13f+seed,.16f*q)+.54f*noise(.33f*d+seed,.28f*q)+.45f*ss(15.f,0.f,d)+.24f*p);
   float dryness=ss(-.07f,.32f,.7f*dd+p*.35f+.33f*noise(.092f*d+seed,.089f*kw));
   V albedo=mix(hex(0xae6e32),hex(0xd59954),dryness*.79f);
   albedo=mix(albedo,hex(0x523422),sat(.69f*dirt+.24f*crimp+.55f*weltDip+.51f*welt));
   albedo*=.97f+.15f*dd+.076f*noise(d*2.7f,q*2.4f)+.17f*p+.04f*tucks;
   Vertex v(pt,albedo,.063f+.074f*dirt,.97f-.21f*crimp-.16f*weltDip);
   v.rest=V(s,q,seed*16.3f);return v;
  };
  auto &m=grid(nu,nv,SKIN,[&](float u,float v){return surface(u*end,((v>.9999f?0.f:v)-.25f)*2*pi);});
  for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++)m.v[j*(nu+1)+i].rest=V(i*end/nu,((j/float(nv))-.25f)*2*pi*10.8f,seed*16.3f);
  for(int k=0;k<2;k++){
   for(float d=3.1f;d<end-(radio?13.f:2.86f);d+=3.66f){
    V a,b;
    for(int u=0;u<2;u++){
     float s=d+u*2.77f,phi=.495f+.072f*sinf(.18f*s/size+.21f*seed)+.024f*noise(s*.72f/size,seed*3.72f);
     float angle=asinf(phi+.159f+.018f*noise(d,seed));
     if(k)angle=pi-angle;
     (u?b:a)=surface(s,angle,.15f).p;
    }
    rod(a,b,.313f,0xe2bc7d,STITCH,.056f,5);
   }
  }
 }
 int staticCount;
 V cradle{7,3,0},jack{-177,58,57};
 V pane(V p,int i,int j);
 static constexpr int iceW=3680,iceH=1340;
 vector<float>iceField;
 void rime();
 void flip(float f){
  float snap=ss(19.76f,22.16f,f)-ss(39.84f,42.27f,f);
  float slow=(ss(12.f,20.f,f)-ss(19.f,23.f,f))-(ss(33.f,40.f,f)-ss(40,43,f));
  float a=(26.1f-52.2f*snap-3.91f*slow-2.9f*gauss((f-22.88f)/1.25f)+3.17f*gauss((f-42.38f)/1.1f))*deg;
  toggle={sw+V(0,0,11.38f),V(),a};
  meshes.resize(staticCount,Surface(0,0,PANEL,0));
  for(auto&m:meshes)if(m.group==1){
   if(m.v.empty())continue;
   for(auto&v:m.v)v.p=toggle.op(v.rest);
   m.normals();
  }
  float approach=ss(.2f,14.9f,f),leave=ss(44.f,57.f,f),swoop=ss(22.8f,33.9f,f);
  if(f>58)return;
  V knob=toggle.op(toggle.a+V(0,0,30.86f));
  float bump=sin(pi*swoop);
  float press=ss(11,17,f)-ss(21.6f,24.9f,f)+ss(31.4f,37.1f,f)-ss(43.f,47,f);
  float side=2*swoop-1;
  V tip=knob+V(-6.2f+108.f*(1-approach)+115.f*leave+3.4f*bump,side*(17.9f-1.55f*press)-24.f*(1-approach)-33.f*leave,1.f+35.f*bump+16.f*(1-approach)+12.f*leave);
  float tilt=mix(-.147f,.135f,swoop)+.056f*sin(f*.21f);
  auto index=[&](float s){
   float j1=ss(17,35,s),j2=ss(47,61,s);
   return tip+V(s,(s-9.5f)*tilt+.28f*j1*(s-22)+.53f*j2*(s-51),.18f*(s-9)+.37f*j1*(s-22)-.32f*j2*(s-47));
  };
  digit(index,1.035f,115,13,false,-.17f+.063f*side);
  // A curled middle finger and the overlapping knuckle, farther from the plane of focus.
  for(int k=0;k<2;k++){
   auto bent=[&](float s){float q=s*.031f;
    return index(51.f+17.7f*k)+V(-7.3f+17.f*k+.67f*s,20.f+k*14.f+14.7f*sin(q)-.20f*s,3.7f+.53f*s-11.36f*cosf(q)*ss(1,25,s));};
   digit(bent,1.037f,98,23+k,false,.05f);
  }
 }


 void cabin();
 int wCam=0,hCam=0;
 void answer(float f);
 void build(string shot){
  if(shot!="fault"&&shot!="radio")exit(2);
  radio=shot=="radio";if(radio)cabin();else mount();
  staticCount=meshes.size();
 }
 V keyDir,fillDir;
 float focus=0,blur=0;
 float ambient(int x,int y,const Fragment&f)const{
  int w=(int)cam.w,h=(int)cam.h;
  float scale=cam.f/f.dep;
  V n=f.n;
  float total=0;
  constexpr int N=16;
  static const V points[N]={{.31f,0},{-.31f,-.25f},{.11f,.52f},{.39f,-.49f},{-.79f,.27f},{.88f,.56f},{-.32f,-1.19f},{-.68f,1.34f},{1.74f,-.51f},{-1.87f,-1.46f},{.87f,2.68f},{1.82f,-3.09f},{-4.25f,1.17f},{4.44f,2.84f},{-1.38f,-7.22f},{-4.77f,7.69f}};
  for(int it=0;it<10;it++){
   int j=(it*17)/10;
   int xx=x+lrintf(points[j].x*scale*1.72f),yy=y+lrintf(points[j].y*scale*1.72f);
   if((unsigned)xx>=w||(unsigned)yy>=h)continue;
   V offset=sample[xx+yy*w].p-f.p;
   float d=max(.001f,offset.dot(offset));
   float v=max(.0f,offset.dot(n)-.11f)/sqrtf(d+.08f);
   total+=v/(1.f+d*.002f);
  }
  return expf(-.43f*total);
 }
 V shade(Fragment f,int i,int j){
  if(f.dep>=1e5)return radio?hex(0x09101b):hex(0x1b2126);
  V p=f.p,q=f.rest;
  V view=(cam.eye-p).unit(),n=f.n.unit();
  if(n.dot(view)<0)n=-n;f.n=n;
  float dotV=sat(n.dot(view));
  float x=q.x+.71f*q.z,y=q.y+.44f*q.z;
  float low=fb(.13f*x,.14f*y);
  float mid=noise(x*1.04f,y*.92f),hi=noise(3.72f*x,3.71f*y);
  float fine=noise(8.11f*x,8.34f*y);
  float stripe=noise(.092f*x+1.16f*y,y*.116f);
  float pit=ss(.29f,.54f,.8f*mid+.35f*hi+.27f*fine+.37f*low);
  float spec=f.spec;
  V base=f.col;
  float rough=.052f;
  if(f.mat==WINDOW||f.mat==BULB||f.mat==LED){
   if(f.mat==BULB)return base*(2.3f+.18f*hi);
   if(radio&&f.mat==LED&&p.x<-26.f){
    // Pilot light on the dash repeater. The mic itself has left the picture.
    float keyed=ss(79.52f,80.23f,119.f*t)*ss(106.24f,105.56f,119.f*t);
    return base*.032f+V(1.79f,.134f,.009f)*keyed*(.64f+.36f*dotV);
   }
   if(f.mat==LED)return base*(.22f+1.28f*head)+V(.023f,.039f,.069f)*ss(.74f,.99f,n.dot(V(-.17f,-.48f,.86f).unit()));
   return pane(p,i,j);
  }
  float metal=0;
  bool hide=f.mat==SKIN;
  if(f.mat==PANEL||f.mat==CAB||f.mat==BADGE||f.mat==TAPE){
   float clump=fb(.051f*x,.067f*y);
   float rusty=ss(.236f,.38f,clump*.81f+.34f*low+.27f*mid+.145f*hi-.052f*fine);
   float graze=ss(.29f,.42f,noise(.83f*x,.76f*y)+.21f*hi+.15f*low);
   float varnish=ss(.07f,.46f,noise(.046f*x,.133f*y)+.54f*low+.18f*hi);
   float ox=ss(.35f,.76f,abs(n.x)+abs(n.y));
   rusty=sat(.89f*rusty+ox*.83f*graze+.34f*pit);
   float scuff=ss(.21f,.46f,low+.33f*mid+.12f*hi+.082f*stripe);
   base*=.92f+.29f*clump+.193f*low+.19f*mid+.185f*hi+.127f*fine;
   base=mix(base,hex(0x402518),sat(.18f*varnish+rusty*.95f));
   base=mix(base,hex(0xa5916a),sat((.27f*scuff+.33f*pit)*rusty+.47f*ox*graze));
   float scrape=ss(.292f,.447f,noise(x*.22f-y*.84f,x*.86f+y*1.89f)+.37f*low);
   float shortScratch=ss(.32f,.52f,noise(.11f*x,y*5.81f-x*1.51f+noise(.05f*x,y*.088f)*.57f)+.35f*low);
   base+=V(.056f,.059f,.047f)*shortScratch*scrape;
   rough=.121f+.061f*varnish+.25f*rusty;
   spec*=.74f+.47f*low-.57f*rusty+.27f*mid+.18f*hi;
   if(f.mat==BADGE||f.mat==TAPE){rough*=.38f;base*=.79f;}
  }else if(f.mat==TYPE){
   base*=.84f+.24f*mid+.33f*hi+.31f*low-.36f*pit;
   rough=.06f;
  }else if(f.mat==NICKEL||f.mat==BRASS){
   metal=1;rough=.078f+.21f*pit;
   float corrosion=ss(.29f,.44f,low+.34f*mid+.16f*hi+.08f*fine);
   base=mix(base,hex(0x61361d),corrosion*.8f);
   base*=.83f+.32f*stripe+.37f*hi+.26f*low-.42f*pit;
   spec*=.82f-.77f*corrosion-.31f*pit+.47f*hi+.37f*stripe+.27f*mid;
  }else if(f.mat==BAKELITE||f.mat==RUBBER){
   rough=f.mat==BAKELITE?.075f:.139f;
   float scuff=ss(.23f,.43f,low+.32f*mid+.31f*hi);
   base*=.93f+.21f*mid+.2f*low+.14f*hi+.13f*fine;
   base+=V(.097f,.072f,.048f)*(.32f*pit+.11f*scuff);
   spec*=.9f+.39f*mid+.3f*hi-.33f*scuff+.36f*low;
  }else if(hide){
   float fibre=.67f*noise(x*4.44f+y*1.3f,y*6.53f)+.33f*noise(x*11.f,y*9.4f);
   float crease=gauss((noise(x*.65f+y*.46f,y*.49f)+.31f*mid)/.054f);
   rough=.42f+.36f*pit;
   spec*=.53f+.36f*mid+.53f*hi;
   base*=.92f+.31f*fibre+.28f*mid+.34f*hi+.31f*fine+.12f*low-.17f*crease-.36f*pit;
  }else if(f.mat==WOOL){
   float knit=cosf(5.2f*x+1.2f*sinf(y*1.98f));
   base*=.77f+.23f*knit+.47f*mid+.31f*hi;
   rough=.46f;
  }else if(f.mat==LENS){rough=.016f;base*=.9f+.18f*mid+.09f*hi;}
  else{base*=.95f+.11f*mid+.12f*hi+.11f*low;}
  float ao=f.ao*ambient(i,j,f);
  V micro=V(mid+.52f*hi,noise(x*1.2f+13,y*1.31f)-.45f*hi,.63f*fine);
  micro=micro-n*micro.dot(n);
  n=(n+micro*rough).unit();dotV=sat(n.dot(view));
  V r=n*(2.f*dotV)-view;
  float daylight=sat(.14f+.86f*(n.dot(keyDir)+.05f));
  float sunset=sat(.04f+.96f*n.dot(fillDir));
  float bias=radio?.92f:.61f;
  float k1=key.visible(p+n*.36f,bias,radio?4.5f:5.78f,9);
  float k2=fillDepth.visible(p+n*.36f,bias*1.2f,7.16f,6);
  float ov=ss(-.83f,.84f,n.dot(V(-.18f,-.71f,.69f)));
  float dx=radio?(p.x+51.f)/225.f:(p.x+40.f)/128.f;
  float dy=radio?(p.y+89.f)/138.f:(p.y+27.f)/83.f;
  float lamp=gauss(dy*.79f+.41f*dx)*(.8f+.16f*cosf(dx*3.85f));
  float amber=radio?(.053f+head*.117f):.46f;
  V cold=V(.43f,.68f,.99f)*(1.02f*lamp+.28f);
  V warm=V(1.42f,.64f,.217f);
  if(radio)cold*=.221f;
  if(!radio){
   float track=p.y-.41f*p.x+.42f*p.z+4.f;
   cold*=.39f+.36f*gauss((track+8.f)/56.f)+.78f*gauss((track+6.f)/18.6f)+.39f*gauss((track+32.f)/7.7f);
   warm*=.54f+1.66f*gauss((p.y+p.x*.38f-18.f)/41.f);
  }
  V amb=V(.092f,.13f,.177f)*(.48f+.75f*ov)+V(.052f,.026f,.019f)*(.6f-.42f*ov);
  amb*=radio?.101f:.68f;
  V direct=cold*(k1*daylight)+warm*(sunset*k2*amber*.51f);
  V col=base*(amb*ao+direct*(.55f+.45f*ao))*(1.f-.71f*metal);
  float fr=pow5(1-dotV);
  float specL=sat(r.dot(keyDir)),specR=sat(r.dot(fillDir));
  float gloss=f.mat==RUBBER?16.f:(f.mat==LENS?95.f:37.f);
  float pane=ss(.04f,.36f,-r.y)*ss(.89f,.64f,abs(r.x+.27f))*ss(.02f,.39f,r.z);
  float sash=.37f+.63f*ss(.013f,.056f,abs(r.x+.23f*r.y+.11f));
  float streak=gauss((r.x+.32f-.47f*r.y)/.071f)*ss(.03f,.42f,-r.y);
  float band=ss(.21f,.12f,abs(r.y+.31f+.29f*r.x))*ss(-.1f,.48f,-r.x);
  V reflected=cold*((powf(specL,gloss)*2.15f+pane*sash*.55f+streak*1.93f+.47f*band)*(.23f+.83f*k1));
  reflected+=V(1.78f,1.1f,.54f)*(amber*(.26f+.79f*k2)*(1.7f*powf(specR,gloss*1.39f)+.51f*gauss((r.x-.65f)/.071f)*ss(-.4f,.19f,r.z)));
  reflected+=V(.034f,.071f,.112f)*(.36f*ss(.35f,.95f,r.y)+.26f*ss(-.46f,.71f,r.z));
  col+=reflected*(spec*(.57f+.88f*fr)*ao);
  if(radio){
   if(f.mat==GLASS)col+=V(.123f,.044f,.006f)*gauss((p.x+110)/13.f)*gauss((p.y-40)/13.8f);
   float instrumentation=gauss((p.x+113)/20.2f)*gauss((p.y-43)/16.1f);
   col+=V(.042f,.008f,.002f)*instrumentation*gauss((p.z-46)*.043f);
   // The battery set is now the only warm lamp in the cab.
   float amberThrow=gauss((p.x+82.f)/113.f)*gauss((p.y-47.f)/93.f)*gauss((p.z-65.f)/139.f);
   col+=V(.212f,.058f,.007f)*(amberThrow*sat(n.dot(V(-.886f,.211f,.28f).unit())+.072f)*ao)*base;
   col*=.75f+.115f*head;
   float keyed=ss(79.52f,80.23f,119.f*t)*ss(106.24f,105.56f,119.f*t);
   col+=V(.16f,.011f,.0014f)*(keyed*gauss((p.x+63.8f)/11.1f)*gauss((p.y+43.f)/10.1f)*gauss(p.z/13.f));
  }
  if(hide||f.mat==WOOL){
   float fuzz=powf(1.f-dotV,1.23f)*(.66f+.58f*hi+.52f*fine);
   col+=V(.083f,.137f,.186f)*fuzz*ao*k1*ss(.0f,.74f,daylight+.14f)*.68f;
   col+=V(.009f,.0032f,.0015f)*ao;
  }
  if(f.mat==LENS){
   col+=cold*(.29f*powf(specL,137.f)*k1)+base*(.013f+.043f*ss(.21f,.61f,1-dotV));
  }
  // Reflection lives on the slightly domed cover, in front of the needle.
  V gauge=p-meter;float rad=radio?49.2f:35.33f;
  float mag=len(gauge.x,gauge.y)/rad;
  if(mag<.934f&&gauge.z<10.8f&&gauge.z>6.f){
   float u=gauge.x/rad,v=gauge.y/rad;
   float shadow=ss(.991f,.72f,mag);
   float angle=cam.z.x;
   float edge=ss(.099f,.62f,-v+u*.48f+angle*.36f);
   float bars=ss(.03f,.15f,abs(u-.17f*v-.26f+angle*.6f));
   float line=.064f*gauss((v-.51f*u+.28f-angle*.35f)/.073f);
   col*=.43f+.51f*shadow;
   col+=V(.091f,.171f,.25f)*(.113f*edge*bars+line*bars+.005f);
   if(radio)col+=V(.22f,.074f,.014f)*(head*.69f+.1f)*(.11f+.4f*ss(.48f,.91f,mag));
  }
  return col;
 }
 void frame(int w,int h,float time);
};


inline float film(float f){f=max(.0001f,f);float g=f*(1.25f+.84f*f)/(1.f+.92f*f+.75f*f*f);return min(1.f,sqrtf(g));}
void World::frame(int w,int h,float time){
 t=time;
 int W=w>=1600?w:roundf(w*1.15f),H=w>=1600?h:roundf(h*1.15f);
 float f=t*(radio?119.f:71.f),s=ss(-.05f,1.1f,t),ev=1;
 keyDir=V(-.61f,-.99f,.74f).unit();fillDir=V(.91f,-.23f,.59f).unit();
 // Advance a second copy of each deforming vertex to the end of the exposure.
 // The shutter follows the real hinge, pressure changes and cable recoil.
 moving=radio?(f>14&&f<82):(f>2&&f<58);
 trajectory=nullptr;
 if(moving){
  if(radio){wCam=W;hCam=H;answer(f+.173f);}else flip(f+.153f);
  advance.resize(meshes.size());
  for(int i=0;i<(int)meshes.size();i++)if(i>=staticCount||meshes[i].group){
   const auto&m=meshes[i];auto&b=advance[i];b.resize(m.v.size());
   for(int k=0;k<(int)b.size();k++)b[k]=m.v[k].p;
  }
 }
 if(!radio){
  flip(f);float jolt=gauss((f-22.5f)/2.08f)-.8f*gauss((f-42.68f)/2.55f);
  float arc=ss(.31f,.96f,t);
  cam.set(W,H,{-7.5f-16.5f*arc+1.27f*sinf(t*4.8f),-4.9f+3.5f*sinf(t*2.54f)+.73f*jolt,10.f},200-13*s,9.4f-6.4f*s,-30+11*s,318-24*s,-4.8f+3.1f*s+.31f*jolt);
  V pt=mix(V(-12,-31,3),V(-4,8,40),ss(.01f,.21f,t));
  pt=mix(pt,V(-45,-14,4),ss(.56f,.92f,t));
  focus=(cam.eye-pt).dot(cam.z);blur=.38f;ev=.93f;
  shadow(key,keyDir,1320,286,{0,0,9});
  shadow(fillDepth,fillDir,930,278,{0,0,12});
 }else{
  wCam=W;hCam=H;answer(f);
  shadow(key,keyDir,1390,589,{0,0,18});
  shadow(fillDepth,fillDir,1000,608,{0,0,10});
 }
 sample.assign(W*H,{});
 if(moving){
  for(int i=0;i<staticCount;i++)if(!meshes[i].group)raster<false>(meshes[i],key);
  back=sample;
  for(int i=0;i<(int)meshes.size();i++){
   auto&m=meshes[i];
   if(i<staticCount&&!m.group)continue;
   trajectory=i<int(advance.size())&&advance[i].size()==m.v.size()?advance[i].data():nullptr;
   raster<false>(m,key);
  }
  trajectory=nullptr;
 }else for(auto&m:meshes)raster<false>(m,key);
 vector<V> lit(W*H);
 vector<float> coc(W*H);
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int k=j*W+i;
  V col=shade(sample[k],i,j);
  lit[k]=col*ev;
  float delta=fabsf(sample[k].dep-focus);
  coc[k]=min(W*.019f,delta*blur*W*.00032f);
 }
 if(moving)exposure(lit,coc,W,H,ev);
 // Oversample crossing fine relief, then integrate a depth-aware ellipse on
 // the film plane. Minute near-field speculars retain their bright pupil.
 vector<unsigned char> out(w*h*3);
 vector<V> filmPlane(w*h);
 vector<float> blurMM(w*h);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  float fx=(i+.5f)*W/w-.5f,fy=(j+.5f)*H/h-.5f;
  int ix=int(fx+.5f),iy=int(fy+.5f),k=j*w+i;
  V sum;float sw=0;
  for(int dj=-1;dj<=1;dj++)for(int di=-1;di<=1;di++){
   int xx=clamp(ix+di,0,W-1),yy=clamp(iy+dj,0,H-1);
   float a=max(.0f,1.27f-fabsf(xx-fx))*max(.0f,1.27f-fabsf(yy-fy));
   sum+=lit[xx+yy*W]*a;sw+=a;
  }
  filmPlane[k]=sum/sw;blurMM[k]=coc[ix+iy*W]*(float(w)/W);
 }
 int w2=(w+1)/2,h2=(h+1)/2;
 vector<V> diffuse(w2*h2);
 for(int j=0;j<h2;j++)for(int i=0;i<w2;i++){
  V sum;
  for(int dj=-1;dj<3;dj++)for(int di=-1;di<3;di++){
   int x=clamp(2*i+di,0,w-1),y=clamp(2*j+dj,0,h-1);
   float weight=(di==-1||di==2?1:3)*(dj==-1||dj==2?1:3);
   sum+=filmPlane[x+y*w]*weight;
  }
  diffuse[i+j*w2]=sum*(1.f/64.f);
 }
 constexpr int count=29;V disk[count];
 for(int p=0;p<count;p++){
  float a=2.39996323f*p,r=sqrtf((p+.5f)/count);
  disk[p]={r*cosf(a)*.86f,r*sinf(a)};
 }
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int k=j*w+i;
  float radius=blurMM[k];V col=filmPlane[k];
  if(radius>.51f){
   V acc=col*.58f;float sum=.58f;
   for(int p=0;p<count;p++){
    V pt=disk[p]*radius;int xx=min(w-1,max(0,int(i+pt.x+.5f))),yy=min(h-1,max(0,int(j+pt.y+.5f)));
    int l=yy*w+xx;
    float wt=.16f+.84f*ss(radius*.18f,radius*.79f,blurMM[l]);
    V f=filmPlane[l];
    if(radius>3.3f)f=mix(f,diffuse[yy/2*w2+xx/2],ss(3.3f,11.f,radius));
    acc+=f*wt;sum+=wt;
   }
   col=acc/sum;
  }
  float u=i/float(w)-.5f,v=j/float(h)-.5f;
  float vig=1.f-.29f*(sq(u*1.65f)+sq(v*1.56f));
  col*=powf(vig,1.85f);
  float d=grainHash(i,j)-.5f;
  for(int c=0;c<3;c++){
   float f=(c==0?col.x:c==1?col.y:col.z);
   out[3*k+c]=(unsigned char)clamp(int(film(f)*252.f+2.35f+d*.92f),0,255);
  }
 }
 if(fwrite(out.data(),1,out.size(),stdout)!=out.size())exit(1);
}
// Work in double before conversion to avoid the reciprocal-math optimisation
// using a different time for an isolated frame than a frame inside a chunk.
__attribute__((noinline)) static float playhead(int i,int n){return float(double(i)/double(max(1,n-1)));}
int main(int argc,char**argv){
 if(argc!=7)return 2;
 int W=atoi(argv[2]),H=atoi(argv[3]),N=atoi(argv[4]),A=atoi(argv[5]),frames=atoi(argv[6]);
 World world;
 auto start=chrono::steady_clock::now();world.build(argv[1]);
 auto seconds=[&](){auto end=chrono::steady_clock::now();double dt=chrono::duration<double>(end-start).count();start=end;return dt;};
 fprintf(stderr,"built in %.2fs\n",seconds());
 for(int i=A;i<A+frames;i++){world.frame(W,H,playhead(i,N));if(i==A||i%48==0)fprintf(stderr,"%s frame %d %.2fs\n",argv[1],i,seconds());else seconds();}
 return 0;
}







void World::cabin(){
 rime();
 // Roald's Series III. The exposed folded steel dash has had two coats over primer.
 const int ochre=0xd49b2f;
 block({0,95,-121},922,346,118,13,6,ochre,CAB,.17f);
 block({0,4,-9},873,135,9,7,3,ochre,CAB,.196f);
 block({0,-73,-32},892,21,68,6.4f,5.3f,0x222323,RUBBER,.12f);
 block({0,-63,17},871,5.3f,16,2.54f,2.21f,0x3d3325,BAKELITE,.14f);
 block({0,-82,-74},889,16,63,4,2.71f,ochre,CAB,.19f);
 for(int i=-3;i<=3;i++)screw({float(71*i+12),-53,0},1.43f,.93f*i+.45f);
 block({-93,-16,.1f},155,27,2.1f,1.9f,.76f,0x302f2a,BADGE,.16f);
 for(int j=0;j<2;j++)for(int i=0;i<26;i++){
  V p(-161.5f+i*5.46f,-21.f+j*10.1f,2.43f);
  block(p,3.8f,9.54f,.51f,1.7f,.44f,0x0e1010,RUBBER,.05f,.31f);
 }
 for(int i:{-1,1})screw({-93+float(i)*74,-16,2.52f},.81f,i*.8f);
 // Embossed fleet label matches the number plate in the very next shot.
 block({-114.f,-43.f,.15f},67,13.14f,.88f,1.04f,.46f,0x211f1c,BADGE,.21f);
 label({-114.f,-43.f,1.12f},"K  318",41.22f,8.04f,0xf3ebd4);
 V pilot(-63.8f,-43.f,.06f);
 disc(pilot,5.11f,1.84f,0x221e1e,BAKELITE,.23f);
 ring(pilot+V(0,0,1.87f),3.92f,.411f,0x665c53,NICKEL);
 disc(pilot+V(0,0,1.81f),3.218f,2.23f,0x85200f,LED,.21f);
 label({-50.9f,-43.f,1.02f},"TX",9.14f,5.11f,0xc7bda1);
 // External original fitting and defroster vents. Glass falls away behind it.
 grid(14,9,WINDOW,[&](float u,float v){return Vertex({(u-.5f)*1480.f,-90.f-v*520.f,-177.f+v*36.f},hex(0x79828b));});
 block({0,-88,-171},900,23,113,6,2.64f,0x151b22,RUBBER,.14f);
 block({-277,-261,-164},19,354,30,4,2.65f,0x263138,BAKELITE,.13f);
 block({-277,-261,-148},11,354,26,4,2.65f,ochre,CAB,.17f);
 for(int i=0;i<2;i++){
  // Spring steel bridge, clips and rubber wipe. The arm hinges clear of the blade.
  V b(-175.f+i*466.f,-96,-137);
  V apex=b+V(108,-49,9.2f);
  disc(b,11.4f,5.6f,0x282621,RUBBER,.21f);
  disc(b+V(0,0,4.6f),7.39f,7.4f,0x534d41,NICKEL,.43f,.74f,42,6);
  rod(b+V(0,0,12),apex+V(0,0,5),3.84f,0x23272b,BAKELITE,.29f);
  rod(b+V(.7f,-2.1f,13.4f),apex+V(.7f,-2.1f,6.4f),.95f,0x78776d,NICKEL,.41f);
  block(apex+V(0,1,1),23,9,7,3,1.32f,0x282b2a,BAKELITE,.19f);
  screw(apex+V(0,1,8),.89f,.13f);
  auto edge=[&](float x){return apex+V(x,-11.8f+.0011f*x*x*.09f+.018f*x,-12.81f-.00018f*x*x);};
  wire(66,12,[&](float u){return edge((u-.5f)*323.f);},2.56f,0x171e24,RUBBER,.112f);
  wire(61,9,[&](float u){return edge((u-.5f)*322.f)+V(0,1.6f,2.48f);},.91f,0x605e55,NICKEL,.37f);
  for(int k:{-1,1}){
   V knot=edge(k*80.f)+V(0,6.28f,8.71f);
   rod(apex,knot,2.48f,0x292f30,BAKELITE,.24f);
   rod(knot,edge(k*137.f)+V(0,1,1.7f),1.94f,0x2e3332,BAKELITE,.21f);
   rod(knot,edge(k*19.f)+V(0,1,1.7f),1.94f,0x2e3332,BAKELITE,.19f);
   disc(knot,3.03f,2.6f,0x524d46,NICKEL,.36f);
   block(edge(k*137.f)+V(0,0,1.f),6.8f,6.9f,4.1f,1.8f,.96f,0x22292a,BAKELITE,.24f);
  }
 }
 // Narrow rounded steel instrument binnacle and 120 km/h speedo.
 block({186,30,-1},251,149,34,18,7,0x242528,RUBBER,.096f);
 block({186,30,33},243,140,6,14,4,0x322f28,PANEL,.163f);
 meter={155,22,39.2};
 instrument(meter,49.2f,false);
 for(int i=0;i<3;i++){
  V q(85.f+1.73f*i,-10.f+33.17f*i,39.15f);
  disc(q,9.4f,2.1f,0x151713,BAKELITE);
  ring(q+V(0,0,1.94f),8.04f,.71f,0xafa587,NICKEL);
  disc(q+V(0,0,1.92f),7.36f,2.28f,i==0?0x59833e:i==1?0x732412:0x3d312c,i==0?LED:LENS,.31f);
 }
 for(int i:{-1,1})for(int j:{-1,1})screw({186.f+i*112.f,30.f+j*61.f,39.08f},1.06f,i+j*.38f);
 // An arc of steering wheel with a mottled ribbed moulding.
 auto wheel=[](float u){float a=-2.93f+3.26f*u;return V(255+177*cosf(a),140+158*sinf(a),178-35*sinf(a)+.8f*sinf(83*a));};
 wire(256,26,wheel,13.46f,0x201d19,RUBBER,.135f);
 // Sender/receiver under the dash, mains switch replaced by a larger later part.
 V base(-125,56,.12f);
 block(base,185,88,32,9,3.25f,0x312f28,PANEL,.148f,.01f);
 block(base+V(0,0,30),183,85,11,7.2f,3.2f,0x171b1b,BAKELITE,.18f,.01f);
 block(base+V(0,0,40),172,75,3,3.6f,1.62f,0x32302c,BADGE,.12f,.01f);
 for(int i:{-1,1})for(int j:{-1,1})screw(base+V(i*79.7f,j*32.16f,43.14f),.81f,i-j*.48f);
 float z=43.4f;
 block({-120,40,z},65,28,3,4,1.56f,0x171716,BAKELITE,.18f);
 block({-120,40,z+2.87f},60,24,1.63f,2.86f,.65f,0x36200f,GLASS,.23f);
 label({-136,38,z+4.64f},"CH",10.66f,4.42f,0xd7a458);
 label({-136,45,z+4.63f},"VHF",11.75f,3.23f,0x95733f);
 for(int k=0;k<2;k++){
  int digit=k==0?0:9;
  for(int d=0;d<7;d++){
   V segA[]={{-4,-8},{5,-7},{5,1},{-4,8},{-5,1},{-5,-7},{-4,0}};
   V segB[]={{4,-8},{5,-1},{5,7},{4,8},{-5,7},{-5,-1},{4,0}};
   V o=V(-117.8f+k*14.9f,40,z+4.82f);V a=o+segA[d],b=o+segB[d];
   bool on=d!=(digit==0?6:4);
   rod(a,b,.96f,on?0xff7818:0x452817,on?BULB:GLASS,.087f,8);
  }
 }
 for(int i=0;i<6;i++){
  V q(-146.2f+i*10.47f,67.29f,43.45f);
  block(q,8.83f,10.41f,4.6f,1.4f,.49f,0x181913,RUBBER,.1f);
  block(q+V(0,0,4.52f),8.52f,9.83f,2.2f,1.3f,.59f,i==0?0x93341d:0x585445,BAKELITE,.19f);
  label(q+V(0,0,6.77f),string(1,"123456"[i]),2.62f,3.31f,0xddd2b6);
 }
 for(int i=0;i<2;i++){
  V q(-67.9f,38+i*34.12f,43.11f);
  disc(q,15.16f,2.8f,0x181814,RUBBER);
  for(int k=0;k<16;k++){float a=(k-7.5f)*.321f;V d(sinf(a),-cosf(a));
   rod(q+d*14.6f+V(0,0,2.92f),q+d*12.39f+V(0,0,2.92f),.29f,0xa8906e,MATTE,.02f);}
  turn(q,{{8.9f,2.6f},{10.7f,4.f},{10.76f,15.23f},{10.3f,16.02f,.18f},{9.07f,16.4f},{.01f,16.54f}},0x25241f,BAKELITE,.19f,216,52);
  ring(q+V(0,0,16.48f),8.5f,.45f,0xa09682,NICKEL,.28f);
  block(q+V(i?3.81f:-3.2f,-4.72f,16.56f),1.08f,6.f,.42f,.36f,.09f,0xe6d0a7,MATTE,.02f,i?.62f:-.6f);
  label(q+V(0,15.5f,.19f),i?"VOL":"SQL",9.88f,2.9f,0xc5b296);
 }
 label({-177,33,43.5},"MOBILE",28.5f,4.61f,0xd2cab0,-.01f);
 label({-128,84,43.6},"FM   TRANSCEIVER",44.8f,3.49f,0xb4ad88,-.005f);
 jack={-177,58,75};
 disc(jack-V(0,0,32),14.6f,4.75f,0x141512,RUBBER);
 disc(jack-V(0,0,28),10.8f,5.74f,0x8e846a,NICKEL,.64f,.49f,96,6);
 turn(jack,{{9.1f,-24},{10.8f,-21},{10.8f,-11.5f},{9.48f,-10.2f},{8.17f,-10.2f},{8.f,-8.f},{6,-6},{5,0},{.1f,.4f}},0x24201b,BAKELITE,.23f,148,36);
 // The hanging clip is visible for only the last two beats.
 V p=cradle;
 block(p,30,58,14.38f,5,2.43f,0x32332f,RUBBER,.14f);
 block(p+V(0,0,14),27.91f,52.18f,3.38f,3.11f,.92f,0x8d8678,NICKEL,.48f);
 for(int i:{-1,1}){
  screw(p+V(0,20.f*i,17.51f),1.18f,i*.46f);
  block(p+V(i*10.2f,-2,17.3f),6.34f,24.17f,11.83f,2.9f,2.09f,0x8e8d83,NICKEL,.67f);
 }
 block(p+V(0,8,17.35f),22.81f,8.54f,11.53f,3.15f,2.33f,0x88897e,NICKEL,.51f);
 // The carbon handset, in two moulded halves with a pressed metal grille.
 group=2;
 disc(p+V(0,0,18),9,3.2f,0x777875,NICKEL,.51f);
 disc(p+V(0,0,20),5,14.7f,0x36332d,NICKEL,.51f);
 block(p+V(0,0,31),64.8f,94.1f,20,17,10.4f,0x292826,BAKELITE,.151f);
 block(p+V(0,0,41),68.8f,97.3f,8,17,5.45f,0x252623,BAKELITE,.19f);
 block(p+V(0,0,47),67.1f,96.87f,3.2f,16.2f,1.33f,0x70685a,NICKEL,.38f);
 block(p+V(0,0,49.3f),68.36f,97.2f,22.5f,17,12.96f,0x22201a,BAKELITE,.231f);
 block(p+V(0,-5,70.1f),52,54,3.16f,10.4f,1.51f,0x454137,BAKELITE,.215f);
 block(p+V(0,-5,73.05f),49.8f,51.85f,1.1f,9,.51f,0x0d0f10,RUBBER,.06f);
 for(int k=0;k<49;k++){
  float x=k*.903f-21.67f;
  rod(p+V(x,-26.2f,74.23f),p+V(x,16.7f,74.23f),.144f,0x544d40,BAKELITE,.098f,5);
 }
 for(int k=0;k<9;k++){
  float y=-26.68f+5.47f*k,dim=48.42f-9.4f*powf(abs(k-4)*.25f,5.f);
  block(p+V(0,y,74.36f),dim,2.35f,2.41f,1.14f,.98f,0x625e51,NICKEL,.42f);
 }
 for(int i:{-1,1})screw(p+V(0,-5+i*31.f,71.92f),.7f,i*.79f);
 block(p+V(-32.95f,-6,51),9.3f,34.17f,9.83f,4.29f,3.3f,0x8d331e,BAKELITE,.169f);
 block(p+V(0,31,71.87f),28.1f,8.4f,1.76f,1.41f,.95f,0x161719,BADGE,.162f);
 label(p+V(0,31,73.75f),"V H F",15,3.7f,0xd0bd97);
 for(int i=0;i<8;i++){
  float y=47.1f+i*2.41f;
  rod(p+V(0,y,50),p+V(0,y+2.44f,50),8.48f-.6f*i,0x151716,RUBBER,.161f,33);
 }
 group=0;
}


V World::pane(V p,int i,int j){
 float x=p.x,y=p.y;
 float s=iceW*.5f+x*5.f,tau=(-y-86.f)*5.f;
 float ice=0;
 if(s>1&&tau>1&&s<iceW-2&&tau<iceH-2){
  int u=s,v=tau,ix=v*iceW+u;
  ice=mix(mix(iceField[ix],iceField[ix+1],s-u),mix(iceField[ix+iceW],iceField[ix+1+iceW],s-u),tau-v);
 }
 V ray=(p-cam.eye)/(cam.eye.z-p.z);
 float x0=ray.x*655.f-148.f;
 float f=noise(x*.91f,y*.84f),d=fb(x*.021f,y*.024f),cr=noise(x*1.97f,y*2.72f);
 float h=ray.y*626.f-57.f+.027f*x0+.22f*f;
 float warp=x0+1.67f*d+.43f*f;
 // Only the overcast sky and snow give the distant ridge an edge.
 float cloud=fb(warp*.019f,h*.086f)*.7f+fb(warp*.011f,h*.031f)*.46f;
 V sky=mix(V(.0025f,.0051f,.0126f),V(.0093f,.0136f,.0249f),ss(-121,-15,h+cloud*33.f));
 sky+=V(.0023f,.0016f,.0015f)*gauss((h+28.f+cloud*7.4f)/15.38f);
 sky*=1+cloud*.43f;
 V c=sky;
 for(int k=0;k<3;k++){
  float z=k*.5f,ox=warp+k*43;
  float range=37.f*gauss((warp+128-46*z)/71.f)+31.f*gauss((warp-174-61*z)/97.f);
  float rise=(24.f-6.8f*k)+19.f*sinf(ox*.088f)*noise(ox*.013f,3.91f*k)+7.3f*noise(ox*.081f,k*3.93f)+range*(1.f-.12f*k)+16.1f*fb(ox*.026f,k*4.31f)+4.2f*noise(.23f*ox,k*4.88f)+1.9f*noise(.58f*ox,2*k);
  float v=h+rise;
  if(v<-.78f)continue;
  float cutslope=-.087f+.10f*noise(.017f*ox,k+1.81f)+.034f*z;
  float gully=fb(.11f*ox+(.147f+cutslope)*h+1.61f*d+.55f*fb(ox*.11f,.076f*h),h*.073f+ox*.022f)+.49f*fb(ox*.19f+h*.12f,h*.31f);
  float patch=ss(.014f,.22f,gully+.28f*noise(.136f*ox,h*.29f)+.19f*noise(.58f*ox,.81f*h)+.29f*d+.18f-v*.009f);
  V rock=mix(V(.0072f,.0109f,.0188f),V(.0011f,.0026f,.0054f),z);
  V valley=rock*(.73f+gully*.52f)+V(.0037f,.0044f,.0077f)*patch*(1.f-.33f*z);
  valley=mix(valley,sky*.61f,.41f*ss(-31,1,h));
  c=mix(c,valley,ss(-.7f,.69f,v));
 }
 if(h>-.41f){
  float near=max(.3f,h);
  float gx=warp/near,gy=1.f/near;
  float snowNoise=fb(gx*3.5f,gy*339.f)+.48f*noise(gx*17.6f,gy*1192.7f)+.22f*noise(gx*33,gy*2860);
  float cuts=gauss((gx-1.73f+snowNoise*.09f)/.16f)+gauss((gx+1.46f+snowNoise*.09f)/.141f);
  float apron=ss(-.72f,.4f,.68f-abs(gx+3.16f)+snowNoise*.36f);
  float stri=noise(warp*.111f,h*1.84f)+.57f*noise(warp*.71f,h*2.23f);
  float tooth=1.f+.21f*stri+.41f*snowNoise-.49f*cuts-.57f*apron;
  V snow=V(.0047f,.0078f,.0149f)*tooth;
  float beams=gauss((gx+2.91f)/3.72f)+gauss((gx-3.04f)/3.39f);
  snow+=V(.026f,.014f,.004f)*head*beams*gauss((h-27.f)/22.7f)*ss(2,12,h)*tooth;
  c=mix(c,snow,ss(-.32f,.42f,h));
 }
 float r=len(x+162.f,y+80.f);
 float streak=(noise(r*.228f,.29f)+.37f*noise(r*2.16f,.18f))*.061f*ss(-286,-121,y);
 float g=ss(-167,-107,y+48.f*d+f*7.f+9*cr);
 float halo=head*gauss((x+71)/203.f)*gauss((y+113)/29.f);
 float frost=sat(.18f*g+.69f*ice+.27f*ss(.18f,.53f,d+.29f*f+.28f*cr)*g);
 c+=V(.003f,.0023f,.0015f)*halo+V(.023f,.034f,.052f)*(streak+.009f+.028f*g+.061f*cr*g);
 c=mix(c,V(.018f,.031f,.055f)*(1.f+f*.6f+cr*.47f)+V(.014f,.009f,.0047f)*halo,frost);
 return c;
}
void World::answer(float f){
 meshes.resize(staticCount,Surface(0,0,PANEL,0));
 head=1.f-ss(85.7f,87.16f,f);
 float reach=ss(5.8f,32.1f,f),squeeze=ss(25.3f,39.f,f);
 float free=ss(40.7f,49.5f,f),haul=ss(47.3f,78.3f,f);
 float tilt=ss(49.f,68.f,f),rebound=gauss((f-48.f)/3.3f);
 float twist=.022f*ss(29,38,f)-.012f*ss(37,41,f)-.21f*free+.6f*haul;
 V m=cradle+V(0,0,51);
 mic={m,{1.41f*squeeze+4*rebound+208.f*haul,-22.f*free-148.f*haul-4.f*rebound,1.77f*squeeze+8.1f*free+156.f*haul},-.18f*tilt-.04f*free,-.34f*haul-.07f*free,twist};
 for(auto&part:meshes)if(part.group==2){
  for(auto&v:part.v)v.p=mic.op(v.rest);
  part.normals();
 }
 // Grip: each finger goes behind the instrument before curling, the thumb bracing
 // on the metal grill as the other four find the far edge of the housing.
 float pull=ss(48,62,f);
 V h=V(279*(1-reach)+1.16f*rebound,66*(1-reach)+2.68f*(1-squeeze),13.f*(1-reach));
 auto hand=[&](V q){
  V pos=m+q+h;
  // Clear the protruding speedometer lip. As the wrist pronates, the finger
  // tips slot into the space behind the microphone before they close.
  float avoid=ss(39.9f,65.8f,pos.x)*ss(47,34,f);
  float height=51.6f+5.7f*ss(89,119,pos.x);
  float clearance=height-pos.z;
  pos.z+=avoid*.5f*(clearance+sqrtf(clearance*clearance+33.f))+
         35.1f*ss(31.5f,17.6f,f)*ss(36,73,pos.x);
  return mic.op(pos);
 };
 if(f>8&&f<82){
  auto thumb=[&](float s){
   float a=ss(5,38,s),q=ss(19,53,s);
   return hand(V(-17.1f+s*.91f,-16.5f+.27f*s+.41f*(s-32)*q+6.91f*(1-squeeze)+3.9f*ss(14,46,s),
      38.47f+.11f*s-.55f*(s-32)*q+.9f*sinf(.18f*s)+18.2f*(1-squeeze)*(1-a)));
  };
  digit(thumb,1.071f,83,27,true,-.106f);
  for(int j=0;j<4;j++){
   float k=j==3?.87f:j==0?1.02f:1.f;
   auto grip=[&](float s){
    float bend=s/(j==3?101.f:113.f);
    float ang=-1.29f+3.18f*bend;
    float spread=ss(31,21,f)*ss(.83f,.16f,bend);
    ang+=spread*(-.14f+.041f*j);
    float heel=ss(.57f,.995f,bend);
    float xx=(50.2f-2.6f*(j==3))*sinf(ang)+5.5f+sq(max(.0f,bend-.67f))*123.f;
    float y=-31.3f+20.7f*j+4.6f*bend+4.72f*sinf(bend*4.f)+heel*(19.4f-6.6f*j);
    float z=-11.05f-21.8f*cosf(ang)+28.6f*squeeze*gauss((bend-.035f)/.151f)+9.7f*heel;
    z-=5.7f*(1-squeeze)*ss(.8f,.3f,bend);
    return hand({xx+7.f*(1-squeeze)+(j*3.7f-1.12f)*spread,y+.063f*s*(j-1)+spread*(j*3.2f-7.41f),z+spread*3.4f*j});
   };
   digit(grip,k,j==3?101:113,11+j,false,.31f);
  }
  // The glove opens into the rolled knit cuff. Two different work leathers, a
  // piped turn across the wrist, then staggered purl ribs in the dark wool.
  auto wrist=[&](float s,float phase,int layer){
   float r=ss(0,22,s),b=ss(19,72,s);
   float w=mix(45.63f,36.2f,b),d=mix(26.5f,30.6f,b);
   float q=phase*34,rs=r*noise(.18f*s,.11f*q);
   float a=phase;
   float fold=-1.9f*gauss((s-14+.28f*q+3*sinf(a*3.1f))/1.64f)
     -2.7f*gauss((s-32.f-3.62f*sinf(a*1.73f))/2.13f)
     -1.92f*gauss((s-44.f+.22f*q+3.98f*sinf(a*1.81f))/1.98f);
   float cloth=layer==1?3.27f+.65f*cosf(q*1.97f):layer==2?7.7f+1.92f*cosf(q*.37f+s*.35f):0;
   float dist=.5f*rs+fold+cloth+.51f*noise(.84f*s,.41f*q)+1.22f*noise(.21f*s,.16f*q)+2.2f*sinf(3.f*a+.3f*s);
   float rad=powf(max(.0001f,1.f-sq(max(0.f,1.f-s/21.85f))),.368f);
   float pad=(w+dist)*rad,depth=(d+dist)*rad;
   V pos=V(28.8f+.91f*s,3.6f+.275f*s,1.96f+.39f*s)+V(-.23f,.96f,-.14f)*(pad*cosf(a))+V(-.276f,.12f,1)*(depth*sinf(a));
   V col=hex(layer==1?0x302f2f:layer==2?0x212932:0xab7136);
   float patina=ss(-.02f,.49f,noise(s*.092f,q*.081f)+.63f*noise(s*.19f,q*.29f)+.37f*noise(.64f*s,q*.63f));
   if(layer==0)col=mix(col,hex(0x522e17),patina*.62f);
   return Vertex(hand(pos),col*(.96f+.32f*rs+.122f*fold+.28f*noise(q*.51f,s*.29f)),layer?.041f:.091f);
  };
  grid(226,176,SKIN,[&](float u,float v){return wrist(70.f*u,(v-.28f)*2*pi,0);});
  // Bias tape and a pair of turned stitches across the heel of the glove.
  auto bind=[&](float u,float offset){
   float a=.014f+3.51f*u;
   float s=30.7f+3.18f*sinf(a*1.6f)+1.23f*sinf(a*4.8f)+offset;
   V pt=wrist(s,a,0).p;
   V normal=mic.dir(V(-.23f,.96f,-.14f)*cosf(a)+V(-.276f,.12f,1.f)*sinf(a));
   return pt+normal*.45f;
  };
  wire(114,8,[&](float u){return bind(u,0);},.72f,0x613e27,WELT,.09f);
  for(int k=0;k<34;k++)rod(bind(k/34.f,1.43f),bind((k+.69f)/34.f,1.43f),.34f,0xcb9a68,STITCH,.067f,6);
  grid(104,258,WOOL,[&](float u,float v){return wrist(56.f+71.f*u,(v-.28f)*2*pi,1);});
  grid(140,179,WOOL,[&](float u,float v){return wrist(96.1f+199.f*u,(v-.28f)*2*pi,2);});
  wire(144,8,[&](float s){return wrist(55.9f,2*pi*s-.28f*2*pi,1).p;},2.7f,0x493e2d,WOOL);
 }
 // Helical neoprene leads recoil halfway, then sway against the dash.
 float k=max(.0f,f-67.f),sway=sin(k*.251f)*expf(-k*.046f);
 V a=jack+V(0,0,27),b=mic.op(m+V(0,83,0));
 wire(32,18,[&](float u){return jack+V(0,8*u*u,27*u);},3.95f,0x1c1a16,RUBBER,.157f);
 V cable0=mic.op(m+V(0,15,0)+V(0,48,0));
 rod(cable0,b,3.79f,0x211d19,RUBBER,.161f,21);
 V start=a+V(0,8,0);
 auto axis=[&](float u){
  float wave=sin(pi*u);
  V q=mix(start,b,u);
  q.y+=wave*(72.f+25.4f*tilt+12.3f*sway+14.6f*u);
  q.z+=(21.6f+20.8f*pull+7.1f*sway)*wave;
  q.x+=wave*(19.4f*sway-37.8f*haul+3.21f*rebound);
  return q;
 };
 wire(1117,12,[&](float u){
  float a=(u*28.64f+.18f*haul)*2*pi;
  V d=(axis(u+.001f)-axis(u-.001f)).unit(),l=V(0,0,1).cross(d).unit(),n=d.cross(l);
  float r=(8.67f-1.56f*haul)*ss(0,.051f,u)*ss(1,.946f,u);
  return axis(u)+(n*cosf(a)+l*sinf(a))*r;
 },2.71f,0x181b1c,BAKELITE,.197f);
 float s=ss(.0f,.97f,t),recover=ss(62,108,f),kick=.31f*sinf(f*.417f)+.11f*sinf(f*1.3f);
 float track=ss(33.f,68.f,f);
 cam.set(int(wCam),int(hCam),{-17.6f+18.f*track-23.f*recover+3.87f*ss(88,120,f),-12.5f-12.f*s-17.3f*track-101.7f*recover-4.31f*ss(93,120,f)+kick,41.f+9.1f*pull},438-48.3f*reach+48.3f*track,9.61f+1.88f*recover,-12.78f+8.f*track-7.41f*recover,494.f-36.f*reach+44.8f*recover,-4.3f+1.2f*track+2.3f*recover+.11f*kick);
 V focal=mix(V(-129.f,42.f,49.f),V(3.f,1.f,73.f),ss(0,24,f));
 focal=mix(focal,mic.op(m+V(0,0,21)),ss(29,55,f));
 focal=mix(focal,V(-4,-19,31),ss(55,76,f));
 focal=mix(focal,V(0,-128,-155),ss(68,98,f));
 focus=(cam.eye-focal).dot(cam.z);
 blur=.179f-.046f*recover;
 keyDir=V(-.5f,-.95f,.57f).unit();
 fillDir=V(.76f,-.42f,.6f).unit();
}


// Hoarfrost on the lower edge of the inner skin. Seeded individual crystal systems
// grow along a scratch or a patch of meltwater and branch at sixty degrees.
void World::rime(){
 iceField.assign(iceW*iceH,0.f);
 Rng rng(52421);
 auto dot=[&](V p,float a,float w){
  float x=(p.x+368.f)*5.f,y=(-p.y-86.f)*5.f;
  if(x<5||y<5||x>iceW-5||y>iceH-5)return;
  for(int j=int(y)-2;j<=int(y)+2;j++)for(int i=int(x)-2;i<=int(x)+2;i++){
   float d=sq(x-i)+sq(y-j);
   iceField[i+j*iceW]+=gauss(d/(.16f+w*w))*a;
  }
 };
 auto branch=[&](auto &&self,V p,float a,float length,float opacity,int depth)->void{
  V dir(cosf(a),sinf(a));float drift=rng(-.13f,.14f);
  float increment=.19f;
  float next=length*rng(.083f,.27f);
  for(float k=0;k<length;k+=increment){
   float u=k/length;
   dot(p,(1-.66f*u)*opacity*rng(.61f,1.42f),.34f+.62f*(1-u));
   if(k>=next&&depth){
    float sub=length*(1.f-.66f*u)*rng(.19f,.45f);
    for(int side:{-1,1})if(rng()>.26f)
     self(self,p,a+side*(1.04f+rng(-.08f,.07f)),sub,opacity*.83f,depth-1);
    next+=length*rng(.095f,.243f);
   }
   p+=dir.rot(drift*u+noise(.17f*p.x,.17f*p.y)*.16f)*increment;
  }
 };
 for(int n=0;n<630;n++){
  float x=rng(-340,340);
  float pile=fb(x*.023f,1.8f)*42.f+22.f*gauss((x-41.f)/11.7f)+18.f*gauss((x+153.f)/24.2f);
  float y=-103.f-rng(-4,15)-pile;
  float h=rng(2.8f,13.4f);
  if(rng()<.12f)h*=1.88f;
  if(abs(x)>183){y-=rng(0.f,89.f);h*=1.23f;}
  V o(x,y);
  for(int k=0;k<4;k++)branch(branch,o,-2.76f+.84f*k+rng(-.33f,.29f),h*rng(.52f,1.27f),rng(.34f,1.22f),2);
 }
 for(int k=0;k<23000;k++){
  float x=rng(-345,345),y=-103-rng(0,204);
  float r=rng(.19f,1.29f)*.97f;
  float thick=ss(-185,-129,y+29*fb(.028f*x,.032f*y)+.051f*abs(x));
  if(rng()<.86f&&thick<.21f)continue;
  float wet=ss(.13f,.41f,noise(x*.0701f,y*.084f)+.46f*noise(x*.27f,y*.35f));
  for(int j=0;j<12;j++){
   float a=j*(pi/6.f);
   dot(V(x+r*cosf(a),y+r*1.51f*sinf(a)),wet*r*(.48f+.28f*cosf(a+1.29f)),.9f);
  }
 }
}


// Reproject the moving surfaces over a stationary negative. The background plate is
// sampled only in the footprint vacated by the foreground during the exposure.
void World::exposure(vector<V>&lit,vector<float>&coc,int w,int h,float ev){
 struct Track{V c;float opacity=0,defocus=0;};
 vector<Track> sweep(w*h);
 int first=w*h,last=-1;
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int k=j*w+i;
  auto&f=sample[k];if(!f.actor)continue;
  V delta=f.velocity;
  float d=delta.len();
  if(d>.0145f*w){delta*=.0145f*w/d;d=.0145f*w;}
  if(d<.31f){sweep[k].c+=lit[k];sweep[k].opacity+=1;sweep[k].defocus+=coc[k];continue;}
  first=min(first,k);last=max(last,k);
  int n=min(43,max(5,3+int(d*1.7f)));
  float weight=1.f/n;
  V color=lit[k]*weight;
  float v=coc[k]*weight;
  float jitter=(grainHash(i,j)-.5f)*.23f;
  for(int a=0;a<n;a++){
   float time=(a+.5f+jitter)*2.f/n-1.f;
   float fx=i+delta.x*time,fy=j+delta.y*time;
   int xx=floorf(fx),yy=floorf(fy);
   if(unsigned(xx)>=w-1||unsigned(yy)>=h-1)continue;
   float u=fx-xx,vv=fy-yy;int slot=xx+yy*w;
   auto put=[&](int p,float a){
    auto&dst=sweep[p];dst.c+=color*a;dst.opacity+=weight*a;dst.defocus+=v*a;
   };
   put(slot,(1-u)*(1-vv));put(slot+1,u*(1-vv));put(slot+w,(1-u)*vv);put(slot+w+1,u*vv);
  }
 }
 if(first>last)return;
 int margin=int(.016f*w+1)*(w+1);
 for(int k=max(0,first-margin);k<=min(w*h-1,last+margin);k++){
  auto&a=sweep[k];
  bool occupied=sample[k].actor;
  if(a.opacity<.001f&&!occupied)continue;
  float alpha=sat(a.opacity*1.026f);
  V behind=lit[k];float blurBack=coc[k];
  if(occupied&&alpha<.89f){
   int x=k%w,y=k/w;
   if((x>2&&y>2&&x<w-3&&y<h-3)||a.opacity<.04f){
    behind=shade(back[k],x,y)*ev;
    blurBack=min(w*.019f,abs(back[k].dep-focus)*blur*w*.00032f);
   }else alpha=1.f;
  }else if(occupied)alpha=1.f;
  if(a.opacity<.002f)alpha=0;
  float norm=1.f/max(a.opacity,.001f);
  lit[k]=mix(behind,a.c*norm,alpha);
  coc[k]=mix(blurBack,a.defocus*norm,alpha);
 }
}
