void World::carve(){
 // Cherry block, end-grain sole, two small dovetailed cleats, a turned grip
 // and a narrow witness mark cut into both long sides by its owner.
 // The chamfer is scarred independently of the top surface. The wear is
 // deepest on the two corners that take the weight when set on its edge.
 auto& body=grid(928,11,PLATEN,[&](float u,float v){
   int i=lrintf(u*928),side=(i/232)%4,slot=i%232,j=lrintf(11*v);
   float hx=57.92f,hy=79.35f,c=1.49f;
   V corner((side==0||side==3)?hx-c:c-hx,side<2?hy-c:c-hy);
   float a=.5f*pi*(side+min(1.f,slot/12.f));
   float along=max(0.f,(slot-12)/220.f);
   if(side%2==0)corner.x*=1.f-2.f*along;else corner.y*=1.f-2.f*along;
   V axis(cosf(a),sinf(a));
   V flat=corner+axis*c;
   float chip=.043f+.16f*noise(flat.x*.21f,flat.y*.21f)
     +.58f*ss(.21f,.44f,noise(flat.x*.41f,flat.y*.4f)+.41f*noise(flat.x*1.5f,flat.y*1.34f))
     +.79f*gauss((flat.x-25.1f)/1.7f)*ss(75.f,78.f,flat.y)
     +.88f*gauss((flat.y+35.84f)/2.3f)*ss(-52.f,-57.f,flat.x)
     +.66f*ss(53.36f,58.1f,abs(flat.x))*ss(73.13f,78.71f,abs(flat.y));
   float t=ss(3,8,j);
   float drop=j<4?mix(2.24f,15.96f,j/3.f):15.96f+1.10f*sinf(t*.5f*pi);
   float edge=gauss((j-5.71f)/2.54f);
   drop-=chip*edge;
   V q=flat-axis*(1.1f*(1-cosf(t*.5f*pi))+.78f*chip*edge);
   if(j==9)q*=.957f;
   if(j==10)q*=.906f;
   if(j==11)q=V(0);
   q.z=j>=9?17.06f:drop;
   V oak=mix(hex(0x754324),hex(0xb77b45),sat(chip*edge*.66f+.16f*edge));
   return Vertex(q,oak,.142f+edge*.12f);
 });
 for(int j=9;j<=11;j++)for(int i=0;i<=928;i++)body.v[j*929+i].n=V(0,0,1);
 block({0,0,1.86f},115.61f,158.55f,2.91f,1.31f,.33f,0x452917,ENDGRAIN,.078f);
 // Real inked relief on the underside is obtained by differencing the very
 // same sheets. It comes into view as the hand levels the block.
 grid(234,331,ENDGRAIN,[&](float a,float b){
  float x=(a-.5f)*115.35f,y=(b-.5f)*158.32f;
  V empty=still[0].at(x-63.1f,y-2.7f),bird=still[1].at(x-63.1f,y-2.7f);
  float relief=ss(.039f,.093f,(bird-empty).len());
  float c=frac(.381f*x+1.1f*fb(.015f*y,.14f*x)+.67f*noise(.073f*x,.031f*y));
  float cut=.28f*ss(.02f,.17f,c)*ss(.94f,.70f,c);
  float z=1.95f-2.01f*relief+.095f*noise(1.4f*x,.96f*y)+(1-relief)*cut;
  return Vertex({x,y,z},mix(hex(0x925124),mix(bird,hex(0x120d0c),.21f),relief),.14f+.09f*relief);
 },true);
 for(int j:{-1,1}){
  block({0,j*64.13f,16.83f},116.12f,9.2f,3.73f,.88f,.53f,0x573319,ENDGRAIN,.142f);
  for(int k:{-1,1}){
   V p={k*45.03f,j*63.94f,20.52f};
   disc(p,2.63f,.14f,0x271509,ENDGRAIN,.075f);
   disc(p+V(0,0,.09f),2.21f,.18f,0xae6d35,ENDGRAIN,.032f);
  }
  V c={j*57.8f,0.f,11.41f};
  rod(c+V(0,.0f,-5.1f),c+V(0,.0f,4.51f),.54f,0xb7955a,ENDGRAIN,.08f);
  rod(c+V(0,.0f,4.51f),c+V(-3.72f*j,0,5.68f),.48f,0xc8a16a,ENDGRAIN,.071f);
  for(int q:{-1,1}){
   float x=53.58f*j,y=78.53f*q;
   rod({x,y,9.4f},{x-2.5f*j,y,11.6f},.31f,0x311610,ENDGRAIN,.096f);
  }
 }
 turn({0,0,17.04f},{{25.8f,0.f},{26.1f,.84f},{26.16f,1.83f},{25.4f,2.8f},{24.33f,3.1f},{24.01f,3.59f},{23.73f,4.f},{20.47f,4.73f},{17.33f,6.74f},{15.11f,8.39f},{13.41f,10.83f},{12.21f,13.12f},{12.13f,15.41f},{12.86f,17.57f},{15.61f,19.71f},{18.46f,21.19f},{21.81f,24.58f},{23.22f,28.05f},{23.37f,31.13f},{22.84f,33.51f},{21.43f,36.63f},{18.84f,39.18f},{14.62f,41.87f},{11.16f,43.1f},{8.74f,43.57f},{5.12f,43.96f},{.01f,44.2f}},
   0x542617,MARK,.231f,129);
 ring({0,0,19.96f},25.29f,.58f,0x31160d,MARK,.17f);
 ring({0,0,23.83f},17.76f,.97f,0x73461e,BRASS,.373f);
 ring({0,0,24.78f},16.85f,.29f,0xb38b48,BRASS,.28f);
 ring({0,0,37.52f},17.13f,.42f,0x31170e,MARK,.27f);
 // Shallow rounded nicks along the cherry block, darkened by every proof.
 Rng r(1831);
 for(int j=0;j<41;j++){
  float x=r(-55.f,54.f),y=r(-78.2f,78.2f),length=r(.91f,7.7f);
  float wid=r(.081f,.28f),end=r(-.41f,.51f);
  if(j%2)y=r(67,76.f)*(x>0?1:-1);
  wire(5,4,[&](float u){return V(x+u*end,y+u*length,17.075f+.08f*sin(pi*u));},wid,r()<.81f?0x341b0e:0xb27b43,ENDGRAIN,.054f);
 }
}
void World::grasp(V center,float shock,float grip,float near){
 int first=meshes.size();
 auto&m=meshes.emplace_back(carvedHand);
 float free=1.f-grip;
 for(int i=0;i<(int)m.v.size();i++){
   auto&v=m.v[i];auto p=v.rest;
   float finger=ss(32.f,-4.f,p.x);
   float thumb=ss(.14f,12.74f,p.y+.17f*(p.x+5.f)-.041f*(p.z-56.f));
   float loose=ss(41.f,-9.f,p.x);
   float index=ss(-28.f,-.4f,p.y)*(1-thumb);
   float spread=loose*free;
   // The pad lets go, the shaft tumbles, and the index hooks it again.
   float bend=ss(64.f,34.8f,p.z)*finger;
   v.p.y+=spread*(10.4f*thumb-7.59f*(1-thumb))-.43f*finger*shock;
   v.p.y+=free*bend*(1.65f*index-1.92f*thumb);
   v.p.x-=free*bend*(4.91f-4.7f*thumb)+spread*(6.7f-2.3f*thumb)+1.6f*finger*shock;
   v.p.z+=free*bend*(1.91f*thumb+3.16f*index)+shock*(.93f*finger+2.41f*index*finger)+spread*(9.5f+3.7f*index)-printPressure*1.38f;
 }
 cuff({72.f,6.5f,63.77f},.376f+.029f*shock,1.087f,.095f);
 apply(first,center+V(1.2f*shock+free*53.1f,-31.34f*free,48.6f*free),{-.26f*shock-4.7f*free,1.31f*shock+5.3f*free,10.6f+near*5.7f+shock*3.11f-7.13f*free});
}
void World::transfer(float f){
 float t1=encore?34.f:50.f,t2=encore?94.f:98.f;
 float start=ss(encore?-6.f:-3.f,encore?29.f:46.f,f);
 float plant=ss(t1-8.1f,t1+.1f,f);
 float up1=ss(encore?48.3f:62.17f,encore?61.f:80.f,f);
 float across=ss(encore?55.f:68.6f,encore?83.5f:98.3f,f);
 float rock1=ss(encore?61.f:69.1f,encore?81.f:95.8f,f);
 float lower2=ss(encore?81.4f:89.8f,t2+.04f,f);
 float pop=encore?0.f:ss(97.75f,99.76f,f)*(1-ss(100.f,102.38f,f));
 float b2=encore?0.f:gauss((f-102.2f)/1.48f);
 float broken=encore?0.f:ss(88.91f,99.51f,f)*(1-ss(103.34f,116.92f,f));
 float takeOff=ss(encore?107.51f:118.71f,encore?117.92f:132.f,f);
 float carry=ss(encore?110.5f:122.5f,encore?133.7f:150.65f,f);
 float panic=encore?0.f:gauss((f-92.91f)/7.31f);
 float contact=ss(t1-2.3f,t1+.5f,f)*(1-ss(t1+6.2f,t1+14.7f,f))
    +ss(t2-2.f,t2+.46f,f)*(1-ss(encore?101.f:109.f,encore?108.1f:119.f,f));
 float snap=gauss((f-t1-.61f)/1.79f)+1.4f*gauss((f-t2-.42f)/1.37f);
 float turnIn=slip?1-ss(8.5f,33.4f,f):0.f;
 float x=-63.1f+117.f*across+(1-start)*(encore?83.2f:122.61f)+carry*(encore?314.f:332.f);
 float y=-2.72f+(1-start)*(encore?53.41f:38.f)-sinf(pi*across)*(encore?6.5f:22.1f)+carry*(encore?75.f:105.f);
 if(slip){
   x+=12.19f*panic*(1-lower2)-.46f*pop;
   y+=22.71f*panic*(1-lower2)+.68f*pop;
 }
 float float1=(1-start)*(encore?84.f:91.f)+13.51f*(1-plant);
 float travel=sin(pi*across);
 // The failed grip supports the block for just long enough to carry it
 // over the second patch of paper. Once clear, let it fall and bounce.
 float drop=encore?lower2:.18f*ss(90.1f,95.76f,f)+.82f*sq(sat((f-94.24f)/3.76f));
 float lift=(encore?28.8f:47.71f)*up1*(1-drop);
 float z=deck-.14f+float1+lift+5.12f*travel+4.74f*pop+takeOff*73.f+carry*43.f;
 float level1=ss(t1-16.f,t1-1.31f,f);
 float ax=(encore?15.31f:46.66f)*(1-start)+3.46f*(1-level1)+(encore?2.46f:7.93f)*travel+15.61f*panic*(1-lower2)+17.3f*carry;
 float ay=(encore?16.41f:24.17f)*(1-start)+3.71f*(1-level1)+(encore?-3.81f:-12.6f)*travel+3.69f*pop-17.6f*carry;
 float az=(encore?-3.12f:-11.73f)*(1-start)+(encore?2.18f:-7.64f)*travel-8.44f*panic*(1-lower2)+14.79f*carry;
 ax+=turnIn*36.74f; ay-=23.76f*turnIn;az-=8.34f*turnIn;
 float tap=.81f*expf(-.47f*max(0.f,f-t2))*sin(max(0.f,f-t2)*2.21f);
 az+=tap*.33f;
 z=max(z,deck-.27f+abs(sinf(ax*deg))*78.28f+abs(sinf(ay*deg))*55.21f);
 page=f<t1?0:(f<t2?1:2);
 printPressure=contact; int k=meshes.size();meshes.insert(meshes.end(),carvedBlock.begin(),carvedBlock.end());
 float grip=1-.96f*broken;
 grasp({},.73f*panic-.18f*snap+.23f*pop,grip,across-.41f);
 apply(k,{x,y,z},{ax,ay,az});
 // The frame anticipates the first impression, is surprised by the second,
 // then settles on the lake. The reprise has none of that startled correction.
 float see=ss(encore?109.f:122.f,encore?139.f:168.f,f);
 float advance=ss(0,t1+3,f);
 float drift=ss(0.f,N-1.f,f);
 float follow=ss(encore?58:75,encore?95:108,f);
 float find=ss(encore?0:0,encore?14:28,f);
 float w=encore?mix(397.f,356.f,advance):mix(422.f,318.f,advance);
 w+=follow*(encore?11.f:31.5f);
 w=mix(w,encore?441.f:389.f,see);
 if(slip)w-=26.f*ss(152,191,f);
 float push=snap*(encore?.33f:1.f);
 w-=36.f*turnIn;
 V target=mix(V(12,5,13),V(-46.1f,-3.9f,22.9f),advance);
 target+=V((encore?67.f:83.83f)*follow,-6.2f*follow-1.29f*push,1.f*push);
 target=mix(target,V(-5.21f,-3.42f,5.72f),see);
 if(encore)target+=V(.71f,1.91f,-1.f);
 float hyper=ss(t2-6.2f,t2+7.1f,f)*(1-see);
 float angle=mix(encore?-18.43f:-29.51f,encore?-7.36f:-11.7f,drift);
 float sides=mix(encore?12.58f:-15.53f,encore?4.3f:-4.8f,drift);
 float roll=(encore?4.1f:-3.71f)*(1.0f-.69f*see)+.21f*push;
 target+=V(21.3f*turnIn,11.4f*turnIn,46.68f*turnIn);
 angle-=18.f*turnIn;
 cam.set(W,H,target,w,angle,sides,690.f+55.f*see,roll);
 V mark(x,y,z);
 V focal=mix(V(-62.f,-16.f,deck),mark+V(-6,-17,36),ss(0,32,f));
 focal=mix(focal,mark+V(0,0,1),turnIn);
 focal=mix(focal,V(11.6f,-31.f,deck),ss(encore?102.f:118.f,encore?121.f:140.f,f));
 focus=(cam.eye-focal).dot(cam.z);
 blur=(encore?.117f:.147f)-.029f*see-.032f*turnIn;
 exposureTarget=V(0,0,23);
 shadowRange=574.f;
 hero=mark;
 printPressure=contact;
}


// The signature is cut into a piece of mottled green sealstone, square to
// within three tenths of a millimetre. Cinnabar catches the pores at the heel.
void World::press(float f){
 V o(162.5f,97.5f,deck);
 page=f<52?3:4;
 float arrival=ss(2.f,37.72f,f),lower=ss(29.7f,51.88f,f);
 float touch=gauss((f-52.6f)/1.79f),lift=ss(72.7f,92.35f,f),out=ss(80.6f,103.27f,f);
 float press=ss(49.3f,55.8f,f)*(1-ss(68.71f,74.18f,f));
 float dab=ss(51.71f,56.4f,f)*(1-ss(67.14f,72.61f,f));
 float sway=.164f*sin(f*.32f)-.047f*sinf(f*.83f);
 float mid=ss(13.f,27.f,f)*(1-ss(39.8f,47.6f,f));
 float z=(1-arrival)*43.92f+(1-lower)*12.76f+lift*51.12f+out*26.f-.196f*press;
 float dx=(1-arrival)*44.16f-(1-lower)*3.27f+out*88.f+.39f*mid+sway*(1-lower);
 float dy=(1-arrival)*24.81f+(1-lower)*.87f+out*13.62f+sway*.37f*(1-lower);
 float ax=4.1f*(1-arrival)+1.6f*(1-lower)-.56f*dab+lift*8.17f+.17f*touch;
 float ay=-11.2f*(1-arrival)+1.4f*(1-lower)+.72f*dab*sinf((f-53)*.32f)+2.66f*lift;
 float az=-.035f/deg-6.9f*(1-arrival)+.44f*mid+.12f*press+out*13.76f;
 int first=meshes.size();
 block({0,0,.19f},18.26f,18.26f,44.03f,1.18f,.81f,0x24463f,STONE,.29f);
 block({0,0,.085f},18.21f,18.21f,1.47f,.54f,.079f,0x613327,STONE,.34f);
 block({0,0,-.125f},18.15f,18.15f,.54f,.63f,.07f,0x9e2414,SEALFACE,.34f);
 // The two inlaid brass lines are separated by dark natural stone.
 for(int j:{0,1}){
   float z=6.19f+1.21f*j;
   block({0,0,z},18.36f,18.37f,j==0?.39f:.18f,1.14f,.088f,0x9a6c36,BRASS,.63f);
 }
 // A pair of hand-cut, ink-dark channels, a bevel and an irregular filled vein.
 for(int j:{0,1}){
  block({0,0,37.8f+.92f*j},18.29f,18.29f,.31f,1.2f,.1f,0x122f2e,STONE,.18f);
 }
 block({0,0,42.6f},17.06f,17.06f,2.93f,1.61f,1.1f,0x3d5e4f,STONE,.27f);
 block({0,0,44.f},15.66f,10.11f,3.72f,2.41f,1.83f,0x305346,STONE,.27f);
 int top=meshes.size();
 ring({0,0,0},4.16f,1.82f,0x325443,STONE,.31f,51);
 apply(top,{0,.12f,47.52f},{90,0,0});
 Rng rr(78115);
 for(int i=0;i<82;i++){
  float x=rr(-8.82f,8.77f),height=rr(.18f,1.18f);
  float amount=rr(.07f,.24f);
  V p(x,9.134f,height);
  if(i%2)p=V(-9.14f,x,height);
  rod(p,p+V(rr(-.06f,.09f),rr(-.04f,.065f),rr(.06f,1.f)),amount,rr()<.82f?0x8f2716:0xbc351a,SEALFACE,.31f,5);
 }
 // Distinct silk strands sharing a moving, gravity-draped loop. The knot loses
 // momentum as the stone contacts paper, just before her thumb relaxes.
 float decay=max(0.f,f-51.8f);
 float settle=sinf(decay*.61f)*expf(-decay*.106f);
 float slack=4.76f*settle+1.63f*sin(.2f*f)*mid-4.69f*lift;
 V knot(-6.83f+.66f*slack,4.61f,50.41f-.93f*dab);
 for(int j=0;j<2;j++){
  wire(47,9,[&](float u){
   float a=pi*(2.12f*u+.61f*j);
   V d=V(0,.61f*j+u*2.8f,47.3f+3.1f*j);
   return mix(d,knot,u)+V(.83f*cosf(a)*u,3.1f*sinf(a),2.06f*sin(a));
  },.92f,j==0?0x6c1910:0x922316,CORD,.064f);
 }
 for(int i=-2;i<=2;i++){
  wire(28,6,[&](float u){float a=u*2*pi;return knot+V(i*.78f,sin(a)*2.04f,cos(a)*2.05f);},.52f,0x8f2414,CORD,.06f);
 }
 for(int j=0;j<2;j++){
  for(int k=0;k<3;k++){
   float a0=2*pi*k/3;
   wire(143,6,[&](float u){
    float a=u*2*pi;
    float wave=sinf(19.3f*a+a0);
    V pt(-2.3f-5.7f*sin(a)+slack*ss(.0f,.71f,u),-13.4f*sq(sinf(pi*u))+.73f*sin(2*a),-36.6f*sq(sin(pi*u))+2.67f*sinf(a));
    return knot+pt+V(.36f*wave-.8f*j,.33f*cosf(19.3f*a+a0)+1.1f*j,.16f*wave);
   },.43f,j?0x942413:0x781609,CORD,.092f);
  }
 }
 auto&m=meshes.emplace_back(carvedHand);
 for(auto&v:m.v){
   V p=v.rest;
   float tip=ss(22.f,-3.f,p.x),thumb=ss(.7f,13.f,p.y);
   float seat=ss(43.f,15.f,p.z);
   float pickup=ss(67.f,77.f,f);
   v.p.z-=1.72f*press+.59f*touch+tip*(.41f-.66f*pickup);
   v.p.y+=tip*(1.4f*mid-.83f*press)*(2*thumb-1);
   v.p.x+=tip*(-.72f*press+.19f*mid)+.22f*sway;
   if(thumb*seat*tip>.04f)v.color*=1.f+.087f*press*thumb;
 }
 cuff({71.57f,1.37f,46.94f},.33f,1.06f,.141f);
 apply(first,o+V(dx,dy,z),{ax,ay,az});
 float see=ss(68.3f,106.f,f),reveal=ss(79.31f,117.f,f),arc=ss(3.f,66.f,f);
 float width=mix(151.f,106.6f,arc)-14.6f*see;
 V target=mix(V(111.3f,88.9f,9.64f),o+V(-1.91f,-.41f,15.48f),ss(.0f,47.16f,f));
 target+=V(-3.1f*see,-2.6f*see, -14.18f*see-.19f*touch);
 cam.set(W,H,target,width,-53.1f+1.2f*arc+25.42f*reveal,-27.6f+5.5f*arc+14.f*see,321.f-40.f*arc,-5.f+3.3f*see+.041f*touch);
 V look=mix(V(77.33f,79.8f,deck),o+V(-7.8f,4.7f,6.32f+z*.56f),ss(1,26,f));
 look=mix(look,o+V(0,.0f,0),ss(43.1f,80.47f,f));
 focus=(cam.eye-look).dot(cam.z);
 // Follow the capillary stain on the thumbnail down to the red face.
 float gripPlane=ss(7.51f,22.42f,f)*(1-ss(31.1f,51.8f,f));
 V thumbPlane=o+V(dx-6.64f,dy+21.5f,z+33.7f);
 focus=mix(focus,(cam.eye-thumbPlane).dot(cam.z),gripPlane*.724f);
 blur=.378f-.137f*see;
 keyDir=V(-.96f,-.48f,.83f).unit();
 fillDir=V(-.17f,.54f,.84f).unit();
 exposureTarget=o+V(0,0,1);
 shadowRange=211.f;
 printPressure=press;hero=o;
}
