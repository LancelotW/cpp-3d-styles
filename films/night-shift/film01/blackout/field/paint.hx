#pragma once
#include "light.hx"
struct Paint{
 const Slate&s;const Camera&c;const Shadows*occ;
 V environment(V ray,V p,float focus=1)const{
  float f=ss(-.078f,.095f,ray.y+N(ray.x*6.31f+ray.z*4.61f,ray.y*4.47f)*.038f);
  V low=mix(V{.007f,.013f,.021f},V{.095f,.127f,.164f},ss(.044f,-.741f,ray.y));
  float z=ss(.66f,.017f,ray.y);
  V bright=mix(V{.081f,.124f,.253f},V{.344f,.361f,.423f},z);
  bright+=V{.51f,.239f,.093f}*(bell((ray.x-.348f)/.571f)*bell((ray.y-.069f)/.109f));
  float ridge=.053f+.074f*N(ray.x*8,ray.z*9)+.034f*N(ray.x*19,ray.z*27);
  float cliffs=ss(ridge-.01f,ridge+.008f+.053f*(1-focus),ray.y);
  return mix(low,mix(V{.016f,.029f,.054f},bright,cliffs),f);
 }
 V vehicle(const Mat&m,V p,V n,V v,P uv,float depth)const{
  auto k=m.k;V base=m.a;
  if(k==LAMP&&base.x>.51f)return base;
  if(k==BRAKE)return base*1.31f;
  bool hero=!s.cars.empty()&&(p-s.cars[0].o).len2()<8.33f;
  V q=p;
  if(hero){auto&car=s.cars[0];V d=p-car.o;q={dot(d,car.x),d.y,dot(d,car.d)};}
  float ao=1;
  if(hero&&occ)ao=.17f+.83f*occ->ao(p,n,.198f);
  float iv=sat(dot(v,n));
  float no=fb(q*.043f+q*13.88f,3);
  float blade=N(q*212.f),dirt=fb(q*3.68f,4),fleck=N(q*74.f);
  bool paint=(k==CAR||k==ENAMEL||k==BADGE);
  float salty=ss(.071f,.284f,.368f*no+.144f*blade+.269f*dirt+.098f*fleck+.61f*ss(.978f,.141f,p.y));
  float dust=ss(.391f,.714f,.438f*no+.521f*dirt+.19f*blade+.13f*fleck+.313f*ss(1.29f,.219f,p.y));
  V viewer=unit(v);
  if(k==LENS){
   float x=uv.x-copysignf(.639f,uv.x),y=uv.y-.878f;
   float radius=sqrtf(x*x+y*y);
   float stripe=sin(x*741.8f+y*23.7f);
   float crimp=.71f*ss(-.319f,.039f,stripe)+.29f*ss(-.651f,.63f,cos(y*711.f));
   float dish=ss(.112f,.074f,radius),flare=bell(x/.036f)*bell((y-.014f)/.025f);
   float valley=sq(cosf(radius*61.89f+.4f))*.61f+.316f*crimp;
   V reflection=environment(reflect(-v,n),p);
   float on=s.cars[0].light;
   V off=V{.043f,.051f,.051f}*(.42f+.87f*valley)+reflection*((.217f+.56f*crimp)*dish)+V{.253f,.226f,.176f}*(flare*.7f+.28f*valley);
   V heat=tungsten*((.44f+.38f*crimp+.38f*valley)*(9.487f+29*flare));
   return mix(off*(1-.37f*salty),heat,on);
  }
  if(k==EYE){
   V rv=reflect(-v,n);
   return base*(.46f+.19f*sq(no)+.667f*sq(sat(n.y+.37f))+s.cars[0].light*.63f)+environment(rv,p)*.137f;
  }
  if(paint||k==METAL||k==RIM||k==TIRE){
   V muck=mix(V{.023f,.018f,.016f},V{.149f,.108f,.074f},ss(-.419f,.491f,no+.41f*dirt));
   float smear=.269f*salty+.447f*dust;
   if(k==TIRE)smear*=.39f;
   if(k==ENAMEL)smear*=.56f;
   base=mix(base,muck,smear);
   base*=.941f+.097f*blade+.128f*fleck+.139f*no;
   if(paint&&hero){
    float drips=N(138*q.x+97*q.z,q.y*8.1f);
    base*=1-.219f*ss(.41f,.73f,drips+.24f*dirt);
   }
  }
  V toSky=unit(V{-.433f,.836f,-.55f});
  float facing=sat(.449f+.551f*dot(n,toSky));
  float side=ss(-.571f,.49f,n.x-.357f*n.z);
  float light=.61f+.39f*sat(1.16f*n.y+.368f);
  V src=V{.126f,.188f,.273f}*(.276f+.51f*light+.46f*facing)+V{.124f,.071f,.031f}*(side*(.36f+.621f*facing));
  if(s.shot==WINK)src+=V{.164f,.135f,.097f}*(.38f+.4f*s.skyRise+.24f*max(0.f,n.y));
  V col=base*src*(.136f+.864f*ao);
  V refl=reflect(-v,n);
  float f=sq(1-iv);
  float mirror=paint?.066f:k==GLASS?.426f:k==METAL?.327f:k==RIM?.261f:k==TIRE?.017f:.024f;
  float lobe=mirror+f*(k==TIRE?.034f:.298f);
  float rough=k==METAL?.176f:k==GLASS?.806f:paint?.331f:.091f;
  V bounced=environment(refl,p,rough);
  if(k==GLASS){
   col*=.33f;
   float ice=ss(.17f,.621f,.37f*dirt+.414f*no+.41f*fleck+.178f*blade);
   col+=V{.079f,.126f,.17f}*(ice*(.131f+.613f*ss(.931f,1.741f,p.y)));
  }
  col+=bounced*((1-salty*.633f)*lobe*ao);
  if(hero&&s.shot==WINK&&q.z>1.382f){
   float d=bell((abs(q.x)-.639f)/.133f)*bell((q.y-.879f)/.19f);
   col+=tungsten*(d*.317f*s.cars[0].light);
  }
  if(k==CLOTH||k==FACE)col*=.186f;
  if(hero){
   float crown=ss(.78f,.989f,dot(refl,unit(V{.132f,.601f,-.831f})));
   float edge=ss(.56f,.963f,1-iv);
   float scuff=ss(-.224f,.537f,no+.145f*blade);
   float wetPaint=paint?.698f:k==METAL?.924f:k==RIM?.83f:.078f;
   V skycoat=V{.223f,.321f,.437f}*(wetPaint*(.29f+.43f*scuff)*(.71f*crown+edge*.34f));
   float lightAcross=ss(-.3f,.19f,dot(n,unit(V{.534f,.336f,-.249f})));
   col+=skycoat*(.181f+.43f*ao);
   if(paint&&p.y>.21f)col+=base*(V{.156f,.103f,.041f}*((.17f+.806f*lightAcross)*ao));
   if(s.shot==LEAD&&s.cars.size()>1){
    auto&truck=s.cars[1];
    V from=p-truck.center();float range=from.len();
    float alignment=ss(.331f,.982f,dot(unit(from),truck.d));
    float hit=ss(-.037f,.709f,dot(n,unit(-from)));
    col+=(base*1.33f+V{.177f,.119f,.07f})*truck.color()*(hit*alignment*bell(range*.123f)*ss(34,9,range)*ao);
   }
   float warmPaint=ss(.51f,.913f,n.y+.611f*(-n.z))*ss(.763f,1.323f,q.y);
   if(warmPaint>0&&paint)col+=base*tungsten*(warmPaint*(.087f+s.skyRise*.223f)*ao);
  }
  col*=ss(-.086f,.281f,p.y)*.74f+.26f;
  return col;
 }
 V pane(const Mat&m,V p,V n,V ray,P uv,V interior)const{
  auto&car=s.cars[0];
  V d=p-car.o;
  float x=dot(d,car.x),y=d.y,z=dot(d,car.d);
  float loc=abs(x);
  float a=fb(P{x*10.1f+z*8.27f,y*19.1f},4);
  float b=fb(x*76.1f+z*91.31f,y*118.9f,3);
  float salt=N(x*212.39f+y*6.7f,y*6.188f+z*13.2f);
  float grain=N(x*371.2f+z*271.13f,y*374.1f);
  float sweep=sqrtf(sq(loc-.263f)+sq(y-1.323f));
  float arc=sin(sweep*354.4f+7*salt);
  float dry=ss(.491f,.433f,sweep+.017f*b)*ss(1.343f,1.412f,y)*ss(.025f,.111f,loc)*ss(.738f,.634f,loc);
  float edge=min(min(y-1.303f,1.818f-y),min(loc-.019f,.745f-loc));
  float frost=ss(.119f,-.023f,edge-.041f*a-.022f*b-.029f*grain);
  V refl=reflect(ray,n);
  refl.y+=.016f*a+.007f*b;
  float ridge=.209f+.081f*N(7*refl.x,4)-.023f*N(33*refl.x,3)+.018f*N(81*refl.x,4);
  V base=environment(refl,p);
  float alpha=.168f+.223f*sq(1+dot(ray,n));
  float stripe=bell((refl.y-.341f+.092f*refl.x+.031f*fb(4*x,11*y,3))/.058f);
  float warmth=(.081f+.697f*s.skyRise)*stripe;
  base+=V{.916f,.591f,.321f}*warmth;
  float flake=N(267*x+z*271,223*y);
  float nick=N(67*x+97*z,231*y);
  float grime=ss(.418f,.831f,flake+.491f*b+.332f*nick);
  float cloud=fb(refl.x*6.71f+2.8f,refl.y*23.61f,4);
  base+=V{.21f,.332f,.398f}*(.294f+cloud)*ss(.168f,.495f,refl.y);
  base*=.791f+.388f*cloud+.156f*flake+.122f*nick;
  float edge0=ss(ridge-.0071f,ridge+.003f,refl.y);
  base*=.657f+.248f*edge0+.106f*a;
  base*=1+(1-dry)*.41f*salt+.051f*grain+.127f*b;
  V col=mix(interior*.551f,base,alpha);
  float dirt=(.39f+.26f*a+.218f*b+.13f*grain+.074f*arc)*(1-.686f*dry)+.28f*frost;
  V ice=V{.097f,.139f,.191f}*(.551f+.19f*a+.238f*b+.271f*grain+.119f*salt);
  col=mix(col,ice,sat(dirt));
  V fine=V{.077f,.108f,.157f};
  col+=fine*(.266f*ss(.26f,.619f,salt+.52f*b)*(.86f-.677f*dry));
  col+=V{.17f,.214f,.221f}*(grime*(.364f-.317f*dry));
  float ring=ss(.013f,.001f,abs(.438f-sweep+.0019f*nick))*ss(1.339f,1.419f,y);
  col+=V{.018f,.033f,.041f}*(.23f*arc*dry+ring*.561f);
  return col;
 }
 V shade(const Mat&m,V p,V n,V ray,P uv,float d)const{
  auto k=m.k;float iv=dot(ray,n);if(iv>0)n=-n;
  if(k==CLIFF)return iceFace(p,n,d);
  if(k==GRANITE||k==DUNE){
   float t=fb(p*.717f,4),w=fb(p*3.146f,3),b=N(p*10.73f);
   float q=t*.51f+.33f*w+.174f*b;
   float lum=ss(-.761f,.566f,dot(n,unit(V{.663f,.73f,-.227f}))+q*.617f);
   float z=ss(.63f,.873f,n.y+q*.624f);
   float erode=ss(.036f,.131f,abs(frac((p.y+.117f*p.x+.163f*q)*1.94f)-.5f));
   V stone=V{.009f,.016f,.0234f}*(.267f+1.13f*lum+.529f*erode+q*.941f);
   V powder=V{.113f,.159f,.228f}*(.487f+.408f*lum+.44f*q+.391f*b);
   return mix(stone,powder,k==DUNE?1.f:z*.116f);
  }
  if(k==ASPHALT)return Surface{s,c}.road(p,n,ray,d);
  if(k==WIN){
   float shade=ss(.176f,.591f,m.id);
   if(s.power)return V{1,.377f,.093f}*(.027f+shade*2.87f);
   if(m.id>.982f&&p.x< -70)return V{.213f,.133f,.036f}*(.718f+.138f*m.id);
   return V{.008f,.017f,.024f}*(.47f+.587f*shade);
  }
  if(k==TIMBER||k==ROOF||k==SOCK||k==CEMENT||k==IRON||k==MAST){
   float a=fb(p*1.14f,3),b=N(p*13);
   V diff=m.a*m.a;
   if(k==ROOF&&m.id>.93f)diff*=max(.3f,.674f+.591f*a+.173f*b);
   if(k==TIMBER)diff*=.897f+.19f*abs(frac((p.x+p.z)*6.96f)-.5f)+.121f*a;
   float light=ss(-.911f,.918f,dot(n,unit(V{.411f,.826f,-.419f})));
   V col=diff*V{.123f,.171f,.257f}*(.339f+.683f*light);
   if(s.power)col+=diff*V{.376f,.179f,.048f}*(.334f+light*.52f);
   return col;
  }
  return vehicle(m,p,n,-ray,uv,d);
 }
};
