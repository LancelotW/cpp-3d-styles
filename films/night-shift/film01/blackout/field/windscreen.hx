#pragma once
// A glimpse past the panel of the medical twin. Distances and thicknesses
// below are projected into the near focal plane. The outside world banks
// independently. The little amber practicals still have power after the cut.
struct Windscreen{
 const Slate&s;
 float offx,offy;
 Windscreen(const Slate&s):s(s){
  float a=s.sec;
  offx=.0042f*sinf(a*1.237f)+.0011f*cosf(a*3.531f)+.00033f*sinf(17.13f*a);
  offy=.0027f*cosf(1.417f*a+.43f)+.00092f*sinf(4.72f*a)+.00031f*cosf(21.91f*a);
  if(s.shot==NORMAL){
   float k=ss(91,119,s.fr);offx+=.011f*k;offy-=.017f*k;
  }else{offy+=.008f+.0053f*ss(.21f,.92f,s.t);offx+=.018f;}
 }
 V render(V behind,float x,float y)const{
  float u=x-offx,v=y-offy;
  float sill=.469f-.151f*sq(u-.56f)+.005f*sinf(6.32f*u);
  float distance=sill-v;
  float upright=.928f+.172f*(v-.251f)+.039f*sq(v-.31f);
  float post=u-upright;
  float edge=abs(post);
  float corner=ss(.282f,.49f,v)*ss(.13f,.013f,min(edge,abs(sill-v)));
  float f=N(24*u+14.9f,19.1f*v);
  float atten=1-.024f*corner;
  V image=behind*atten;
  if(distance<.217f||edge<.079f){
   float salt=N(u*226.71f+v*58.19f,v*88.31f+96.3f);
   float wet=fb(u*47.11f+.621f*salt,v*66.731f,3);
   float arch=hypotf(u-.296f,v-.539f);
   float stroke=ss(.0032f,.0006f,abs(arch-.371f+.0004f*salt));
   float rime=ss(.091f,-.021f,min(distance,edge-.018f)+.029f*wet+.011f*salt);
   image+=V{.0013f,.0031f,.0047f}*((rime+.16f*stroke)*(.632f+.44f*salt+.13f*f));
   float ring=ss(.66f,.92f,.68f*salt+.39f*wet);
   image+=V{.0061f,.0087f,.0091f}*(rime*ring);
  }
  if(distance<.159f){
   // A muted reflection from the hooded instrument lamps in the windscreen.
   float a=hypotf((u-.219f)*.71f,(v-.457f)*1.11f);
   float b=hypotf((u-.077f)*.678f,(v-.446f)*1.46f);
   float ghost=(.71f*bell((a-.039f)*117.f)+.321f*bell((b-.034f)*110.f));
   image+=V{.0063f,.00205f,.00051f}*(ghost*ss(.211f,.031f,distance)*(.768f+.312f*f));
  }
  if(edge<.05f){
   float k=ss(.0267f,.0137f,edge);
   V steel=V{.000167f,.000281f,.000613f};
   float trim=bell((post+.0179f)*291.f)+.42f*bell((post-.017f)*309.f);
   float fleck=.69f+.31f*N(v*173.f,u*11.56f);
   steel+=V{.0044f,.0069f,.0091f}*(trim*fleck);
   steel+=V{.00211f,.000937f,.000311f}*(ss(-.003f,-.018f,post)*ss(.16f,.43f,v));
   float screw=bell((frac((v+.031f)*8.471f)-.51f)*21.f)*bell((post+.012f)*276.f);
   steel+=V{.0036f,.0042f,.0041f}*screw;
   image=mix(image,steel,k);
  }
  if(distance<.026f){
   float k=ss(.0077f,-.0061f,distance);
   float rim=bell((distance+.0021f)/.0031f);
   V base=V{.000193f,.000319f,.000517f};
   base+=V{.00289f,.00414f,.00682f}*(rim*(.74f+.26f*f));
   float knurl=N(u*235.4f,f*2.01f+77.8f);
   float strip=ss(-.019f,-.0061f,distance)*ss(-.0016f,-.0061f,distance);
   base+=V{.00077f,.00087f,.00107f}*(strip*(.71f+.27f*knurl));
   float gloss=bell((distance+.011f)/.0029f)*(.397f+.603f*ss(-.4f,.64f,f));
   base+=V{.0021f,.00116f,.00043f}*gloss;
   if(u<.44f&&distance<-.016f){
    float z=(u+.046f)*6.173f;float id=floorf(z);
    float dx=frac(z)-.5f;
    float dy=(-distance-.078f)*7.56f;
    float r=hypotf(dx,dy);
    float lip=bell((r-.428f)*35.f);float light=bell((r-.363f)*30.f);
    float ticks=ss(.51f,.93f,cosf(atan2f(dy,dx)*43.f+1.75f*id));
    float warmth=(.71f+.39f*N(17.121f*id,31))*ss(.44f,.381f,u)*ss(-.016f,-.022f,distance);
    base+=V{.0021f,.0031f,.0047f}*(lip*warmth);
    base+=V{.071f,.023f,.0041f}*(light*(.413f+.587f*ticks)*warmth);
    base+=V{.006f,.0016f,.0002f}*(bell((r-.358f)*7.43f)*warmth);
   }
   image=mix(image,base,k);
  }
  return image;
 }
};
