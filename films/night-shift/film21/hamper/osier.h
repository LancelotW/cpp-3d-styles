#pragma once
// Basketry. The loom is measured round a low rectangular former with
// quarter-circle corners. The four turns and the straights share a single
// continuous strip coordinate, so the over-under never skips a stake.
namespace osier{
constexpr float a=351,b=207,r=93,sx=a-r,sy=b-r,quarter=.5f*pi*r;
constexpr float P=4*(sx+sy+quarter);
constexpr int stakes=142,rows=14;
struct Arc{V p,n,t;};
inline float brim(float u){
 return 114.7f+1.8f*cosf(u*4*pi-1.1f)+.68f*sinf(u*14*pi+.68f)+.38f*cosf(u*22*pi);
}
inline Arc arc(float s,float z){
 float u=frac(s);float q=P*u;
 float sign=1;if(q>P*.5f){q-=P*.5f;sign=-1;}
 V p,n;
 if(q<quarter){
   float alpha=q/r;n=V(sinf(alpha),-cosf(alpha));p=V(sx,-sy)+n*r;
 }else if((q-=quarter)<2*sy){
   p={a,-sy+q};n={1,0};
 }else if((q-=2*sy)<quarter){
   float alpha=q/r;n=V(cosf(alpha),sinf(alpha));p=V(sx,sy)+n*r;
 }else{q-=quarter;p={sx-q,b};n={0,1};}
 p*=sign;n*=sign;
 float h=ss(-40.f,184.f,z);
 float taper=-11.0f+.202f*z+1.3f*sinf(pi*z/127.f);
 float lean=.81f*sinf(2*pi*u*11+z*.017f)+.59f*sinf(2*pi*u*6+.4f)-.66f*h;
 p+=n*(taper+lean);p.z=z;
 return {p,n,V(-n.y,n.x)};
}
inline float signedRoot(float x,float exp=.59f){return copysignf(powf(abs(x),exp),x);}
inline V dye(int id,int table=0){
 constexpr int colours[][7]={
   {0xc38343,0xe2ac62,0xde9a4b,0xe5b173,0xd39453,0xf1bf79,0xd39654},
   {0xd6954e,0xd39954,0xe1a862,0xe3a65b,0xd38e47,0xd99d5c,0xeeb775},
   {0xbc7541,0xe4a857,0xda9347,0xe6ad67,0xd48e46,0xd99750,0xd48648}
 };
 return hex(colours[table][hash32(id+3189)%7]);
}
template<class F>
inline void strip(World&w,int along,int n,Kind mat,V colour,float thickness,float half,float shine,F shape,float section=.67f){
 // shape returns centre plus fixed section axes. There is a slight change
 // in radius from one piece of willow to the next.
 vector<V> axis(n+1);
 for(int j=0;j<=n;j++){
  float a=2*pi*j/n;
  axis[j]=V(signedRoot(cosf(a),section)*thickness,signedRoot(sinf(a),section)*half);
 }
 struct Section{V p,X,Y;float u,shade;};
 vector<Section> path(along+1);
 for(int j=0;j<=along;j++){
  auto&v=path[j];v.u=0;v.shade=1;
  shape(j/float(along),v.p,v.X,v.Y,v.shade);
  if(j)v.u=path[j-1].u+(v.p-path[j-1].p).len();
 }
 auto&m=w.grid(n,along,mat,[&](float a,float s){
   int i=lrintf(a*n),k=lrintf(s*along);
   const auto&b=path[k];
   return Vertex(b.p+b.X*axis[i].x+b.Y*axis[i].y,colour,shine,b.shade,
    V(b.u,axis[i].y+axis[i].x*.7f,grainHash(int(colour.y*9856),along)*691.f));
 });
 for(int j=0;j<=along;j++){
  int k=j*(n+1);
  V mid=(m.v[k].n+m.v[k+n].n).unit();
  m.v[k].n=m.v[k+n].n=mid;
 }
}
} // osier
namespace osier{
constexpr float pitch=9.24f;
inline float hand(float d,float pick){
 return .41f*sinf(.046f*d+pick*.19f)+.17f*sinf(.097f*d-pick*.38f);
}
inline float bed(float x,float y){
 return 8.13f+.42f*sinf(.051f*x+.018f*y)+.29f*sinf(.121f*y+.072f*x)+.17f*cosf(.028f*x-.015f*y);
}
}
void World::floor(){
 using namespace osier;
 // A common curved bed under both sets of picks. The first derivative
 // is deliberately small at the crossing, where the willow must touch.
 // At the edges the narrow rounded vane turns down into the next shed.
 for(int side=0;side<2;side++){
  float half=side?196.f:340.f,breadth=side?340.f:196.f;
  int count=int((breadth-3.f)/pitch);
  for(int j=-count;j<=count;j++){
   float y=j*pitch;
   float pad=82;
   float bend=max(0.f,abs(y)-breadth+pad);
   float end=half-pad+sqrtf(max(.01f,pad*pad-bend*bend))+1.4f;
   float delta=grainHash(j,40+side);
   auto seam=[&](float u,V&p,V&X,V&Y,float&oc){
    float d=(u*2-1)*end;
    // Positions are relative to the actual weaving lines of the
    // opposing strands, including the small change of pitch by hand.
    float other=d-hand(y,d/pitch);
    float osc=cosf(pi*(other/pitch+j));
    float z=(side?1:-1)*1.23f*tanhf(2.74f*osc);
    p={d,y+hand(d,j),0};
    X={0,0,1};Y={0,1,0};
    if(side){swap(p.x,p.y);swap(Y.x,Y.y);}
    p.z=bed(p.x,p.y)+z+.065f*delta;
    oc=.81f+.08f*z+.046f*delta;
   };
   int samples=ceilf(end*2/pitch*(draft?4.25f:5.68f));
   strip(*this,samples,draft?7:8,CORE,dye(j+side*311),.78f,4.31f,.08f,seam,.67f);
  }
 }
}
void World::basket(){
 using namespace osier;
 // Uprights splay as they rise. The stakes are wider than they are deep.
 for(int j=0;j<stakes;j++){
   float u=j/float(stakes),seed=grainHash(j,909);
   auto stake=[&](float t,V&p,V&X,V&Y,float&oc){
     float z=mix(2.8f,brim(u),t);
     auto f=arc(u+.00018f*sinf(.071f*z+j),z);
     float e=(z-14.5f)/(brim(u)-24.7f)*(rows-1);
     p=f.p-f.n*(.44f*cosf(pi*(j+e)));
     X=f.n;Y=f.t;oc=.86f+.13f*t;
   };
   strip(*this,rows*3,8,STAKE,dye(j+313,2),1.73f,3.35f+seed*.46f,.09f,stake,.77f);
 }
 // Individually threaded overlapping rushes. Each one is woven out
 // where the previous one was woven in.
 for(int i=0;i<rows;i++){
  float phase=grainHash(i,70);
  auto weft=[&](float u,V&p,V&X,V&Y,float&oc){
    float k=u*stakes,angle=pi*(k+i);
    float t=i/float(rows-1);
    float z=14.5f+t*(brim(u)-24.7f)+.39f*sinf(u*53.f*2*pi+i*.46f)+.13f*sinf(angle*2.f);
    auto f=arc(u,z);
    float step=cosf(angle),offset=3.58f*step+.21f*sinf(u*28.f*pi+i*2.1f);
    p=f.p+f.n*offset;
    X=f.n;Y=V(0,0,1)+f.n*.198f;oc=.89f+.067f*t-.066f*abs(sinf(angle));
  };
  auto c=dye(i+91,1);
  if(i==1||i==11)c=hex(0xaf6031);
  if(i==2||i==10)c=hex(0xe7ba7b);
  strip(*this,stakes*(draft?4:6),draft?6:8,REED,c,1.42f+phase*.11f,4.02f,.094f,weft,.63f);
 }
 for(int j=0;j<3;j++){
  auto beam=[&](float u,V&p,V&X,V&Y,float&oc){
   float z=j==0?6.2f:(j==1?brim(u)-5.2f:brim(u));
   auto f=arc(u,z);p=f.p;X=f.n;Y={0,0,1};oc=j?.92f:.75f;
  };
  strip(*this,420,9,RIM,hex(j?0xc7864d:0xad6736),j?5.78f:6.14f,5.21f,.16f,beam,.91f);
 }
}
void World::trim(){
 using namespace osier;
 // The border is woven as a three-way plait. Lash it down with a narrow
 // matching cane at every fourth stake.
 for(int j=0;j<3;j++){
  auto rope=[&](float u,V&p,V&X,V&Y,float&oc){
    float a=2*pi*(49*u+j/3.f);
    auto f=arc(u,brim(u));
    V v=V(0,0,1);float x=5.93f*cosf(a),z=(3.12f+3.11f*sinf(3*a+pi*.16f))*sinf(a);
    p=f.p+f.n*x+v*(z+4.4f);
    X=f.n*cosf(a)+v*sinf(a);Y=v*cosf(a)-f.n*sinf(a);
    oc=.91f+.066f*sinf(a);
  };
  int c[3]={0xe8ac63,0xcd884d,0xedba71};
  strip(*this,(draft?15:24)*49,draft?7:9,RIM,hex(c[j]),3.71f,4.08f,.19f,rope,.91f);
 }
 for(int j=0;j<35;j++){
   for(int k=-1;k<=1;k++){
     auto stitch=[&](float v,V&p,V&X,V&Y,float&oc){
       float a=2*pi*v;
       float s=(j+.095f)/35.f+(k*3.16f+1.8f*sinf(a))/P;
       auto f=arc(s,brim(s)+1.34f);V U=V(0,0,1);
       X=f.n*cosf(a)+U*sinf(a);Y=f.t;
       p=f.p+f.n*(10.44f*cosf(a))+U*(12.99f*sinf(a));
       oc=.91f+.08f*sinf(a);
     };
     strip(*this,21,6,STITCH,hex(k==0?0xebbd82:0xc2874e),.98f,1.46f,.11f,stitch,.57f);
   }
 }
}
void World::handle(float side){
 using namespace osier;
 // Thick bent cane growing from leather sleeves on the short sides. A
 // waxed binding runs around both canes at the outside of each handle.
 auto bow=[&](float u){
   float a=pi*u;
   return V(side*(358.65f+41.f*powf(max(0.f,sinf(a)),.69f)),78.f*cosf(a),
            99.3f+53.f*sinf(a)+4.1f*sinf(2*a));
 };
 auto axes=[&](float u,V&X,V&Y){
   V t=(bow(min(1.f,u+.001f))-bow(max(0.f,u-.001f))).unit();
   X=(V(side*.8f,0,-.65f)-t*t.dot(V(side*.8f,0,-.65f))).unit();
   Y=t.cross(X).unit();
 };
 for(int i=0;i<2;i++){
  auto cane=[&](float u,V&p,V&X,V&Y,float&){
    axes(u,X,Y);p=bow(u)+X*(i?3.6f:-3.6f);
  };
  strip(*this,79,11,RIM,hex(i?0xe7a452:0xca783c),4.31f,5.2f,.21f,cane,.86f);
 }
 for(float y:{-78.f,78.f}){
  int first=meshes.size();
  block(V(0,0,-1.9f),27.6f,59.f,3.8f,11.f,1.5f,0x913e26,LEATHER);
  for(float dz:{-17.f,13.f}){
   disc(V(0,dz,1.91f),5.4f,1.94f,0xde9f49,BRASS,.75f,.8f,23);
   disc(V(0,dz,3.76f),1.7f,.9f,0xbd8438,BRASS,.84f,.2f,16);
  }
  for(float d:{-1.f,1.f}){
   wire(24,7,[&](float t){return V(d*(11.f-1.42f*sq(2*t-1)),t*45-22,2.01f);},.46f,0xf3c18b,STITCH);
  }
  apply(first,V(side*364.5f,y,82.f),V(0,side*96.5f,0));
 }
 auto winding=[&](float t){
   float u=.323f+.354f*t,a=2*pi*23*t;
   V X,Y;axes(u,X,Y);
   return bow(u)+X*(8.5f*cosf(a))+Y*(6.f*sinf(a));
 };
 wire(23*(draft?8:12),6,winding,1.68f,0xd8a067,STITCH,.12f);
}
void World::hamper(){
 floor();basket();trim();handle(-1);handle(1);
}
