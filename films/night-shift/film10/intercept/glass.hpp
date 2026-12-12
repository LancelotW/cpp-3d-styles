#pragma once
// The single insert sees the moulding from one hand's length. Build the
// rolled lip, black gasket, silver and trapped water at that magnification.
namespace choice {
using namespace photography;
inline bool oldShell(const Car& r,const Tri& f){
 if(f.m.tag!=garage::BADGE&&f.m.tag!=garage::TRIM&&f.m.tag!=garage::BODY)return false;
 auto mirror=[&](V p){
  V a=garage::bodyLocal(r,r.local(p));
  return a.x>=.826f && a.x<=1.026f && fabsf(a.y-.846f)<.063f && a.z>.455f && a.z<.616f;
 };
 return mirror(f.a)&&mirror(f.b)&&mirror(f.c);
}
inline void housing(Scene& s){
 auto& r=s.car[1];s.object=2;
 garage::Coach g(s,r);
 auto shell=[](float a,float radius,float d){
  float dx=.098f*radius*garage::powS(cosf(a),.79f),dy=.051f*radius*garage::powS(sinf(a),.801f);
  return V(.926f+dx,.846f+dy+.105f*dx,.532f+d-.23f*dx);
 };
 constexpr int N=184;
 Mat scarlet=g.paint,edge=g.paint;
 scarlet.emit=V(.018f,.00049f,.00071f);edge.emit=V(.084f,.00195f,.00253f);
 g.oval(N,21,[&](float a,float t){return shell(a,cosf(1.5707963f*t),-.023f+.103f*sinf(1.5707963f*t));},scarlet);
 g.oval(N,11,[&](float a,float t){
  return shell(a,1-.053f*(1-cosf(t*PI*.5f)),-.023f-.0093f*sinf(PI*.5f*t));
 },edge);
 Mat rubber=garage::black;
 g.oval(N,7,[&](float a,float t){
  return shell(a,.947f-.059f*t,-.0323f-.0047f*sinf(PI*.63f*t));
 },rubber);
 g.oval(N,3,[&](float a,float t){return shell(a,.896f-.009f*t,-.03696f+.0018f*t);},garage::liner);
 g.oval(N,16,[&](float a,float t){return shell(a,.890f*(1-t),-.0363f-.0057f*(1-sq(1-t)));},
        garage::mat(0x829091,.082f,.934f,.88f,K_CHROME,garage::BADGE));
 s.object=0;
}
inline V glassWetting(V out,const Layer& world,float tx,float ty,float dx,float dy,float d,float strength){
 if(d>=1)return out;
 float crown=sqrtf(1.f-.963f*d);
 float scale=.049f+.115f*crown;
 V bent=world.sample((tx+scale*dx)*world.w,(ty-1.79f*scale*dy)*world.h);
 float rim=smooth(.29f,.89f,d),under=sat(-dy-.1f*dx),over=sat(dy-.21f*dx);
 float sky=sq(under)*bell((d-.485f)/.287f);
 float catchlight=sq(bell((sq(dx+.324f)+sq(dy-.524f))/.121f));
 float weight=strength*smooth(1,.61f,d);
 V glass=bent*(.823f-.547f*rim)+V(.208f,.315f,.446f)*(sky+.059f*over)
       +V(.87f,.903f,.965f)*(.78f*catchlight);
 return mix(out,glass,weight);
}
// The convex silver in the right wing is a second exposure of the very
// same world, looking back in real time. The droplets adhere to the glass,
// independent of the moving street behind them and the clear filter in front.
inline V wingSilver(const Scene& s,V p,const Layer& world){
 const Car& r=s.car[1];
 V a=garage::bodyLocal(r,r.local(p))-V(.926f,.846f,.49f);
 float u=a.x/.176f,v=(a.y-.105f*a.x)/.091f;
 float rr=u*u+v*v;
 float mag=.94f+.235f*rr;
 float tx=.5f-u*mag,ty=.5f-v*mag+.048f*u;
 float edge=smooth(.22f,.325f,rr);
 V out=world.sample(tx*world.w,ty*world.h);
 float stain=.014f+.0081f*edge;
 for(int j=0;j<2;j++){
  float pitch=j?.0031f:.0094f;
  float x=a.x/pitch+.31f,y=a.y/pitch+.7f;
  int ix=int(floorf(x)),iy=int(floorf(y));
  uint32_t seed=(uint32_t(ix)*65513u+uint32_t(iy)*722731u+j*327139u);
  float hit=rnd(seed+9);if(hit<.50f)continue;
  float radius=.038f+.168f*sq((hit-.50f)*2.f);
  float dx=(x-ix-.5f-.492f*(rnd(seed+31)-.5f))/radius;
  float dy=(y-iy-.5f-.454f*(rnd(seed+72)-.5f))/(radius*(1.011f+.215f*rnd(seed+307)));
  dx+=.111f*dy*(rnd(seed+17)-.5f);
  float d=dx*dx+dy*dy;
  if(d<1)out=glassWetting(out,world,tx,ty,dx,dy,d,.926f);
 }
 // The sheltered side of the shell sheds three much larger drops. The
 // contact line creeps off first, then the centre of each bead follows.
 constexpr V drops[]={{-.061f,-.006f,.00222f},{.053f,.029f,.00185f},{-.016f,-.029f,.00146f}};
 int n=0;
 for(V bead:drops){
  float x=(a.x-bead.x)/bead.z;int id=n++;if(fabsf(x)>1.5f)continue;
  float slide=1.71f*sq(smooth(.19f*id,.93f+.13f*id,s.u))+.14f*s.u;
  float yy=(a.y-bead.y)/bead.z,y=(yy+slide)*.817f;
  x+=.15f*std::clamp(yy,-2.8f,1.4f);
  x*=1+.29f*sat(y);
  if(yy<0&&y>0&&fabsf(x)<.244f)
    out=glassWetting(out,world,tx,ty,x*4.08f,0,sq(x*4.08f),.31f);
  out=glassWetting(out,world,tx,ty,x,y,sq(x)+sq(y),.976f);
 }
 V glass=V(.85f,.927f,1.01f);
 return out*glass*(.784f-.099f*edge)+V(.19f,.304f,.396f)*stain;
}
}
