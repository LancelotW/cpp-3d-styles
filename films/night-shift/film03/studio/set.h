// Workshop: worn bench, ink, blind registration guides and an open basket
// of beautifully ruined earlier impressions. The basket is actually plaited.
void World::props(){
 Rng r(8471);
 grid(6,5,FLOOR,[&](float a,float b){return Vertex(V(-2400+4500*a,-1800+3400*b,-382),hex(0x2f2219));});
 block({287,17,-52},1022,835,49,4.8f,2.2f,0x29190e,TIMBER,.084f);
 for(int i=0;i<7;i++){
  float y=-372.f+i*119.f;
  block({286.f,y,-11.f},1017,118.32f+r(-.34f,.28f),9.4f+r(-.1f,.08f),1.52f,.92f,0x6d4021,TIMBER,.091f);
 }
 // Scratches, thin varnish flakes and the shadows left by knots.
 for(int i=0;i<165;i++){
  V o(r(-220,326),r(-270,267),-1.40f);
  float a=r(-1.1f,1.2f),d=r(9.f,53.f),s=r(.032f,.21f);
  if(r()<.76f)a*=.12f;
  wire(4,5,[&](float u){return o+V(u*d,sinf(5*u)*.28f,0).rot(a);},s,r()<.61f?0x37200f:0x8c5934,TIMBER,.08f);
 }
 // Laminated registration board and the ink-dark kento cut into its right lip.
 block({0,0,-3.0f},427.7f,295.7f,3.62f,2.4f,.81f,0x68452b,ATELIER,.044f);
 block({0,0,-.16f},423.6f,291.7f,3.1f,1.56f,.67f,0x9a643b,ATELIER,.079f);
 block({0,0,2.87f},398.5f,268.f,.37f,.7f,.098f,0xb09a72,FELT,.025f);
 block({196.83f,113.f,2.85f},2.63f,34.79f,1.32f,.29f,.19f,0x251712,TIMBER,.057f);
 block({181.42f,131.79f,2.85f},33.55f,3.23f,1.27f,.21f,.17f,0x311914,TIMBER,.057f);
 block({-122.7f,131.8f,2.85f},37.26f,2.85f,1.31f,.24f,.15f,0x342012,TIMBER,.042f);
 // Shallow glazed bowls. The second one holds an uneven bed of lip-red paste.
 auto bowl=[&](V o,float radius,int enamel,int tint,bool strong){
  float R=radius;
  turn(o,{{.45f*R,0.f},{.51f*R,.3f},{.52f*R,2.0f},{.63f*R,3.1f},{.84f*R,6.5f},{.96f*R,10.3f},{1.f*R,14.67f},{1.f*R,16.68f},{.976f*R,17.36f},{.923f*R,17.32f},{.9f*R,16.63f},{.85f*R,13.46f},{.71f*R,9.22f},{.5f*R,6.61f},{.025f*R,5.8f}},enamel,HORN,.32f,165);
  ring(o+V(0,0,17.2f),R*.954f,.52f,strong?0x72411e:0x836e4d,LACQUER,.31f);
  if(strong)ring(o+V(0,0,16.73f),R*.901f,.47f,0x534433,LACQUER,.29f);
  grid(175,40,strong?INK:WATER,[&](float u,float v){
   float a=u*2*pi,x=.862f*R*v*cosf(a),y=.862f*R*v*sinf(a);
   float h=13.61f+1.67f*powf(v,26.f)+(strong?1.47f*fb(x*.37f,y*.58f)-1.55f*gauss(sdrect(x+1.3f,y-1.6f,8.9f,8.37f,.27f)/2):.08f*fb(x*.39f,y*.2f));
   return Vertex(o+V(x,y,h),hex(tint),strong?.15f:.67f,1-.51f*v*v*v*v);
  });
  for(int i=0;i<(strong?8:16);i++){
   float a=r(-.3f,3.3f);
   V c=V(cosf(a),sinf(a));
   disc(o+c*(R*.939f)+V(0,0,17.42f),r(.2f,1.2f),r(.11f,.25f),tint,INK,.1f,.03f,11);
  }
 };
 bowl({-141,-208,-1.28f},54,0x504431,0x100e13,false);
 bowl({253,-26,-1.33f},35.2f,0xd2bb89,0x9a170b,true);
 // Rinsed indigo linen rag under the little paste lid.
 grid(68,115,CLOTH,[&](float u,float v){
  float x=107*u-53.5f,y=189*v-94.5f;
  float z=2.2f+4.7f*ss(.29f,.0f,u)+2.3f*sinf(.18f*x+.051f*y)+1.1f*fb(.13f*x,.03f*y);
  return Vertex(V(284,133,1)+V(x,y,z).rot(.13f),hex(0x21303b),.055f);
 });
 disc({270,69,6},34.8f,6.8f,0x371b10,LACQUER,.275f);
 ring({270,69,13},31.54f,.4f,0xb28b4b,BRASS,.38f);
 ring({270,69,13},29.76f,.33f,0xab874e,BRASS,.38f);
 // Brush rest and two ink-carrying brushes. Individual tapering wet hairs.
 block({61,-181,-2},23.6f,68,10,3.6f,2.25f,0x2c2018,LACQUER,.18f,-.13f);
 for(int i=0;i<2;i++){
  V o(-61.f+13.f*i,-186.f+20.f*i,9.6f+2.7f*i);
  float skew=-.046f-.066f*i;
  int k=meshes.size();float R=5.5f+1.1f*i;
  turn({},{{R*.072f,-42.f},{R*.38f,-31.4f},{R*.74f,-20.1f},{R,-8.3f},{R*.95f,-.1f}},0x201d19,HORN,.22f,53);
  for(int n=0;n<27;n++){
   float a=r(0,pi*2),jiggle=r(-1.6f,1.6f),len=r(34.1f,43.1f);
   wire(12,4,[&](float t){float rad=(R+jiggle)*powf(1.01f-t,.57f);return V(cosf(a)*rad+sinf(t*1.25f)*t*t*jiggle,sinf(a)*rad,-.78f-t*len);},r(.052f,.19f),r()<.13f?0x86613b:0x241b14,HORN,.15f);
  }
  disc({0,0,-3.62f},R*1.065f,17.14f,0x211a13,LACQUER,.285f);
  disc({0,0,12.81f},R*.936f,175.f,0xbb8248,BAMBOO,.141f);
  disc({0,0,179.3f},R*.988f,15.42f,0x241b14,LACQUER,.231f);
  for(int j=0;j<2;j++)ring({0,0,13.1f+j*1.1f},R*.98f,.29f,0x9d7043,BRASS,.2f);
  apply(k,o,{0,89.95f,skew/deg});
 }
}

void World::scrapBin(){
 Rng rng(7331);
 V b=basin;
 disc(b+V(0,0,-250),160,4.7f,0x2c1c11,WICKER,.16f);
 auto bandpos=[&](float a,float z,float r){
  float rx=207.f+z*.218f+r+1.4f*sinf(7*a+.02f*z)+.93f*sinf(15*a);
  return b+V(cosf(a)*rx,sinf(a)*rx*.952f,1.41f*sinf(a*4)+z);
 };
 const int teeth=93;
 for(int i=0;i<teeth;i++){
  float angle=2*pi*i/teeth;
  wire(41,7,[&](float s){
   return bandpos(angle+.036f*s+.0051f*sinf(9*s+angle),-249.f+248.8f*s,1.46f*cosf(s*24*pi));
  },2.68f,0x925321,WICKER,.173f);
 }
 for(int j=0;j<32;j++){
  float z=-243.f+7.43f*j;
  float stain=rng(.66f,1.08f);
  grid(558,5,WICKER,[&](float u,float v){
   float a=u*2*pi;
   float l=cosf((a-.036f*(1+z/249))*teeth*.5f+pi*j);
   float r=2.68f*l+.64f*gauss((v-.51f)/.32f);
   V p=bandpos(a,z+(v-.5f)*7.48f,r);
   return Vertex(p,hex(0x976133)*(stain*(.82f+.18f*sinf(v*pi))),.13f,.8f);
  });
 }
 for(int i=0;i<3;i++)wire(380,11,[&](float s){return bandpos(s*2*pi,-i*5.7f,i==0?.0f:i==1?2.45f:-1.7f);},i==0?4.97f:3.7f,0xb5814f,WICKER,.12f);
 for(int j=0;j<45;j++){
  float a=2*pi*j/45;
  for(int q=-1;q<2;q++)wire(22,6,[&](float s){
   float t=s*2*pi;
   return bandpos(a+.0087f*q+.0068f*s,-5.54f-10.1f*sinf(t),6.87f*cosf(t));
  },1.15f,0x83592d,WICKER,.088f);
 }
 // Folded proof fragments in depth, each sampled from the same edition.
 for(int i=0;i<19;i++){
  float d=rng(32,163),a=rng(-pi,pi),roll=rng(-pi,pi);
  float width=rng(64,128),height=rng(108,178);
  float x0=rng(-189,131-width*.5f),y0=rng(-123,110-height*.5f);
  float crease=rng(.23f,.78f),tip=rng(-.34f,.52f),crinkle=rng(18,46);
  float z=-202+i*6.94f;
  auto&m=grid(27,34,DEBRIS,[&](float u,float v){
   float x=(u-.5f)*width,y=(v-.5f)*height;
   float p=(u-crease)+.19f*v;
   float h=abs(p)*crinkle+tip*y+5.2f*sin(4*v+2*u)+1.62f*fb(.09f*x,.092f*y);
   float deckle=ss(.88f,1.f,u);
   x+=deckle*(8.f*fb(i, .11f*y)+.3f*noise(x,y));
   V q=V(x,y,h).rot(roll)+V(cosf(a),sinf(a))*d;
   float norm=q.xy().len();
   if(norm>164){float off=norm-164; q.z+=off*.76f; q.x*=164/norm; q.y*=164/norm;}
   q.z+=z;
   float pack=q.z+73.f-17.f*ss(97.f,171.f,norm);
   q.z-=.43f*(sqrtf(pack*pack+15.f)+pack);
   return Vertex(b+q,hex(0xe6cfa9),.017f,.77f);
  });
  for(int y=0;y<=m.ny;y++)for(int x=0;x<=m.nx;x++){
   auto&v=m.v[y*(m.nx+1)+x];v.rest=V(x0+width*x/m.nx,y0+height*y/m.ny,i%4==0?1:0);
  }
 }
}
