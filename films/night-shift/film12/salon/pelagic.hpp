#pragma once
// A stranded sardine. Floor-space coordinates in millimetres. Local X
// runs from snout to tail, Y points down and Z is towards the audience.
// Keep the rest parametrisation on the moving mesh; the scales, pores,
// scratches, lateral line and the little dark spots travel with it.
namespace brine {
enum class Tissue : uint8_t {none,flank,iris,socket,cheek,lip,pectoral,tail,dorsal,pelvic,weed,crown};
struct Tip {
 V p,uv,n;
 Tip()=default;Tip(V pos,V tex):p(pos),uv(tex){}
};
struct Cloth {
 int w,h; Tissue type;
 vector<Tip> v;
 Cloth(int cols,int rows,Tissue t):w(cols+1),h(rows+1),type(t),v(w*h){}
 void normals(){
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
    int k=i+w*j;
    V e1=v[k+(i<w-1)].p-v[k-(i>0)].p;
    V e2=v[k+(j<h-1)*w].p-v[k-(j>0)*w].p;
    v[k].n=e1.cross(e2).unit();
  }
 }
};
struct School{
 vector<Cloth> skin;
 template<class F> Cloth& panel(int nx,int ny,Tissue t,F fun){
   auto &c=skin.emplace_back(nx,ny,t);
   for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++)c.v[j*(nx+1)+i]=fun(i/float(nx),j/float(ny));
   c.normals();return c;
 }
};
struct Fragment{V p,n,uv;float dep=1.e8f;Tissue type=Tissue::none;int under=-1;};
struct Exposure {
 vector<V> trace;
 vector<Fragment> shot;
 vector<Fragment> under;
 int w=0,h=0;
 Camera cam;
 void open(Camera c,bool ghost){
  cam=c;
  if(ghost){cam.W=(c.W+1)/2;cam.H=(c.H+1)/2;cam.f*=.5f;cam.w*=.5f;cam.h*=.5f;cam.scale*=.5f;}
  w=cam.W;h=cam.H;shot.assign(w*h,Fragment());under.clear();
 }
 template<class F> static void triangle(V a,V b,V c,int w,int h,F fn){
   int x0=max(0,int(ceilf(min({a.x,b.x,c.x})))),x1=min(w-1,int(floorf(max({a.x,b.x,c.x}))));
   int y0=max(0,int(ceilf(min({a.y,b.y,c.y})))),y1=min(h-1,int(floorf(max({a.y,b.y,c.y}))));
   if(x0>x1||y0>y1)return;
   V u=b-a,v=c-a;
   float d=u.x*v.y-u.y*v.x;if(fabsf(d)<1.e-10f)return;
   float fx=v.y/d,fy=-v.x/d,gx=-u.y/d,gy=u.x/d;
   for(int y=y0;y<=y1;y++){
    float p=(x0-a.x)*fx+(y-a.y)*fy,q=(x0-a.x)*gx+(y-a.y)*gy;
    for(int x=x0;x<=x1;x++,p+=fx,q+=gx)
    if(p>=-.000052f&&q>=-.000052f&&p+q<=1.000052f)fn(x+y*w,a.z+u.z*p+v.z*q,p,q);
   }
 }
 template<class Project,class Plot> void mesh(const Cloth& c,int W,int H,Project point,Plot shade){
   trace.resize(c.v.size());
   for(int k=0;k<(int)c.v.size();k++)trace[k]=point(c.v[k].p);
   auto go=[&](int i,int j,int k){
    V a=trace[i],b=trace[j],d=trace[k];
    triangle(a,b,d,W,H,[&](int l,float z,float u,float v){shade(l,c,i,j,k,z,u,v);});
   };
   for(int j=1;j<c.h;j++)for(int i=1;i<c.w;i++){
    int l=j*c.w+i;
    go(l-c.w-1,l-c.w,l);go(l,l-1,l-c.w-1);
   }
 }
 void expose(const School& s,const Camera& c,bool ghost=false){
   open(c,ghost);
   for(auto& surf:s.skin){
    auto project=[&](V p){if(ghost)p.y=-p.y;return cam.proj(p);};
    mesh(surf,w,h,project,[&](int l,const Cloth& b,int i,int j,int k,float dep,float u,float v){
      auto& r=shot[l];
      if(dep>=r.dep||dep<1.f)return;
      auto &a=b.v[i],&d=b.v[j],&e=b.v[k];
      float w=1.f-u-v;
      if(!ghost&&(b.type==Tissue::pectoral||b.type==Tissue::pelvic)&&(r.type==Tissue::flank||r.type==Tissue::cheek)){
        under.push_back(r);r.under=int(under.size()-1);
      }
      r.dep=dep;r.type=b.type;
      r.n=(a.n*w+d.n*u+e.n*v).unit();
      r.p=a.p*w+d.p*u+e.p*v;
      r.uv=a.uv*w+d.uv*u+e.uv*v;
    });
   }
 }
};
struct Penumbra {
 static constexpr int W=996,H=668;
 static constexpr float scale=2.78f;
 vector<float> m,shadow,bed;
 vector<V> curl;
 V lamp;
 V uv(V p)const{
   V q=p-lamp*p.y;
   return {W*.5f+q.x*scale,H*.5f+q.z*scale,-p.y};
 }
 void filter(int radius,bool horizontal){
   vector<float> out(W*H);
   int stride=horizontal?1:W,rows=horizontal?H:W,n=horizontal?W:H;
   for(int j=0;j<rows;j++){
    int a=j*(horizontal?W:1);
    float k=0;
    for(int i=0;i<=radius;i++)k+=shadow[a+i*stride];
    for(int i=0;i<n;i++){
     out[a+i*stride]=k/(radius*2+1);
     if(i>=radius)k-=shadow[a+(i-radius)*stride];
     if(i+radius+1<n)k+=shadow[a+(i+radius+1)*stride];
    }
   }
   shadow.swap(out);
 }
 void cast(Exposure& e,const School& scene,V key,float broad,bool ambient){
  lamp=key/key.y;m.assign(W*H,-70.f);
  if(ambient)bed.assign(W*H,90.f);
  for(auto&surf:scene.skin){
   if(surf.type==Tissue::crown)continue;
   e.mesh(surf,W,H,[&](V p){return uv(p);},[&](int l,const Cloth&,int i,int j,int k,float z,float u,float v){
     m[l]=max(m[l],z);
     if(ambient)bed[l]=min(bed[l],z);
   });
  }
  shadow.resize(W*H);
  if(ambient){
    // In the last few millimetres around each low tent of skin,
    // capillarity bends the specular profile up towards the animal.
    for(int i=0;i<W*H;i++)shadow[i]=ss(3.23f,.66f,bed[i]);
    filter(2,true);filter(2,false);filter(1,true);filter(1,false);
    curl.assign(W*H,V(0));
    for(int j=2;j<H-2;j++)for(int i=2;i<W-2;i++){
       int k=i+j*W;
       curl[k]=V(shadow[k+1]-shadow[k-1],shadow[k],shadow[k+W]-shadow[k-W]);
    }
  }
  for(int i=0;i<W*H;i++)shadow[i]=(m[i]>-.025f?1.f:0.f);
  int r=clamp(int(roundf(broad*scale)),1,131);
  filter(r,true);filter(r,false);filter(r,true);filter(r,false);
 }
 V ridge(V p)const{
   float x=p.x*scale+W*.5f,y=p.z*scale+H*.5f;
   int i=int(x),j=int(y);
   if(i<0||j<0||i>=W-1||j>=H-1)return V(0);
   int k=i+j*W;
   return mix(mix(curl[k],curl[k+1],x-i),mix(curl[k+W],curl[k+W+1],x-i),y-j);
 }
 float cover(V p)const{
   float x=p.x*scale+W*.5f,y=p.z*scale+H*.5f;
   int i=int(x),j=int(y);
   if(i<0||j<0||i>=W-1||j>=H-1)return 0;
   int k=i+j*W;
   return mix(mix(shadow[k],shadow[k+1],x-i),mix(shadow[k+W],shadow[k+W+1],x-i),y-j);
 }
 float visible(V p)const{
   V q=uv(p);int i=int(q.x),j=int(q.y);
   if(i<2||j<2||i>=W-2||j>=H-2)return 1;
   int k=i+j*W;float a=0;
   for(int f:{-W,1,W,-1,0})a+=ss(-1.35f,-.055f,q.z-m[k+f]);
   return .2f*a;
 }
};

struct Swim {
 static constexpr float body=130.f,tail=156.f;
 struct Frame {
  V centre,axis,down,wide;
  V at(float h,float v,float u=0)const{return centre+axis*u+down*h+wide*v;}
 };
 struct Cross {float w,r,z;};
 static Cross anatomy(float x){
   struct K{float s,w,r,z;};
   static const K a[]={
      {-1.f,.23f,.47f,1.2f},{0,.79f,1.73f,1.04f},{1,1.78f,2.89f,.84f},
      {4,3.894f,5.1f,.29f},{9,5.82f,7.68f,.155f},{15,7.05f,9.77f,.03f},
      {22,8.12f,11.76f,.21f},{29,8.69f,13.48f,.41f},{41,9.41f,15.08f,.71f},
      {51,9.72f,15.61f,.96f},{61,9.51f,15.28f,.96f},{72,8.71f,14.23f,.69f},
      {83,7.32f,12.19f,.35f},{94,5.82f,9.68f,-.41f},{102,4.48f,7.46f,-.91f},
      {113,2.91f,4.96f,-1.42f},{119.5f,2.31f,3.94f,-1.51f},{124,2.07f,3.48f,-1.56f},
      {128,1.61f,3.35f,-1.57f},{130.5f,.68f,2.95f,-1.59f},{133.f,.1f,2.22f,-1.6f},{158.f,.1f,.02f,-1.6f}
   };
   int n=min(int(std::size(a))-2,1);
   while(x>a[n+1].s&&n<(int)std::size(a)-2)n++;
   auto spline=[&](float K::*member){
    auto &p=a[n-1],&q=a[n],&r=a[n+1],&s=a[min(n+2,int(std::size(a)-1))];float d=r.s-q.s;
    float m=(r.*member-p.*member)/(r.s-p.s),k=(s.*member-q.*member)/max(.0001f,s.s-q.s);
    float u=sat((x-q.s)/d);
    return cubic(q.*member,q.*member+m*d/3.f,r.*member-k*d/3.f,r.*member,u);
   };
   return {spline(&K::w),spline(&K::r),spline(&K::z)};
 }
 static constexpr int N=644;
 Frame rig[N+1];
 float time=0,rest=0,turn=0,rise=0,thresh=0,twist=0,pre=0,fin=0,flex=0,kick=0,tailWait=0,bend=0;
 float pulseAt(float t)const{return sin((time-t)*46.f)*flash(time,t,.129f);}
 void articulate(float t){
  time=t;rest=ss(4.14f,4.39f,t);turn=ss(4.154f,4.425f,t);
  float air=sat((t-4.158f)/.242f);
  rise=51.7f*4.f*air*(1.f-air)+3.61f*pulse(t,4.445f,.045f,.073f);
  thresh=ss(4.4f,4.46f,t);
  float after=max(.0f,t-4.4f);
  float damp=t>=4.4f?sinf(after*55.f)*expf(-after*10.f):0.f;
  float lad=max(.0f,t-7.022f);
  float wrig=t>=7.022f?sin(lad*36.f)*expf(-lad*8.5f):.0f;
  pre=pulse(t,4.102f,.188f,.071f);
  fin=ss(1.87f,2.24f,t)+.37f*pulseAt(2.55f)+2.2f*flash(t,4.13f,.285f)+wrig;
  flex=.38f*pre+.72f*flash(t,4.165f,.064f)-1.29f*flash(t,4.286f,.057f)+.42f*flash(t,4.344f,.031f);
  kick=1.1f*wrig-.213f*flash(t,7.149f,.091f)+.144f*damp;
  tailWait=.05f*flash(t,.6f,.57f)+.13f*flash(t,2.46f,.48f);
  float yaw=-.107f+.303f*ss(4.096f,4.44f,t)-.039f*ss(7.029f,7.312f,t);
  float angle=-.122f-pi*turn+.21f*damp+.121f*rest+.051f*wrig+.28f*pre;
  V a;
  float base=-999.f,ds=160.f/N;
  for(int i=0;i<=N;i++){
   float x=ds*i,u=x/155.f;
   Cross c=anatomy(x);
   float v=ss(0,115,x);
   float breath=.051f*sin(t*4.15f+u*3.f)*(.61f+.47f*fin);
   float touch=max(2.24f,max(6.42f*ss(24.f,2.f,x),c.w*.974f));
   float h=touch+breath;
   float wave=ss(20,141,x);
   float bodyBend=ss(.0f,1.f,u);
   float localPitch=-.612f*flex*cosf(u*pi)
                   -.293f*kick*wave*sinf(5.4f*u-1.42f)-.064f*tailWait*wave;
   localPitch+=.099f*damp*sinf(u*5.97f-.37f);
   float yawNow=yaw+.105f*sinf(4.7f*u-.313f)+wave*(.28f*flex+wrig*.405f+.031f*tailWait);
   float roll=angle+.87f*flex*(u-.417f)+.27f*wrig*wave;
   float p=clamp(localPitch,-1.72f,1.72f);
   V d(cosf(yawNow)*cosf(p),sinf(p),sinf(yawNow)*cosf(p));
   if(i)a+=d*ds;
   V down(-d.y*cosf(yawNow),cosf(p),-d.y*sinf(yawNow));
   V wide=d.cross(down);
   rig[i]={a+V(0,-h,0),d,down*cosf(roll)+wide*sinf(roll),wide*cosf(roll)-down*sinf(roll)};
   float offset=c.z*rig[i].wide.y+sqrtf(sq(c.w*rig[i].down.y)+sq(c.r*rig[i].wide.y));
   base=max(base,rig[i].centre.y+offset);
  }
  // Transport around the centre of mass, take the instantaneous support
  // function of every body cross-section so it can never sink through oak.
  float targetX=-3.2f+13.76f*rest+1.32f*damp+2.12f*ss(7.04f,7.36f,t);
  float targetZ=.14f+9.f*rest+.56f*damp-.93f*wrig;
  float support=base-rig[275].centre.y;
  float ballistic=rise+9.42f+14.83f*ss(4.01f,4.16f,t)*(1.f-air);
  float offset=max(0.f,ballistic-support);
  V translate=V(targetX-rig[275].centre.x,-base-offset+.215f,targetZ-rig[275].centre.z);
  for(auto&f:rig)f.centre+=translate;
  bend=damp;
 }
 Frame at(float x)const{
  float u=clamp(x*N/160.f,0.f,N-.001f);int i=int(u);
  auto &a=rig[i],&b=rig[i+1];u-=i;
  return {mix(a.centre,b.centre,u),mix(a.axis,b.axis,u),mix(a.down,b.down,u),mix(a.wide,b.wide,u)};
 }
 float respiration()const{return .42f+.18f*sin(6.21f*time+.3f)+.27f*flash(time,2.71f,.43f)+.21f*flash(time,4.115f,.13f)+.19f*sin(21*time)*flash(time,4.54f,.22f);}
 static float gillX(float y){return 29.15f-.038f*sq(y+1.69f)-1.77f*ss(-4.f,-10.f,y)-.68f*ss(6.f,11.f,y)+.38f*ss(-2,2,y);}
 static float slit(float x){return 1.173f+.327f*x+.01151f*x*x+.318f*sin(.46f*x+.46f)+.387f*ss(7.f,13.f,x);}
 V surface(float x,float z,float side,float lift=0)const{
   auto f=at(x);Cross k=anatomy(x);
   float h=sqrtf(max(.01f,1.f-sq((z-k.z)/k.r)));
   float c=-side*(h*k.w+lift);
   return f.at(c,z,-.917f*ss(3.41f,.0f,x)*(.28f+.72f*h*h));
 }
 void skin(School& S)const{
  float t=time,b=respiration();
  S.panel(407,185,Tissue::flank,[&](float u,float v){
   // A beak with a continuous turned leading edge, and a rounded,
   // vanishing joint under the transparent rays of the tail.
   float x=-.83f+(133.5f+.83f)*u*(.5f+.5f*ss(0,.119f,u));
   float cap=min(0.f,x);x=max(x,.0f);
   float join=sqrtf(sat(1.f-sq(cap/.83f)));
   float a=(2.f*v-.5f)*pi,sa=sinf(a),ca=cosf(a);
   Cross m=anatomy(x);
   float z=m.z+m.r*sa*join;
   x-=ss(125.f,133.f,x)*(2.81f*sa*sa+.26f*sin(11*a));
   float side=ca>=0?1:-1;
   float r=m.w;
   float g=gillX(z);
   float ripples=.013f*sin(1.331f*x+.38f*z+2.8f*noise(x*.43f,z*.51f))+
        .032f*noise(1.2f*x,.72f*z)+.03f*noise(.48f*x+.138f*z,.93f*z);
   float k=ss(13,28,x)*ss(119,96,x);
   float bone=(.24f-.667f*gauss((x-g)*1.84f)+(.246f+.47f*b)*gauss((x-g+1.29f)*.813f))*ss(13,22,x)*ss(31.06f,28.87f,x);
   float eyeD=len(x-11.31f,z+1.36f);
   bone+=.329f*gauss((eyeD-4.443f)*1.872f)-.22f*gauss((eyeD-3.897f)*1.6f);
   bone+=.101f*gauss((z+6.6f-.091f*x)*2.51f)*gauss((x-10.221f)*.121f);
   bone+=.128f*gauss((z-2.43f-.091f*x)*2.42f)*gauss((x-11.31f)*.212f);
   bone+=.143f*gauss((z-5.18f-.22f*x+.04f*sq(x-12.73f))*2.42f)*gauss((x-17.5f)*.145f);
   bone+=.083f*gauss((x-18.42f-.467f*z+.047f*sq(z))*1.391f)*ss(9.f,-4.f,z);
   if(x<18){
     float gap=z-slit(x);
     bone+=(-.52f*gauss(gap*3.81f)+.16f*gauss((gap+.381f)*2.5f)+.234f*gauss((gap-.312f)*4.f))*ss(15.86f,10.2f,x);
   }
   float cheek=.423f*gauss((x-23.f)*.25f)*gauss((z+1.62f)*.141f);
   if(x<12.7f){
    float m=ss(.96f,1.59f,sa+.999f);
    z+=b*.54f*m*ss(12,1,x);x+=.13f*m*b;
   }
   float h=ca*(r+bone+cheek+k*ripples)*join;
   z=m.z+(z-m.z)*(.13f+.87f*ss(133.61f,130.41f,x));
   V p=at(x).at(-h,z,-.917f*ss(3.41f,.0f,x)*(1.f-.72f*join*sa*sa)+cap);
   return Tip(p,{x,z,a});
  });
  for(int side:{-1,1}){
   // A raised operculum over a separate narrow gill, lifted by a
   // fraction with each breath. The outer margin catches the light.
   S.panel(17,82,Tissue::cheek,[&](float u,float v){
     float z=-8.2f+17.9f*v,edge=gillX(z);
     float x=edge-(1.f-u)*mix(.56f,2.55f,sqrtf(max(.0f,sin(v*pi))));
     float wave=.034f*sin(.93f*z+1.51f*x)+.012f*cosf(5.2f*z);
     float lift=(-.23f*(1.f-u)+(.42f+.765f*b)*u+wave)*ss(0,.086f,v)*ss(1,.939f,v);
     V p=surface(x,z,side,lift);
     return Tip(p,{x,z,u});
   });
   S.panel(121,11,Tissue::lip,[&](float u,float v){
     float x=13.79f*u,z=slit(x)+(v-.5f)*((.24f+.83f*b)*ss(1,.23f,u)+.31f)+.052f*sin(17.51f*u)-.071f*sin(6.32f*u);
     z+=.066f*(v-.5f)*sin(24.f*u);
     V p=surface(x,z,side,.153f+.244f*sq(2.f*v-1.f)+.052f*sin(22*u)-.582f*ss(.72f,1.f,u));
     p+=at(x).axis*(-.513f*ss(.071f,0,u));
     return Tip(p,{x,z,v});
   });
   for(int outer=0;outer<=1;++outer){
     float R=outer?4.435f:4.024f;
     S.panel(91,18,outer?Tissue::socket:Tissue::iris,[&](float u,float v){
      float a=2.f*pi*u;
      float k=outer?.829f+.192f*v:.0001f+.9999f*v;
      float ecc=((outer?.024f:.006f)*cosf(5.f*a+.68f)+.021f*sin(3.f*a-.669f))*sq(k);
      float x=k*R*cosf(a)*(1.f+ecc),z=k*R*sinf(a)*(.951f+.44f*ecc);
      float elev=outer?.096f+.191f*sq(sinf(v*pi))+.063f*sinf(a*3.f+1.351f):.247f+1.104f*(1.f-sq(v));
      elev+=outer?.025f*sin(a*8.f-.581f):.003f*sin(a*3.f)*v*v;
      V p=surface(x+11.31f,z-1.36f,side,elev);
      return Tip(p,{x/R,z/R,(float)side});
     });
   }
  }
 }
 void fins(School& S)const{
  // Stroke each ray of a translucent comb of cartilage. Membranes flex
  // more at their tips than at their muscular insertion on the flank.
  auto floorLimit=[](V p){p.y=min(-.11f,p.y);return p;};
  float t=time,b=respiration();
  S.panel(52,128,Tissue::tail,[&](float u,float v){
    float s=v*2-1,sec=abs(s),q=ss(.0f,1.f,sec),vc=sec;
    float ray=sec+.034f*sin(8.1f*sec)*sq(sec);
    float irregular=.534f*sq(sin(54.97f*v))-.83f*gauss((v-.774f)*82.f)-.527f*sin(19.7f*v);
    irregular+=.37f*noise(41.f*v,27.3f)+.173f*noise(63.f*v,13.91f);
    float tip=ss(.904f,1.f,sec);
    float nose=136.16f+18.36f*powf(ray,1.19f)-16.74f*tip+irregular;
    float root=123.16f+.504f*cosf(v*7.5f);
    float x=mix(root,nose,u);
    float reach=ray*18.13f-3.86f*tip;
    float z=-1.58f+copysignf(mix(3.07f*ray,reach,u),s)+.66f*sq(u)*sin(v*pi);
    z+=.429f*sq(u)*cosf(1.33f+4.5f*v)+.284f*ss(.42f,1.f,u)*sin(3.4f*v+t*6.1f)*tailWait;
    float delta=.111f*sq(sin(v*19.f*pi))+.076f*cosf(38.69f*v);
    float sail=(.97f*sin(4.1f*v-.38f)+.69f*sin(11.f*v+1.1f))*(.81f*u+.17f)+delta;
    float lift=-.5f-1.32f*s-1.06f*tailWait*sinf(1.2f*t+3.f*v)+3.13f*kick;
    float h=sail+lift*u*u-.32f*(1.f-u);
    V p=at(x).at(h,z);
    return Tip(floorLimit(p),{u,v,s});
  });
  for(int dorsal=0;dorsal<=1;dorsal++){
    S.panel(32,75,dorsal?Tissue::dorsal:Tissue::pelvic,[&](float u,float v){
      float fold=.96f+.07f*tailWait+.08f*flex+.026f*sin(6.2f*t)*flash(t,2.314f,.32f);
      float x0=dorsal?54.72f+20.1f*v:92.49f+18.72f*v;
      float x=x0+u*(dorsal?8.68f+2.17f*(1-v):6.42f+1.72f*v);
      float w=dorsal?11.63f*(1.f-.83f*powf(v,.61f))+.58f+.86f*sin(v*9.1f):4.08f*(1.f-.56f*v);
      w*=ss(-.01f,.064f,v)*ss(1.12f,.97f,v);
      float ruffle=.261f*sq(cosf((dorsal?14:17)*pi*v))+.739f*noise(28.16f*v,1.02f);
      Cross c=anatomy(x);
      float z=c.z+(dorsal?-1.f:1.f)*(c.r-.69f+u*(w*fold+ruffle));
      float h=(u*(1.77f+sin(v*pi*2.02f)*.814f)+.094f*sinf(v*pi*29.2f))*(dorsal?-1.f:1.f);
      V p=at(x).at(h,z);
      return Tip(floorLimit(p),{u,v,(float)dorsal});
    });
  }
  for(int side:{-1,1}){
    S.panel(41,78,Tissue::pectoral,[&](float u,float v){
      float span=ss(.88f,.06f,v);
      float x=28.14f+2.16f*v-.37f*sinf(pi*v)+u*(9.61f+12.79f*span+.81f*sinf(8.1f*v)+.44f*sq(sin(13.f*pi*v)));
      x+=u*u*(.153f*noise(37.1f*v,2.f)-.614f*gauss((v-.611f)*81.04f));
      float z=4.44f+v*3.219f+u*(v*1.28f+1.96f)-sin(2.8f*u)*1.279f;
      float lift=.126f+.46f*sq(1-u)+.097f*sin(v*38.4f)-.61f*ss(.072f,.0f,u);
      lift+=u*(.53f+.56f*b+(.19f+.37f*fin)*sin(t*7.46f+u*2.42f))+u*sq(1.f-v)*1.053f;
      V p=surface(x,z,side,lift);
      return Tip(floorLimit(p),{u,v,(float)side});
    });
    // Paired ventral vanes set into muscle, with one folded under
    // the belly. The upper one trails across the lower silver plate.
    S.panel(28,56,Tissue::pelvic,[&](float u,float v){
      float x0=60.18f+3.41f*v-.46f*sin(pi*v);
      float x=x0+u*(13.66f-4.66f*v+.243f*sin(15.f*pi*v)+.67f*sin(3.84f*v));
      auto base=anatomy(x0);
      float z0=base.r+base.z-3.34f+1.21f*v;
      float root=base.w*sqrtf(sat(1-sq((z0-base.z)/base.r)));
      float raised=sat(.5f+side*(.5f-turn));
      float flare=(.64f+raised*.39f+.49f*ss(3,45,rise));
      float depth=u*(1.79f+3.17f*v+.18f*noise(v*34.f,u*3))*flare;
      float z=z0+depth-.66f*sin(u*pi);
      float h=-side*(root-.196f+.17f*sinf(v*43.3f)-.76f*u+1.17f*sinf(u*pi)+.42f*flex*u);
      // In the jump the paired fins fold flat as the trunk rolls.
      // At grazing incidence attach each ray to the instantaneous
      // cross-section, even on the outside of the spinal curve.
      float fold=ss(8.f,45.f,rise);
      if(fold>0){
        auto cross=anatomy(x);
        float tucked=min(z0+u*(.47f+1.23f*v)-.42f*sin(u*pi),cross.z+cross.r-.244f);
        float guide=cross.w*sqrtf(max(.006f,1.f-sq((tucked-cross.z)/cross.r)));
        float free=.11f*sinf(v*47.3f)-.217f+ss(.0f,.31f,u)*(.497f+.31f*u+.13f*flex);
        h=mix(h,-side*(guide+free),fold);
        z=mix(z,tucked,fold);
      }
      return Tip(floorLimit(at(x).at(h,z)),{u,v,float(side)});
    });
  }
 }
 static void kelp(School& S,float t){
   V a(28.51f,-.61f,-37.83f),b(65.69f,-1.26f,-54.81f),c(89.71f,-.33f,-23.12f),d(109.32f,-1.1f,-43.75f);
   for(int f=0;f<3;f++){
    S.panel(150,18,Tissue::weed,[&](float u,float v){
      float s=2.f*v-1.f;
      float x=f==0?u:f==1?.57f*u+.43f:.35f*u+.54f;
      V p=lerp4(a,b,c,d,x);
      V r=lerp4(a,b,c,d,x+.001f)-lerp4(a,b,c,d,x-.001f);
      V wide=V(-r.z,0,r.x).unit();
      float split=f==0?0.f:(f==1?-1.f:1.f)*(10.31f*u+u*3.47f*sin(3.8f*u));
      float swell=f==0?(.73f+2.71f*ss(.17f,.39f,u))*ss(1.01f,.91f,u):(2.79f+1.02f*sinf(u*4.88f))*ss(.03f,.28f,u)*ss(1.09f,.86f,u);
      float fringe=.19f*noise(u*86.f,f*2.11f)+.15f*sin(91.27f*u);
      float pitch=.86f*sin(16.31f*u+.27f*f)+1.037f*sin(8.7f*u);
      p+=wide*(split+s*(swell+fringe)*cosf(pitch));
      p.y-=.38f+.64f*sq(sinf(12.54f*x+.35f))+.61f*abs(s)+s*swell*sinf(pitch)-.32f*sq(s);
      p.y-=1.77f*sin(7.f*x-.89f)*sq(sin(5.6f*x));
      p.y=min(-.092f,p.y);
      p+=V(-.17f,0,-.93f)*(ss(4.46f,4.81f,t)*u);
      return Tip(p,{u,v,float(f)});
    });
   }
 }
 void compose(School& s,float t){
   s.skin.clear();articulate(t);skin(s);fins(s);kelp(s,t);
 }
};
} // namespace brine
