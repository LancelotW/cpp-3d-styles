#pragma once
#include "light.hpp"
namespace photography {
struct Flow {
 V rgb;
 float weight=0;
 Flow& operator+=(Flow q){rgb+=q.rgb;weight+=q.weight;return *this;}
 Flow& operator-=(Flow q){rgb-=q.rgb;weight-=q.weight;return *this;}
};
inline float jitt(int i){return rnd(0x7748491u*uint32_t(i)+751u);}
inline void photons(Scene& s,Stage& stage,V p,V energy,float size,int type,float alpha=1.f){
 // type 0 practical, 1 headlamp, 2 rear, 3 sidelight, 4 town.
 V v=s.cam.project(p);float z=v.z;int W=s.w,H=s.h;
 if(z<=.01f||alpha<=0.f)return;
 float sx=v.x-.5f,sy=v.y-.5f;
 float pp=s.cam.focal/z,rad=size*pp;
 int ix=int(v.x),iy=int(v.y);
 float border=type==4?1.f:W*.071f;
 if(sx<-border||sx>W+border||sy<-border||sy>H+border)return;
 int k=clampIx(iy,H)*W+clampIx(ix,W);float err=type==4?.1f:std::max(.044f,1.11f*size);
 if(type==4&&ix>=0&&iy>=0&&ix<W&&iy<H){
  int l=std::clamp(int(floorf(sx)),0,W-2),t=std::clamp(int(floorf(sy)),0,H-2),i=t*W+l;
  float ax=sat(sx-l),ay=sat(sy-t);
  auto clear=[&](int index){return float(s.depth[index]+err>=z);};
  alpha*=mix(mix(clear(i),clear(i+1),ax),mix(clear(i+W),clear(i+W+1),ax),ay);
  if(alpha<.005f)return;
 }else if(type>=1&&type<=3&&ix>=0&&iy>=0&&ix<W&&iy<H){
  // Sample both lips of the practical as the rival crosses it. A single
  // centre visibility test causes the full veil to blink on in one frame.
  float clear=0;for(int dy=-2;dy<=2;dy++)for(int dx=-2;dx<=2;dx++){
   int x=clampIx(int(v.x+dx*rad*.411f),W),y=clampIx(int(v.y+dy*rad*.277f),H);
   clear+=smooth(-.04f,.04f,s.depth[y*W+x]+err-z);
  }
  alpha*=clear*.04f;if(alpha<.002f)return;
 }else if(s.depth[k]+err<z&&ix>=0&&iy>=0&&ix<W&&iy<H){
  float coverage=0;
  for(int dy:{-1,0,1})for(int dx:{-1,0,1}){
   int ax=clampIx(int(v.x+dx*rad*.78f),W),ay=clampIx(int(v.y+dy*rad*.78f),H);
   coverage+=s.depth[ay*W+ax]+err>=z;
  }
  alpha*=coverage/9;if(alpha<.015f)return;
 }
 float strength=peak(energy)*alpha;
 if(strength<=.0001f)return;
 if((type==1||type==2)&&rad<4.2f){
  float sig=std::max(.46f,rad*.59f),g=.5f/(sig*sig);
  V core=energy*(alpha*smooth(4.2f,2.1f,rad)*std::clamp(rad*rad/(sig*sig),.026f,1.21f)*.53f);
  for(int y=std::max(0,int(sy-3*sig));y<std::min(H,int(sy+3*sig+1));y++)
   for(int x=std::max(0,int(sx-3*sig));x<std::min(W,int(sx+3*sig+1));x++)
    s.image[y*W+x]+=core*expf(-(sq(x-sx)+sq(y-sy))*g);
 }
 if(type==4||type==0){
  float sig=std::max(type==4?.41f:.49f,rad*(type==4?.61f:.63f));
  float attenuation=type==4?(.31f+.46f*smooth(3800,520,z)):.77f;
  float spread=type==4?2.7f:3.4f;
  float maxsize=std::min(W*.141f,sig*spread+1.f);
  sig=std::min(sig,maxsize/3.13f);
  float amp=type==4?std::clamp(rad*rad/(sig*sig),.043f,1.14f):sat(rad*rad/(sig*sig));
  V light=energy*(alpha*attenuation*amp);
  int L=std::max(0,int(sx-maxsize)),R=std::min(W-1,int(sx+maxsize+1)),T=std::max(0,int(sy-maxsize)),B=std::min(H-1,int(sy+maxsize+1));
  float id=.5f/(sig*sig);
  for(int y=T;y<=B;y++)for(int x=L;x<=R;x++){
   float d2=(sq(x-sx)+sq(y-sy))*id;if(d2>5.6f)continue;
   s.image[y*W+x]+=light*expf(-d2);
  }
 }
 if(type==4||strength<.21f)return;
 V tint=energy/std::max(.001f,peak(energy));
 float source=type==1?.39f:type==2?.108f:type==3?.064f:.57f;
 float signal=source*std::min(1.22f,sqrtf(strength*.106f))*std::min(1.23f,.069f+sqrtf(rad*29.f/W));
 float range=std::min(.24f*W,(.062f*W+rad*1.86f)*(type==2?.66f:1.f));
 float strong=std::max(1.8f,rad*.62f+.0011f*W);
 int L=std::max(0,int(sx-range)),R=std::min(W-1,int(sx+range+1)),T=std::max(0,int(sy-range)),B=std::min(H-1,int(sy+range+1));
 for(int y=T;y<=B;y++)for(int x=L;x<=R;x++){
  float dx=x-sx,dy=y-sy;
  float dist2=dx*dx+dy*dy;
  float wide=std::max(0.f,1-dist2/sq(range));
  float edge=wide*wide;
  float veil=edge*(.186f/(1+dist2/sq(range*.305f))+.51f/(1+dist2/sq(strong*1.32f)));
  s.image[y*W+x]+=tint*(signal*veil);
 }
 if(type==1||type==0){
  float span=std::min(.34f*W,.057f*W+rad*6.8f),syWidth=.00084f*W+.083f*rad;
  T=std::max(0,int(sy-syWidth*4-2));B=std::min(H-1,int(sy+syWidth*4+2));L=std::max(0,int(sx-span));R=std::min(W-1,int(sx+span));
  for(int y=T;y<=B;y++)for(int x=L;x<=R;x++){
   float dx=x-sx,dy=y-sy-.0024f*dx;
   float weight=bell(dy/syWidth)*bell(dx/(.49f*span));
   s.image[y*W+x]+=tint*V(.071f,.103f,.154f)*(weight*signal);
  }
 }
}
inline void shafts(Scene& s){
 // Integrate a short section of each pair of beams over rain. The
 // projected cone shrinks at the reflector and clips at visible geometry.
 int W=s.w,H=s.h;
 int step=W>1440?3:2;
 if(s.shot=="visitor"||s.shot=="jump")return;
 Layer fog;fog.size(W/step+2,H/step+2);
 for(int i=0;i<2;i++){
  const Car& c=s.car[i];if(c.lights<.001f)continue;
  V axis=norm(c.f+c.u*(c.pitch-.039f)),up=cross(axis,c.r),origin=c.point(0,.673f+c.pitch*1.89f,1.916f);
  if(!s.visible(origin+axis*13.4f,18.7f))continue;
  V d=origin-s.cam.p;
  float para=dot(axis,d);
  for(int y=0;y<fog.h;y++)for(int x=0;x<fog.w;x++){
   int px=std::min(W-1,x*step),py=std::min(H-1,y*step);
   V ray=s.cam.f+s.cam.r*((px+.5f-.5f*W)/s.cam.focal)+s.cam.u*((.5f*H-py-.5f)/s.cam.focal);
   float dist=len(ray);ray/=dist;
   float g=dot(axis,ray),b=dot(d,ray),limit=s.depth[py*W+px]*dist;
   float along=std::clamp((b*g-para)/std::max(.001f,1-g*g),0.f,32.f);
   float t=std::clamp(b+along*g,0.f,limit);
   V point=ray*t-d;
   along=dot(axis,point);
   if(along<-.25f||along>36.f)continue;
   float z=std::max(.001f,along),xlocal=dot(point,c.r),ylocal=dot(point,up);
   float u=(fabsf(xlocal)-.58f)/(.21f+.224f*z),v=ylocal/(.154f+.083f*z);
   float d2=u*u+v*v;if(d2>8)continue;
   float amp=.043f*sq(sat(1-z/36.f))*smooth(-.19f,.34f,z)*sat(t/1.5f);
   float phase=.227f+.77f*sq(sat(-g))+.26f*sq(g);
   float opacity=(.79f+.21f*sinf(z*1.4f+point.x*1.2f))*amp*phase*expf(-d2*.754f)*c.lights;
   fog.pixel[y*fog.w+x]+=lightColor(i)*opacity;
  }
 }
 for(int y=0,k=0;y<H;y++)for(int x=0;x<W;x++,k++)s.image[k]+=fog.sample(float(x)/step,float(y)/step);
}
inline void weatherLights(Scene& s,Stage& stage){
 for(const Glow& glow:s.glows)photons(s,stage,glow.p,glow.radiance,glow.radius,glow.object==4?4:0);
 for(int i=0;i<2;i++){
  const auto& c=s.car[i];
  for(int side:{-1,1}){
   V p=lampFront(c,side),toward=norm(s.cam.p-p);float a=dot(toward,c.f);
   if(a>-.08f)photons(s,stage,p,lightColor(i)*27,.116f,1,c.lights*smooth(-.08f,.78f,a));
   p=c.point(side*(i?.632f:.620f),i?.443f:.454f,i?2.067f:2.087f);
   photons(s,stage,p,V(4.15f,2.21f,.57f),.056f,3,smooth(-.16f,.65f,a));
   for(int j=0;j<2;j++){
    p=lampRear(c,side,j);a=dot(norm(s.cam.p-p),-c.f);
    if(a>.05f)photons(s,stage,p,V(1,.042f,.019f)*(1.81f+8.3f*c.brake),.09f,2,smooth(.05f,.73f,a));
   }
  }
 }
 shafts(s);
}
#include "spin.hpp"
inline V wheelShutter(const Scene& s,const Stage& st,const RunningGear& gear,int x,int y,int k,int vehicle,V source){
 const Car& c=s.car[vehicle];const Camera& cam=s.cam;
 V p=cam.p+(cam.f+cam.r*((x+.5f-.5f*s.w)/cam.focal)+cam.u*((.5f*s.h-y-.5f)/cam.focal))*s.depth[k];
 V a=c.local(p),hub={std::copysign(vehicle?.758f:.747f,a.x),vehicle?.315f:.305f,std::copysign(vehicle?1.22f:1.2f,a.z)};
 const auto& map=gear.ring[vehicle][a.x>0][a.z>0];
 if(map.live){V average=map.sample(s,p);if(average.x>=0)return average;}
 float rot=std::clamp(c.spin-s.prevCar[vehicle].spin,-2.18f,2.18f)*.87f;
 V axis=c.dir(garage::Ry(V(1,0,0),a.z>0?c.steer:0.f));
 V center=c.point(hub)+st.axles.at(vehicle,hub);float side=std::copysign(1.f,a.x);
 // Since the shutter sees each spoke pass in front of the brake disc,
 // integrate rays through the plane of the rim, including the gaps.
 V cv=center+axis*(side*(vehicle?.092f:.081f)),eyeDir=p-cam.p;
 float v=dot(eyeDir,axis);if(fabsf(v)<.0021f)return source;
 V onFace=cam.p+eyeDir*(dot(cv-cam.p,axis)/v);
 float rr=len(onFace-cv);
 if(rr<.245f&&rr>.011f){p=onFace;center=cv;}
 else{V q=p-center;center+=axis*dot(q,axis);}
 V radial=p-center,arc=cross(axis,radial);
 V acc=source;float weight=1;
 int n=std::clamp(int((cam.focal/s.depth[k])*len(radial)*fabsf(rot)*.46f),4,16);
 V a0=cam.local(center),rr0=cam.localDir(radial),rr1=cam.localDir(arc);
 float delta=rot/n,ca=cosf(delta),sa=sinf(delta);
 float angle=delta*jitt(k)-.5f*rot;
 float cosine=cosf(angle),sine=sinf(angle);
 for(int j=0;j<n;j++){
  V pos=a0+rr0*cosine+rr1*sine;
  float sc=cam.focal/pos.z;
  float next=cosine*ca-sine*sa;sine=sine*ca+cosine*sa;cosine=next;
  int u=int(.5f*s.w+sc*pos.x),v=int(.5f*s.h-sc*pos.y);if(u<0||v<0||u>=s.w||v>=s.h)continue;
  int idx=u+v*s.w;
  auto& a=st.main.g[idx];if(a.object!=vehicle+1)continue;
  acc+=s.image[idx];weight+=1;
 }
 return acc/weight;
}
// A fast ankle or a leaping profile must expose part of the background
// beyond its instantaneous silhouette. The main gather alone would leave
// a sharp cut edge. Integrate the foreground independently in sensor space.
inline void animalExposure(const Scene& s,const Stage& stage,std::vector<V>& dest){
 int W=s.w,H=s.h;
 int left=W,top=H,right=0,bottom=0;
 struct Point {int k;float x,y;};
 std::vector<Point> active;
 for(int y=0,k=0;y<H;y++)for(int x=0;x<W;x++,k++){
  if(stage.main.g[k].object!=3)continue;
  const auto& m=stage.motion[k];
  float u=std::abs(m.dx),v=std::abs(m.dy);if(std::max(u,v)<1.25f)continue;
  int ax=int(.5f*u)+2,ay=int(.5f*v)+2;
  left=std::min(left,x-ax);top=std::min(top,y-ay);
  right=std::max(right,x+ax);bottom=std::max(bottom,y+ay);
  active.push_back({k,float(x),float(y)});
 }
 if(active.empty())return;
 left=std::max(0,left);top=std::max(0,top);right=std::min(W-1,right);bottom=std::min(H-1,bottom);
 int w=right-left+1,h=bottom-top+1;
 std::vector<Flow> buffer(w*h);
 for(auto p:active){
  int k=p.k;auto m=stage.motion[k];float z=s.depth[k];
  float extent=std::max(std::abs(m.dx),std::abs(m.dy));
  int n=std::clamp(int(extent+.9f),3,48);
  float gain=smooth(1.25f,3.4f,extent)/n;
  V color=s.image[k]*gain;
  float jitter=.2f+.6f*jitt(k);
  for(int j=0;j<n;j++){
   float dt=(j+jitter)/n-.5f;
   float ax=p.x+dt*m.dx,ay=p.y+dt*m.dy;
   int x=int(floorf(ax)),y=int(floorf(ay));
   if(x<0||y<0||x>=W-1||y>=H-1)continue;
   int cell=y*W+x,off=(y-top)*w+x-left;
   auto add=[&](int i,int index,float weight){
    if(stage.main.g[i].object==3||s.depth[i]<z*.976f)return;
    auto& a=buffer[index];a.rgb+=color*weight;a.weight+=weight*gain;
   };
   float x1=ax-x,y1=ay-y;
   add(cell,off,(1-x1)*(1-y1));add(cell+1,off+1,x1*(1-y1));
   add(cell+W,off+w,(1-x1)*y1);add(cell+W+1,off+w+1,x1*y1);
  }
 }
 for(int y=top,k=0;y<=bottom;y++)for(int x=left;x<=right;x++,k++){
  auto& f=buffer[k];if(f.weight<.001f)continue;
  V& d=dest[y*W+x];d=mix(d,f.rgb/f.weight,sat(f.weight));
 }
}
inline void shutter(Scene& s,const Stage& stage){
 int W=s.w,H=s.h;
 RunningGear gear(s,stage);std::vector<V> dest(W*H);
 const bool animals=(s.shot=="jump"||s.shot=="pilgrims"||s.shot=="goodnight")&&!std::getenv("PASS_NO_LIMBS");
 for(int y=0,k=0;y<H;y++)for(int x=0;x<W;x++,k++){
  V center=s.image[k];const Motion& m=stage.motion[k];
  float d2=m.dx*m.dx+m.dy*m.dy;
  auto& a=stage.main.g[k];int obj=a.object;float distance=s.depth[k];
  if((obj==1||obj==2)&&s.car[obj-1].speed>1.7f){
   bool wheel=garage::wheelMat(a.m);const Car& c=s.car[obj-1];
   if(!wheel&&distance<16.f){
    V p=c.local(s.cam.p+(s.cam.f+s.cam.r*((x+.5f-.5f*W)/s.cam.focal)+s.cam.u*((.5f*H-y-.5f)/s.cam.focal))*distance);
    float d=sq(fabsf(p.z)-(c.red?1.22f:1.20f))+sq(p.y-(c.red?.315f:.305f));
    wheel=d<.0635f&&fabsf(p.x)>.55f;
   }
   if(wheel){dest[k]=wheelShutter(s,stage,gear,x,y,k,obj-1,center);continue;}
  }
  if(d2<.68f){dest[k]=center;continue;}
  float extent=sqrtf(d2);
  int samples=std::clamp(int(extent*.87f)+1,3,23);
  float jitter=jitt(k)*.88f+.06f;
  V sum=center;float wt=1;
  for(int j=0;j<samples;j++){
   float t=(j+jitter)/samples-.5f;
   float uf=x+.5f+m.dx*t,vf=y+.5f+m.dy*t;
   if(uf<0||vf<0||uf>=W||vf>=H)continue;
   int u=int(uf),v=int(vf),idx=u+v*W;
   int next=stage.main.g[idx].object;
   float factor=1;
   if(obj!=next){
    if(distance>s.depth[idx]*1.028f){
     auto& n=stage.motion[idx];float ratio=sat((sq(n.dx)+sq(n.dy))/(1+d2));factor=.022f+.73f*ratio;
    }else factor=(animals&&obj==3)?.91f:.43f;
   }else if(!obj&&s.depth[idx]<distance*.41f)factor=.38f;
   sum+=s.image[idx]*factor;wt+=factor;
  }
  dest[k]=sum/wt;
 }
 if(animals)animalExposure(s,stage,dest);
 s.image.swap(dest);
}
inline void defocus(Scene& s,Stage& stage,const director::Lens& lens){
 int W=s.w,H=s.h,ww=(W+1)/2,hh=(H+1)/2;
 float maxBlur=0;for(auto& m:stage.motion)maxBlur=std::max(maxBlur,m.dof);
 if(maxBlur<.47f)return;
 std::vector<Flow> far(ww*hh),near(ww*hh);
 for(int y=0;y<hh;y++)for(int x=0;x<ww;x++){
  int k=2*y*W+2*x,ry=2*y+1<H?W:0,rx=2*x+1<W?1:0;
  float rad=stage.motion[k].dof*.5f;
  if(rad<.24f)continue;
  bool front=s.depth[k]<lens.focus;auto& dest=front?near:far;
  float r=std::max(.63f,rad);
  V c=(s.image[k]+s.image[k+rx]+s.image[k+ry]+s.image[k+ry+rx])*.25f;
  float fx=(x-float(ww)*.5f)/ww;
  float flat=.951f-.37f*fx*fx;
  int dymax=int(r);float factor=1.f/std::max(1.f,PI*r*r*flat);
  Flow value{c*factor,factor};
  for(int dy=-dymax;dy<=dymax;dy++){
   int t=y+dy;if(unsigned(t)>=hh)continue;
   float q=sqrtf(std::max(0.f,r*r-float(dy*dy)))*flat;
   int dx=int(q+.15f);
   int left=std::max(0,x-dx),right=x+dx+1;
   dest[t*ww+left]+=value;if(right<ww)dest[t*ww+right]-=value;
  }
 }
 Layer a,b;a.size(ww,hh);b.size(ww,hh);std::vector<float> cover(ww*hh);
 for(int y=0;y<hh;y++){
  Flow f,n;
  for(int x=0;x<ww;x++){
   int k=y*ww+x;f+=far[k];n+=near[k];
   V local=s.image[2*y*W+2*x];
   a.pixel[k]=f.weight>.0001f?f.rgb/f.weight:local;
   b.pixel[k]=n.weight>.0001f?n.rgb/n.weight:local;
   cover[k]=sat(n.weight);
  }
 }
 for(int y=0,k=0;y<H;y++)for(int x=0;x<W;x++,k++){
  int m=(y/2)*ww+(x/2);float d=stage.motion[k].dof;
  float f=smooth(.49f,2.33f,d);
  V pixel=s.image[k];
  if(s.depth[k]>=lens.focus){
   if(f>0)pixel=mix(pixel,a.sample(.5f*x-.25f,.5f*y-.25f),f);
   if(cover[m]>.03f)pixel=mix(pixel,b.sample(.5f*x-.25f,.5f*y-.25f),smooth(.041f,.96f,cover[m]));
  }else if(f>0)pixel=mix(pixel,b.sample(.5f*x-.25f,.5f*y-.25f),f);
  s.image[k]=pixel;
 }
}
inline void soften(Layer& image){
 int W=image.w,H=image.h;std::vector<V> dest(W*H);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int a=std::max(0,x-1),b=std::min(W-1,x+1);
  dest[y*W+x]=(image.pixel[y*W+a]+image.pixel[y*W+x]*2+image.pixel[y*W+b])*.25f;
 }
 for(int y=0;y<H;y++){
  int a=std::max(0,y-1),b=std::min(H-1,y+1);
  for(int x=0;x<W;x++)image.pixel[y*W+x]=(dest[a*W+x]+dest[y*W+x]*2+dest[b*W+x])*.25f;
 }
}
inline float filmCurve(float x){
 x=std::max(.00001f,x-.00076f);
 return sqrtf(sat((x*(x+.014f))/(x*(x+.41f)+.019f)));
}
#include "filter.hpp"
inline void finish(Scene& s,const director::Lens& lens,Stage& stage){
 defocus(s,stage,lens);
 int W=s.w,H=s.h;
 Layer beauty;beauty.w=W;beauty.h=H;beauty.pixel.swap(s.image);
 clearFilter(s,lens,beauty);
 Layer pyramid[6];
 pyramid[0].shrink(beauty);
 for(auto& p:pyramid[0].pixel){
  float v=peak(p);float t=(.157f+.843f*smooth(.043f,.75f,v))/(1+.098f*v);
  p*=t;
 }
 for(int i=0;i<6;i++){if(i)pyramid[i].shrink(pyramid[i-1]);soften(pyramid[i]);}
 int ow=s.outW?s.outW:W,oh=s.outH?s.outH:H;
 std::vector<unsigned char> output(ow*oh*3);
 float ix=1.f/W,scaleX=float(W)/ow,scaleY=float(H)/oh;
 for(int y=0,k=0;y<oh;y++)for(int x=0;x<ow;x++,k++){
  float tx=(x+.5f)*scaleX,ty=(y+.5f)*scaleY;
  float dx=tx-.5f*W,dy=ty-.5f*H;
  float rad=(dx*dx+dy*dy)*ix*ix;
  float xx=tx-.5f-dx*.024f*rad,yy=ty-.5f-dy*.024f*rad;
  float ux=(xx+.5f)/W,uy=(yy+.5f)/H;
  V glow;
  constexpr float weights[]={.038f,.031f,.034f,.042f,.049f,.031f};
  for(int j=0;j<6;j++){
   const Layer& q=pyramid[j];
   glow+=q.sample(ux*q.w-.5f,uy*q.h-.5f)*weights[j];
  }
  V a;
  if(scaleX>1.001f){
   float rx=.245f*scaleX,ry=.245f*scaleY;
   a=(beauty.sample(xx-rx,yy-ry)+beauty.sample(xx+rx,yy-ry)+beauty.sample(xx-rx,yy+ry)+beauty.sample(xx+rx,yy+ry))*.25f;
  }else a=beauty.sample(xx,yy);
  if(rad>.025f){
   float lensEdge=rad*.003f;
   a.x=mix(a.x,beauty.sample(xx+dx*lensEdge,yy+dy*lensEdge).x,.65f);
   a.z=mix(a.z,beauty.sample(xx-dx*lensEdge,yy-dy*lensEdge).z,.73f);
  }
  V color=(a+glow*V(1.02f,.89f,.85f))*((1-.82f*rad)*lens.exposure);
  float mid=luma(color);color=mix(V(mid),color,1.057f);color*=V(1.038f,.994f,.968f);
  V rgb{filmCurve(color.x),filmCurve(color.y),filmCurve(color.z)};
  for(int j=0;j<3;j++)output[k*3+j]=(unsigned char)std::clamp(int(rgb[j]*255+(jitt(k*3+j))),0,255);
 }
 fwrite(output.data(),1,output.size(),stdout);
}
}
