constexpr float deck=3.64f;
float deckle(float p,int seed){
 float amp=noise(.811f*p,seed*.527f)+.73f*noise(2.115f*p,seed*.344f)+.53f*noise(.148f*p,seed*7.f);
 return .53f*amp+.22f*noise(.045f*p,seed+3.7f);
}
float ripX(float y){
 return 13.2f*noise(.021f*y,7.0412f)+3.4f*noise(.066f*y,11.2f)+1.66f*noise(.42f*y,5.17f)+.85f*noise(1.2f*y,4.36f)+.55f*noise(2.77f*y,19.73f)+.022f*y-1.8f;
}
void World::proof(){
 auto&m=grid(172,120,PAPER,[&](float a,float b){
  float x=(a-.5f)*390,y=(b-.5f)*260;
  float margin=ss(.8f,1.f,max(abs(x)/195.f,abs(y)/130.f));
  float z=deck+.074f*noise(.044f*x,.051f*y)+.026f*noise(.35f*x,.43f*y)+margin*.35f*fb(x*.04f,y*.05f)+.47f*sq(margin)*ss(-135,145,x-y);
  return Vertex(V(x+ss(190,195,abs(x))*deckle(y,5+(x<0)),y+ss(124,130,abs(y))*deckle(x,1+(y<0)),z),hex(0xeadfc0),.018f);
 });
 for(auto&v:m.v)v.rest=V(v.p.x,v.p.y,20);
 // Fine uncut paper threads running off the two near edges.
 Rng r(6298);
 for(int side:{0,1})for(int i=0;i<98;i++){
  float a=r(-1,1);V p=side?V(194.85f,a*130,deck):V(a*195,129.81f,deck+.03f);
  float w=r(.11f,1.42f),wiggle=r(-1.7f,1.5f),s=r(.024f,.064f);
  wire(4,3,[&](float u){return p+V(u*w,wiggle*u+.27f*sinf(4*u),.08f*ss(0,1,u)).rot(side?0:pi*.5f);},s,0xdbccb0,FIBRE,.018f);
 }
}
void World::hold(float f){
 float read=spare?1-ss(.0f,49.f,f):tension?ss(77.f,143.f,f):0;
 float matchCam=ss(.01f,.93f,read);
 // The grip stills just before the woodcut takes over, eliminating parallax
 // during the optically matched transition to and from the moving ink.
 float open=(1-read)*(1-ss(.71f,.92f,read));
 float into=spare?1.f-ss(68.f,124.4f,f):ss(-5.f,34.f,f);
 float hover=spare?1.f:ss(0,37,f);
 float end=spare?ss(70.f,125.0f,f):0;
 float strain=(spare?1.f-ss(49.8f,65.6f,f):ss(26.f,54.f+(tension?12:0),f));
 float before=ss(25.f,45.f,f);
 float tearing=reject?ss(54.2f,65.34f,f):0;
 float impulse=reject?.76f*gauss((f-57.6f)/2.21f)-.31f*gauss((f-66.3f)/2.74f):tension?.26f*gauss((f-67.f)/2.76f):.045f*gauss((f-57.f)/3.55f);
 float taut=strain*(1-.71f*tearing);
 float t0=spare?f-48.f+67.f:f;
 float still=spare?1-end:1.f;
 float drift=open*still;
 float sway=drift*(1.39f*sinf(.115f*t0)+.39f*sinf(.247f*t0));
 float a0=spare?0:1.f-hover;
 float rise=21.f*sinf(into*pi);
 float height=spare?deck+143.f*into+52.f*sin(pi*end):83.f+63.64f*into+rise;
 float bank=spare?ss(73.1f,121.f,f):0.f;
 V center=V(spare?mix(-438.f,.0f,bank):mix(-257.f,-438.f,into),spare?11.f*sinf(pi*bank):12.f*a0,height);
 center+=V((1.8f*sinf(.108f*t0)+.48f*noise(.12f*t0,2.f))*drift,1.23f*sway,.92f*sway-.74f*impulse);
 float xrot=(8.15f-.63f*taut)*drift-4.71f*a0+4.03f*sinf(pi*into);
 float yrot=(-3.26f-5.32f*a0)*drift+3.6f*impulse-.87f*sway;
 float zrot=(3.1f+3.68f*a0)*drift-3.68f*sinf(pi*bank)+.66f*sway;
 float over=reject?ss(57.f,104.f,f):0;
 float pull=spare?ss(122.f,151.f,f):0;
 float flatten=ss(.025f,.68f,open)*(spare?1.f-end:1.f);
 float front=130.f-tearing*260.f;
 page=reject?1:tension?2:3;
 awakening=ss(.752f,.936f,read);
 match=ss(.921f,1.f,read);
 int sideNo=0;
 for(int side:{-1,1}){
  float sd=side;
  float recoil=reject?(ss(54,70,f)-.87f*ss(71,94,f)):0;
  float let=reject?ss(67+1.3f*sd,72.8f+.7f*sd,f):0;
  float age=reject?max(.0f,(f-70.f-2.8f*sd)):0;
  float fall=reject?ss(69.3f+2.1f*sd,94.f+3.8f*sd,f):0;
  float floating=reject?ss(64.3f,72.1f,f):0;
  float withdraw=reject?ss(69.4f+.29f*sd,87.42f,f):spare?ss(124.3f+sd,164.6f,f):0;
  float flutter=sin(age*.49f+.22f*sd)*expf(-.065f*age);
  float rock=sin(age*.26f+.11f*sd)*expf(-.043f*age);
  float roll=mix(0.f,(side>0?14.4f:-21.3f)*deg,fall);
  auto point=[&](float x,float y,bool hand=false){
   float nx=x/195.f,ny=y/130.f;
   float c=(x+.04f*y)*.014f;
   float edge=ss(.93f,1.f,max(abs(nx),abs(ny)));
   float r1=ss(.46f,.99f,abs(nx));
   float fan=ss(-.83f,1.f,-ny);
   float bend=gauss((x+1.f+.053f*y+1.3f*sinf(.066f*y))*.135f)*ss(-72,115,y);
   float furrow=gauss((abs(x)-25.2f-.08f*y)*.056f)*ss(8,124,y);
   float rib=cosf(.14f*x+.081f*y+1.5f*noise(.041f*x,.047f*y)+.1f*sway);
   float height=-(16.84f-7.f*taut)*(nx*nx+.33f*ny*ny)+.87f*gauss((x+47)*.02f);
   height+=(-7.5f+5.2f*taut)*fan+2.64f*nx*ny+(1.f-taut)*16.84f*powf(abs(nx),4.f)*ss(-.41f,1.f,-ny);
   height+=(5.2f*taut*bend-2.21f*taut*furrow)*(1.f-tearing);
   height+=(1.f-.75f*taut)*5.2f*sin(.029f*x+.57f*ny+.49f*sway);
   height+=.37f*fb(.057f*x,.071f*y)+.83f*edge*noise(.118f*x,.051f*y);
   height+=.93f*rib*ss(.44f,1.f,ny)*(.18f+.81f*taut);
   height+=rise*.25f*nx*fan+.51f*sway*(nx+ny);
   height+=4.81f*(1-taut)*sin(.03f*y-.039f*x+.052f*f)*r1;
   V q(x-.74f*nx*nx*nx,y-1.33f*ny*nx*nx,height*flatten);
   q.x=mix(x,q.x,flatten);
   q.y=mix(y,q.y,flatten);
   q.z+=.29f*edge*end;
   if(reject){
    float fEdge=ss(-4.f,5.f,y-front)*tearing;
    float split=ss(.0f,171.f,y-front);
    float tearWeight=split+fEdge*.023f;
    float u=ss(-6.1f,12.f,y-front);
    float wave=ss(-3.7f,111,y-front);
    float openAngle=sd*tearing*(.23f+.042f*sd);
    float d=sat((y-front)/206.f);
    float nearFront=gauss((y-front)*.014f)*gauss((x+3.f)*.022f)*sin(pi*tearing);
    q.z+=u*(22.7f+8.6f*sd)*wave*sd+nearFront*sd*6.5f*ss(0.f,13.f,y-front);
    q.z+=sin(.069f*y+.16f*x-.71f*f)*nearFront*4.87f;
    q.x+=sd*wave*(.27f*(y-front))*(.5f+.41f*strain);
    q.x+=sd*nearFront*u*2.34f;
    q.y-=sq(d)*13.31f;
    q.z+=14.3f*wave*nx*sin(.123f*f);
    // Carried until released, each half describes an individual tumble.
    if(hand){
     q.x+=sd*withdraw*113;
     q.y+=withdraw*157;
     q.z+=withdraw*68.3f;
    }else{
     float airy=ss(0,10,age)*(1-.66f*fall);
     float h=fall;
     V centerPart(sd*135.f,0.f,0);
     V loose=q-centerPart;
     loose=loose.rotx(fall*(sd>0?-.65f:.41f)+.53f*rock*airy);
     loose=yaw(loose,fall*(sd>0?.99f:-.22f)+.49f*flutter*airy).rot(roll);
     q=loose+centerPart;
     q.x-=sd*h*(sd>0?35.8f:34.6f);
     q.y+=fall*(sd>0?-13.f:36.f)+26.f*rock*airy;
     q.z+=28.f*sin(pi*fall)+airy*12.4f*flutter-((side>0?229.f:185.f)*fall);
     q.z+=13.4f*airy*sin(.031f*x+.04f*y-.41f*f);
     q.z+=fall*(12.1f*gauss((y-35.f)/46.f)+42.f*sq(nx));
     q.z+=51.f*ss(141.f,205.f,q.xy().len())*fall;
     if(!hand){
      float dist=q.xy().len(),overflow=max(0.f,dist-162.f);
      q.x-=overflow*q.x/max(1.f,dist)*.94f*fall;
      q.y-=overflow*q.y/max(1.f,dist)*.94f*fall;
      q.z+=overflow*.48f*fall;
      // The two falling halves meet a bed of old, compressed proofs.
      // Their front tips catch on different creases as the rear half turns.
      float bed=-78.f+9.f*sinf(q.x*.028f+q.y*.011f)+28.f*ss(87.f,161.f,dist);
      float lip=side>0?24.7f*ss(42.f,-7.f,q.x):0;
      float dz=(q.z+center.z)-bed-lip;
      q.z+=ss(.44f,.91f,fall)*.5f*(sqrtf(dz*dz+19.73f)-dz);
      q.x+=sd*ss(.79f,.999f,fall)*ss(61.f,-.13f,q.x*sd)*(side>0?4.f:5.8f);
     }
    }
   }
   if(hand&&spare){
    q.y+=withdraw*151.f;q.x+=sd*withdraw*121.8f;q.z+=ss(126,146,f)*39.5f;
   }
   q=yaw(q.rotx(xrot*deg),yrot*deg).rot(zrot*deg)+center;
   if(spare&&!hand)q.z=max(deck,q.z);
   return q;
  };
  int nx=76,ny=226;
  auto&m=grid(nx,ny,reject?SPOIL:PAPER,[&](float u,float v){
   float y=(v-.5f)*260.f;
   float x=mix(reject?ripX(y):0.f,sd*195.f,u);
   x+=ss(190.f,195.f,abs(x))*deckle(y,4+(side>0));
   y+=ss(126.f,130.f,abs(y))*deckle(x,2+(y>0));
   return Vertex(point(x,y),hex(0xe8d8bd),.016f);
  },side<0);
  for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
   float v=j/float(ny),u=i/float(nx),y=(v-.5f)*260.f;
   float x=mix(reject?ripX(y):0.f,sd*195.f,u);
   m.v[i+j*(nx+1)].rest={x,y,reject?((y>front||tearing>.999f)?u*195.f+.023f:33.f):20.f};
  }
  if(reject){
   Rng r(32817+side*2);
   for(int k=0;k<119;k++){
    float y=r(-129.f,129.f),x=ripX(y),offset=r(-2.1f,2.2f);
    float width=r(.27f,2.4f)*ss(-1.f,7.f,y-front);
    V p=point(x+sd*.57f,y);
    wire(3,3,[&](float u){return p+V(-sd*u*width,offset*u,.43f*(u-.19f))*ss(.01f,.34f,width);},
      r(.036f,.125f),0xe4d4b2,FIBRE,.018f);
   }
  }
  // The two thumbs are not mirror copies: the right hand arrives later and
  // withdraws first. Their contacts follow the two actual material points.
  float settle=spare?ss(111.f,127.f,f):0;

  float xx=sd*(11.58f+1.15f*sd+6.73f*(1-taut)+6.8f*(1.f-into))+1.57f*sinf(.07f*t0);
  float yy=111.1f+3.1f*sd+.62f*sway+2.22f*pull+19.62f*ss(.28f,.94f,matchCam);
  V o=point(xx,yy,true);
  if(spare)o.z=max(deck,o.z);
  gripPoint[sideNo++]=o;
  float loose=reject?let:pull;
  int first=meshes.size();
  clasp({},side,loose,1-taut,taut,.03f*sway,sd*.12f+sway*.14f+.19f*tearing);
  // Follow the tangent of the strained paper all the way across the grip.
  V dx=(point(xx+1,yy,true)-point(xx-1,yy,true)).unit();
  V dy=(point(xx,yy+1,true)-point(xx,yy-1,true)).unit();
  V normal=dx.cross(dy).unit();dy=normal.cross(dx);
  for(int ri=first;ri<(int)meshes.size();ri++){
   auto&m=meshes[ri];
   for(auto&v:m.v){
    V local=v.p;
    float dist=max(abs(local.x),abs(local.y));
    V ll=dx*local.x+dy*local.y;
    if(dist<31.f&&local.y<23.3f){
     float weight=ss(31.f,14.9f,dist)*ss(23.3f,12.f,local.y);
     V xyz=point(xx+local.x,yy+local.y,true)-o;
     ll+=normal*(weight*xyz.dot(normal));
    }
    v.p=o+ll+normal*local.z;v.n=dx*v.n.x+dy*v.n.y+normal*v.n.z;
   }
  }
 }
 hero=center;
 float toward=spare?1-bank:into;
 V target=center+V(-3.28f*drift+.77f*sway+4.4f*impulse,2.7f*drift+1.43f*sway,-.39f*drift);
 target+=V(.0f,9.1f*over,-143.f*over);
 float trail=sin(into*pi);
 if(spare)target.x-=22.6f*trail;
 else target.x+=12.9f*trail;
 float field=(spare?447.f:446.f)+27.f*(1.f-toward)+13.f*trail+88.f*over;
 target.y-=3.62f*drift;
 field-=21.37f*taut*open;
 if(spare)field+=13.f*ss(128.f,167.f,f);
 float viewW=mix(field,390.f*.93f,matchCam)-22.f*sin(pi*matchCam);
 target.y-=8.1f*sinf(pi*matchCam);

 cam.set(W,H,target,viewW,(-12.f+3.1f*toward-4.9f*over+1.2f*trail)*(1.f-matchCam),(-5.45f+2.2f*toward+2.81f*trail)*(1.f-matchCam),mix(862.f+24.6f*trail+72.f*over,743.f,matchCam),(-1.93f-.28f*sway+.57f*impulse)*(1.f-matchCam));
 V sharp=target+V(0,18.f+16.f*(1-toward),-4.f)*(1-matchCam);
 float find=ss(21,56,t0)*ss(107,76,t0)*(1-over)*(1-matchCam);
 sharp=mix(sharp,(gripPoint[0]+gripPoint[1])*.5f+V(0,0,5),.81f*find);
 if(reject)sharp.z-=37.f*over;
 focus=(cam.eye-sharp).dot(cam.z);
 blur=(.111f+.024f*over)*(1-matchCam);
 exposureTarget=center+V(.0f,.0f,-24.f-106.f*over);
 shadowRange=716.f;
}
