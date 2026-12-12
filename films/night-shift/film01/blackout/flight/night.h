#pragma once
#include "shade.h"
// Clear, cold air above a thin bank of broken cloud. The aircraft lights
// scatter through the bank independently of the optical bloom in the lens.
struct NightAir {
 const Action &a;const Camera &cam;
 V openWater(V dir,V p,float dist)const{
  // A pixel near the horizon spans dozens of wavelets. Fade each octave
  // against the projected sea footprint to keep the short chop from strobing.
  float dip=max(.0021f,-dir.y);
  float footprint=dist/(cam.F*max(.063f,dip));
  float u=p.x*.941f-p.z*.339f,v=p.z*.941f+p.x*.339f;
  float wind=a.s*.74f;
  float fetch=fb(u*.0043f+34,v*.0057f-19,839)-.5f;
  float swell=fb(u*.0191f+fetch*.47f,v*.0392f-wind*.078f,52)-.5f;
  float curl=ss(23.f,2.1f,footprint);
  float line=noise(u*.0411f-v*.0091f+2.4f*fetch,v*.127f+1.56f*swell-wind*.114f,129)-.5f;
  float slope=.54f*fetch+.82f*swell+line*curl*.56f;
  if(footprint<9.4f){
    float chop=noise(u*.139f-v*.032f+swell*.69f,v*.274f+line*.94f-wind*.311f,39)-.5f;
    slope+=chop*.48f*ss(9.4f,.87f,footprint);
  }
  if(footprint<2.91f){
    float tooth=noise(u*.379f+v*.071f+2.09f*line,v*.819f-wind*.56f,8)-.5f;
    slope+=tooth*.37f*ss(2.91f,.51f,footprint);
  }
  V dusk=un(V(-.513f,0,-.857f));
  float west=ss(.184f,.993f,dot(dir,dusk));
  float glitter=ss(.085f,.742f,slope);
  float broad=ss(.527f,.033f,dip);
  float glint=ss(.424f,.931f,west)*ss(.48f,.083f,dip+.092f*slope);
  float sheen=std::clamp(.517f+.76f*slope,.081f,.991f);
  V cold=mix(rgb(4,10,19),rgb(22,38,55),(.226f+.67f*broad)*sheen);
  V color=cold*(.681f+.376f*sheen);
  color+=rgb(50,67,80)*(glitter*glitter*(.29f+.49f*broad));
  color+=rgb(82,62,53)*(glint*(.153f+.79f*glitter+.137f*sheen));
  if(dist<1380.f&&p.x< -87.f){
    float shoal=p.x-coastEdge(p.z);
    float froth=ss(22,1.76f,abs(shoal-7.21f-17.4f*swell));
    color+=rgb(39,52,61)*(froth*(.24f+.66f*glitter+.21f*line));
    if(a.take==HORIZON&&shoal>0&&shoal<113.f){
     float lamp=ss(.607f,.856f,noise(p.z*.138f,8.129f,311));
     color+=V(.183f,.066f,.014f)*(lamp*glitter*glitter*ss(113,4,shoal));
    }
  }
  float horizon=ss(1511.f,6171.f,dist);
  color=mix(color,mix(rgb(22,35,53),rgb(67,54,55),west),horizon*.68f);
  if(a.take==ABORT&&dip>.047f){
    // Worn ribbons of sea smoke, far below both the camera and the aeroplane.
    // They tear into streamers as the lens pans over the channel.
    V q=cam.p+dir*((cam.p.y-68.f)/dip);
    float x=.0049f*q.x-.0011f*q.z+.023f*a.s;
    float z=.0072f*q.z+.0028f*q.x;
    float b=fb(x+102.f,z,534);
    float c=fb(2.91f*x+.773f*b,4.37f*z+.54f*b,73);
    float roll=ss(.471f,.749f,.711f*b+.289f*c);
    float wisp=ss(.067f,.181f,dip)*ss(.71f,.45f,dip)*roll;
    V veil=mix(rgb(15,25,39),rgb(49,66,85),sat(b*.57f+c*.56f));
    color=mix(color,veil,wisp*.814f);
  }
  return color;
 }
 V sky(V dir)const{
  V c=skyColor(dir,a.s);
  float y=max(0.f,dir.y);
  float west=ss(-.151f,.974f,dot(dir,un(V(-.637f,0,-.767f))));
  float h=fb(dir.x*3.14f+dir.z*5.41f+a.s*.01f,y*27.f,741);
  float silver=ss(.091f,.861f,h);
  float opening=ss(.127f,.017f,y+.046f*(h-.46f));
  V veil=c*V(.043f,.073f,.123f)*(.651f+.47f*silver);
  V gap=V(.047f,.015f,.004f)*sq(west)*opening;
  return veil+gap+rgb(4,8,15);
 }
 V ridge(V col,V p,float z,V dir,Kind k)const{
  float high=ss(79,641,p.y);
  float distance=ss(440,3790,z);
  float w=ss(-.437f,.793f,dot(dir,un(V(-.582f,0,-.813f))));
  float vapour=fb((p.z*.0031f+p.x*.0021f)-a.s*.017f,p.y*.017f+.00141f*p.x,23);
  float roll=ss(.246f,.814f,vapour);
  V tint=V(.021f,.039f,.067f)*(.69f+.36f*high+.664f*roll);
  V c=(z>54?hazy(col,z,p,dir,a.s):col)*tint;
  float valley=ss(60,1720,z)*(1-high);
  c+=V(.0021f,.0043f,.00647f)*(valley*(.064f+roll));
  c+=V(.0051f,.00161f,.00042f)*(w*distance*high);
  return c;
 }
 // Integrate the near part of a soft beam along each camera ray. The closest
 // approach supplies the local density, beam radius, scattering angle and
 // travelled distance. The intact aircraft and terrain cast a depth stop.
 void scatter(Frame&out)const{
  if(a.take!=HORIZON&&a.take!=ABORT&&a.take!=CIRCLE)return;
  float inCloud=a.take==CIRCLE?1-ss(.56f,.743f,a.t):1.f;
  if(inCloud<.001f)return;
  for(float d:{-1.f,1.f}){
   V lamp=a.ship.at({d*4.296f,3.28f,1.557f});
   V aim=un(a.ship.rot({-.012f*d,-.043f,1}));
   V rel=cam.p-lamp;
   float offset=dot(rel,aim);
   if(offset< -16.f&&a.take!=ABORT)continue;
   float facing=sat(dot(un(rel),aim));
   float fog=(a.take==ABORT?.671f:.248f)*a.beam*inCloud;
   V p=cam.project(lamp);
   if(p.z<1.f)continue;
   int w=cam.w,h=cam.h;
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    V ray=un(cam.ray(x+.5f,y+.5f));
    float k=dot(ray,aim);
    float denom=max(.00031f,1-k*k);
    float rayHit=(k*offset-dot(rel,ray))/denom;
    rayHit=max(.133f,rayHit);
    float z=max(0.f,offset+k*rayHit);
    if(z>81.f)continue;
    V radius=rel+ray*rayHit-aim*z;
    float rad=.217f+.074f*z;
    float rr=len2(radius)/sq(rad);
    if(rr>13.84f)continue;
    float stop=out.z(x,y);
    float match=dot(cam.f,ray)*rayHit;
    if(stop>0&&stop<match-.14f)continue;
    float reach=ss(77,24,z);
    float trans=1.f/(1+.096f*z+.0027f*z*z);
    float soft=1/(1+rr);
    float shaft=(soft*soft+.061f*soft)*reach*trans;
    float phase=.11f+.29f*sq(facing)+.79f*q8(facing);
    V pos=cam.p+ray*rayHit;
    float density=.371f+.864f*fb(pos.z*.112f-pos.x*.039f+a.s*.033f,pos.y*.293f,311);
    out.color(x,y)+=V(.871f,.567f,.279f)*(fog*phase*shaft*density);
   }
  }
 }
};
