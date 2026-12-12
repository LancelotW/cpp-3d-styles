// A second take of the printmaker at the bench. Distances in mm.
// The original joint fails in exactly the same way. What matters afterwards
// is how much time passes before this very familiar hand knows what to do.
constexpr float seated=deck-.14f;
float liveFrame;
const V pegSeat(53.9f,-2.72f,seated);
float catchBreath(float f){
 return 1.32f*ss(117.6f,127.5f,f)-2.12f*ss(129.2f,147.6f,f)
       -.29f*ss(147.f,157.f,f)+1.09f*ss(157,180,f);
}
float breathOut(float f){
 return ss(128.5f,136.f,f)*(1-ss(145.1f,159.7f,f))*(.85f+.12f*sinf(.49f*f)+.07f*cosf(.847f*f));
}
float rockTable(float f){
 float a=max(0.f,f-212);
 return 1.28f*expf(-a*.486f)*sinf(a*1.88f);
}
Measure leave(float f){
 if(f<=186.25f)return {pegSeat,{}};
 float test=ss(186.33f,196.76f,f);
 float lift=ss(192.4f,202.55f,f),sweep=ss(193.87f,213.24f,f);
 float drop=sq(sat((f-204.83f)/7.17f));
 float twist=ss(194.5f,206.6f,f),flat=ss(209.6f,212.f,f);
 float click=rockTable(f);
 V a(-2.77f*test+13.86f*twist,-.92f*test+9.15f*twist,0);
 a*=1-flat;
 a.z=1.93f*test-13.83f*ss(193.8f,212.5f,f)+.42f*click;
 a.x+=click;
 V p=pegSeat+V(2.81f*test+244.71f*sweep,-6.1f*test-151.8f*ss(193.62f,212.46f,f)-20.3f*sinf(sweep*pi),0);
 p.z=mix(seated+21.47f*test+71.88f*lift,-1.43f,drop);
 float edge=abs(sinf(deg*a.x))*79.41f+abs(sinf(deg*a.y))*57.86f;
 p.z=max(p.z,(f<203?seated:-1.43f)+edge);
 return {p,a};
}
// A long arrested reflex, a small intake, then the whole arm goes heavy.
// The peg does not go straight back into its hole. It catches on the lip.
Measure apprehend(float f){
 if(f>=177.f)return leave(f);
 Measure h=knob(106.f,board(106.f));
 float held=ss(106,109,f)*(1-ss(152,166,f));
 float pulse=.76f*gauss((f-109.f)/3.74f)+.58f*gauss((f-133.8f)/7.52f)+.26f;
 V tremor(.93f*sinf(1.85f*f)+.49f*cosf(.81f*f),.62f*sinf(1.69f*f+.27f),.57f*sinf(2.09f*f+1.33f)+.64f*sinf(.64f*f));
 float sag=ss(129.5f,148.8f,f),resign=ss(146.3f,156.36f,f);
 float breath=catchBreath(f);
 h.p+=tremor*(held*pulse)+V(-1.48f,-1.11f,3.56f)*breath+V(14.92f,9.38f,-39.53f)*sag+V(-3.5f,2.44f,-10.29f)*resign;
 h.a+=V(1.39f,-2.37f,1.26f)*breath+V(-19.45f,29.66f,8.1f)*sag+V(-2.13f,4.68f,-4.84f)*resign;
 h.a+=tremor*(held*pulse*.87f);
 float seek=ss(149.27f,163.97f,f),down=sat((f-152.11f)/11.89f);
 V lip=pegSeat+V(9.82f,-.88f,13.21f);
 h.p.x=mix(h.p.x,lip.x,seek);h.p.y=mix(h.p.y,lip.y,seek);
 h.p.z=mix(h.p.z,lip.z,down*down*(2.22f-1.22f*down));
 h.a=mix(h.a,V(-1.66f,1.66f,-3.26f),ss(149.1f,163.9f,f));
 if(f>=164.f){
  float recoil=ss(164,166.6f,f)-ss(166.6f,173.6f,f);
  float align=ss(165.7f,174.1f,f);
  // It strikes the rim. She hauls it clear with her wrist, corrects the
  // angle and drives it home. The tenon must clear the lip as she turns.
  h.p=mix(lip,pegSeat+V(0,0,13.f),align)+V(2.37f,3.92f,8.16f)*recoil;
  h.a=h.a*(1-align)+V(-4.6f,5.06f,3.1f)*recoil;
  h.p.z-=13.f*sq(sat((f-173.36f)/3.64f));
 }
 return h;
}
void suspense(World&w,float f){
 auto b=leave(f),k=apprehend(f);
 w.page=2;
 w.printPressure=.51f*gauss((f-177.85f)/2.36f)+.12f*gauss((f-184.73f)/1.67f);
 int first=w.meshes.size();
 w.meshes.insert(w.meshes.end(),jig.board.begin(),jig.board.end());w.apply(first,b.p,b.a);
 int grip=w.meshes.size();
 w.meshes.insert(w.meshes.end(),jig.grip.begin(),jig.grip.end());w.apply(grip,k.p,k.a);
 if(f<235.f){
  int hand=w.meshes.size();
  float pressure=.93f*gauss((f-98.36f)/4.67f)-.25f*gauss((f-164.28f)/1.38f)-.52f*gauss((f-177.50f)/1.67f)
    -.48f*gauss((f-212.54f)/1.87f)+.21f*gauss((f-205.24f)/3.3f);
  float release=ss(213.4f,223.1f,f);
  w.grasp({},pressure,1-release,.59f-.32f*ss(128,152,f)+.28f*ss(158,172,f));
  float chest=catchBreath(f),droop=ss(129.f,151.f,f)-ss(153.f,171.f,f);
  float recoil=gauss((f-166.77f)/2.23f)-.54f*gauss((f-178.9f)/2.6f);
  float squeeze=gauss((f-115.6f)/5.15f)+.87f*gauss((f-177.7f)/4.46f);
  for(int i=hand;i<(int)w.meshes.size();i++)for(auto&v:w.meshes[i].v){
   float sleeve=ss(41.f,145.f,v.p.x);
   float change=sleeve*(chest*5.2f-droop*6.34f+recoil*8.4f);
   v.p.z+=change;v.p.y-=change*.69f;
   if(i==hand){
    float joint=gauss((v.rest.x-8.f)/21.f)*ss(56.f,73.f,v.rest.z);
    v.p.z+=1.78f*joint*squeeze;
    v.color*=1+.17f*joint*squeeze;
   }
  }
  k.p+=V(116,68,57)*ss(216.f,233.68f,f);
  w.apply(hand,k.p,k.a);
 }
 w.hero=b.p;
}
