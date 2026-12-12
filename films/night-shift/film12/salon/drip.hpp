#pragma once
// Dawn. A hanging drop is a second, much smaller lens. Integrate the
// distorted image of the gallery through its changing meniscus, including
// internal reflection at the upper surface and reflected skylights.
namespace brine {
inline bool transmit(V in,V outward,float n,V& ray){
 float a=-in.dot(outward);
 float q=1-n*n*(1.f-a*a);
 if(q<=0)return false;
 ray=in*n+outward*(n*a-sqrtf(q));
 return true;
}
inline float fresnel(float c){return .02037f+.97963f*pow5(1.f-sat(c));}
inline V windows(V d,float b=.005f) {
 // Three ranges of the long light. The luminous panes and the dark
 // structural grid between them are seen from both the floor and frame.
 float y=-d.y;
 float u=atan2f(d.x,d.z)/pi;
 float base=.22f+.11f*cosf(8.6f*u+.4f);
 V air=mix(hex(0x14231e),hex(0x4e5847),ss(-.21f,.91f,y));
 air*=.68f+.29f*cosf(19.f*u)+.29f*y;
 float yy=y-base;
 if(yy>0)air=mix(hex(0x535950),hex(0x766549),ss(.08f,.57f,yy));
 if(y<-.24f)air=mix(air,hex(0x57351d),ss(-.21f,-.66f,y))*(.79f+.19f*cosf(73.f*u+14.f*y));
 auto rect=[&](float a,float hh){return ss(hh+b,hh-b,abs(a));};
 auto lamps=[&](float x,float v,float w,float h,V radiance,int nx,int ny){
   float A=rect(x,w)*rect(v,h);
   float xs=rect(fract2(x*nx/(2*w)+.5f*(nx%2==0)),.456f);
   float ys=rect(fract2(v*ny/(2*h)+.5f*(ny%2==0)),.46f);
   float l=A*(.078f+.922f*xs*ys);
   air+=l*radiance;
 };
 lamps(u+.182f,y-.566f,.115f,.245f,{10.7f,9.76f,7.81f},5,3);
 lamps(u-.412f,y-.498f,.062f,.319f,{5.38f,6.72f,8.23f},3,4);
 lamps(u+.648f,y-.488f,.077f,.391f,{8.5f,10.7f,11.54f},4,4);
 float fan=ss(.487f,.381f,abs(fract2(u*11)));
 air+=V(2.87f,2.93f,3.24f)*(ss(.912f,.946f,y)*fan);
 air+=V(1.f,.72f,.316f)*(.422f*gauss(yy*38)+.71f*gauss((yy+.053f)*96)+.163f*gauss((yy+.085f)*62));
 air+=V(1,.825f,.617f)*(.239f*gauss((y+.144f)*52)+.107f*gauss((y+.21f)*162));
 return air;
}

struct Pendant{
 static constexpr int samples=448;
 // Local x, z and squared radius of the surface of revolution at one height.
 struct Row {float x,z,r;Row operator+(Row b)const{return{x+b.x,z+b.z,r+b.r};}
   Row operator-(Row b)const{return{x-b.x,z-b.z,r-b.r};}Row operator*(float v)const{return{x*v,z*v,r*v};}};
 Row a[samples+2];
 const Gallery* gallery=nullptr;
 float radius=5,l=21,top=1690,z0=68,x0=1360,inv=1;
 void prepare(const Gallery& g){
  gallery=&g;
  float t=g.c.t;
  float s=ss(98.5f,101.97f,t);
  float strain=ss(100.8f,101.98f,t);
  float end=ss(101.66f,102.14f,t);
  float flick=sin(18.6f*t+.76f)*.095f+sin(26*t)*.05f;
  radius=(2.72f+3.17f*s+.62f*strain-.3f*end)*(1.f+.014f*sinf(12.6f*t));
  l=7.6f+11.4f*s+3.36f*strain+5.7f*end+flick;
  inv=samples/l;
  top=1688.72f-.36f*s;
  float neck=1.22f+.48f*s-.64f*strain-.61f*end;
  float yc=l-radius;
  for(int i=0;i<=samples+1;i++){
   float y=float(i)/inv;
   float u=y/yc;
   float r=y>yc?sq(radius)-sq(y-yc):
       sq(neck+(radius-neck)*smooth((u-.306f)/.694f)
        +(.87f+1.62f*s)*sq(max(0.f,1.f-u/.391f)));
   if(u<.17f)r*=smooth(u/.17f);
   a[i]={.155f*sinf(4.1f*u-.6f)+(.112f*sinf(t*11.3f)+flick)*u,
    -1.752f+1.68f*smooth(u)+.044f*cosf(u*4.6f+t*7.1f),r};
  }
 }
 inline float field(V p)const{
  if(p.y<0)return -p.y*6.f+sq(p.x)+sq(p.z);
  float v=min((float)samples,p.y*inv);int i=int(v);
  auto b=mix(a[i],a[i+1],v-i);
  return sq(p.x-b.x)+sq(p.z-b.z)-b.r+max(.0f,p.y-l)*2.f*radius;
 }
 V nrm(V p)const{
  constexpr float d=.016f;
  V i(d,0,0),j(0,d,0),k(0,0,d);
  return V(field(p+i)-field(p-i),field(p+j)-field(p-j),field(p+k)-field(p-k)).unit();
 }
 bool trace(V a,V d,V& hit,bool inner=false)const{
  float near=0,far=28.f;
  if(!inner){
    near=(-8.f-a.z)/d.z;far=(8.f-a.z)/d.z;if(near>far)swap(near,far);
    V b=a+d*near,c=a+d*far;
    // A conservative box in the drop's own space avoids marching
    // empty glass on either side of the narrowing neck.
    if(max(b.y,c.y)<-.025f||min(b.y,c.y)>l+.024f||
       min(b.x,c.x)>radius+.45f||max(b.x,c.x)<-radius-.45f)return false;
  }
  float sgn=inner?-1.f:1.f;
  float t=near+(inner?.011f:0.f),before=near;
  for(int i=0;i<180&&t<=far;i++){
   float q=field(a+d*t)*sgn;
   if(q<=0){
     for(int j=0;j<9;j++){
       float test=(before+t)*.5f;
       if(field(a+d*test)*sgn<0)t=test;else before=test;
     }
     hit=a+d*t;return true;
   }
   before=t;
   t+=clamp(q*.049f,.027f,.97f);
  }
  return false;
 }
 V context(V p,V d)const{
   if(d.z<-.027f||d.y<-.025f){
    p+=V(x0,top,z0);
    const auto& gilt=gallery->frame;
    float dis=.43f;
    for(int j=0;j<44;j++){
     V m=p+d*dis;
     if(m.y<1555.f||m.z>139.f||m.z<-48.f||m.y>1745.f)break;
     float mx=gilt.continuous(m.x,m.y);
     if(m.z<mx+.04f){
       m.z=mx;
       return gallery->gilt(m,-d,.18f)*(.79f+.39f*ss(2.f,21.f,dis));
     }
     dis+=max(.8f,min(4.8f,(m.z-mx)*.31f));
    }
    if(d.z<-.041f){
     V wall=projectZ(p,d,backZ);
     if(wall.y<1625.f)return mix(hex(0x4a3123),hex(0xb5813a),(.58f+.37f*sinf(.042f*wall.y)));
     if(wall.y>floorY)return hex(0x462d1b)*(.66f+.46f*sinf(wall.x*.027f));
     return gallery->light.wall(wall)*V(1.32f,1.73f,1.67f);
    }
   }
   return windows(d)*1.96f;
 }
 V colour(V p,V d)const{
   V n=nrm(p);if(n.dot(d)>.0f)n=-n;
   V out=reflect(d,n);
   float edge=fresnel(-d.dot(n));
   V sum=context(p,out)*edge;
   float white=gauss((out.y+.631f)*8.f)*gauss((out.x+.646f)*9.f)*ss(-.01f,.31f,out.z);
   float azure=gauss((out.y+.21f)*19.f)*gauss((out.x-.79f)*7.5f)*ss(-.06f,.37f,out.z);
   sum+=V(1,.941f,.85f)*white*2.35f+V(.65f,.808f,.917f)*azure*.58f;
   V inner;float k=1-edge;
   if(!transmit(d,n,.75f,inner))return sum;
   for(int i=0;i<4&&k>.006f;i++){
     V p2;
     if(!trace(p,inner,p2,true)){sum+=context(p,inner)*(.65f*k);break;}
     float dist=(p2-p).len();
     p=p2;n=-nrm(p);
     V back;
     if(transmit(inner,n,1.33333f,back)){
       float f=fresnel(-back.dot(n));
       V env=context(p,back);
       V absorb=V(1,1,1)-V(.0145f,.00786f,.00531f)*dist;
       sum+=env*absorb*(k*(1.f-f));
       k*=f;
     }
     k*=.972f;inner=reflect(inner,n);
   }
   return sum+V(.0011f,.0018f,.0019f);
 }
 void draw(Gallery& g){
  if(!g.c.morning)return;
  prepare(g);
  auto& cam=g.c.cam;auto& pic=g.screen;
  V offset(x0,top,z0);
  V centre=cam.proj(offset+V(0,l*.5f,0));
  float mag=cam.f/centre.z;
  int rx=int((radius+4)*mag)+3,ry=int((l*.6f+radius*.45f)*mag)+3;
  int W=pic.w,H=pic.h;
  for(int j=max(0,int(centre.y)-ry);j<=min(int(centre.y)+ry,H-1);j++)
   for(int i=max(0,int(centre.x)-rx);i<=min(int(centre.x)+rx,W-1);i++){
    int k=i+j*W;
    float depth=pic.z[k];
    V start=cam.origin-offset;
    V color;int coverage=0;
    static const V tap[]={{.124f,-.376f},{.376f,.124f},{-.124f,.376f},{-.376f,-.124f}};
    for(int t=0;t<4;t++){
      V q=tap[t];
      V d=cam.ray(i+q.x,j+q.y).unit();
      V hit;
      if(trace(start,d,hit)){
        float z=cam.dep(hit+offset);
        if(z<pic.z[k]+.095f){
          color+=colour(hit,d);coverage++;depth=min(depth,z);continue;
        }
      }
      color+=pic.rgb[k];
    }
    if(coverage){
      pic.rgb[k]=color*.25f;
      if(coverage>=2)pic.z[k]=depth;
    }
   }
 }
};
} // namespace brine
