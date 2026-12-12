#pragma once
#include "geometry.hx"
struct Moment {
 int W,H,F,NF;bool paired;float t,T;
 Moment(int W,int H,int F,int NF,bool p):W(W),H(H),F(F),NF(NF),paired(p),t(F/24.f),T(F/float(NF-1)){}
 Camera lens()const{
  V eye,aim,hero;float fov,iris,roll;
  if(!paired){
   float a=.16f*T+.84f*s(T);
   eye=cubic({-.152f,1.437f,-.624f},{.098f,1.411f,-.672f},{.807f,1.292f,-.984f},{1.288f,1.310f,-1.179f},a);
   aim=cubic({-.013f,1.38f,0},{.053f,1.364f,0},{.226f,1.313f,0},{.341f,1.302f,0},a);
   hero=mix(V{.002f,1.375f,-.008f},V{.49f,1.351f,0},s(a));
   fov=mix(45.8f,53.5f,a);iris=mix(.0075f,.0218f,a);roll=mix(-.026f,.013f,s(a));
  }else{
   float a=1-.09f*(1-T)-.91f*(1-s(T));
   eye=cubic({-1.105f,1.421f,-1.051f},{-.654f,1.34f,-.882f},{.066f,1.344f,-.702f},{.064f,1.371f,-.599f},a);
   aim=cubic({-.749f,1.324f,0},{-.526f,1.35f,0},{-.013f,1.389f,0},{.001f,1.383f,0},a);
   hero=mix(V{-.466f,1.361f,0},V{0,1.384f,-.004f},ss(.158f,.691f,a));
   fov=mix(53.1f,43.7f,a);iris=mix(.0167f,.00725f,a);roll=mix(.019f,-.004f,s(a));
  }
  V shift{.00137f*sinf(t*.776f),.00118f*sinf(t*1.14f-.321f),.0004f*cosf(t*1.228f)};
  eye+=shift;roll+=.00084f*sinf(t*1.357f);
  return Camera(W,H,eye,aim,fov,dot(hero-eye,unit(aim-eye)),iris,roll);
 }
};
static float breezeClock=0;
inline V lineAt(float x,int l){
 float y=l==0?1.51f:l==1?1.704f:l==2?1.623f:1.79f;
 float z=l==0?0.f:l==1?.648f:l==2?-.602f:1.11f;
 float incline=l==0?.008f:l==1?-.074f:l==2?-.066f:.013f;
 float twist=breezeClock*1.94f+l*1.937f;
 float slack=ss(2.67f,.026f,abs(x));
 y+=slack*(.000519f*sinf(twist+.245f*x)+.000281f*cosf(4.817f*breezeClock+x));
 z+=slack*(.00283f*sinf(twist-.716f*x)+.0018f*sinf(twist*.554f-1.13f*x));
 return {x,y+.0117f*sq(x+.247f)+incline*x+.0004f*N(21.7f*x,l*2.72f),z+.027f*x+.00057f*N(x*9.2f,l*12)};
}
struct Page {
 float x,yaw,grain,seed,camber,w,h,wind,angle,yoff,t,hole;
 int li,number;
 bool signedPrint;
 V at(float u,float v)const{
  float a=(u-.5f)*w,b=v*h;
  auto q=lineAt(x+a,li);
  q.y-=.00451f+yoff+a*yaw;
  q.z-=.00043f;
  q.z+=ss(.108f,0,v)*(.00073f*sinf(u*22+seed)+.00027f*N(u*42,8+seed));
  float r=u*TAU;
  float wave=angle+.039f*sinf(t*1.98f+seed+u*3.75f)*v+.054f*wind*cosf(4.8f*u+v*1.1f-t*3.2f);
  wave+=v*(camber*(u-.44f)+.033f*cosf(10.3f*u+seed+v*.69f)+.016f*sinf(22*u+v*1.89f+t*1.21f));
  wave+=.018f*ss(.45f,1.f,v)*sinf(v*6.3f+u*3.9f-seed+wind*3);
  q.z+=b*sinf(wave);
  q.y-=b*cosf(wave);
  q.x+=v*v*.0027f*sinf(t*1.97f+seed);
  float rim=ss(.387f,.511f,abs(u-.5f));
  float s0=u<.5f?1.f:-1.f;
  q.z+=rim*mix(.0007f,.005f,v)*s0*cosf(seed+s0*.47f+v*1.33f);
  float press=ss(.18f,0,v);
  float dx=abs(abs(u-.5f)-.335f);
  q.z+=.00176f*press*sinf(54*dx+seed+v*4)*bell(dx*6.7f);
  q.z+=.00061f*press*sinf(136*dx-11*v+seed*.66f);
  q.z+=.00107f*ss(.83f,1.f,v)*sinf(27.7f*u+seed)*cosf(seed+.873f*v);
  float edgeL=.00036f*sinf(u*31+seed)+.000165f*N(a*174,seed+23);
  q.y+=edgeL*(1-v)+.00083f*v*v*N(a*38,seed);
  float sq0=signedPrint?1.491f:.282f+.86f*h1(733*number);
  float fold=ss(.76f,1.012f,v)*ss(.721f,1.009f,u);
  float foldL=ss(.743f,1.f,v)*ss(.228f,0.f,u)*(.7f+.39f*cosf(seed));
  float curl=fold*sq0*(.676f+.2f*cosf(seed+t*1.57f)+wind*.28f);
  q.z-=.0286f*curl+.0153f*foldL;
  q.y+=.0116f*curl*curl+.0056f*sq(foldL);q.x-=.0066f*sq(curl)-.0029f*sq(foldL);
  float p=v*.9f+.1f;
  q.z+=p*(.00016f*N(r*3.9f+seed,v*13)+.00027f*sinf(v*12+u*18+seed)+.000114f*N(r*13,v*26+seed));
  if(signedPrint){
   float crease=u-.83f+.38f*(v-.87f)+.006f*N(41*u,8*v);
   q.z+=.00103f*expf(-96*abs(crease))*ss(.532f,1.f,v);
   q.z+=.0005f*expf(-78*abs(crease+.036f+v*.028f))*ss(.664f,1.f,v);
  }
  return q;
 }
 V point(float u,float v)const{
  auto p=at(u,v);
  if(u<.017f||u>.983f){
   float k=u<.5f?1.f:-1.f;
   p.x+=k*ss(.017f,0,min(u,1-u))*(.000382f*fb(122*v,.1f*seed)+.00054f*fb(13*v,seed+33)+.000181f*N(617*v,6+seed));
  }
  if(v<.018f||v>.982f){
   float k=v<.5f?-1.f:1.f;
   p.y+=k*ss(.018f,0,min(v,1-v))*(.000393f*fb(109*u,seed+.46f)+.00051f*fb(19*u,seed+7)+.000204f*N(713*u,8+seed));
  }
  return p;
 }
};
struct Drying{
 const Moment& m;
 Geometry &room;
 void clothespin(V p,float angle,int ident,float twist,float spread,bool near){
  Rnd r(ident*121+62);
  V y=unit(Y+X*(twist+angle*.112f)+Z*(.027f-angle*.633f)),z=unit(rotate(Z,X,angle*.633f)),x=unit(cross(y,z));z=unit(cross(x,y));
  auto wp=[&](float a,float b,float d){return p+(x*a+y*b+z*d)*.001f;};
  // Split bent bamboo strip, dark pressure marks beneath its little collar.
  float seed=r.f();
  V col=mix(rgb(0x926133),rgb(0xdcaa70),seed);
  float w=r.r(4.57f,5.9f),len=r.r(20.8f,24.7f);
  for(int k:{-1,1}){
   float ank=r.r(-.15f,.15f),grow=r.r(.937f,1.049f);
   Mat g{PEG,col*r.r(.84f,1.061f),seed+.08f*k};
   auto foot=[&](float h,float th,float wi){
    float gap=sq(ss(8.0f,22.0f,h))*3.76f+1.296f+2.f*bell(h*.4f);
    if(h<0)gap+=.038f*(-h);
    V c=wp(ank*h*.18f,h,gap*k+spread);
    return array<V,8>{c+(.00085f*wi)*x+(.00098f*th)*z,c-(.00085f*wi)*x+(.00098f*th)*z,c-(.001f*wi)*x+(.00057f*th)*z,c-(.001f*wi)*x-(.00068f*th)*z,c-(.000825f*wi)*x-(.001f*th)*z,c+(.00089f*wi)*x-(.001f*th)*z,c+(.001f*wi)*x-(.00066f*th)*z,c+(.001f*wi)*x+(.00061f*th)*z};
   };
   auto a=foot(-14.2f,1.14f,.801f*w);
   for(int i=1;i<=10;i++){
    static float const hs[]={-14.2f,-13.8f,-11.47f,-7.41f,-2.3f,0,2.8f,6.75f,11.f,15.f,23.91f};
    float h=i==10?len+.84f:i==9?len:hs[i];
    float thick=i==10?1.62f:i>=8?2.38f:i<=2?1.47f:i==5?1.45f:1.85f;
    auto b=foot(h*grow,thick,(i==10?.796f:i<3?.924f:i==4||i==5?.821f:i>7?1.06f:1.f)*w);
    for(int j=0;j<8;j++){int l=(j+1)%8;V n=unit(cross(a[l]-a[j],b[j]-a[j]));room.quad({a[j],n,{0,hs[i-1]}},{a[l],n,{1,hs[i-1]}},{b[l],n,{1,h}},{b[j],n,{0,h}},g);}
    if(i==1||i==10){
     auto &cap=i==1?a:b;
     for(int j=1;j<7;j++)room.tri(cap[0],cap[j],cap[j+1],g);
    }
    a=b;
   }
  }
  Mat band{BINDING,0xa07445,seed};
  for(int i=0;i<3;i++){
   float h=5.3f+i*.83f;
   for(int k:{-1,1}){
    room.stick(wp(-w,h-.24f,4.23f*k),wp(w,h+.22f,4.09f*k),.000494f,band,6);
    room.stick(wp(k*w,h-.23f,4.13f),wp(k*w,h+.1f,-4.19f),.000496f,band,6);
   }
  }
  if(near)for(int i=0;i<6;i++){
   V a=wp(r.r(-w,w),r.r(-9,11),-4.0f);room.stick(a,a+.001f*Y*r.r(2,9),.000059f,{PEG,col*.721f},3);
  }
 }
 void stringer(int l,float begin,float end){
  Rnd r(l*182+119);
  bool near=l==0||l==2;
  int n=int((end-begin)*(near?625:130));
  float seed=h1(l*317+116);
  float rad=l==0?.00143f:.00129f;
  int twists=l==0||l==2?3:1;
  for(int k=0;k<twists;k++){
   vector<Geometry::Stem> points;points.reserve(n+1);
   for(int i=0;i<=n;i++){
    float x=mix(begin,end,i/float(n));
    float theta=TAU*k/3.f+x*402+1.47f*N(x*6,seed);
    float f=twists==1?0:.00088f;
    V p=lineAt(x,l)+V{0,cosf(theta),sinf(theta)}*f;
    points.push_back({p,rad*(.91f+.085f*N(x*176,87.98f+k))});
   }
   room.tube(points,{CORD,mix(rgb(0x99724b),rgb(0xdaa76d),r.f()),seed},near?7:5,.028f);
  }
  if(near)for(int j=0;j<int((end-begin)*155);j++){
   float x=r.r(begin,end);
   float theta=r.r(0,TAU);
   V a=lineAt(x,l)+V{0,cosf(theta),sinf(theta)}*.00163f,b=a+V{r.r(-.006f,.006f),r.r(-.004f,.004f),r.r(-.0016f,.0016f)};
   room.stick(a,b,r.r(.000036f,.000113f),{THREAD,0xc99b5f,r.f()},3,.000028f);
  }
 }
 void sheet(int l,int j,float x,int lod){
  int id=32*l+j+13;
  Rnd r(id*291+77);
  float phase=r.r(0,TAU),time=m.t+(m.paired?17.8f:0);
  float gust=ss(.74f,2.03f,time-(m.paired?17.8f:0)-x*.71f)*ss(4.8f,2.9f,time-(m.paired?17.8f:0)-x*.71f);
  float wind=.47f+.59f*gust+.07f*sinf(time*1.91f+phase);
  float swing=-.036f+.098f*wind*sinf(time*2.29f-2.27f*x+phase)+.05f*sinf(time*1.18f+phase*.45f)+r.r(-.022f,.026f);
  float phaseLag=time-x*.727f+phase*.078f;
  swing+=-.047f*gust*(1+cosf(2.84f*phaseLag))+.021f*cosf(3.74f*phaseLag)*wind;
  float w=.39f+r.r(-.0028f,.0028f),h=.26f+r.r(-.0026f,.0026f);
  if(l==0&&j==0){w=.39f;h=.26f;}
  Page p{x,r.r(-.009f,.009f),r.f(),phase,r.r(-.112f,.136f),w,h,wind,swing,r.r(-.00097f,.00092f),time,0,l,id,m.paired&&l==0&&j==0};
  Mat mat{p.signedPrint?UNDER:PAPER,0xf3e7cf,float(id)};
  int nx=lod==0?146:lod==1?84:45,ny=lod==0?79:lod==1?53:31;
  vector<Vert> v((nx+1)*(ny+1));
  for(int b=0;b<=ny;b++)for(int a=0;a<=nx;a++){
   float u=a/float(nx),f=b/float(ny);
   v[b*(nx+1)+a]={p.point(u,f),{},{u,f}};
  }
  int m0=nx+1;
  for(int b=0;b<=ny;b++)for(int a=0;a<=nx;a++){
   int i=b*m0+a;
   V A=v[i+(a<nx)].p-v[i-(a>0)].p,B=v[i+(b<ny?m0:0)].p-v[i-(b>0?m0:0)].p;
   v[i].n=unit(cross(A,B));
  }
  for(int b=0;b<ny;b++)for(int a=0;a<nx;a++){
   int i=b*m0+a;
   if(lod==2||(a>0&&b>0&&a<nx-1&&b<ny-1)){
    room.quad(v[i],v[i+1],v[i+m0+1],v[i+m0],mat);
   }else{
    int index[]={i,i+1,i+m0+1,i+m0,i};bool refine[]={b==0,a==nx-1,b==ny-1,a==0};
    P t{(a+.5f)/nx,(b+.5f)/ny};
    Vert center{p.point(t.x,t.y),unit(v[i].n+v[i+m0+1].n),t};
    for(int side=0;side<4;side++){
     auto A=v[index[side]],B=v[index[side+1]];
     if(!refine[side])room.tri(A,B,center,mat);
     else{
      Vert left=A;
      int n=lod==0?16:7;
      for(int j=1;j<=n;j++){
       float f=j/float(n);P t=mix(A.uv,B.uv,f);
       Vert right=j==n?B:Vert{p.point(t.x,t.y),unit(mix(A.n,B.n,f)),t};
       room.tri(left,right,center,mat);left=right;
      }
     }
    }
   }
  }
  if(lod<=1)for(int side=0;side<4;side++){
   int n=side<2?ny:nx;
   for(int k=0;k<(lod==0?432:179);k++){
    int i=r.i(0,n-1);float t=r.f();
    int a=side==0?i*m0:side==1?i*m0+nx:side==2?i:ny*m0+i;
    P uv=mix(v[a].uv,v[a+(side<2?m0:1)].uv,t);
    V root=p.point(uv.x,uv.y);
    V outward=side==0?-X:side==1?X:side==2?Y:-Y;
    V tangent=side<2?Y:X;
    V tip=root+outward*r.r(.00011f,.000893f)+tangent*(.0016f*r.pm())+Z*(r.pm()*.00042f);
    float w=r.r(.000055f,.000148f);
    auto c=Mat{SHRED,0xfeeccd,id+.1f};
    room.tri(root-tangent*w,root+tangent*w,tip,c);
   }
  }
  for(int i:{-1,1}){
   float u=.5f+i*r.r(.282f,.385f);
   V pin=lineAt(x+w*(u-.5f),l);
   clothespin(pin,swing,id*2+i,r.r(-.191f,.156f),r.r(-.24f,.31f),lod<2);
  }
 }
 void make(int row){
  breezeClock=m.t+(m.paired?17.8f:0.f);
  for(int l=row;l<=row;l++) {
   stringer(l,-2.43f,2.6f);
   for(int j=-5;j<=5;j++){
    float x=.428f*j+.014f*(h2(j+17,l+8)-.44f);
    if(j==0)x=0;
    if(l==1){if(j==0||j==-1)continue;x+=.218f;}
    if(l==2){if(j>-3&&j<3)continue;x+=j>0?.081f:-.058f;}
    sheet(l,j,x,l==0&&abs(j)<=1?0:l==0||(l==2&&abs(j)==3)?1:2);
   }
  }
 }
};
