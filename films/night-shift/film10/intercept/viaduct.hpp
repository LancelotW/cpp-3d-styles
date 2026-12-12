#pragma once
// Inside White. Parameterise the bent windscreen in the same coordinates
// as the twin linkages on the car. The moving glass of water is thin enough
// to refract the stop lights and thick enough to lose the little silhouette.
namespace choice {
using namespace photography;
struct Pane {
 float q,v;
};
inline Pane screenPosition(V d){
 // A camera riding just behind a raked screen. Intersect on the crown
 // and refine twice for the lateral and top to bottom curvature.
 constexpr V eye(.228f,1.049f,.201f);
 float k=.186f/(.574f*d.z+d.y);
 float q=.34f,v=.47f;
 for(int j=0;j<3;j++){
  V p=eye+d*k;
  float b=q*q;
  v=(p.z-.185f+.08f*b-.092f*v*(1-v))/(.879f-.072f*b);
  q=p.x/(.593f+.185f*v+.012f*v*(1-v));
  float y=mix(1.230f-.037f*b-.014f*b*b,.726f+.029f*b,v)+.072f*v*(1-v)*(1-.28f*b);
  k+=(y-p.y)/(.573f*d.z+d.y);
 }
 return {q,v};
}
struct Wash {
 const Scene& s;
 Layer image[5];
 float rise,dt,drive;
 V front,across,up;
 explicit Wash(Scene& in):s(in){
  auto& cam=s.cam;auto& w=s.car[0];
  auto basis=[&](V a){return garage::bodyLocal(w,V(dot(w.r,a),dot(w.u,a),dot(w.f,a)));};
  front=basis(cam.f);across=basis(cam.r);up=basis(cam.u);
  rise=.5f+.5f*sinf(s.time*4.84f);
  dt=s.time-52.52f;
  drive=s.u;
  image[0].w=s.w;image[0].h=s.h;image[0].pixel.swap(in.image);
  in.image.resize(s.w*s.h);
  for(int j=1;j<5;j++)image[j].shrink(image[j-1]);
  soften(image[3]);soften(image[4]);
 }
 V trace(float x,float y,int mip)const{
  float k=1.f/(1<<mip);
  return image[mip].sample((x+.5f)*k-.5f,(y+.5f)*k-.5f);
 }
 V glass(int x,int y,V ray,V source)const{
  using water::noise;
  if(ray.z<.035f||ray.y<-.462f*ray.z||ray.y>.835f*ray.z)return source;
  auto [q,v]=screenPosition(ray);
  // Separate the sheet pushed by the blades from the wet film they leave
  // behind. The turbulent acceleration is in metres per second on glass.
  float edge=0,cleared=0,beads=0;
  for(int side:{-1,1}){
   float a=.036f+(side==1?1.017f:1.22f)*rise;
   float c=cosf(a),d=sinf(a);
   float I=((side>0?.672f:-.177f)-q)/.711f,J=(.947f-v)/.691f;
   float along=I*c+J*d,dist=I*d-J*c;
   float r=sqrtf(I*I+J*J);
   float radius=smooth(.105f,.19f,r)*smooth(1.219f,1.134f,r);
   float swept=radius*smooth(.025f,-.024f,dist)*smooth(-.18f,.031f,I);
   cleared=std::max(cleared,swept);
   edge=std::max(edge,radius*smooth(-.012f,.009f,dist)*smooth(.079f,.021f,dist)*smooth(.06f,.24f,along));
   beads=std::max(beads,swept*sq(noise(r*383.f,side*7.f,1269))*smooth(-.33f,.025f,dist));
  }
  float q0=q+.281f*dt, v0=v+1.18f*dt;
  float stream=noise(q0*10.47f+4.18f,v0*6.43f,657);
  float stripe=noise(q*14.34f+stream*.87f,v*11.21f+6.2f*dt,1104);
  float rip=noise(q0*33.f+2.17f*stripe,v0*22.61f+stream,434);
  float X=q+.036f*(rip-.5f)+.021f*(stripe-.5f)+.028f*sin(20.f*v0+stripe*5.4f);
  float Y=v+.048f*(stream-.5f)+.024f*(rip-.5f);
  float sx=(X-.536f-.167f*dt)/.474f,sy=(Y-.671f+1.13f*dt)/.321f;
  float smear=1.07f-.55f*(sx*sx+sy*sy)+.73f*(stream-.5f)+.53f*(stripe-.5f)+.318f*(rip-.5f);
  float puddle=smooth(.091f,.517f,smear)*fast(drive,-.161f,.236f,.566f,.969f);
  float remaining=.57f*sq(stripe)*(.92f-.756f*cleared);
  float frontWater=v-.811f+1.89f*drive+.178f*(stream-.5f)+.118f*(stripe-.5f)+.046f*(rip-.5f);
  float lip=smooth(-.048f,.01f,frontWater)*smooth(.133f,.027f,frontWater)*smooth(.561f,.223f,fabsf(q-.49f));
  float shoulder=smooth(-.047f,.066f,frontWater)*smooth(.738f,.242f,frontWater)*smooth(.56f,.219f,fabsf(q-.48f));
  float patch=sat(puddle*(1-.374f*cleared)+remaining+.58f*edge+.298f*lip+.27f*shoulder);
  float u=X*23.45f+11.3f*dt,w=Y*12.83f+24.7f*dt;
  float a=noise(u+1.2f*rip,w+1.61f*stream,1211)-.5f;
  float b=noise(.731f*u+2.292f*stripe,w*1.785f+1.61f*rip,3612)-.5f;
  float f=noise(q0*126.f+5*a,v0*79.f+4*b,12191)-.5f;
  float g=noise(q0*98.f+4*b,v0*183.f+2*a,9112)-.5f;
  // A curved layer of water displaces the view. Wide pupils mix the steep
  // slopes into a soft, bright halo but leave the four red sources legible.
  float strength=smooth(.022f,.93f,patch);
  float lensing=s.w*(.0023f+.058f*strength+.012f*beads+.046f*lip);
  float dx=lensing*(a+.41f*f+.23f*(stream-.5f));
  float dy=lensing*(.893f*b+.48f*g+.389f*(rip-.5f)-.172f*edge+.57f*lip);
  float u0=x+dx,v1=y+dy;
  int mip=s.w>1400?2:1;
  V refracted=trace(u0,v1,mip);
  V soft=trace(x+dx*.316f,y+dy*.316f,mip+1);
  V wide=trace(x+dx*.672f,y+dy*.538f,mip+2);
  V through=mix(refracted,soft,.206f+.29f*patch);
  through=mix(through,wide,.087f+.23f*patch);
  through*=1-.089f*patch+.24f*patch*(f+g+.65f*a);
  float depth=sat(.091f+.88f*sqrtf(patch)+.11f*beads);
  V out=mix(source,through,depth);
  float shine=(.0061f+.0043f*f+.0049f*g)*(.55f+patch)+.039f*edge+.043f*lip+(.017f+.052f*sq(f+g))*shoulder;
  out+=V(.376f,.666f,.936f)*shine;
  // Fine drops in unswept areas and the incomplete fan below the blade.
  float jx=(q+.143f*v-.021f*dt)*102.f,jy=(v+.071f*dt)*93.f;
  int ix=int(floorf(jx)),iy=int(floorf(jy));
  unsigned seed=water::cell(ix,iy,7167u);
  if(rnd(seed)>.27f+.49f*cleared-.187f*puddle){
   float radius=.103f+.261f*sq(rnd(seed+54));
   float ax=(jx-ix-.5f-.519f*(rnd(seed+6)-.5f))/radius;
   float ay=(jy-iy-.5f-.541f*(rnd(seed+22)-.5f))/(radius*1.07f);
   float l=ax*ax+ay*ay;
   if(l<2.52f){
    V distant=trace(x-ax*.034f*s.w,y-ay*.037f*s.w,mip+1);
    out=mix(out,distant+V(.036f,.058f,.076f)*sat(.3f-ay),.56f*smooth(2.52f,.04f,l));
   }
  }
  return out;
 }
};
inline void windscreen(Scene& s,Stage& stage,Lens lens){
 defocus(s,stage,lens);
 for(auto& a:stage.motion)a.dof=0;
 Wash wash(s);
 for(int y=0,k=0;y<s.h;y++){
  V row=wash.front+wash.up*((s.h*.5f-.5f-y)/s.cam.focal);
  for(int x=0;x<s.w;x++,k++){
   V ray=row+wash.across*((x+.5f-s.w*.5f)/s.cam.focal);
   V source=wash.image[0].pixel[k];
   auto& g=stage.main.g[k];
   bool linkage=g.object==1&&s.depth[k]<.963f&&(g.m.tag==garage::TRIM||g.m.kind==K_RUBBER);
   V refracted=wash.glass(x,y,ray,source);
   s.image[k]=linkage?mix(refracted,source,.46f):refracted;
  }
 }
}
}
