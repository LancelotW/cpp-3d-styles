#pragma once
// Each 1440 by 740 bath sheet has been folded into quarters along its
// length. The resulting 360 by 740 pad winds on itself, not on a core.
// The short, woven end of the towel is nearest the camera.
namespace spugna {
const int dyes[]={0xc94738,0xe4a135,0x215694};
constexpr int ivory=0xfff3d5;
struct Fold {
 float turns=3.87f,pitch=12.23f,inner=6.25f;
 float cx=0,cy=0,ang=0,rx=1,rz=1,end=-.71f,toward=1;
 float h=171.3f,q=0,offset=0,amid=0;
 int id=0;
 Fold(int number,bool alone):id(number){
   if(id==0){cx=-2.1f;cy=-3.85f;ang=-2.71f;rx=1.039f;rz=1.104f;end=.74f;toward=-1;h=171.f;q=.312f;}
   if(id==1){cx=121.8f;cy=.7f;ang=-.29f;rx=1.021f;rz=1.066f;end=-.45f;h=166.48f;q=1.62f;}
   if(id==2){cx=239.93f;cy=-6.5f;ang=2.51f;rx=.965f;rz=.993f;end=-.79f;toward=1;h=163.8f;q=2.17f;}
   if(alone){cx-=12.2f;cy=-14.4f;ang=2.8f;end=-.57f;}
   amid=ang*deg;
   float turn=turns-frac((end*toward-pi)/(2*pi));
   offset=9.19f+rz*(inner+pitch*turn+6.1f)-1.95f;
 }
 float gather(float s)const{return .24f*ss(.923f,1.f,s);}
 float length(float s)const{return 740.f*s*(2*inner+pitch*turns*s)/(2*inner+pitch*turns);}
 V cloth(float s,float y,float normal,float hem,float tip=0.f)const{
   float a=2*pi*(s-1)*turns*toward+end;
   float u=y/h;
   float e=ss(.68f,1.f,abs(u));
   float radius=inner+turns*pitch*s;
   float l=length(s);
   float g=ss(.52f,1.f,s);
   // The fold yields a little as it goes over the high point.
   a+=.103f*sinf(3.7f*u+q*2.f)+.114f*u-.048f*cosf(8*u+2.6f*q);
   a+=gather(s)*(.37f*sinf(u*3.16f+q)+.08f*cosf(9.1f*u+q));
   float r=radius+normal;
   float ridge=.73f*cosf(3*a+4.7f*u+q)+.46f*sinf(5*a+1.2f*u+2*q)+.39f*cosf(2*a-6.f*u+1.4f*q);
   float fold=2.3f*sinf(4.4f*u-1.4f*a+q)*(.66f+.34f*cosf(2*a+5*u));
   float rim=2.7f*gauss((u-.955f)*32.f)+1.66f*gauss((u+.94f)*16.f)-1.28f*gauss((u-.907f)*29.f);
   float corrugated=1.07f*sinf(7*a+8*u+q)+1.36f*cosf(3*a+5*u+q);
   float seam=2.04f*gauss((s-.995f)*185.f)-1.29f*gauss((s-.988f)*203.f);
   // Cloth gathering along the heavy folded edge. The pull at one end
   // is largely spent by the time it reaches the middle of the sheet.
   float dart=gauss((s-.986f)*31.f);
   seam+=dart*(1.6f*sinf(7.71f*u+4.14f*q)+.73f*sinf(16.37f*u+2.8f*q)+.48f*cosf(23.4f*u+q));
   seam+=e*(.41f+.69f*sinf(8.f*u+q))*gauss((s-.994f)*154.f);
   // Short diagonal drags in the nap where the rolled corners bear weight.
   float ridgelet=0;
   for(int j=0;j<4;j++){
     float side=(j&1)?-1.f:1.f;
     float x=(side*u-.84f+.031f*sinf(q*2.76f+1.3f*a)+.042f*a+((j&2)?.12f:0.f));
     float falloff=gauss((a-.36f*sinf(2.2f*q+j))*(j<2?.99f:2.04f));
     ridgelet+=falloff*(1.44f*gauss(24.8f*x)-.82f*gauss(38.f*x+1.53f));
   }
   r+=ridgelet*ss(.70f,.86f,s)+.62f*g*sinf(16.8f*u+q+.52f*a)*sinf(.53f*a-q);
   r+=s*(ridge+fold+e*corrugated+rim)+g*(.32f*noise(l*.105f,y*.109f)+seam)+.33f*hem;
   // A folded end has four tucked edges. The edge of the pad is not
   // square, and the centre pulls in a little under the last winding.
   float vy=y+e*(3.07f*sinf(a+q*2.f)+1.96f*cosf(a*3.7f+q)-4.37f*(1.f-s));
   vy+=1.83f*sinf(1.7f*a+q)*cosf(4.03f*u+q)+1.09f*e*cosf(5.07f*a+q);
   vy+=gather(s)*8.1f*sinf(7.9f*u+3.2f*q);
   vy+=hem*(1.37f*cosf(3.1f*a+q)+.99f*sinf(2.14f*a-q));
   // Two coloured outside selvedges, an ivory double fold in between.
   vy+=copysignf(1.f,y)*hem*(.92f*cosf(normal*1.043f)-.33f*cosf(normal*2.17f));
   vy+=1.15f*sinf(q*3.f+a*.52f)*s;
   float x=rx*(r*sinf(a)+tip*toward*cosf(a))+1.49f*sinf(3.87f*u+q)+1.19f*u;
   float z=rz*(r*cosf(a)-tip*toward*sinf(a))+offset;
   float ground=10.62f+.56f*sinf(.16f*y+q)*sinf(.081f*x);
   z=ground+.5f*((z-ground)+sqrtf(sq(z-ground)+2.f));
   V result=V(x,vy,z).rot(amid)+V(cx,cy);
   // The forepart of the first two rolls is under slight pressure.
   // Let the two terry envelopes turn against the same tangent sheet.
   if(id<2){
     float face=61.39f+.026f*result.y-.028f*(result.z-67.f)+.34f*cosf(.046f*result.y);
     float d=(result.x-face)*(id==0?-1.f:1.f);
     if(d<12.f){
       float s=.5f*(d+sqrtf(d*d+4.46f));
       float expansion=(s-d)*ss(12.f,5.f,d);
       result.x+=expansion*(id==0?-1.f:1.f);
       result.z+=expansion*.19f*clamp((result.z-69.f)/19.f,-1.f,1.f);
     }
   }
   return result;
 }
 Vertex at(float s,float axial,float side,float hem,float tip=0.f)const{
   float u=clamp(.5f-axial/(2*h),0.f,1.f);
   float v=length(s);
   float tex=360*u+.71f*sinf(.027f*v+q)+.34f*sinf(.059f*v+1.6f*q);
   float valley=.82f+.18f*ss(-.88f,.41f,side/6.1f)+.045f*hem;
   float depth=mix(1.f,.81f+.19f*ss(0,1,s),hem);
   float ao=valley*depth*(.76f+.24f*ss(0,.38f,s));
   return Vertex(cloth(s,axial,side,hem,tip),hex(dyes[id]),.07f,ao,V(tex,v+tip,hem*(axial>0?1.f:-1.f)));
 }
};
inline V stripe(int i,float d){
  return (int(max(0.f,d)/96.f)%2)?hex(ivory):hex(dyes[i]);
}
} // spugna
void World::bath(int number){
 using namespace spugna;
 Fold pad(number,last);
 const int nv=draft?68:108,front=draft?14:20,inner=draft?16:26;
 int nx=draft?306:465,ny=nv+front*2+inner;
 auto sweep=[&](float s,int j){
  float y=0,z=0,e=0;
  if(j<=nv){y=pad.h*(2.f*j/nv-1.f);z=6.21f;}
  else if(j<=nv+front){
    float a=pi*(j-nv)/front;
    y=pad.h+6.31f*sinf(a);z=6.21f*cosf(a);e=sinf(a);
  }else if(j<=nv+front+inner){
    y=pad.h*(1.f-2.f*(j-nv-front)/inner);z=-6.21f;
  }else{
    float a=pi*(j-nv-front-inner)/front;
    y=-pad.h-6.03f*sinf(a);z=-6.21f*cosf(a);e=sinf(a);
  }
  return pad.at(s,y,z,e);
 };
 Kind k=Kind(ROSSO+number);
 // Redistribute intervals to put fibres around the larger turns.
 auto&m=grid(nx,ny,k,[&](float u,float v){
   float s=u*(1.36f-.36f*u);
   return sweep(s,lrintf(v*ny));
 });
 for(int i=0;i<=nx;i++){
  int a=i,b=i+ny*(nx+1);
  V n=(m.v[a].n+m.v[b].n).unit();
  m.v[a].n=m.v[b].n=n;
 }
 nap(m,pad.id,pad.toward,nv,front);
 // Rounded rolled hems follow the actual free edge rather than faking
 // a shadow across a cylindrical base.
 for(int back:{0,1}){
  grid(12,nv,k,[&](float u,float v){
    float phi=pi*u;
    float axial=pad.h*(2*v-1);
    return pad.at(back?0:1,axial,6.22f*cosf(phi),0,(back?-1:1)*4.29f*sinf(phi));
  });
  for(float sign:{-1.f,1.f})grid(12,9,k,[&](float u,float v){
    float phi=pi*u,a=pi*.5f*v;
    return pad.at(back?0:1,sign*(pad.h+6.34f*sinf(a)),6.22f*cosf(phi)*cosf(a),sinf(a),(back?-1:1)*4.29f*sinf(phi)*cosf(a));
  });
 }
 // Two lines of small cotton piping on the top, with a freshly exposed,
 // compressed valley underneath the rolled hem.
 for(int j=0;j<2;j++){
   auto ridge=[&](float t,V&p,V&X,V&Y,float&oc){
     float s=1-.0048f*(j+1);
     float y=(2*t-1)*pad.h;
     Vertex v=pad.at(s,y,6.12f,0);
     X=(pad.cloth(s,y,7.2f,0)-v.p).unit();Y=(v.p-pad.cloth(s-.0008f,y,6.12f,0)).unit();
     p=v.p;oc=.93f;
   };
   auto first=meshes.size();
   osier::strip(*this,108,6,k,hex(dyes[number]),.47f,.47f,.08f,ridge,.95f);
   auto&line=meshes[first];
   for(int i=0;i<int(line.v.size());i++){
      line.v[i].uv={360.f*(1.f-float(i/7)/108),740.f-6.33f*(j+1),0};
   }
 }
 // Scattered standing loops disturb the silhouette of the folded nap.
 // True little sections of yarn, most concentrated on the rolled edge.
 Rng rng(47812+number*317);
 int count=draft?756:4100;
 struct Hair{V base,up,b,side,color;float ao;};
 vector<Hair> yarn; yarn.reserve(count);
 for(int j=0;j<count;j++){
   float u=rng(),s=j%3?rng(.741f,1):rng(.12f,1.f);
   float y,side;
   float a=(j%3==0)?rng(.27f,2.7f):0.f;
   y=j%3?pad.h*(2*u-1):pad.h+6.28f*sinf(a);
   side=6.23f*cosf(a);
   auto v=pad.at(s,y,side,sinf(a));
   V A=(v.p-pad.cloth(s,y-1,side,sinf(a))).unit();
   V B=(pad.cloth(s,y,side+1,sinf(a))-v.p).unit();
   V T=(v.p-pad.cloth(s-.00047f,y,side,sinf(a))).unit();
   float angle=rng(-1.45f,1.45f);
   V up=B*cosf(a)+A*sinf(a),cross=A*cosf(a)-B*sinf(a);
   V xa=T*cosf(angle)+cross*sinf(angle),xb=T*sinf(angle)-cross*cosf(angle);
   V color=mix(stripe(number,v.uv.x),hex(ivory),.52f*ss(.91f,.98f,v.uv.z))*rng(.89f,1.25f);
   yarn.push_back({v.p-up*.13f,up*rng(.25f,1.12f),xa*rng(.17f,.52f),xb*.194f,color,v.ao});
 }
 // Each row returns to a zero-width end cap before the next loop.
 for(int begin=0;begin<count;begin+=512){
  int end=min(begin+512,count);
  auto& tuft=meshes.emplace_back(1,5*(end-begin)-1,PILE);
  for(int j=begin;j<end;j++){
   const auto&a=yarn[j];
   for(int k=0;k<5;k++){
    float alpha=k*pi*.25f;
    V p=a.base+a.b*cosf(alpha)+a.up*sinf(alpha);
    for(int h=0;h<2;h++){
      auto&b=tuft.v[(j-begin)*10+2*k+h];
      b=Vertex(p+a.side*(h?1.f:-1.f)*sinf(alpha),a.color,.08f,a.ao);
      b.n=(a.up+a.b*(cosf(alpha)*.7f)).unit();
    }
   }
  }
 }
}
void World::rolls(){
 if(fine)return;
 if(first){bath(0);bath(1);}bath(2);
}
