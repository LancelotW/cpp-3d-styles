#pragma once
#include "../print/edition.h"
#include "workshop.hx"
struct Image {
 int w,h;vector<unsigned char> data;
 V read(int a,int b)const{
  auto p=data.data()+(a+w*b)*3;
  return V{float(p[0]),float(p[1]),float(p[2])}*(1.f/255);
 }
 V sample(float u,float v)const{
  float x=std::clamp(u*w-.5f,0.f,w-1.001f),y=std::clamp(v*h-.5f,0.f,h-1.001f);
  int i=int(x),j=int(y);
  return mix(mix(read(i,j),read(i+1,j),x-i),mix(read(i,j+1),read(i+1,j+1),x-i),y-j);
 }
 Image half()const{
  Image a{w/2,h/2,{}};
  a.data.resize(a.w*a.h*3);
  for(int j=0;j<a.h;j++)for(int i=0;i<a.w;i++)for(int k=0;k<3;k++){
   auto p=data.data()+6*(j*w+i)+k;a.data[3*(j*a.w+i)+k]=(p[0]+p[3]+p[3*w]+p[3*w+3]+2)/4;
  }
  return a;
 }
};
struct Fibre {
 static constexpr int w=1536,h=1024;
 vector<float> n;
 Fibre():n(w*h){
  Rnd r(19202);
  for(int i=0;i<237000;i++){
   P origin={r.f()*w,r.f()*h};float a=r.r(0,TAU),len=r.r(1.5f,7.2f);
   if(i<24100)len*=r.r(1.8f,3.3f);
   P d{cosf(a),sinf(a)},q{d.y,-d.x};
   float slope=r.pm()*.162f;
   float lum=r.r(-1.f,.87f)*(i<850?.89f:.41f)*r.f();
   for(float t=0;t<len;t+=.84f){
    P p=origin+d*t+q*(slope*t*t/len);
    int x=floorf(p.x),y=floorf(p.y);
    float u=p.x-x,v=p.y-y;
    int a0=(x+w)%w,a1=(x+1+w)%w,b0=(y+h)%h,b1=(y+h+1)%h;float amp=lum*sinf(PI*t/len);
    n[b0*w+a0]+=amp*(1-u)*(1-v);n[b0*w+a1]+=amp*u*(1-v);n[b1*w+a0]+=amp*(1-u)*v;n[b1*w+a1]+=amp*u*v;
   }
  }
 }
 float read(float a,float b)const{
  float x=frac(a)*w,y=frac(b)*h;int i=int(x),j=int(y);int u=(i+1)%w,v=(j+1)%h;
  return mix(mix(n[j*w+i],n[j*w+u],x-i),mix(n[v*w+i],n[v*w+u],x-i),y-j);
 }
};
struct Proofs{
 vector<Image> cuts[3];Fibre f;
 Proofs(bool paired){
  int w=2088,h=1392;
  for(int i=0;i<3;i++){
   if(i==1&&!paired)continue;
   if(i==2){w=768;h=512;}
   auto &set=cuts[i];
   set.push_back({w,h,edition::make(w,h,i==2?'A':paired?'D':'B',i==1)});
   for(int j=0;j<3;j++)set.push_back(set.back().half());
  }
 }
 V read(bool seal,float a,float b,float pixel)const{
  auto &p=cuts[seal];float f=std::clamp(pixel*.00287f-.29f,0.f,2.995f);
  int i=int(f);return mix(p[i].sample(a,b),p[i+1].sample(a,b),f-i);
 }
};
constexpr V skylight{.61f,.785f,1.076f};
constexpr V honey{1.23f,.621f,.212f};
constexpr V ember{1.11f,.398f,.135f};
constexpr V azure{.088f,.154f,.243f};
struct LocalLight{
 // The bowls, brush bundles and little wooden blocks occlude one another. Bake in
 // object space, so the same warm sliver remains in place on both camera passes.
 Orth sun;
 vector<Orth> canopy;
 LocalLight(const Geometry&g):sun(g,1954,{0,.97f,.492f},3.92f,sunny){
  canopy.reserve(8);
  for(int i=0;i<8;i++){
   float phi=i*2.39996f+.652f;
   V d=unit(polar(phi)+Y*(.316f+.174f*(i%4)*float(i%4)));
   canopy.emplace_back(g,824,V{0,.96f,.61f},3.97f,d);
  }
 }
 float ao(V p,V n)const{
  float v=0,w=0;
  for(auto&k:canopy){
   float weight=.15f+max(0.f,dot(n,k.light));
   V a=k.pt(p+n*.0038f);
   if(a.x<0||a.y<0||a.x>k.K-2||a.y>k.K-2){v+=weight;w+=weight;continue;}
   int x=int(a.x),y=int(a.y);float u=a.x-x,t=a.y-y;
   auto pz=k.depth.data()+x+y*k.K;
   auto at=[&](int f){
    float occl=pz[f]-a.z-.0039f;
    return occl<0?1.f:1-.956f*bell(occl*2.467f);
   };
   v+=weight*mix(mix(at(0),at(1),u),mix(at(k.K),at(k.K+1),u),t);w+=weight;
  }
  return .084f+.916f*sq(v/w);
 }
 float direct(V p,V n)const{
  return .047f+.953f*sun.shadow(p+n*.00237f,1.234f,2);
 }
};
struct Veil {
 Orth image;
 Veil(const Geometry& winter):image(winter,772,{-1.24f,1.59f,2.48f},4.86f,sunny){
  int n=image.K;
  auto& c=image.depth;
  for(auto&a:c)a=float(a> -100);
  vector<float> temp(c.size());
  auto sweep=[&](const vector<float>& from,vector<float>& to,int span){
   for(int j=0;j<n;j++){
    float v=0;auto src=from.data()+j*n;
    for(int i=0;i<span;i++)v+=src[i];
    for(int k=0;k<n;k++){
     if(k+span<n)v+=src[k+span];
     if(k>span)v-=src[k-span-1];
     to[k*n+j]=v/(2*span+1);
    }
   }
  };
  sweep(c,temp,5);sweep(temp,c,5);sweep(c,temp,3);sweep(temp,c,4);
 }
 float read(V q)const{
  V t=image.pt(q);int n=image.K;
  if(t.x<0||t.y<0||t.x>=n-1||t.y>=n-1)return 0;
  int x=t.x,y=t.y;
  const float* a=image.depth.data()+x+y*n;
  return mix(mix(*a,a[1],t.x-x),mix(a[n],a[n+1],t.x-x),t.y-y);
 }
};
struct Radiance {
 const Moment&m;
 const Camera&c;
 const Proofs&ink;
 const Orth&key;
 const LocalLight&studio;
 const Veil& branches;
 V lightPoint(V p)const{return p+sunVector*((1.788f-p.z)/sunVector.z);}
 float panes(V p,float* direct=0)const{
  V q=lightPoint(p);
  float d=max(.0031f,(1.816f-p.z)*.0231f);
  float x=q.x+N(q.x*11,q.y*9)*.0017f,y=q.y;
  float twigs=(x+1.279f)+.727f*(y-1.874f)+.021f*N(y*23.1f,4.7f)+.036f*N(x*16.2f,y*11.1f);
  float branchShade=1.f-.573f*bell(twigs/(d*1.251f+.0038f))*ss(1.832f,1.919f,y);
  branchShade*=1-.48f*bell((twigs-(y-1.871f)*1.328f)/(d*1.144f+.008f))*ss(1.849f,1.941f,y);
  float inside=ss(-1.566f-d,-1.493f+d,x)*ss(-.441f+d,-.537f-d,x);
  float height=ss(.847f-d,.929f+d,y)*ss(2.397f+d,2.309f-d,y);
  float u=abs(frac((x+.5075f)/.25375f+.5f)-.5f)*.25375f;
  float v=abs(frac((y-.8605f)/.191125f+.5f)-.5f)*.191125f;
  float studs=1-.771f*expf(-sq(u/(d*.641f+.0068f)));
  float bars=1-.671f*expf(-sq(v/(d*.64f+.007f)));
  float cloud=ss(-.68f,.416f,N(4.15f*x,3.17f*y)+.27f*N(8.8f*x,10.31f*y));
  float value=height*inside*bars*studs*(.63f+.37f*cloud)*branchShade;
  if(direct)*direct=value;
  return (.119f*height+.881f*value);
 }
 float visibility(V p,float shade=.60f)const{
  V pt=key.pt(p);
  if(pt.x<1||pt.x>key.K-2||pt.y<1||pt.y>key.K-2)return 1.f;
  int x=int(pt.x),y=int(pt.y);
  auto k=key.depth.data()+x+y*key.K;
  auto read=[&](int i){
   float d=k[i]-pt.z-key.epsilon*1.94f;
   return d>0?mix(.135f,shade,ss(.032f,.18f,d)):1.f;
  };
  return mix(mix(read(0),read(1),pt.x-x),mix(read(key.K),read(key.K+1),pt.x-x),pt.y-y);
 }
 V air(V p,V col,V ray,float distance)const{
  float width=ss(.241f,1.85f,distance);
  float lift=.029f*min(distance,4.f);
  V dust=V{.12f,.092f,.064f}*lift;
  V q=lightPoint(p);
  float shaft=ss(-2.05f,-1.415f,q.x)*ss(-.253f,-.979f,q.x)*ss(2.716f,1.957f,q.y);
  float edge=.52f+.28f*ss(-.46f,.64f,N(q.x*8,q.y*12))+.2f*sq(cosf(24.741f*q.x));
  dust+=honey*(.048f*shaft*edge*width);
  return col*(1-lift*.323f)+dust;
 }
 V outside(V ray)const{
  float t=ss(-.096f,.588f,ray.y);
  V sky=mix(V{1.141f,1.524f,1.851f},V{.352f,.634f,.987f},t);
  float a=max(0.f,1-dot(ray,sunny));
  return sky+V{1.121f,.551f,.146f}*(.452f*bell(a*33)+1.951f*bell(a*122)+6.223f*bell(a*2341));
 }
 V paper(const Mat&m0,V p,V n,P uv,V ray,float dist)const{
  float u=uv.x,v=uv.y,k=m0.id;
  float a=fb(13.2f*u+k*.71f,11.7f*v+k,3),b=N(u*43.67f+k,v*34.7f+1.2f);
  float f=N(403*u+k,237*v+k*.72f),G=N(1126*u+3*k,709*v+5);
  float sh=ink.f.read(.76f*u+.53f*k,.76f*v+.617f*k);
  float e=min(min(u,1-u),min(v,1-v)*.66667f);
  float edge=ss(.0048f,-.0003f,e+.0006f*b+.00028f*f);
  float wobble=(N(k,131*u)*.000198f+N(k+7,173*v)*.000211f);
  float fold1=abs(u-.843f+.33f*(v-.868f)+.0032f*N(53*u,8*v));
  float fox=ss(.048f,.0036f,e+.005f*b+.003f*f);
  float warp=.005f*ss(.082f,.003f,e)*b;
  float nick=ss(.888f,1.281f,b+.53f*f-.242f*G);
  float fines=ss(.673f,1.06f,abs(sh)*.78f+G*.76f+b*.14f);
  float phase=(k==13)?0:N(k,.1753f)*.00084f;
  V a0=ink.read(m0.k==UNDER,u+phase+.00039f*a+wobble+.00007f*sh,v+phase+.00035f*b+.000138f*f,dist*610000.f/c.fl);
  V base=a0*a0;
  float dark=ss(.62f,.02f,a0.lum());
  float tooth=.068f*f+.036f*G+.461f*sh+.031f*b+.031f*a;
  tooth*=ss(.0037f,.00012f,dist/c.fl);
  float pit=ss(.61f,.93f,f*.68f+G*.39f+sh*.53f);
  float bleed=ss(.18f,.90f,-b-.56f*sh);
  float load=N(k*11.426f,7.462f);
  base*=1.f+tooth*.529f+.054f*dark*bleed+.084f*dark*load;
  base*=V{1.f,.984f,.954f}+V{-.081f,-.188f,-.294f}*(fox*(.429f+.372f*b+.416f*nick));
  base*=1.f-.176f*nick*fox-.113f*fines;
  float creaseVignette=ss(.172f,.014f,v),rib=expf(-sq((abs(u-.5f)-.352f)/.068f));
  float creaseLight=creaseVignette*(.026f*cosf(88*u+v*31+k)+.049f*sinf(157*u+v*8+k)*rib+.0237f*G);
  base*=1+creaseLight;
  base+=V{.080f,.049f,.021f}*(ss(.014f,.001f,e)*max(0.f,-b-.537f));
  base+=rgb(0xe1c99f)*(.072f*dark*pit+.013f*ss(.32f,.67f,sh)*dark);
  float hits=panes(p),keyVal=visibility(p,.438f);
  float behind=max(0.f,-dot(n,sunny));
  float contact=ss(.087f,.013f,v);
  float corner=ss(.314f,.44f,abs(u-.5f))*ss(.63f,1.f,v);
  float nearPin=ss(.14f,.056f,v)*ss(.101f,.022f,abs(abs(u-.5f)-.33f));
  float sun=hits*keyVal*(.113f+1.214f*behind);
  sun*=1-.236f*branches.read(p);
  float rim=powf(max(0.f,1+dot(n,ray)),2);
  float cloth=.893f+.12f*dot(n,unit(V{-.56f,.35f,-.52f}));
  float flank=.461f+.583f*bell(p.x*1.435f)+.086f*N(2*p.x,2*p.y);
  V indirect=V{.326f,.356f,.411f}*(flank*cloth)+V{.112f,.065f,.041f}*(.631f+.37f*n.y);
  float local=.92f+.11f*ss(1.273f,1.448f,p.y)+.073f*ss(.07f,.53f,-p.x);
  V col=base*indirect*local;
  V trans=mix(V{1.683f,1.128f,.612f},V{1.401f,1.137f,.857f},dark*.71f);
  float crease=ss(.009f,.00026f,abs((u-.83f)+.38f*(v-.87f)+.006f*N(41*u,8*v)))*ss(.532f,1.f,v);
  float tint=.926f+.064f*a+.037f*b+.083f*f+.056f*G+.729f*sh;
  col+=base*trans*(sun*tint*(m.paired?1.095f:.96f));
  col*=1-.09f*contact-.18f*nearPin-.12f*corner;
  if(m0.k==UNDER){
   col*=1.f+.243f*crease;
   float line=ss(.0037f,.0001f,fold1)*ss(.61f,.88f,v);
   col+=V{.081f,.052f,.022f}*line;
   float bruise=ss(.004f,.001f,abs(fold1-.0043f))*ss(.664f,.88f,v);
   col*=1-.16f*bruise;
  }
  float spots=ss(.392f,.827f,N(239*u,k+311*v)+sh*.35f);
  col*=1-.047f*fox*spots;
  float cut_u=ss(.012f,0,min(u,1-u)),cut_v=ss(.012f,0,min(v,1-v));
  float crease3=sin(1.2f*k+78*u+21*v)*N(7*u,11*v);
  col*=1+.084f*(cut_u+cut_v)*crease3;
  col+=V{.95f,.56f,.17f}*(edge*(.061f+sun*.46f)+.088f*rim);
  return col;
 }
 V shoji(V p,V ray)const{
  float a=fb(8*p.x+2*p.z,p.y*10,4),b=N(201*p.x+147*p.z,p.y*129);
  float cool=ss(-.246f,.953f,p.x);
  float light=ss(.96f,2.21f,p.y)*.842f+.247f;
  float sun=bell((p.x+.742f)*1.53f)*bell((p.y-1.79f)*2.74f);
  float rim=ss(.081f,0,abs(frac((p.x+.5075f)/1.015f+.5f)-.5f));
  V colour=mix(V{1.323f,.869f,.396f},V{.316f,.414f,.556f},cool);
  float occl=branches.read(p);float opacity=ss(-.54f,.38f,a);
  float shade=1-.551f*occl-.088f*opacity*occl;
  float bars=ss(.017f,.002f,abs(frac((p.y-.884f)/.191125f+.5f)-.5f)*.191125f);
  float ribs=ss(.017f,.002f,abs(frac((p.x+.481f)/.25375f+.5f)-.5f)*.25375f);
  float screen=(1-.139f*bars-.112f*ribs)*(.789f+.166f*a+.172f*b-.29f*rim)*light;
  float translucence=.5f+.5f*ss(.894f,1.982f,p.y+.042f*a);
  V dye=mix(colour,V{.383f,.541f,.692f},occl*.51f);
  return dye*(screen*shade*translucence)+V{2.31f,1.332f,.44f}*(sun*shade);
 }
 V solid(const Mat&o,V p,V n,P uv,V ray,float d)const{
  auto k=o.k;float id=o.id;
  if(k==SHOJI)return shoji(p,ray);
  if(k==SNOW)return V{.57f,.732f,.934f}*(.992f+.27f*n.y+.131f*N(p*37.f))+V{.671f,.381f,.176f}*ss(.38f,.9f,dot(n,sunny));
  if(k==BARK||k==TILE)return V{.026f,.039f,.061f}+V{.284f,.162f,.093f}*sat(dot(n,sunny));
  if(k==PLUM)return V{.661f,.083f,.018f}*(.54f+.681f*sat(dot(n,sunny)));
  if(k==SHRED)return V{1.142f,1.005f,.762f}*(.356f+.84f*panes(p)+.183f*N(p*637));
  float z=dot(n,sunny);
  bool tools=(p.y<1.746f&&p.z>.027f&&p.z<1.59f&&abs(p.x)<2.4f&&k!=PEG&&k!=CORD&&k!=THREAD&&k!=BINDING);
  float ao=tools?studio.ao(p,n):1.f;
  float sun=panes(p)*visibility(p,.251f);
  if(tools)sun*=studio.direct(p,n);
  float f=.091f+.842f*max(0.f,z);
  float upward=sat(n.y);
  float back=ss(.15f,.823f,n.z);
  float iv=sat(-dot(n,ray)),grazing=sq(1-iv);
  float falloff=.53f+.481f*ss(.47f,1.88f,p.y);
  V a=o.a*o.a;
  float wood=N(87*p.x+137*p.z,67*p.y);
  if(k==LINEN){
   float streak=ss(.0073f,.0013f,abs(uv.y-.107f))+ss(.0047f,.001f,abs(uv.y-.128f));
   float rim=ss(.021f,.002f,min(uv.x,1-uv.x));
   float wrinkle=.861f+.194f*N(118*uv.x,27*uv.y)+.143f*wood;
   a=mix(a,V{.367f,.412f,.437f},streak*.74f+rim*.24f)*wrinkle;
   a*=1+.32f*fb(19*uv.x,9*uv.y);
  }
  if(k==STRAW||k==HEMP)a*=.75f+.24f*N(39*p.x-311*p.z,117*p.y)+.19f*wood;
  if(k==PROOF||k==SCRAPS){
   auto &im=ink.cuts[k==PROOF?2:0];V v0=im[k==PROOF?0:2].sample(uv.x,uv.y);
   a=v0*v0;if(k==PROOF)a*=1.181f;
  }
  if(k==PEG){
   float h=uv.x*12.94f+1.138f*id+.21f*N(uv.x*7.72f,uv.y*.68f);
   float g=N(h,uv.y*.32f)+.341f*N(h*4.51f,uv.y*1.1f);
   a*=.91f+.193f*g+.13f*N(uv.x*113,uv.y*3.68f)+.082f*wood;
   a*=.72f+.316f*ss(1.1f,6.6f,abs(uv.y));
  }
  if(k==CORD||k==THREAD){
   float freq=uv.x*31.4f+uv.y*1092;
   a*=.876f+.214f*N(freq,uv.y*88)+.174f*wood+.14f*sinf(freq);
  }
  if(k==WOOD||k==CHEST||k==CHEST||k==AXLE){
   float X0=(p.x+.218f*p.z)*27,YY=p.y*199+47*p.z;
   if(k==CHEST){
    float cut=fb(2.17f*p.x,13.74f*p.z,3);
    X0=p.x*21+cut*.23f;YY=p.z*267.f+cut*7.46f+7.81f*id;
   }
   float grain=.26f*N(X0,YY+wood*.6f)+.174f*N(4*X0,YY*2.3f)+.281f*fb(3*p.x,18*p.y+4*p.z);
   if(k==CHEST&&p.y>.819f){
    float nick=ss(.52f,.93f,N(X0*.3f,YY*3.057f)+.17f*wood);
    float raw=ss(.073f,.026f,p.z+.017f*wood);
    float ring=powf(sat(1.f-16.37f*abs(sqrtf(sq(p.x+.531f)+sq(p.z-.417f))-.141f)),4);
    grain+=.322f*nick+.416f*raw-.397f*ring;
    grain+=.198f*fb(7.8f*p.x,p.z*13.9f)-.173f*ss(.361f,.063f,-p.x);
   }
   a*=max(.19f,.78f+grain+.091f*wood);
  }
  float lustre=k==PORCELAIN||k==INK?.893f:k==BINDING||k==BRASS?.707f:k==CHEST?.386f:k==PEG?.141f:.067f;
  float shaft=sat(.51f+.46f*dot(n,unit(V{-.781f,.631f,-.5f})));
  V diffuse=skylight*((.128f+.221f*shaft+.391f*upward+.071f*back)*falloff)+honey*((.071f+.137f*shaft)*falloff);
  if(k==PEG||k==BINDING||k==CORD||k==THREAD)diffuse+=V{.16f,.108f,.051f};
  V value=a*(diffuse*ao+honey*(sun*f*1.93f));
  V shine=reflect(ray,n);
  float w=ss(-.591f,.741f,shine.z-.221f*shine.x);
  value+=skylight*((.0071f+.186f*grazing)*w*lustre);
  float s0=sq(p8(max(0.f,dot(shine,sunny))));
  value+=honey*(sun*(.115f*s0+1.48f*fourth(s0))*(lustre+.034f));
  value+=honey*(grazing*.119f*sun);
  if(k==PORCELAIN||k==INK||k==CHEST||k==BRASS){
   V q=shine;
   q.z+=.037f*wood;
   float t=abs((1.75f-p.z)/max(.016f,q.z));
   V win=p+q*t;
   float up=ss(.638f,1.241f,win.y)*ss(2.6f,2.15f,win.y)*ss(.06f,.21f,q.z);
   float crossbar=abs(frac((win.x+.5075f)/.25375f+.5f)-.5f)*.25375f;
   float panel=ss(.006f,.051f,crossbar);
   float geometry=ss(-2.01f,-1.42f,win.x)*ss(.47f,-.601f,win.x);
   float spec=up*geometry*(.16f+.84f*panel)*(.472f+grazing*.817f)*(.7f+.279f*ao);
   value+=V{1.38f,1.017f,.521f}*(spec*lustre*(k==CHEST?.391f:k==INK?.192f:1.21f)*sat(.093f+sun*2+ao*.51f));
   if(k==PORCELAIN)value+=V{.084f,.053f,.021f}*ss(.68f,.06f,abs(uv.y-.926f)*7.4f);
  }
  if(k==THREAD)value+=honey*(.133f+.331f*sun);
  if(k==RED)value*=V{.761f,.841f,.706f};
  if(k==INK)value*=V{.363f,.429f,.487f};
  if(k==SCRAPS&&int(id)%3==0)value=mix(value, V{.237f,.203f,.151f}*(.831f+.149f*wood),.924f);
  return value;
 }
 V shade(const Tri&T,V p,V n,P uv,V ray,float d)const{
  auto k=T.m.k;
  if(dot(n,ray)>0)n=-n;
  V col=(k==PAPER||k==UNDER)?paper(T.m,p,n,uv,ray,d):solid(T.m,p,n,uv,ray,d);
  return air(p,pmax(col,{}),ray,d);
 }
};
