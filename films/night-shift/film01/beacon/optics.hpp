#pragma once
#include "materials.hpp"

namespace Optic {
using Housing::overcast;
constexpr float eta=1.515f;
constexpr float floorY=280.f,belly=362.f,innerRadius=72.f,capHeight=48.5f;
inline float fresnel(float cosIncident,float f0=.0419f){
 float f=1.f-sat(cosIncident);
 return f0+(1.f-f0)*sq4(f)*f;
}
inline bool transmit(V d,V n,float ratio,V&out){
 float c=-dot(d,n);
 float k=1.f-ratio*ratio*(1.f-c*c);
 if(k<=0.f)return false;
 out=d*ratio+n*(ratio*c-sqrtf(k));
 return true;
}
struct Contact {
 float distance=1.e9f;
 V p,n;
};
// Air cavity beneath the Fresnel steps. A cylinder tangent to an asphere
// avoids branchy mesh traversal for the two internal interfaces.
template<bool back> inline Contact cavity(V p,V d){
 Contact c;
 V o=p-Y*belly;
 auto solve=[&](float a,bool cap){
  float A=d.x*d.x+d.z*d.z+a*d.y*d.y;
  float B=d.x*o.x+d.z*o.z+a*o.y*d.y;
  float C=o.x*o.x+o.z*o.z+a*o.y*o.y-sq(innerRadius);
  float det=B*B-A*C;
  if(det<=0.f||A<.000001f)return;
  float t=((back?sqrtf(det):-sqrtf(det))-B)/A;
  float y=o.y+t*d.y;
  if(t<.0001f||t>=c.distance||(cap?y<0.f:y>0.f))return;
  V q=p+t*d;
  c={t,q,unit({q.x,a*y,q.z})};
 };
 solve(0,false);solve(sq(innerRadius/capHeight),true);
 return c;
}
struct ExitTable {
 static constexpr int N=2336;
 array<V,N>normal;
 ExitTable(){
  auto&profile=Fixture::optic();
  int k=0;
  for(int j=0;j<N;j++){
   float h=276.f+j*(1.f/16.f);
   while(k+2<int(profile.size())&&h>=profile[k+1].y)k++;
   auto a=profile[k],b=profile[k+1];
   auto dir=[&](int i){
    auto p=profile[i],q=profile[i+1];return unit(V{q.y-p.y,p.r-q.r,0.f});
   };
   V slope=dir(k),f=slope,g=f;
   if(k>0&&a.smooth>0.f)f=unit(mix(f,unit(f+dir(k-1)),a.smooth));
   if(k+2<int(profile.size())&&b.smooth>0.f)g=unit(mix(g,unit(g+dir(k+1)),b.smooth));
   normal[j]=unit(mix(f,g,ramp(a.y,b.y,h)));
  }
 }
 inline V at(V p)const{
  V a=normal[std::clamp(int((p.y-276.f)*16.f),0,N-1)];
  return unit(V{p.x,0,p.z})*a.x+Y*a.y;
 }
};
inline const ExitTable exitSlope{};
inline V wetNormal(V p,V n,float u,float&bead,float&frost,float&fleck,float time){
 float h=p.y;
 float coarse=fractal(u*.065f+119.72f,h*.077f+3.05f,3);
 float fine=noise(u*.682f+91.07f,h*.576f);
 float salt=noise(u*1.704f,h*1.87f);
 float stain=noise(u*.191f+30.5f,h*.038f-17);
 float stress=.43f*fine+.12f*salt+.34f*coarse+.21f*stain;
 // Fine vertical mould marks and an interrupted tide line of salt.
 float striae=noise(u*1.91f,h*.021f-12.5f);
 float soft=.52f*noise(u*.47f+9.5f,h*.11f)+.48f*striae;
 float run=ss(.34f,.73f,-stain+.21f*soft);
 float thick=ss(375.f,411.f,h)*ss(-.44f,.61f,-.16f-p.x*.012f+coarse+.17f*fine);
 float rim=ss(300.f,280.f,h-8.f*coarse-4.f*salt);
 frost=sat(.91f*ss(.18f,.75f,.46f*coarse+.37f*fine+.26f*salt+.61f*thick+.37f*rim+.18f*stain-.09f));
 fleck=ss(.51f,.87f,.51f*salt+.39f*fine+.32f*soft+.21f*coarse+.1f*rim);
 V tangent=unit({-p.z,0.f,p.x});
 V vertical=unit(cross(tangent,n));
 float clear=spot((h-345.f)/13.f)*spot(u/32.f);
 V offset=(tangent*(.011f*soft+.013f*stress+.015f*run)+vertical*(.014f*coarse+.009f*fine+.006f*salt))
          *(1.f-.74f*clear);
 offset+=V{fine,soft,salt}*(.056f*frost+.022f*fleck);
 bead=0.f;
 auto drops=[&](float pitch,float seed,float coverage){
  float a=(u+seed)/pitch,b=(h+seed*.38f)/pitch;
  int x=int(floorf(a)),y=int(floorf(b));
  u32 id=cell(x,y)+u32(seed*1000.f);
  float q=random01(id);
  if(q>coverage)return;
  float dx=frac(a)-(.25f+.5f*random01(id+1)),dy=frac(b)-(.27f+.46f*random01(id+2));
  float size=.061f+.164f*sq(random01(id+3));
  float length=1.f+.54f*random01(id+4);
  dx=dx/size;dy=dy/(size*length);
  float t=dx*dx+dy*dy;
  if(t>1.15f)return;
  float cap=ss(1.12f,.8f,t);
  float strength=cap*(.57f+.37f*t)*(1.f-.55f*clear);
  bead=max(bead,cap);
  offset+=(tangent*dx+vertical*dy)*strength;
 };
 drops(8.21f,733.9f,.43f);
 drops(3.24f,129.3f,.27f);
 // Surface tension holds two beads in the smooth middle belt. A small
 // amount of meltwater runs down the clear paths between the salt streaks.
 auto rivulet=[&](float az,float start,float stop,float phase,float rad){
  float trail=ss(phase,phase+1.74f,time);
  float front=mix(start,stop,trail);
  float side=(u-az-.53f*sinf(h*.42f+phase)-.044f*(h-start))/rad;
  float height=(h-front)/(rad*(.95f+.38f*trail));
  float mark=ss(start+2.f,start-1.f,h)*ss(front-1.f,front+1.6f,h)*spot(side*1.45f);
  float dist=side*side+height*height;
  float water=ss(1.21f,.79f,dist);
  bead=max(bead,water);
  frost*=1.f-mark;
  offset+=(tangent*side+vertical*height)*(.84f*water)+tangent*(.12f*side*mark);
 };
 rivulet(-45.7f,358.6f,334.4f,.17f,1.76f);
 rivulet(60.3f,356.2f,341.9f,.61f,1.21f);
 return unit(n+offset);
}
inline V farSide(Contact back,V dir,float hot,float haze){
 if(back.distance>900.f)return rgb(12,17,25);
 V p=back.p,n=back.n;
 float theta=atan2f(p.x,p.z);
 float phase=theta*68.f;
 float crimp=sinf(phase)*(.107f+.147f*ss(20,59,abs(p.x)));
 float tooth=ss(.8f,1.f,cosf(phase));
 V r=unit(V{p.z,0,-p.x});
 V n2=unit(n+r*crimp);
 V inGlass;
 if(!transmit(dir,-n2,1.f/eta,inGlass))inGlass=dir;
 V q=p+inGlass*(10.6f/max(.44f,dot(n2,inGlass)));
 V outNormal=exitSlope.at(q);
 V backgroundRay;
 bool clear=transmit(inGlass,-outNormal,eta,backgroundRay);
 if(!clear)backgroundRay=reflect(inGlass,outNormal);
 float horizon=ss(-.074f,.117f,backgroundRay.y);
 V b=overcast(backgroundRay,.29f);
 float scatter=ss(.19f,.81f,haze);
 V col=mix(rgb(6,11,17),rgb(13,20,29),horizon);
 col+=b*((clear?.087f:.14f)*(.64f+.19f*cosf(phase)+tooth*.32f));
 col*=V{.71f,.87f,.93f}*(.69f+.17f*scatter+.19f*ss(284.f,349.f,p.y));
 float lineGap=ss(.65f,.97f,abs(sinf(phase)));
 col+=rgb(15,23,30)*((.41f+.54f*tooth)*lineGap*horizon);
 if(hot>0.f){
  float reflection=spot((p.y-346.1f)/12.f)*hill(p.x/39.f);
  float band=spot((p.y-347.f+6.f*sinf(phase))/3.11f);
  col+=rgb(84,36,10)*(hot*(reflection*(.17f+.91f*tooth)+.18f*band));
 }
 return col;
}
inline V dish(V p,V ray,float heat){
 float r=radial(p);
 float lap=ss(.37f,.82f,cosf(r*3.72f));
 float polish=noise(p.x*.35f,p.z*.45f);
 V n=unit({p.x*.0031f,1.1f+polish*.051f,p.z*.0031f});
 V env=overcast(reflect(ray,n),.2f);
 float seam=ss(2.41f,.21f,abs(r-51.9f));
 V c=rgb(13,18,23)+env*(.094f+.14f*lap+.043f*polish);
 c*=.74f+.18f*polish-.61f*seam;
 if(heat>0)c+=rgb(59,22,7)*(heat*hill(r/47.f)*(.48f+.62f*lap));
 return c;
}
inline V socket(V origin,V ray,float heat,V through){
 // The old porcelain holder has three separate flanges and a nickel neck.
 if(ray.y>=.25f&&origin.y>329)return through;
 float rr=ray.x*ray.x+ray.z*ray.z;
 float t=-(origin.x*ray.x+origin.z*ray.z)/max(.0001f,rr);
 if(t<0)return through;
 V near=origin+ray*t;
 float h=radial(near),nearY=near.y;
 if(h>31.f||nearY>331.f+36.f*abs(ray.y)||nearY<259.f)return through;
 float best=1.e9f;
 V colour=through;
 auto cylinder=[&](float rad,float lo,float hi,V albedo,bool metal){
  if(h>rad)return;
  float w=sqrtf(max(0.f,(rad*rad-h*h)/rr));
  float t0=t-w,t1=t+w;
  bool rim=false;
  if(ray.y<-.0001f){
   float tx=(hi-origin.y)/ray.y;
   if(tx>t0){rim=true;t0=tx;}
  }
  if(t0>=best||t0<0||t0>t1)return;
  V q=origin+ray*t0;
  if(q.y<lo-.01f||q.y>hi+.01f)return;
  best=t0;
  V n=rim?Y:unit(V{q.x,0,q.z});
  float v=sat(-dot(ray,n));
  float thread=metal?.61f+.39f*ss(-.63f,.69f,sinf(q.y*3.39f-.48f*q.x)):1.f;
  float k=.51f+.49f*ss(-.71f,.9f,dot(n,V{.8f,.44f,-.47f}));
  colour=(albedo*(k*thread)+overcast(reflect(ray,n),.53f)*((metal?.113f:.027f)+.081f*sq4(1-v)))
          *(.65f+.35f*ss(278.f,319.f,lo));
  if(heat>0)colour+=rgb(54,23,6)*(heat*ss(279.f,329.f,hi)*(.61f+.42f*k));
 };
 cylinder(29.18f,279,290.8f,rgb(29,31,36),true);
 cylinder(24.1f,289.1f,301.7f,rgb(38,43,47),false);
 cylinder(25.8f,294.7f,297.1f,rgb(48,51,54),false);
 cylinder(23.5f,301.3f,303.9f,rgb(33,38,43),false);
 cylinder(16.45f,302.1f,314.8f,rgb(25,29,33),true);
 cylinder(17.4f,312.1f,315.4f,rgb(24,28,32),true);
 cylinder(12.71f,315.3f,318.9f,rgb(19,23,26),true);
 return colour;
}
inline V lamp(V o,V d,const Camera&cam,V col){
 // Refraction through the far envelope is negligible here. Trace its two
 // specular surfaces separately from the leads and the pitched coil.
 V c{.2f,347.7f,.3f},axes{24.85f,40.51f,24.85f};
 V a=(o-c)/axes,b=d/axes;
 float A=dot(b,b),B=dot(a,b),C=dot(a,a)-1,det=B*B-A*C;
 if(det<=0.f||B>=0)return col;
 float t=(-B-sqrtf(det))/A;
 V g=o+t*d;
 if(g.y<310.f)return col;
 V n=unit((g-c)/axes/axes);
 V r=reflect(d,n);
 float f=fresnel(-dot(d,n));
 V glass=overcast(r,.079f)+Housing::iceBreak(r,.096f)*.53f;
 float pock=noise(g.x*.731f+g.z*.54f,g.y*.821f);
 V lineDir=unit({.9571f,0,.2897f}),across=unit(cross(lineDir,Y));
 float dz=dot(d,across);
 if(abs(dz)>.12f){
  float ctr=-dot(o,across)/dz;
  V loc=o+d*ctr;
  float u=dot(loc,lineDir),y=loc.y;
  float side=copysignf(1.f,u),x=abs(u);
  if(y>309.f&&y<351.f&&x<21.1f){
   float lead=6.81f+8.31f*ss(323,338,y)+.19f*side;
   float radius=.73f+.42f*ss(326.f,317.f,y)+.27f*ss(342.f,345.44f,y);
   float post=abs(x-lead);
   float rod=ss(radius+.17f,radius-.15f,post)*ss(348.2f,346.98f,y);
   float bottom=ss(3.2f,2.56f,abs(x-6.83f))*ss(325.66f,323.7f,y);
   float connector=ss(1.52f,.92f,abs(x-14.69f))*ss(2.67f,2.17f,abs(y-346.44f));
   float metal=max(max(rod,bottom),connector);
   float shine=spot((x-lead-.46f*side)/.29f);
   V wire=mix(rgb(10,13,15),rgb(67,88,102),shine)*(.71f+.24f*side+.081f*pock);
   wire+=rgb(102,41,11)*(cam.heat*ss(337.f,346.f,y));
   col=mix(col,wire,metal);
   float join=ss(2.31f,1.87f,abs(y-320.9f))*ss(9.1f,7.83f,x);
   col=mix(col,rgb(29,36,44),join*.83f);
  }
  if(x<28.f&&y>328&&y<365){
   float end=ss(15.52f,14.11f,x);
   float broken=ss(41.5f,44.f,cam.frame);
   float gap=ss(1.61f,1.03f,abs(u-3.18f))*broken;
   float drop=broken*spot((u-3.18f)/8.1f)*1.19f;
   float pitch=5.87f*u+.61f;
   float y0=344.41f+1.86f*sq(u/15.3f)+.11f*u/14.f-drop;
   float dy=y-y0;
   float winding=.65f*sinf(pitch);
   float core=ss(.51f,.16f,abs(dy-winding))*(.84f+.16f*cosf(pitch));
   float envelope=ss(.83f,.31f,abs(dy));
   float metal=end*sat(.61f*core+.58f*envelope)*(1.f-gap);
   col=mix(col,mix(rgb(9,12,15),rgb(51,59,65),ss(.18f,.96f,cosf(pitch))),metal);
   if(cam.heat>0.f){
    float hottest=cam.frame>=41.f?spot((u-5.31f)/10.73f):spot((u+2.97f)/19.7f);
    float live=cam.heat*(.32f+.79f*hottest)*(1-gap);
    float turn=ss(.5f,.97f,sinf(pitch+.89f));
    V burn=mix(rgb(352,111,18),rgb(530,268,83),sat(hottest*cam.heat));
    col+=burn*(metal*live*(.57f+.44f*turn));
    col+=rgb(184,68,11)*(spot(dy/1.56f)*end*live);
    col+=rgb(123,46,6)*(hill(dy/3.56f)*ss(22.f,11.f,x)*live);
   }
  }
  if(cam.heat>0){
   float aura=hill((y-345.f)/12.2f)*hill(u/17.7f);
   col+=rgb(69,24,4)*(aura*cam.heat);
   float spec=ss(.76f,1.f,powf(sat(dot(r,unit(c-g))),4.f));
   glass+=rgb(176,69,15)*(spec*cam.heat);
  }
 }
 float hot=cam.heat;
 float etch=ss(.73f,.91f,pock);
 V out=mix(col,glass,min(.88f,f*1.23f+.026f*etch));
 float rim=ss(.19f,.01f,abs(dot(d,n)));
 out+=rgb(25,34,39)*(rim*.76f);
 out+=rgb(69,29,6)*(hot*rim*spot((g.y-344.1f)/9.2f));
 return out;
}
// The bright end of the valley is behind the camera and to the seaward
// side of the fitting. The azimuth repeats on each annular prism. Dark
// rock interrupts its reflection and the snow below returns only a sliver.
inline V glacialRift(V r){
 float k=.321f*r.x+.951f*r.z+.089f*r.y;
 float rip=noise(14.6f*r.y+3.47f,6.11f*r.z+5.23f*r.x);
 float veil=noise(6.1f*r.x+1.51f*r.z,43.1f*r.y+2.41f*r.z);
 float cold=ss(-.08f,-.61f,r.x);
 float halo=hill((k+.068f*rip)/.206f);
 float tongue=spot((k+.05f*rip+.011f*veil)/.060f);
 float lip=spot((k+.037f*rip+.018f*veil-.128f)/.016f);
 float split=ss(-.081f,.073f,r.y-.018f-.09f*rip);
 float wall=ss(-.24f,.73f,.63f*veil+.71f*rip+.26f*split);
 float high=ss(.94f,.63f,r.y);
 float low=ss(-.95f,-.48f,r.y);
 float cut=.32f+.68f*split;
 float sky=cold*cut*low*high*(.69f+.31f*wall);
 float hole=ss(.968f,.998f,dot(r,unit({-.931f,.247f,-.226f})));
 float splitEdge=ss(.996f,.9995f,dot(r,unit({-.928f,.29f,-.234f})));
 float crown=ss(.953f,.999f,dot(r,unit({-.397f,.82f,.438f})));
 float brow=ss(.979f,.999f,dot(r,unit({-.746f,.633f,.214f})));
 float lower=ss(.951f,.999f,dot(r,unit({-.632f,-.648f,.369f})));
 float fracture=.86f+.27f*rip+.17f*veil;
 V white=rgb(264,336,382)*((.73f*hole+.91f*splitEdge+.52f*crown+.74f*brow+.21f*lower)*fracture);
 return white+rgb(115,160,190)*(sky*halo)+rgb(291,348,384)*(sky*(tongue+.43f*lip)*(.36f+.81f*wall));
}
inline V shade(V p,V normal,V dir,const Camera&cam){
 float u=atan2f(p.x,-p.z)*84.f;
 float bead,frost,fleck;
 V n=wetNormal(p,normal,u,bead,frost,fleck,cam.elapsed);
 if(dot(n,dir)>-.015f)n=normal;
 float face=sat(-dot(n,dir)),f=fresnel(face);
 V mirror=reflect(dir,n);
 V reflected=overcast(mirror,.036f+.18f*frost+.08f*fleck);
 reflected+=Housing::iceBreak(mirror,.08f*frost+.086f*fleck)*1.31f;
 reflected+=glacialRift(mirror);
 if(mirror.y<-.06f&&p.y<344.f){
  float t=(261.f-p.y)/mirror.y;
  V q=p+mirror*t;
  float rim=ss(118.f,114.f,radial(q))*ss(79.f,91.f,radial(q));
  reflected=mix(reflected,rgb(68,58,33),rim*.74f);
 }
 V rayInGlass{};
 if(!transmit(dir,n,1.f/eta,rayInGlass))rayInGlass=dir;
 Contact inside=cavity<false>(p,rayInGlass);
 V body=rgb(8,13,21);
 float thickness=inside.distance;
 float hot=cam.heat;
 if(thickness<85.f&&inside.p.y>floorY-.5f){
  V v=inside.n;
  float uv=atan2f(inside.p.x,-inside.p.z);
  float ribs=ss(17,66,abs(inside.p.x))*.101f+.009f;
  V tangent=unit({-inside.p.z,0,inside.p.x});
  v=unit(v+tangent*(ribs*sinf(uv*84.f))+
    Y*(.0042f*noise(u*.36f,inside.p.y*.29f)));
  V lumenRay;
  float incidence=abs(dot(rayInGlass,v));
  V bounce=reflect(rayInGlass,v);
  if(transmit(rayInGlass,v,eta,lumenRay)&&incidence>.001f){
   Contact back=cavity<true>(inside.p,lumenRay);
   float desk=(floorY-inside.p.y)/min(-.0001f,lumenRay.y);
   V thru;
   if(lumenRay.y<0.f&&desk<back.distance)thru=dish(inside.p+lumenRay*desk,lumenRay,hot);
   else thru=farSide(back,lumenRay,hot,frost);
   thru=socket(inside.p,lumenRay,hot,thru);
   thru=lamp(inside.p,lumenRay,cam,thru);
  float internal=fresnel(incidence);
   body=mix(thru,overcast(bounce,.17f)+Housing::iceBreak(bounce,.24f)*.57f,internal);
   if(hot>0){
    float zeta=spot((inside.p.y-345.f)/15.1f);
    float fluting=.32f+.68f*sq4(cosf(uv*42.f));
    body+=rgb(66,25,8)*(hot*zeta*hill(inside.p.x/55.f)*fluting);
   }
  }else{
   // Critical angle on the steep facets. The second reflection looks out
   // through the opposite edge of the same glass.
   V split=reflect(bounce,normal);
   body=overcast(bounce,.12f)*.28f+overcast(split,.21f)*.094f+Housing::iceBreak(bounce,.11f)*.12f;
   body+=rgb(10,15,24);
  }
  float path=sat((thickness-8.f)/48.f);
  body*=mix(V{.87f,.96f,.97f},V{.32f,.64f,.69f},path);
 }else{
  V edge=reflect(rayInGlass,unit(V{p.x,.31f*(p.y-343.f),p.z}));
  body=overcast(edge,.23f)*.16f+rgb(9,16,23);
 }
 float tint=ss(.22f,.02f,face);
 V col=mix(body,reflected,min(.965f,f+.017f*bead));
 col+=rgb(21,32,39)*(tint*.66f);
 float rim=sq4(1.f-face)*ss(-.47f,.87f,-normal.x+.38f*normal.y);
 float whistle=ss(.6f,.995f,dot(mirror,unit({-.938f,.299f,.174f})));
 col+=rgb(77,112,137)*(rim*(.24f+.41f*noise(u*.19f,p.y*.21f)+.15f*normal.y)+
                       .12f*whistle*whistle*(.6f+.45f*bead));
 float prism=ss(.23f,.76f,abs(normal.y));
 float band=ss(.66f,.99f,sq(cosf((p.y+.31f)*1.09f)));
 float grains=noise(p.x*1.45f+p.z*.91f,p.y*1.35f);
 float crust=sat(.72f*frost+.21f*fleck);
 V ice=mix(rgb(32,43,57),rgb(75,88,98),ss(-.44f,.71f,grains+.41f*n.y));
 col=mix(col,ice,crust);
 col+=rgb(88,103,119)*(bead*(.009f+.21f*ss(.16f,.45f,mirror.y)));
 col+=rgb(127,155,174)*(bead*ss(.29f,.97f,mirror.y)*(.44f+.4f*grains));
 col+=rgb(41,54,66)*(fleck*(.2f+.42f*max(0.f,n.y)));
 if(hot>0.f){
  float spread=hill((p.y-345.f)/29.f)*hill(p.x/56.f);
  float veil=spread*(.38f+.31f*frost+.26f*prism);
  float echo=spot((p.y-347.5f)/5.f)*spot((p.x-6.f)/39.f);
  float iris=ss(.49f,.98f,powf(max(0.f,1.f-.00017f*p.x*p.x),2.f));
  float arc=prism*(.16f+.84f*band)*iris*hill((p.y-345.f)/51.f);
  col+=rgb(61,23,6)*(hot*(veil+.49f*echo+.94f*arc));
  col+=rgb(74,28,4)*(hot*bead*spread);
 }
 return col;
}
}
