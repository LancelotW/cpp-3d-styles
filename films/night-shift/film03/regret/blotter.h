// A square of unprinted absorbent paper folded over the first three fingers.
// Its recto and verso are two different surfaces. We roll the whole wrist
// to read the mark on the side that has been in contact with the lake.
namespace cleaning {

Surface hand(0,0,SKIN,1);
void model(){
 if(!hand.index.empty())return;
 Vol skin({-44,-61,-7},{168,59,71},.61f);
 skin.extended=true;
 auto digit=[&](int n,float r,V a,V b,V c,V d,V e){
  skin.link(a,b,.92f*r,.95f*r,.86f,n,0);
  skin.link(b,c,.96f*r,r,1.21f,n,1);
  skin.link(c,d,.963f*r,1.11f*r,1.76f,n,2);
  skin.link(d,e,1.098f*r,1.22f*r,4.51f,n,3);
 };
 // Three fingers carry the fold. The little finger, the shortest ray,
 // braces the bare lower leaf. Leave a web between the thumb and index.
 digit(0,9.38f,{4.73f,22.74f,23.16f},{20.37f,32.8f,26.72f},{36.74f,35.72f,26.4f},{55.64f,29.64f,23.78f},{77.1f,15.21f,23.9f});
 digit(1,8.08f,{-12.64f,10.83f,9.27f},{3.7f,10.91f,11.31f},{22.73f,11.08f,19.31f},{53.31f,10.68f,28.29f},{85.21f,10.2f,25.13f});
 digit(2,8.32f,{-18.08f,-8.88f,9.41f},{-1.46f,-8.57f,11.15f},{21.81f,-7.16f,19.98f},{51.94f,-7.44f,29.04f},{87.23f,-5.22f,25.52f});
 digit(3,7.71f,{-5.15f,-27.6f,9.57f},{9.17f,-26.08f,12.7f},{30.48f,-25.08f,19.98f},{56.28f,-24.34f,26.74f},{91.61f,-18.03f,25.53f});
 digit(4,6.53f,{19.05f,-44.28f,8.83f},{31.42f,-43.67f,12.88f},{44.14f,-40.16f,20.96f},{64.71f,-35.47f,22.29f},{91.61f,-27.48f,26.02f});
 skin.pad({78.3f,-7.8f,25.94f},{35.16f,32.56f,14.82f},.028f,.24f,5.14f);
 skin.pad({68.82f,18.74f,22.13f},{27.94f,14.8f,15.06f},.12f,-.22f,4.68f);
 skin.pad({100.4f,-.43f,28.56f},{36.1f,25.56f,16.41f},.061f,.264f,4.46f);
 skin.pad({124.51f,6.23f,31.82f},{26.6f,24.22f,16.44f},.146f,.29f,4.78f);
 skin.form(hand);
}
// The filter is charged only by the difference between impressions B and C.
// Setting a bird down on the cloth would pick up the blank white reserves.
// Wet ink instead leaves interrupted lines under the loaded finger pads.
struct Stock{V q,clean,dirty;float wrinkle;};
vector<Stock> leaf[2];
constexpr int nx=154,ny=185;
V transfer(const World&w,float x,float y){
 V s=V(x,y).rot(.032f)+V(53.7f,-5.2f);
 auto pigment=[&](V at){
  V a=w.still[1].at(at.x,at.y),b=w.still[2].at(at.x,at.y);
  V d=a-b;
  float black=sat(d.x*.94f+d.y*1.48f+d.z*.74f);
  float blue=sat((d.y-d.z)*1.9f+.61f*(b-a).len());
  float red=ss(-56.f,-66.f,at.y)*sat((b.x-b.y)*9.f-.3f)*sat((b-a).len()*3.7f);
  red*=.11f+.89f*gauss((at.x-37.63f)/5.9f);
  return V(black,blue,red);
 };
 float tooth=fb(.51f*x,.93f*y)+.21f*noise(x*2.31f,y*2.14f);
 float slur=fb(.17f*y,.21f*x)+.33f*tooth;
 float loaded=.89f+.49f*fb(.121f*x,.096f*y)+.41f*tooth;
 V wet=pigment(s+V(slur,.47f*slur))*.68f;
 wet+=pigment(s+V(1.37f+slur,.87f))*.21f;
 wet+=pigment(s+V(-1.83f,-1.61f+slur))*.17f;
 wet+=pigment(s+V(-4.41f,-3.73f+slur))*.14f;
 float little=ss(.19f,.54f,noise(.089f*x+.19f*y,.55f*x-.39f*y)+.41f*tooth);
 float mark=sat((wet.x*1.23f+wet.y*.49f)*loaded+.068f*little);
 float farEdge=ss(74.3f,47.8f,abs(y));
 float weight=(.63f+.29f*farEdge);
 V d=mix(V(1),V(.062f,.087f,.126f),sat(mark*weight));
 d=mix(d,V(.641f,.248f,.109f),sat(.81f*wet.z*loaded));
 return d;
}
void prepare(const World&w){
 if(!leaf[0].empty())return;
 for(int top:{0,1}){
  auto &s=leaf[top];s.reserve((nx+1)*(ny+1));
  for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
   float u=float(i)/nx,v=float(j)/ny;
   float y=-72.35f+141.7f*v;
   float start=-52.6f+.038f*y+.79f*sinf(y*.047f);
   float finish=top?9.77f+.072f*y:53.15f-.039f*y;
   float x=mix(start,finish,u);
   float selvage=ss(.85f,1.f,u);
   x+=selvage*(2.53f*fb(y*.22f,top*4.83f)+.91f*noise(y*1.5f,top+7)+.48f*noise(y*.84f,top+1));
   y+=(top?-.046f:.029f)*(x-start)+ss(.71f,1.f,abs(2*v-1))*(2.67f*fb(x*.21f,top*7.41f)+.93f*noise(x*1.19f,top*2.94f)+.47f*noise(x*1.81f,y*1.82f));
   float edge=ss(.852f,.999f,abs(2*v-1))+.44f*selvage;
   float wrinkle=.68f*fb(.113f*x,.108f*y)+.53f*fb(.28f*x+.34f*y,.043f*y)+.17f*noise(.61f*x,.41f*y);
   wrinkle+=.25f*gauss((x+.27f*y-5.34f)/1.31f)-.21f*gauss((x+.27f*y-7.72f)/1.41f);
   float fiber=.62f*noise(.91f*x,1.73f*y)+.44f*noise(1.84f*x,.42f*y)+.71f*fb(.31f*x,.59f*y);
   V tint=mix(hex(0xfff1d4),hex(0xf2d9aa),.19f+.08f*edge+.29f*wrinkle);
   tint*=.961f+.177f*fiber+.23f*wrinkle+.037f*edge;
   V mark=transfer(w,x,y);
   V stained=tint*mix(V(1),mark,top?.072f:1.f);
   s.push_back({{x,y,0},tint,stained,wrinkle});
  }
 }
}
// Fold, dab, peel and check. A hand leads a flexible fold by a few frames.
// Fingers retain the loose edge while the stuck corner trails the wrist.
struct Wipe{
 float f,in,rest,push,swipe,pull,lift,check,flick,let;
 V origin,swing,angles;
 Wipe(float frame):f(frame){
  in=1-ss(237.4f,262.86f,f);
  rest=ss(264.6f,271.3f,f)*(1-ss(302.38f,308.f,f));
  float rub=ss(276.1f,283.83f,f),again=ss(289.76f,296.7f,f);
  // The second stroke sticks under her fingers, then slips a little too far.
  again+=.085f*gauss((f-296.96f)/1.25f)-.068f*gauss((f-292.48f)/1.21f);
  push=rest*(.47f+.38f*gauss((f-271.33f)/2.33f)+.40f*gauss((f-280.23f)/3.6f)+.63f*gauss((f-293.47f)/3.18f));
  swipe=gauss((f-279.6f)/2.84f)-1.22f*gauss((f-293.04f)/2.69f);
  pull=ss(303.84f,319.73f,f);lift=ss(310.5f,320.6f,f);
  check=ss(319.25f,337.55f,f);flick=ss(339.81f,349.6f,f);let=ss(345.03f,351.2f,f);
  float fall=ss(345.8f,356.25f,f);
  float rise=1-ss(249.87f,267.06f,f);
  float hold=ss(257.f,266.88f,f);
  float roll=18.1f*rise+111.67f*pull+4.44f*gauss((f-319.34f)/3.97f)-8.47f*check;
  roll-=51.56f*flick+54.42f*fall;
  float pitch=-5.11f*rise-6.64f*lift-7.33f*check+11.26f*flick+8.61f*fall;
  float angle=1.83f-19.67f*in-4.03f*rub+6.41f*again+7.34f*pull-6.84f*check;
  angle+=15.4f*flick+29.83f*fall;
  angles=V(roll,pitch,angle)*deg;
  float x=54.37f+256.7f*in+5.4f*(1-hold)-14.73f*rub+20.74f*again;
  float y=-5.01f+85.4f*in-11.1f*sinf(pi*in)+3.33f*(1-hold)-15.11f*rub+16.52f*again;
  float z=deck+.19f+rise*66.74f+14.f*in+1.61f*gauss((f-262.3f)/2.8f);
  z+=68.92f*sinf(angles.x)*ss(303.8f,308.81f,f)+29.2f*lift-8.1f*check;
  x+=105.6f*ss(307.14f,322.6f,f)-4.57f*check;
  y+=26.81f*pull+4.67f*check;
  x+=129.1f*flick+68.6f*fall;
  y+=61.15f*flick+94.77f*fall;
  z+=18.06f*gauss((f-345.6f)/3.7f)-21.1f*fall;
  origin={x,y,z};
  swing={in,swipe,flick};
 }
 V dir(V p)const{return yaw(p.rotx(angles.x),angles.y).rot(angles.z);}
 V position(V p)const{return origin+dir(p);}
 V shape(const Stock&s,int top)const{
  V p=s.q;float x=p.x,y=p.y;
  float far=ss(33.1f,69.65f,abs(y));
  float outer=ss(11.f,53.f,abs(x));
  float detached=1-rest;
  float corner=(.57f+.43f*outer)*far;
  float twitch=sin(.31f*f+.043f*y+.015f*x)*(.64f+1.94f*in)+.34f*sin(.67f*f+.017f*x);
  float stress=gauss((f-312.61f)/3.4f);
  float flap=gauss((f-345.88f)/4.47f);
  float press=1.f-.51f*push;
  float drape=detached*(1.f-ss(312,334,f)*.42f);
  float crease=x+20.f+.43f*y+1.18f*sinf(.086f*y);
  float ridge1=.43f*gauss(crease/4.48f)-.22f*gauss((crease-5.13f)/4.91f);
  float ridge2=gauss((x-27.3f+.12f*y)/2.34f);
  p.z=.23f+s.wrinkle*press+.56f*press*(.42f+ridge1+.34f*ridge2);
  p.z+=far*(.93f+.88f*cosf(.231f*x+.013f*y)+1.32f*outer)*press;
  p.z+=outer*(1.11f+.83f*sinf(.174f*y+.056f*x))*(.27f+.81f*press);
  p.z+=drape*((3.92f+twitch)*far-6.33f*outer+1.61f*ridge1);
  p.z+=.65f*twitch*corner+swipe*(1.31f*far+.88f*outer);
  p.z-=.62f*push*(1.f-.65f*far)*(1.f-.43f*outer);
  p.z+=flap*(9.38f*sinf(.073f*y+.052f*x)+6.21f*cosf(.031f*x-.033f*y))*(.17f+.83f*outer+.63f*far);
  p.y-=drape*(.92f*far*(y>0?1.f:-1.f)+.53f*sinf(.19f*x));
  // The dry outer corners follow the wrist. The wet fibres resist it.
  p.x+=swipe*(1.66f*far+1.51f*outer)+stress*2.34f*outer;
  p.y+=swipe*(1.77f*outer+.94f*far);
  if(top){
   // The returning flap goes over the knuckles and under the thumb pad.
   float seam=-52.6f+.038f*y+.79f*sinf(y*.047f);
   float arc=ss(seam+1.31f,-13.7f,x);
   float raised=ss(37.9f,14.f,y)*ss(-52.f,-25.2f,y);
   float finger=.94f*gauss((y-8.54f)/8.84f)+.92f*gauss((y+8.27f)/8.91f)+.76f*gauss((y+25.8f)/8.41f);
   float up=arc*(2.8f+raised*(12.65f+4.32f*finger)+.104f*(x+25.6f));
   up+=ss(-48.f,-18.f,x)*(.68f+1.51f*gauss((x+.43f*y+33.4f)/3.14f))*(.47f+.73f*raised);
   p.z+=.42f+up+detached*arc*(1.21f+.87f*twitch)+s.wrinkle*.7f;
   p.z-=push*(1.31f*arc+.25f*raised);
   p.z+=.86f*far*arc;
   p.x+=arc*(1.45f*push+.66f*swipe);
   // The folded paper must bridge the finger valleys, even as the pads
   // slide beneath it. Use the convex upper envelope of the four fingers.
   float sx=p.x+swipe*1.54f,sy=p.y;
   auto fingerTop=[&](float tx,float ty,float r,float incline){
    float u=sx-tx;
    float xx=max(0.f,-u),yy=abs(sy-ty);
    float pad=max(0.f,yy-r*.78f);
    float end=max(0.f,yy-r*.26f);
    float top=2.f*r+1.87f+incline*max(0.f,u)-.039f*sq(xx)-.0097f*sq(end)-.034f*sq(pad)-1.31f*push;
    float d=max(0.f,top-p.z+2.18f);
    p.z+=d*d/(d+2.18f);
   };
   fingerTop(-12.64f,10.83f,8.13f,.197f);
   fingerTop(-18.08f,-8.88f,8.47f,.193f);
   fingerTop(-5.15f,-27.6f,8.18f,.227f);
   // The short outer ray is on top of the backing sheet, clear of this flap.
   p.z+=1.65f*gauss((x-4.7f)/8.22f)*gauss((y-21.8f)/7.5f);
  }
  V o=position(p);
  if(f<320){
   float stuck=ss(-19.f,-68.f,y)*stress;
   o.z-=stuck*(7.41f+6.42f*outer);
   float floor=deck+.175f+(top?.37f:0.f);
   o.z=max(o.z,floor);
  }
  return o;
 }
};
void paper(World&w,const Wipe&m){
 for(int top:{0,1}){
  auto&stock=leaf[top];
  float stain=ss(267.f,281.81f,m.f)*.64f+.36f*ss(289.8f,301.f,m.f);
  auto&mesh=w.meshes.emplace_back(nx,ny,FIBRE,1);
  for(int i=0;i<(int)stock.size();i++){
   const auto&s=stock[i];
   V q=m.shape(s,top);
   auto&v=mesh.v[i];
   v.p=q;v.rest=s.q+V(0,0,532.f+top);
   v.color=mix(s.clean,s.dirty,stain);v.luster=.012f;v.ao=.98f;
  }
  mesh.normals(!top);
 }
}
void pinch(World&w,const Wipe&m){
 float f=m.f;
 float brace=ss(260.6f,272.1f,f)-ss(299.4f,309.2f,f);
 float lift=1-brace+.37f*gauss((f-286.2f)/2.32f);
 float drive=gauss((f-277.8f)/2.91f)-1.18f*gauss((f-291.83f)/2.72f);
 float gather=ss(300.71f,308.13f,f)*(1-ss(343.f,350.f,f));
 int a=w.meshes.size();
 auto&mesh=w.meshes.emplace_back(hand);
 for(auto&v:mesh.v){
  V p=v.p;
  float tip=ss(49.f,-5.f,p.x);
  float thumb=ss(14.f,26.f,p.y)*ss(58.f,4.f,p.x);
  float outside=ss(-32.f,-39.8f,p.y)*ss(65.f,23.f,p.x);
  float spread=ss(343.86f,348.82f,f);
  p.z-=m.push*(.76f+1.05f*tip);
  p.y+=m.push*(thumb*1.62f-.67f*tip);
  float joint=gauss((p.x-39.f)/24.f);
  p.z+=joint*gauss((p.y+16.f)/21.f)*(1.5f*m.push+1.74f*m.swipe);
  p.y-=joint*gauss((p.y+38.f)/9.f)*(1.54f*m.push+1.18f*m.swipe);
  p.x+=thumb*(-3.07f*m.push+1.41f*m.swipe-2.81f*gather);
  p.z-=thumb*(.56f*m.push+.82f*gather);
  p.y+=thumb*(1.33f*m.swipe-2.88f*gather);
  // The outer fingertip arrives after its neighbours, splays on the
  // second scrub, then draws back to hook the damp paper for inspection.
  p.z+=outside*(5.91f*lift+2.68f*gather-.88f*brace);
  p.x+=outside*(4.71f*lift+2.59f*gather-1.86f*drive);
  p.y+=outside*(2.62f*lift-2.86f*brace+1.37f*m.swipe);
  float tendon=gauss((p.x-62.f)/24.f)*ss(25.f,37.f,p.z);
  float tension=0;
  for(int j=0;j<4;j++){
   float u=(p.y-(10.f-j*16.7f)*(1.f-.0068f*(p.x-52.f)))/3.5f;
   tension+=gauss(u);
  }
  p.z+=tendon*tension*(.76f+1.19f*m.push+.68f*gather);
  v.color*=1+.095f*m.push*tendon*(.62f+tension);
  p.x-=m.swipe*1.54f*tip;
  p.z+=thumb*spread*9.61f;
  p.y+=thumb*spread*6.88f;
  p.x-=spread*tip*4.26f;
  p.z=max(1.03f,p.z);
  v.p=p;
 }
 w.cuff({103.8f,.67f,31.78f},.236f,1.05f,.212f);
 for(int i=a;i<(int)w.meshes.size();i++){
  for(auto&v:w.meshes[i].v){
   V p=v.p;
   float wrist=ss(13.f,121.f,p.x),tip=1-wrist;
   p.z+=wrist*(-5.61f*m.push+1.4f*m.swipe+4.04f*gauss((f-285.41f)/3.11f));
   p.x-=wrist*(2.26f*m.swipe+1.43f*m.push+4.58f*drive);
   p.y-=wrist*(1.7f*m.swipe+4.7f*drive);
   float rotation=(m.angles.x*(1-.44f*wrist));
   V q=yaw(p.rotx(rotation),m.angles.y).rot(m.angles.z);
   q+=m.origin;
   q+=V(40.41f,-68.3f,74.9f)*m.let;
   if(i>a&&f<321.f)q.z=max(deck+.13f,q.z);
   v.p=q;v.n=yaw(v.n.rotx(rotation),m.angles.y).rot(m.angles.z);
  }
 }
}
} // namespace cleaning
void blotter(World&w,float f){
 using namespace cleaning;
 model();prepare(w);
 Wipe m(f);paper(w,m);pinch(w,m);
}

// Reflected light from the broad ivory sheet and the window reaches the
// reverse of the tissue. The same material coordinates hold the paper tooth.
V scatter(const World&w,const Fragment& g,V light){
 if(g.mat!=FIBRE||g.rest.z<531.f)return light;
 float x=g.rest.x,y=g.rest.y;
 float clump=fb(.38f*x,.42f*y);
 float pulp=noise(.47f*x+1.87f*y,2.16f*x-.27f*y)+.51f*noise(6.21f*x+1.3f*y,1.77f*y)+.47f*clump;
 V eye=(w.cam.eye-g.p).unit();
 float underside=ss(-.09f,.56f,eye.dot(g.n))*ss(532.8f,532.3f,g.rest.z);
 float bounce=ss(5.f,47.f,g.p.z)*underside;
 V warm=V(.49f,.445f,.369f)*(.89f+.18f*clump+.17f*pulp);
 light+=g.col*warm*bounce;
 light*=.988f+.104f*pulp+.061f*clump;
 return light;
}
