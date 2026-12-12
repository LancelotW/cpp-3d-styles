#pragma once
#include "paint.hx"
// The sky and the snow have separate exposures from every practical source.
// A shallow inversion hugs the valley. The tops break through to the last
// light, while something lying on the ground loses all contrast from far out.
struct PolarNight{
 const Slate &s;const Camera &cam;
 float afterglow()const{return s.shot==WINK?.25f+.75f*s.skyRise:0;}
 V sky(V ray)const{
  V c=twilight(ray,s.sec,s.skyRise);
  float h=ray.y,band=ss(.116f,-.013f,h);
  float a=afterglow();
  float frost=ss(-.41f,.48f,fb(ray.x*8.31f+5,ray.y*17.18f-s.sec*.004f,3));
  float slit=bell((ray.x-.065f)*7.61f)*bell((h-.025f-.013f*frost)*42.f);
  c*=V{.076f,.127f,.181f}*(.837f+.31f*frost+.32f*band+a*.66f);
  c+=V{.031f,.0127f,.0031f}*slit*(.913f+a*1.13f);
  c+=V{.0017f,.0039f,.0063f}*(.41f+.75f*frost);
  return c;
 }
 V air(V col,V p,float d,V ray)const{
  float a=afterglow();
  float cliff=ss(12,114,p.y);
  float bluish=ss(-.224f,.19f,ray.y);
  float warm=bell((ray.x-.106f)*7.1f)*bell((ray.y-.034f)*18.14f);
  float veil=ss(42,790,d)*(1-cliff);
  float f=fb(.00391f*p.x+.00121f*p.z+s.sec*.007f,.0191f*p.y+.0017f*p.z,3);
  float shelf=ss(-.12f,.54f,f)*ss(201,17,p.y);
  float ext=d*(.000271f+.000137f*bluish+.00141f*veil+.000566f*shelf);
  // Low rifts of fixed-world mist pass in front of the rough stone.
  // Sample the inversion at a representative point *on the ray*, which
  // keeps the streamers continuous where one ridge gives way to the next.
  V mistPoint=cam.e+ray*min(1744.f,d*.882f);
  float ribbons=ss(7,59,mistPoint.y)*ss(202,57,mistPoint.y)*ss(219,1191,d);
  float sheet=ss(-.267f,.693f,fb(mistPoint.x*.0036f+mistPoint.z*.0017f+s.sec*.0047f,
        mistPoint.y*.0187f+.0022f*mistPoint.z,3)+.169f*N(mistPoint.x*.012f,mistPoint.y*.079f+91.f));
  ext+=ribbons*.552f*sheet;
  float scatter=sat(1.f-1.f/sq(1+.642f*ext+.12f*ext*ext));
  V haze=mix(V{.00097f,.00271f,.00524f},V{.0069f,.0131f,.0232f},ss(502.f,3000.f,d)*(.3f+.7f*cliff));
  haze+=V{.0056f,.0026f,.00097f}*(warm*ss(960,2701,d));
  haze*=1+.279f*f+.041f*shelf+.69f*a;
  haze+=V{.0073f,.0103f,.0138f}*(ribbons*sheet);
  if(s.shot==NORMAL&&s.power){
    // The lit streets softly colour the inversion. They darken with it.
    float homes=bell((p.x+207.f)/143.f)*bell((p.z-251.f)/461.f);
    float strip=bell(p.x/34.f)*bell((p.z-301.f)/498.f);
    haze+=V{.0132f,.00503f,.0016f}*((.81f*homes+.39f*strip)*ss(111,-1,p.y)*(.84f+.37f*f));
  }
  return mix(col,haze,scatter);
 }
 V surface(V c,Kind k,V p,V n,V ray,float d)const{
  float a=afterglow();
  if(k==WIN&&s.power)return c*(.97f+.19f*ss(.2f,3.f,p.y));
  if(k==ASPHALT)return c;
  if(k==LENS||k==LAMP||k==BRAKE){
    if(!s.cars.empty()&&s.cars[0].light>.01f)return c;
    return c*V{.198f,.243f,.343f}*(1+1.3f*a);
  }
  if(k==CLIFF){
   float glimmer=ss(64,301,p.y)*ss(-.21f,.619f,n.y-.21f*n.z);
   return c*V{.032f,.061f,.094f}*(.72f+glimmer*.897f+.4f*a);
  }
  if(k>=TIRE||k==GLASS){
   float hero=(!s.cars.empty()&&(s.cars[0].o-p).len()<3.73f)?1.f:0.f;
   float back=s.shot==WINK?.96f:.56f;
   float brightness=.068f+.074f*ss(34,5,d)+.142f*hero*back;
   V lit=V{.98f,1.021f,1.309f}*(brightness+.242f*a);
   if(s.shot==INBOUND){
    // The pilot's landing lamps only reach the front pair of parked cars
    // when the aircraft is genuinely low enough to illuminate them.
    V toeye=cam.e-p;float dz=-toeye.z;
    float catchlight=ss(103,11,dz)*ss(-4,14,dz)*ss(20,4,cam.e.y)*sat(dot(n,unit(toeye)));
    lit+=V{.61f,.538f,.447f}*catchlight;
   }
   return c*lit;
  }
  return c*V{.038f,.066f,.101f}*(.88f+.641f*a+.271f*ss(-.312f,.797f,n.y));
 }
 V sea(V c,V p,V dir,float d)const{
  float silver=bell((dir.x-.088f)*6.14f);
  float a=ss(-.329f,-.071f,dir.y);
  float low=.33f+.39f*a+.28f*silver;
  float chop=fb(.021f*p.x-.009f*s.sec,.041f*p.z+.19f*s.sec,3);
  float r=ss(-.21f,.42f,chop);
  V water=c*V{.059f,.089f,.136f}*(low*(.63f+.81f*r))+V{.00043f,.00111f,.00211f};
  float glimmer=ss(.021f,.721f,chop)*ss(-.351f,-.154f,dir.y);
  water+=V{.011f,.017f,.026f}*(glimmer*(.21f+.79f*silver));
  float fade=ss(1060,2310,d);
  // The far inlet between the ridges sits under the same bank of mist.
  // Otherwise a perfectly clear patch of water cuts a hole through it.
  if(fade>0){
   V remote=air(V{.00137f,.00317f,.00671f},p,d,dir);
   return mix(water,remote,fade);
  }
  return water;
 }
};
// Shore lamps have a broken reflection out on the black water. Bake a table
// in bearing, then modulate the reflected ray by local wave slope. Every lamp
// belongs to the island and disappears on the exact frame of the power cut.
struct Quay{
 static constexpr int W=2048;
 struct Entry{V radiance{};float z=0,sum=0;};
 array<Entry,W> shore{};
 vector<Glow> lamps;
 const Camera&cam;const Slate&s;
 Quay(const Camera&cam,const Slate&s):cam(cam),s(s){
  if(s.shot!=NORMAL||!s.power)return;
  Rnd r(1472);
  for(int j=0;j<69;j++){
   float x=-453+j*10.37f+r.r(-2.71f,3.1f);
   if(abs(x)<58||r.f()<.22f||x>156)continue;
   float z=coast(x)+r.r(7.28f,16.4f);
   float g=ground(x,z);
   float k=r.r(.136f,.428f)*(r.test(.18f)?1.41f:1.f);
   V pos={x,g+r.r(4.13f,6.71f),z};
   V c=r.test(.132f)?V{.441f,.764f,1.f}:mix(V{1,.31f,.069f},V{1,.638f,.273f},r.f());
   lamps.push_back({pos,c,.181f,k,1});
   float u=(pos.x-cam.e.x)/(pos.z-cam.e.z);
   float mid=.5f*W*(1+u);
   float span=.5f*W*r.r(.0026f,.0053f);
   for(int i=max(0,int(mid-4*span));i<min(W,int(mid+4*span));i++){
    float power=k*pulse((i-mid)/span);
    auto &o=shore[i];o.radiance+=c*power;
    o.z+=(pos.z-cam.e.z)*(cam.e.y+11.2f)/(cam.e.y+22.4f+pos.y)*power;
    o.sum+=power;
   }
  }
 }
 V reflected(V p,V dir)const{
  if(s.shot!=NORMAL||!s.power)return {};
  float dz=p.z-cam.e.z;
  float n=N(p.x*.327f+s.sec*.176f,p.z*.71f+s.sec*.722f);
  float m=N(p.x*.106f-s.sec*.042f,p.z*.329f+s.sec*.511f);
  float f=(p.x-cam.e.x)/dz+.00151f*n+.00173f*m;
  int i=int((1+f)*(.5f*W));if(i<0||i>=W)return {};
  auto &a=shore[i];if(a.sum<=.0001f)return {};
  float fall=bell((dz-a.z/a.sum+12*m)/38.2f);
  float crest=ss(.06f,.87f,m+.81f*n);
  return a.radiance*((.0067f+.187f*crest*crest)*fall*ss(-177.f,-51.f,p.z));
 }
};

// At a height of 150 m the camera can see right through the mouth of the fjord.
// This additional wall is several kilometres behind the nearer weathered crags.
// Its submerged foot closes the back of the sound from the oblique view too.
inline void headOfSound(Geometry &g){
 constexpr int W=597,H=29;
 constexpr float scale=1.f/(H-1);
 vector<V> grid(W*H);
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  float u=(i-298)*12.9f;float t=j*scale;
  float z=3320.f+2112.f*t+151.f*fb(u*.0021f+33,t*1.84f,4);
  float run=u+106*fb(u*.0013f,t*1.491f,4);
  float shoulder=ss(73,1274,abs(run+273.f));
  float channel=bell((run-67)/479.f);
  float top=383.f+191.f*shoulder+136.f*fb(run*.00211f,41.f,6);
  float shatter=abs(fb(run*.00779f-t*.813f,93.f+t*1.23f,6));
  float knuckle=abs(fb(run*.0398f+3.1f*t,t*2.81f,4));
  float rise=t*(1.49f-t*.483f);
  float side=fb(u*.0053f+.07f*t,z*.00143f,5);
  float y=-30.f+(max(221.f,top-88*shatter-61.f*knuckle-47*channel+63*side)+21.f*side)*rise;
  grid[i+W*j]={u,y,z};
 }
 vector<Vert> last(W);
 for(int j=0;j<H;j++){
  Vert left,prior;
  for(int i=0;i<W;i++){
   V p=grid[W*j+i];
   V dx=grid[W*j+min(i+1,W-1)]-grid[W*j+max(0,i-1)];
   V dz=grid[i+W*min(H-1,j+1)]-grid[i+W*max(0,j-1)];
   Vert a{p,unit(cross(dz,dx)),{}};
   if(i&&j)g.quad(prior,last[i],a,left,{CLIFF,0x42475a});
   prior=last[i];last[i]=a;left=a;
  }
 }
}
