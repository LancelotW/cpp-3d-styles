#pragma once
// Lacquered, quarter-sawn oak and a shallow splash of seawater. The floor
// has two specular interfaces: a dark, rubbed varnish under the brine,
// and a sharply reflecting skin with a pulled-up edge over the liquid.
namespace brine {
constexpr float waterX=1360.f,waterZ=745.f;
constexpr float dripX=-60.f,dripZ=23.4f;
inline float join(float a,float b,float r){
  float v=max(.0f,r-abs(a-b));return min(a,b)-v*v*(.25f/r);
}
struct Sample {
 V oak;
 float gx,gy,gloss,d,dx,dz;
};
struct Lagoon {
 static constexpr int W=1840,H=1472;
 static constexpr float unit=4.f;
 vector<Sample> board;
 vector<V> wall;
 vector<V> matte;
 static constexpr int mw=1780,mh=1256;
 V photo(float x,float y,bool dry)const{
    float p=x-511.f,q=y-1047.f;
    p=clamp(p,0.f,mw-1.01f);q=clamp(q,0.f,mh-1.01f);
    int i=int(p),j=int(q),k=i+j*mw;p-=i;q-=j;
    auto& pic=dry?matte:wall;
    return mix(mix(pic[k],pic[k+1],p),mix(pic[k+mw],pic[k+mw+1],p),q);
 }
 void mirrorRoom(Gallery& g){
   if(!wall.empty())return;
   // Shoot the actual sleeping painting and its ornate frame once from
   // the reflection side. Never keep rendered pictures as input files.
   Cues picture;picture.setup("morning",0,1192,894);
   picture.t=102;picture.sec=102.;picture.dawn=1.f;
   picture.inPicture=false;
   picture.cam.set(1192,894,{1000,750},2040);
   g.c=picture;g.light.set(picture);
   g.frame.prepare(false);g.label.make();
   g.pane.draw(picture);
   V view=V(-.08f,.691f,.719f).unit();
   wall.resize(mw*mh);
   for(int j=0;j<mh;j++)for(int i=0;i<mw;i++){
    V q=V(float(i)+511.f,float(j)+1047.f);
    V c;
    float z=g.frame.height(q.x,q.y);
    if(z>Gilt::Void+3){
      q.z=z;c=g.gilt(q,view,.46f);
      c*=1.29f;
    }
    else if(q.y<=1500.f&&q.x<=2000.f){
     c=square(g.pane.image.at(q.x,q.y))*V(1.04f,.917f,.721f);
    }else{
      q.z=backZ;c=g.light.wall(q);
      if(abs(q.x-1000)<186.f&&abs(q.y-1860)<58)c=g.label.surface(g.light,q,view,c);
    }
    wall[i+j*mw]=c;
   }
   // Desilver the specular image on the worn varnish.
   matte=wall;
   vector<V> temporary(mw*mh);
   auto filter=[&](int span,bool horizontal){
     int stride=horizontal?1:mw,rows=horizontal?mh:mw,n=horizontal?mw:mh;
     for(int j=0;j<rows;j++){
      int a=horizontal?j*mw:j;
      V s;
      for(int i=-span;i<=span;i++)s+=matte[a+stride*max(0,i)];
      for(int i=0;i<n;i++){
        temporary[a+i*stride]=s/float(2*span+1);
        s+=matte[a+min(n-1,i+span+1)*stride]-matte[a+max(0,i-span)*stride];
      }
     }
     matte.swap(temporary);
   };
   filter(6,true);filter(6,false);filter(14,true);filter(16,false);
 }
 static float footprint(float x,float z){
   float d=(len((x+6.4f)*.00838f,(z+.041f*x-1.24f)*.0171f)-1.f)*53.f;
   auto add=[&](float x0,float z0,float rx,float rz,float tilt,float r){
     float u=x-x0,v=z-z0;
     d=join(d,(len((u-tilt*v)/rx,(v+tilt*u)/rz)-1.f)*min(rx,rz),r);
   };
   add(65,-28,46,25,.103f,17.f);
   add(120,-20,23,14,.24f,8.5f);
   add(91,20,27,27,-.04f,7.7f);
   add(7,50,45,21,.43f,12.f);
   add(-91,31,24,13,-.38f,12.f);
   add(-114,2,24,28,.71f,7.2f);
   add(-77,-42,32,21,.23f,13.3f);
   add(-106,-46,16,7.3f,-.44f,9.1f);
   add(-16,-58,39,12,.16f,9.f);
   add(52,-65,21,11,-.07f,7.02f);
   d+=10.6f*fb(x*.0349f+39.2f,z*.0341f-16.f)+3.27f*noise(x*.097f,z*.092f);
   d+=.557f*noise(x*.269f,z*.283f)+.317f*noise(x*.66f,z*.73f);
   return d;
 }
 void woodwork(){
  if(!board.empty())return;
  board.resize(W*H);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
    float x=(i-W*.5f)/unit,z=(j-H*.5f)/unit;
    V point=V(x+waterX,0,z+waterZ);
    auto item=Gallery::wood(point,.149f);
    auto& a=board[i+j*W];
    float dust=grainHash(i,j)-.5f;
    // Slender scratches, open pores and the bow in the fibres are all
    // fixed to the boards, and remain under the moving reflected image.
    float A=.70710678f*(point.x+point.z)+71.f,B=.70710678f*(point.z-point.x)-114.f;
    if((int(floorf(A/87)+floorf(B/87))+16384)%14>=7)swap(A,B);
    float root=.132f*noise(A*.19f,B*.833f)+noise(A*.053f,B*.117f);
    float pore=ss(.267f,.495f,noise(A*.851f,7.81f*B+3.58f*root)+dust*.097f);
    float scratch=ss(.382f,.488f,noise(.083f*A,13.8f*B-.34f*A))*ss(.45f,.009f,noise(.034f*A,.03f*B));
    float torn=ss(.26f,.54f,noise(.417f*A,4.394f*B-.231f*root))*ss(-.237f,.28f,noise(.314f*B,.047f*A));
    float rift=.071f*sin(B*28.f+.76f*root)+.237f*noise(.41f*A,B*3.4f+root)+.103f*noise(.18f*A,B*4.68f+root*.81f);
    a.oak=item.base*(.824f+.119f*dust-.42f*pore+.54f*scratch-.367f*torn+rift);
    a.gx=item.n.x*1.6f+.0039f*pore-.0036f*scratch;
    a.gy=item.n.z*1.3f-.0041f*pore-.0032f*torn;
    a.gloss=item.gloss*(.877f+.077f*dust+.163f*root);
    a.d=footprint(x,z);
   }
   // Separate spatters and satellites from thrown water.
   Rng seq(42389);
   for(int k=0;k<348;k++){
     float t=seq(-pi,pi);
     float x=seq(99,167)*cosf(t),z=seq(47,106)*sinf(t);
     float r=.231f+powf(seq(),4.12f)*3.92f;
     if(k<14){r+=1.84f;x+=seq(-14,14);z+=seq(-11,11);}
     int mx=roundf(x*unit+W*.5f),my=roundf(z*unit+H*.5f);
     int R=ceilf(unit*(2.1f*r+2.17f));
     float aspect=seq(.61f,1.162f),bias=seq(-.251f,.251f);
     for(int j=max(2,my-R);j<min(H-2,my+R);j++)
      for(int i=max(2,mx-R);i<min(W-2,mx+R);i++){
       auto &a=board[i+j*W];
       float u=(i-W*.5f)/unit-x,v=(j-H*.5f)/unit-z;
       float q=len(u+bias*v,v/aspect)-r;
       a.d=join(a.d,q,min(.51f,.29f*r));
      }
   }
   for(int j=1;j<H-1;j++)for(int i=1;i<W-1;i++){
     int k=i+j*W;
     V a=V(board[k+1].d-board[k-1].d,board[k+W].d-board[k-W].d).unit();
     board[k].dx=a.x;board[k].dz=a.y;
   }
 }
 void prep(Gallery& g){mirrorRoom(g);woodwork();}
 Sample lookup(V p)const{
   float a=clamp(p.x*unit+W*.5f,1.f,W-2.001f),b=clamp(p.z*unit+H*.5f,1.f,H-2.001f);
   int i=int(a),j=int(b),k=i+j*W;a-=i;b-=j;
   auto interpolate=[](const Sample& A,const Sample& B,float t){
     return Sample{mix(A.oak,B.oak,t),mix(A.gx,B.gx,t),mix(A.gy,B.gy,t),mix(A.gloss,B.gloss,t),
       mix(A.d,B.d,t),mix(A.dx,B.dx,t),mix(A.dz,B.dz,t)};
   };
   return interpolate(interpolate(board[k],board[k+1],a),interpolate(board[k+W],board[k+W+1],a),b);
 }
 V reflected(V p,V r,bool dry)const{
   if(r.z>-.071f)return windows(r,dry?.087f:.012f);
   float length=-(p.z+waterZ-62.f)/r.z;
   float U=p.x+waterX+length*r.x,V0=floorY+length*r.y;
   if(U<542||U>2256||V0<1096){
     float amount=min({ss(544,728,U),ss(2240,2104,U),ss(986,1247,V0)});
     return mix(windows(r,.032f)*.47f,photo(U,V0,dry),amount);
   }
   if(V0>floorY)return hex(0x3b2618);
   return photo(U,V0,dry);
 }
 struct Disturbance{
   float time;
   struct Impact {V centre;float duration,age,speed,attenuation,extent,scale,repeats,initial;};
   vector<Impact> active;
   explicit Disturbance(float t):time(t){
    auto stir=[&](float moment,V q,float mag,float wave,float speed,float life,float extent,float initial=0.f){
      float a=t-moment;
      if(a<0||a>life)return;
      active.push_back({q,life,a,speed,mag*expf(-3.66f*a/life)*ss(.0f,.056f,a)*ss(life,life*.774f,a),extent,wave,2*pi/wave,initial});
    };
    stir(1.293f,{-45,0,1},.0081f,10.2f,87.f,.62f,.9f);
    stir(1.85f,{dripX,0,dripZ},.198f,11.85f,144.f,1.12f,1.f);
    stir(1.965f,{dripX,0,dripZ},.118f,6.42f,105.f,.94f,1.f);
    stir(2.093f,{dripX+8,0,dripZ+2},.061f,5.85f,115.f,.73f,1.f);
    stir(4.054f,{-1,0,3},.074f,9.2f,116.f,.77f,.58f,8.f);
    stir(4.164f,{69,0,1},.127f,8.3f,137.f,.79f,1.17f,3.f);
    stir(4.4f,{18,0,8},.268f,16.88f,137.f,1.31f,.39f,5.f);
    stir(4.426f,{-29,0,9},.211f,12.12f,137.f,1.08f,.71f,3.1f);
    stir(4.492f,{74,0,29},.142f,8.6f,121.f,.92f,1.f);
    stir(4.641f,{11,0,-11},.051f,7.41f,126.f,.84f,.71f);
    stir(7.069f,{63,0,25},.069f,9.21f,124.f,.84f,1.f);
    stir(7.175f,{43,0,19},.101f,6.83f,114.f,.74f,.79f);
   }
   V slope(V p)const{
     V n;
     for(auto& a:active){
       V delta=p-a.centre;delta.x*=a.extent;
       float radius=max(.02f,len(delta.x,delta.z));
       float q=radius-a.initial-a.age*a.speed;
       if(abs(q)>a.scale*2.5f)continue;
       float f=a.attenuation*gauss(q/(a.scale*1.09f))*sinf(a.repeats*q+.4f);
       n+=delta*(f/radius);
     }
     return n;
   }
 };
 struct Glass{
   int w=0,h=0;
   vector<V> c;
   vector<float> a;
   void form(const Exposure& ghost,const Material& tint){
     w=ghost.w;h=ghost.h;c.resize(w*h);a.resize(w*h);
     V lens=ghost.cam.origin;lens.y=-lens.y;
     for(int i=0;i<w*h;i++){
       auto& f=ghost.shot[i];
       if(f.type==Tissue::none||f.type==Tissue::crown){c[i]=V(0);a[i]=0;continue;}
       c[i]=tint.finish(f,(lens-f.p).unit(),V(.033f,.026f,.022f),true);a[i]=1.f;
     }
     // A trace of angular diffusion in the wet varnish is most apparent
     // where the animal and its dark reflected contour almost meet.
     auto seed=c;auto mask=a;
     for(int j=1;j<h-1;j++)for(int i=1;i<w-1;i++){
       int p=i+j*w;
       c[p]=seed[p]*.448f+(seed[p-1]+seed[p+1]+seed[p-w]+seed[p+w])*.138f;
       a[p]=mask[p]*.448f+(mask[p-1]+mask[p+1]+mask[p-w]+mask[p+w])*.138f;
     }
   }
   V over(V other,float x,float y)const{
     x=x*.5f-.25f;y=y*.5f-.25f;
     if(x<0||y<0||x>=w-1||y>=h-1)return other;
     int i=int(x),j=int(y),k=i+j*w;x-=i;y-=j;
     float alpha=mix(mix(a[k],a[k+1],x),mix(a[k+w],a[k+w+1],x),y);
     if(alpha<.001f)return other;
     V col=mix(mix(c[k],c[k+1],x),mix(c[k+w],c[k+w+1],x),y);
     return other*(1.f-alpha)+col;
   }
 } ghost;
 void paint(Picture& pic,const Camera& cam,const Swim& swim,const Penumbra& shade,const Penumbra& broad){
  float t=swim.time;
  Disturbance surf(t);
  float off=ss(.0f,47.f,swim.rise);
  float inv=1.f/cam.scale;
  for(int j=0;j<pic.h;j++)for(int i=0;i<pic.w;i++){
    int k=i+j*pic.w;
    V D=cam.ray(i,j);
    float depth=-(cam.origin.y+.47f)/D.y;
    V p=cam.origin+D*depth;
    auto s=lookup(p);
    V v=-D.unit();
    float wet=ss(.228f+.28f*inv,-.119f-.38f*inv,s.d);
    float contact=0.f,wick=0,skin=0;
    V rip;
    if(wet>.001f){
      float corner=expf(-sq((s.d+.249f)/.741f));
      rip=V(s.dx,0,s.dz)*(corner*.252f)+surf.slope(p);
      V field=broad.ridge(p);
      float caustic=.144f+.017f*sin(.987f*p.x+1.49f*p.z)+.014f*noise(p.x*1.65f,p.z*1.013f);
      rip.x-=field.x*caustic;rip.z-=field.z*caustic;
      wick=gauss((field.y-.32f)*13.78f)*ss(.069f,.26f,len(field.x,field.z));
      skin=gauss((field.y-.43f)*5.3f);
      rip.x+=.00109f*noise(.099f*p.x,.14f*p.z)+.00065f*noise(.314f*p.x+.16f*t,.56f*p.z);
      rip.z+=.00133f*noise(.21f*p.x,.121f*p.z)+.00079f*noise(.753f*p.x,.35f*p.z-.17f*t);
      contact=corner;
    }
    float uv=p.z+.345f*p.x;
    float sash=ss(-135,-65,uv)*ss(104,46,uv);
    float mullion=1.f-.48f*gauss((p.x+.634f*p.z-81.f)*.051f)-.34f*gauss((p.x+.55f*p.z+108.f)*.076f);
    float split=p.x+.713f*p.z;
    float bar=ss(-134.f,-59.f,split)*ss(103.f,45.f,split);
    float light=.147f+.969f*sash*mullion*(.41f+.729f*bar);
    float ns=shade.cover(p),ao=broad.cover(p)*(1-.88f*off);
    V key=V(1.032f,.747f,.49f)*(light*(1.f-.89f*ns));
    V sky=V(.077f,.126f,.242f)*(.78f+.311f*ss(-76.f,79.f,p.z));
    // The puddle darkens the wood and loses the reflected grain.
    V ground=s.oak*(sky+key*.74f)*(1.f-wet*.34f);
    V wax=V(s.gx,-1,s.gy).unit();
    V r=reflect(-v,wax);
    V dry=reflected(p,r,true)*max(0.f,s.gloss)*(.134f+.23f*pow5(1.f-sat(-v.y)));
    dry+=V(.0067f,.0091f,.011f)*(.37f+.77f*s.gloss);
    V color=ground+dry;
    if(wet>.001f){
      V n=V(rip.x,-1.f,rip.z).unit();
      V R=reflect(-v,n);
      float facing=sat(v.dot(n));
      V refl=reflected(p,R,false);
      float offset=(13.f+swim.rise)*cam.scale*1.82f;
      refl=ghost.over(refl,i+rip.x*offset,j+rip.z*offset+cam.scale*(cam.Y.y*.999f+skin*.51f));
      float f0=.179f+.881f*pow5(1.f-facing);
      V bright=V(.811f,.947f,1.071f)*(.136f*gauss((R.y+.49f)*6.21f)*gauss((R.x+.52f)*4.32f));
      float stream=expf(166.3f*(R.dot(V(.288f,-.645f,-.708f).unit())-1.f));
      V brine=ground*.806f+refl*f0+bright+V(.981f,.942f,.751f)*(.153f*stream+.004f*light);
      float rim=ss(.724f,.172f,abs(s.d+.439f));
      brine+=V(.864f,.891f,.937f)*rim*(.014f+.181f*sq(max(.0f,s.dx*.46f-s.dz*.83f)));
      brine*=1.f-.51f*gauss((s.d-.03f)*2.93f);
      brine*=1.f-.182f*skin;
      float capillary=.048f+.31f*sat((R.x+.319f)*1.54f)+.13f*noise(p.x*2.1f,p.z*.341f);
      brine+=V(.85f,.903f,.978f)*(max(.0f,capillary)*wick);
      color=mix(color,brine,wet);
    }
    // Thin fractures of window light along the capillary ridge.
    float lightbar=ss(-161,-106,split)*ss(-39,-77,split);
    float beam=gauss((p.z-.343f*p.x+81.f)*.025f);
    float slip=gauss((p.x-61.f+p.z*.552f)*.059f);
    color+=V(.121f,.186f,.254f)*(beam*(.21f+.641f*lightbar)*(.26f+.67f*s.gloss)*(1.f-.74f*wet));
    color+=V(.121f,.089f,.047f)*slip*(.406f-.257f*wet)*ss(-99,-12,p.z);
    color*=1.f-.638f*ao;
    pic.rgb[k]=color;pic.z[k]=depth;
  }
 }
};
} // namespace brine
