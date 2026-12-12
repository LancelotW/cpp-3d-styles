// Interior prop studies. The basket is built of woven reeds. Individual fibres seat
// at the edge of the selvage of the cloth, where it slips over the bench.
void basket(V p,float R,float H){
 const int n=47;
 auto pos=[&](float a,float v,float dr){
  float rr=R*(.749f+.235f*v+.058f*sinf(v*PI));
  float tilt=1+.026f*sinf(3*a+.41f)+.011f*sinf(7*a)+.0131f*N(cosf(a)*3,sinf(a)*3);
  float h=v*H*(1+.029f*sinf(3*a+.68f)+.014f*cosf(a*8));
  V q=polar(a)*(rr*tilt+dr);q.z*=.821f;
  return p+q+Y*h;
 };
 for(int i=0;i<n;i++){
  float a=i*TAU/n;
  vector<Geometry::Stem> stem;
  for(int k=0;k<=8;k++)stem.push_back({pos(a,k/8.f,0),.0021f});
  g.tube(stem,{STRAW,0x956232,r.f()},5,.027f);
 }
 for(int line=0;line<25;line++){
  float u=(line+.5f)/25;
  float alpha=r.r(.71f,1.07f);Mat mat{STRAW,rgb(0xc39051)*alpha,r.f()};
  V last1,last2;
  for(int i=0;i<=n*3;i++){
   float a=i*TAU/(n*3);
   float dr=(line%2==1?1:-1)*.00307f*cosf((i+1)*PI/3.f);
   V bottom=pos(a,u-.022f,dr),top=pos(a,u+.0217f,dr+.0004f);
   if(i>0)g.quad(last1,bottom,top,last2,mat);
   last1=bottom;last2=top;
  }
 }
 for(int side:{-1,0,1}){
  vector<Geometry::Stem> rim;
  for(int i=0;i<=144;i++){
   float angle=i*TAU/144;
   V q=pos(angle,1,.002f+.003f*side)+Y*(.0051f*side);
   rim.push_back({q,.00481f});
  }
  g.tube(rim,{STRAW,0xc99656,r.f()},9,.023f);
 }
 for(int i=0;i<84;i++){
  float a=i*TAU/84.f;
  g.stick(pos(a,.938f,.007f),pos(a+.012f,1.062f,.0062f),.00186f,{STRAW,rgb(0xae7843)*r.r(.591f,1.08f),r.f()},5);
 }
 for(int j=0;j<11;j++){
  float a=r.r(0,TAU),yaw=r.r(0,TAU);
  V center=p+Y*(H*r.r(.674f,.996f))+polar(a)*(R*r.r(0,.52f));
  float w=r.r(.056f,.142f),d=r.r(.075f,.164f),depth=r.r(.024f,.071f);
  float twist=r.pm()*.34f,q=r.r(.03f,.6f);
  Mat mat{SCRAPS,0xedd8b2,float(j)};
  auto scrap=[&](float u,float v){
   V delta{(u-.5f)*w,depth*(.582f*sinf(u*5.83f+3*j+v*.61f)+twist*cosf(9.4f*v))+(v-.5f)*.102f,(v-.5f)*d};
   delta.x+=.0047f*N(21.41f*v,j)*ss(.78f,1.f,u);
   delta.y+=.009f*N(6*u+11*j,7*v);
   return Vert{center+orient(delta,yaw),unit(Y+polar(yaw)*(.711f*cosf(5.83f*u+3*j))),{q+.411f*u,.018f+.728f*v}};
  };
  for(int i=0;i<13;i++)for(int k=0;k<14;k++)g.quad(scrap(i/13.f,k/14.f),scrap((i+1)/13.f,k/14.f),scrap((i+1)/13.f,(k+1)/14.f),scrap(i/13.f,(k+1)/14.f),mat);
 }
}
void rag(){
 auto point=[&](float a,float b){
  float x=.306f+a*.236f;
  float h=.846f+.0038f;
  float s=b*.411f-.145f+.018f*a+.006f*sinf(a*9);
  float folds=.40f*sinf(a*17.21f+.5f*b)+.31f*sinf(a*39.1f+b*1.72f)+.17f*cosf(a*43.2f-b*5.42f)+.34f*N(6*a,3*b);
  float sag=max(0.f,-s);
  float z=.0232f+max(s,.0f);
  float arch=ss(.15f,.04f,b);
  float roll=ss(-.016f,.013f,s);
  float r=ss(.122f,.022f,s);
  z+=r*(.0075f*folds-.008f);
  h-=sag+.00089f*r;
  h+=roll*(.0024f+.0036f*folds)+.017f*arch*N(a*5.24f,6.713f);
  x+=sag*(.116f*folds-.08f)+.0018f*N(a*17,7.14f*b);
  V p{x,h,z};return p;
 };
 auto vert=[&](float a,float b){
  V p=point(a,b);
  return Vert{p,unit(cross(point(a,b+.0043f)-p,point(a+.0043f,b)-p)),{a,b}};
 };
 for(int i=0;i<64;i++){
  float a=i/64.f,b=(i+1)/64.f;
  for(int j=0;j<42;j++)g.quad(vert(a,j/42.f),vert(a,(j+1)/42.f),vert(b,(j+1)/42.f),vert(b,j/42.f),{LINEN,0x1a3849,1.f});
  for(int j=0;j<3;j++){
   V v=point(r.r(a,b),0);
   g.stick(v,v+V{r.pm()*.0037f,-r.r(.005f,.017f),r.pm()*.0041f},.00061f,{HEMP,0x5d696b,r.f()},3,.00021f);
  }
 }
}
void rolls(V p,V along,float L,int count){
 along=unit(along);V side=unit(cross(Y,along));
 for(int i=0;i<count;i++){
  float a=r.r(-.073f,.072f),length=L*r.r(.793f,1.083f),radius=r.r(.017f,.0267f);
  V v=rotate(along,Y,a);
  V start=p+side*(.049f*(i%3))+Y*(radius+.044f*(i/3))-v*(length*.5f);
  if(i>=3)start+=side*.028f;
  V end=start+v*length;
  g.stick(start,end,radius,{GRAIN,0xddc397,r.f()},24);
  for(int c:{-1,1}){
   V base=c==1?end:start;
   for(int q=0;q<3;q++){
    V center=base-v*(c*.0016f*q);
    vector<Geometry::Stem> ring;
    for(int j=0;j<=24;j++){float t=j*TAU/24.f;ring.push_back({center+(Y*sinf(t)+side*cosf(t))*(radius-.0047f*q),.0019f});}
    g.tube(ring,{GRAIN,0xe0c39c,r.f()},6,.013f);
   }
   for(int b=0;b<2;b++){
    V center=mix(start,end,.5f+c*.251f)+v*(.0037f*b);
    vector<Geometry::Stem> loop;
    for(int j=0;j<=23;j++){
     float t=j*TAU/23.f;
     loop.push_back({center+(Y*sinf(t)+side*cosf(t))*(radius+.00071f),.00156f});
    }
    g.tube(loop,{STRAW,i%2?0x8b3525u:0x71573fu,r.f()},6,.023f);
   }
  }
 }
}
void waiting(){
 V center{-.205f,.87358f,.361f};
 float angle=.037f;
 auto v=[&](float u,float b){
  V delta{(u-.5f)*.389f,.0005f*N(13.2f*u,12*b)+.0067f*ss(.036f,0,u)+.0041f*ss(.012f,0,b),( .5f-b)*.259f};
  delta.y+=.00069f*sinf(u*63)+.00027f*cosf(b*48);
  return Vert{center+orient(delta,angle),Y,{u,b}};
 };
 for(int i=0;i<33;i++)for(int j=0;j<23;j++){
  float a=i/33.f,b=(i+1)/33.f,c=j/23.f,d=(j+1)/23.f;
  g.quad(v(a,c),v(b,c),v(b,d),v(a,d),{PROOF,0xe8dac3});
 }
}
void station(){
 basket({-1.164f,.846f,.263f},.193f,.188f);
 rag();
 rolls({-.9934f,.849f,.578f},X,.285f,5);
 rolls({1.256f,.848f,.131f},X,.433f,3);
 waiting();
 // The baren handle and two carving chisels are still on the bench.
 V p={-.192f,.851f,.746f};
 pot(p,.061f,.016f,{SOOT,0x581e12,r.f()},.94f,1.f,.91f);
 g.curve(p-X*.038f+Y*.014f,p-X*.046f+Y*.074f,p+X*.037f+Y*.078f,p+X*.037f+Y*.014f,.012f,.012f,{BINDING,0x936133,r.f()},19,8,.23f);
 for(int i=0;i<3;i++){
  V a={.763f+.029f*i,.854f,.074f+.021f*i};V d=unit(X+Z*(.321f-i*.047f));
  g.stick(a,a+d*.137f,.009f,{AXLE,0x67381e,r.f()},13,.0062f);
  g.stick(a+d*.118f,a+d*.165f,.0049f,{BRASS,0xa17d54,r.f()},8,.0032f);
  g.stick(a+d*.165f,a+d*.215f,.0032f,{SOOT,0x342f29,r.f()},8,.0054f);
 }
}
