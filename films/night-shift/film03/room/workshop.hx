#pragma once
#include "papers.hx"
constexpr V sunVector{-.682f,.314f,.972f};
const V sunny=unit(sunVector);
struct Furniture{
 Geometry &g;
 Rnd r{719357};
 Mat mwood(float m=1,Kind k=WOOD){
  return Mat{k,mix(rgb(0x34251e),rgb(0x945b33),r.r(.17f,.9f))*m,r.f()};
 }
 Mat oak(float x=1,Kind k=WOOD){
  return Mat{k,mix(rgb(0x75452d),rgb(0xe1a554),r.r(.08f,.81f))*x,r.f()};
 }
 void board(V center,V half,Mat mat,float yaw=0){g.box(center,half,mat,yaw);}
 void pot(V p,float radius,float H,Mat material,float base,float belly,float lip,int n=27){
  vector<Geometry::Stem> v;
  float lean=r.r(-.04f,.04f);
  for(int i=0;i<=15;i++){
   float q=i/15.f;
   float h=mix(base,belly,s(q*1.38f));
   h=mix(h,lip,ss(.55f,.97f,q));
   h+=.043f*bell((q-.953f)*37);
   h+=.015f*sinf(i*8.35f+lean*254.f);
   v.push_back({p+Y*(q*H)+Z*(lean*q*radius),radius*h});
  }
  if(n>12){
   v.push_back({p+Y*(H+.0007f),radius*(lip-.057f)});
   v.push_back({p+Y*H*.72f,radius*min(lip-.08f,belly-.12f)});
   v.push_back({p+Y*H*.151f,radius*max(.03f,base-.11f)});
  }
  // Wheel throwing keeps the vertical axis fixed even at the inverted inner rim.
  vector<Vert> ring(n+1);float salt=r.r(-6,6);
  for(int i=0;i<v.size();i++){
   auto& b=v[i];auto& lo=v[max(0,i-1)];auto& hi=v[min(i+1,int(v.size()-1))];
   float dy=hi.p.y-lo.p.y,dr=hi.r-lo.r;
   Vert left,old;
   for(int j=0;j<=n;j++){
    float f=j/float(n),a=f*TAU;
    V axis=polar(a);
    V pos=b.p+axis*(b.r*(1+.013f*sinf(3*a+salt)+.0094f*cosf(5*a+salt*.3f)));
    pos.y+=.0012f*sinf(a*2+salt)+.00056f*cosf(8*a+salt*3.2f);
    Vert at{pos,unit(axis*dy-Y*dr),{f,i/15.f}};
    if(i&&j)g.quad(old,ring[j],at,left,i==16?Mat{BRASS,0xb5884f,r.f()}:material);
    old=ring[j];ring[j]=at;left=at;
   }
  }
  g.ell(p+Y*(H*.804f),{radius*(lip-.061f),H*.03f,radius*(lip-.061f)},{INK,0x150f0c},n);
 }
 void roundBowl(V p,float rad,float height,U glaze){
  pot(p,rad,height,{PORCELAIN,glaze,r.f()},.446f,1.f,1,34);
  g.ell(p+Y*height*.94f,{rad*.949f,.0012f,rad*.943f},{INK,0x121a21,r.f()},40);
 }
 void brushes(V p,float rad,float height,U glaze,int n){
  pot(p,rad,height,{PORCELAIN,glaze,r.f()},.784f,.95f,.964f);
  for(int i=0;i<n;i++){
   float L=r.r(.20f,.388f),thick=r.r(.0035f,.00665f);
   V d=unit(Y+X*(r.pm()*.268f)+Z*(r.pm()*.22f));
   V a=p+V{.16f*r.pm(),0,.16f*r.pm()}*rad+Y*.027f,b=a+d*L;
   g.stick(a,b,thick,{AXLE,r.test(.2f)?0x342522u:0xbb8650u,r.f()},9,thick*.84f);
   g.stick(b-d*.029f,b,thick*1.075f,{BRASS,r.test(.47f)?0xb58443u:0x49312bu,r.f()},11);
   g.stick(b,b+d*.015f,thick*1.12f,{BRISTLE,0x432a24,r.f()},10,thick*1.256f);
   g.stick(b+d*.013f,b+d*r.r(.025f,.047f),thick*1.246f,{BRISTLE,0x2d1712,r.f()},10,.00013f);
   for(int l=0;l<4;l++){
    float h=r.r(0,.013f);
    V c=b+d*h;
    g.stick(c+X*(thick*.6f),c+d*r.r(.017f,.031f)+X*(thick*1.39f),.000288f,{BRISTLE,0x533f2c,r.f()},3,.00003f);
   }
  }
 }
 void stack(V p,float w,float d,float h,bool open){
  int n=std::clamp(int(h/.0037f),4,48);
  float yaw=r.r(-.083f,.081f);
  V col=mix(rgb(0x948061),rgb(0xe3caa5),r.f());
  for(int i=0;i<n;i++){
   float a=(i+.51f)/n;
   V q=p+Y*(a*h)+X*r.r(-.0038f,.0033f)+Z*r.r(-.002f,.002f);
   board(q,{w,h*1.023f/n,d},{GRAIN,col*r.r(.84f,1.19f),r.f()},yaw+r.r(-.018f,.017f));
  }
  if(open){
   V c=p+Y*(h+.007f);
   board(c,{w*1.028f,.013f,d*1.021f},mwood(.79f),yaw);
   for(int k:{-1,1})
    g.box(c+orient(X*(w*k*.326f)+Y*.01f,yaw),{.011f,.009f,d*1.1f},{CORD,0xbca479,r.f()},yaw);
  }
 }
 void shoji(V o,float W,float H,float angle,bool paper,bool ornate=false){
  V u=orient(X,angle),z=orient(Z,angle);
  auto panel=[&](float x,float y,float shift,float w,float h,float depth,Mat m){
   board(o+u*x+Y*y+z*shift,{w,h,depth},m,angle);
  };
  if(paper)panel(0,0,0,W-.01f,H-.01f,.0027f,{SHOJI,0xf1d5aa,r.f()});
  int v=ornate?6:4,h=ornate?12:8;
  for(int j=1;j<v;j++)panel(W*(float(j)/v-.5f),0,-.016f,.0139f,H,.021f,mwood(1.2f));
  for(int j=1;j<h;j++)panel(0,H*(float(j)/h-.5f),-.016f,W,.011f,.021f,mwood(1.187f));
  for(int j:{-1,1}){
   panel(j*(W*.5f-.016f),0,-.023f,.034f,H,.061f,mwood());
   panel(0,j*(H*.5f-.023f),-.023f,W,.051f,.063f,mwood());
   panel(j*(W*.5f-.039f),0,-.024f,.009f,H,.042f,oak(.79f));
   panel(0,j*(H*.5f-.044f),-.024f,W,.011f,.049f,oak(.708f));
  }
 }
 void alcove(){
  // Sediment-darkened mud, planks and ranma above the sliding screens.
  for(int i:{-1,1}){
   float x=2.549f*i;
   board({x,.413f,.041f},{.097f,.875f,3.7f},mwood(.71f));
   board({x,2.741f,.041f},{.097f,.743f,3.7f},mwood(.61f));
   board({x,2.419f,.041f},{.216f,.105f,3.7f},mwood(.83f));
   board({x,.861f,.041f},{.218f,.085f,3.7f},mwood(.71f));
  }
  board({0,2.935f,.47f},{5.218f,.174f,3.7f},mwood(.56f));
  board({0,2.987f,1.717f},{5.28f,.276f,.13f},mwood(.81f));
  board({0,-.034f,.413f},{5.286f,.092f,4.92f},mwood(.49f));
  board({0,.351f,1.879f},{5.4f,1.033f,.071f},mwood(.391f));
  for(int i=-8;i<=8;i++){
   V q{i*.31f,.44f,1.818f};
   board(q,{.308f,.896f,.046f},mwood(.766f));
  }
  for(int i=-2;i<=2;i++){
   float x=1.015f*i;
   shoji({x,1.625f,1.802f},1.015f,1.529f,0,i>=0||i== -2);
   shoji({x,2.64f,1.799f},1.015f,.502f,0,true);
  }
  for(int i:{-1,1}){
   float x=2.54f*i;
   for(int k=0;k<5;k++){
    V p{x,1.625f,1.28f-1.02f*k};
    shoji(p,1.02f,1.529f,1.5708f,true);
   }
   board({x,1.625f,-.548f},{.09f,3.26f,.147f},mwood());
   board({x,1.625f,.682f},{.099f,3.26f,.134f},mwood());
  }
  for(int i=-2;i<=3;i++){
   float x=i*1.015f-.5075f;
   board({x,1.54f,1.704f},{.079f,3.07f,.149f},mwood(.69f));
   board({x,1.54f,1.618f},{.045f,3.07f,.024f},mwood(1.014f));
  }
  for(float q:{.828f,2.384f,2.874f}){
   board({0,q,1.714f},{5.11f,.079f,.261f},mwood());
   board({0,q-.039f,1.626f},{5.11f,.018f,.151f},oak(.87f));
  }
  for(int i=0;i<5;i++)
   board({0,2.646f,-.81f+.567f*i},{5.41f,.162f,.137f},mwood(.72f));
  // Sliding aside one shoji panel, leaving a narrow shadow groove at its leading edge.
  shoji({.636f,1.631f,1.592f},1.041f,1.488f,0,true,true);
  for(int i=0;i<3;i++)board({0,.878f+i*.008f,1.617f+i*.028f},{5.09f,.012f,.137f},oak(.711f));
 }
 void drawers(float x,float y,float z,int cols,int rows,float width,float height){
  float w=width/cols,h=height/rows;
  board({x,y+height*.5f,z},{width+.047f,height+.033f,.397f},mwood(.625f));
  for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
   V p{x+((i+.5f)-cols*.5f)*w,y+(j+.5f)*h,z-.207f};
   float out=r.test(.113f)?r.r(.037f,.153f):r.r(.002f,.012f);
   p.z-=out;
   Mat dark=mwood(.8f);
   board(p+Z*out*.5f,{w-.006f,h-.005f,.019f+out},dark);
   board(p,{w-.016f,h-.014f,.027f},mwood());
   g.ell(p-Z*.016f,{.021f,.014f,.0025f},{BRASS,0x4d331f,r.f()},13);
   g.stick(p-Z*.014f,p-Z*.027f,.0063f,{BRASS,0x7b4a28,r.f()},9);
   g.ell(p-Z*.028f,{.009f,.009f,.0069f},{BRASS,0x895b2a,r.f()},15);
   if(r.test(.63f))board(p-X*(w*.319f)+Y*(.153f*h)-Z*.014f,{w*.199f,.025f,.00057f},{GRAIN,0xd0b387,r.f()},r.pm()*.006f);
  }
  board({x,y+height+.025f,z-.031f},{width+.081f,.04f,.516f},mwood(.897f));
 }
 #include "scraps.hx"
 void bench(){
  float T=.846f;
  for(int j=0;j<6;j++){
   board({-.125f,T-.044f,.122f+.163f*j},{3.31f,.088f,.1625f},oak(.936f,CHEST));
   if(j==0)board({-.124f,T-.006f,.0364f},{3.33f,.0083f,.009f},oak(.69f));
  }
  for(int i:{-1,1})for(int j:{-1,1})board({-.12f+i*1.5f,.394f,.56f+j*.353f},{.143f,.795f,.103f},mwood(.78f));
  board({-.14f,T-.143f,.144f},{3.202f,.153f,.055f},mwood(.81f));
  stack({.631f,T,.417f},.389f,.26f,.048f,false);
  stack({-.626f,T,.214f},.39f,.26f,.035f,true);
  stack({-1.395f,T,.748f},.384f,.242f,.131f,true);
  brushes({.898f,T,.723f},.052f,.171f,0x132935,17);
  brushes({-.73f,T,.596f},.061f,.148f,0x4f6163,13);
  brushes({.25f,T,.832f},.047f,.138f,0x856648,10);
  roundBowl({.181f,T,.277f},.102f,.044f,0x333122);
  roundBowl({.145f,T,.576f},.083f,.034f,0x131c21);
  pot({.459f,T+.006f,.144f},.047f,.019f,{PORCELAIN,0x7b2a12,r.f()},.92f,1,1,32);
  g.ell({.459f,T+.025f,.144f},{.043f,.0034f,.043f},{RED,0xdb3520,r.f()},30);
  board({.383f,T+.034f,.11f},{.023f,.054f,.023f},{PORCELAIN,0x283643,r.f()},.113f);
  board({.383f,T+.056f,.11f},{.024f,.0037f,.024f},{BRASS,0xbd924b,r.f()},.113f);
  V handle={.367f,T+.012f,.374f};V axis=unit(X*.334f+Z*.049f);
  g.stick(handle-axis*.092f,handle+axis*.137f,.0071f,{AXLE,0xcd995a,r.f()},18,.0049f);
  g.stick(handle-axis*.131f,handle-axis*.087f,.0079f,{SOOT,0x241a13,r.f()},18,.007f);
  g.stick(handle-axis*.165f,handle-axis*.127f,.0011f,{BRISTLE,0x201b1c,r.f()},17,.0079f);
  board({.314f,T+.005f,.367f},{.009f,.01f,.042f},{SOOT,0x281c24,r.f()});
  board({-.205f,T+.013f,.361f},{.423f,.026f,.288f},oak(.81f,CHEST),.037f);
  station();
  for(int i=0;i<4;i++){
   V p={-.59f,.861f,.411f+i*.016f};
   V d=unit(X*.35f+Z*r.r(-.14f,.22f));
   g.stick(p,p+d*.24f,.005f,{AXLE,0x845232,r.f()},9);
   g.stick(p+d*.24f,p+d*.279f,.007f,{BRISTLE,0x2a130d,r.f()},10,.00027f);
  }
  drawers(1.479f,.02f,1.118f,4,6,1.68f,1.22f);
  for(int i=0;i<3;i++){
   stack({1.106f+i*.402f,1.284f,1.114f},.342f,.267f,r.r(.042f,.217f),true);
  }
  pot({.804f,1.282f,1.063f},.091f,.195f,{PORCELAIN,0x252625,r.f()},.54f,1,.396f);
  drawers(-2.03f,.014f,1.072f,2,7,.842f,1.32f);
  brushes({-2.052f,1.382f,1.079f},.0694f,.156f,0x35211c,12);
 }
 #include "winter.hx"
 void orchard(){
  latticeSnow();
  // A tile ridge and pockets of compacted snow, the spring bourgeons still closed.
  board({-1,.613f,5.031f},{8.6f,1.208f,.447f},{BARK,0x3d2623,r.f()});
  for(int i=-45;i<45;i++){
   float x=i*.109f;
   float dr=.063f*x+.165f;
   g.stick({x,1.753f+dr,6.03f},{x,1.214f+dr,4.154f},.058f,{TILE,0x474240,r.f()},8);
   g.stick({x,1.859f+dr,6.015f},{x,1.326f+dr,4.130f},r.r(.082f,.121f),{SNOW,0xd4e4e7,r.f()},9);
   g.ell({x,1.242f+dr,4.126f},{.061f,.061f,.044f},{TILE,0x3a3836,r.f()},10);
  }
  V a{-1.91f,.02f,3.46f};
  vector<Geometry::Stem> v;
  for(int j=0;j<10;j++){float f=j/9.f;v.push_back({a+Y*(f*3.69f)+X*(.116f*N(14,f*4)+f*.77f),.098f-.075f*f});}
  g.tube(v,{BARK,0x36251d,r.f()},14,.137f);
  for(int j=3;j<10;j++){
   for(int k:{-1,1}){
    V o=v[j].p,dir=unit(X*float(k)+Y*r.r(.01f,.551f)+Z*r.pm()*.63f);
    vector<Geometry::Stem> limb,cap;
    float L=r.r(.644f,1.525f),thick=r.r(.012f,.026f);
    for(int n=0;n<=8;n++){
     float u=n/8.f;
     V p=o+dir*(L*u)+Y*(.262f*sq(u)+.053f*r.pm()*u);
     limb.push_back({p,thick*(1-.93f*u)});
     cap.push_back({p+Y*(thick*(1.61f-u)),thick*1.46f*(1-u)});
    }
    g.tube(limb,{BARK,0x402f25,r.f()},7,.13f);
    g.tube(cap,{SNOW,0xf1ede8,r.f()},7,.13f);
    for(int n=2;n<8;n++){
     V start=limb[n].p;
     for(int t=0;t<3;t++){
      V tip=start+V{r.pm()*.162f,r.r(.081f,.355f),r.pm()*.229f};
      g.curve(start,start+Y*.093f,tip-Y*.152f,tip,.005f,.00075f,{BARK,0x201515,r.f()},5,4,.11f);
      g.ell(tip,{.0028f,.005f,.0029f},{BARK,0x542617,r.f()},7);
     }
    }
   }
  }
 }
 void make(){alcove();bench();orchard();}
};
