// Second Impression, insert four. The handle pulls out of a blind hole.
// Everything, including the loose joint, is built and lit in workshop space.
// Millimetres and camera frames at 24 Hz. Continuous time for the shutter.

struct Jig{vector<Surface> board, grip;};
static Jig jig;

void mortise(World& w){
 // Terminate the chamfered cherry block's upper face on a real circular
 // opening. The next surface turns down into it. Preserve wood coordinates.
 auto &body=w.meshes.at(0);
 assert(body.mat==PLATEN && body.nx==928 && body.ny==11);
 for(int i=0;i<=928;i++){
  auto& v=body.v[11*929+i];
  V p=body.v[10*929+i].p.xy().unit();
  v.p=v.rest=p*11.33f+V(0,0,17.06f);
 }
 w.turn({},{{11.37f,17.06f},{10.68f,16.93f},{10.19f,16.3f},{9.87f,15.7f}},0xab7443,ENDGRAIN,.12f,142);
 w.turn({},{{9.94f,15.74f},{9.9f,14.5f},{9.79f,3.67f},{.01f,3.58f}},0x231009,ENDGRAIN,.038f,142);
 w.ring({0,0,17.07f},21.91f,.26f,0x462515,ENDGRAIN,.045f);
 // The original turned handle is open underneath. Close its flange around a
 // short, pale, tapered tenon. Score the glue and expose a few raised fibres.
 w.turn({},{{.01f,4.11f},{8.24f,4.11f},{9.12f,4.81f},{9.47f,5.73f},{9.77f,13.08f},{9.81f,16.74f},{10.14f,17.06f}},0xffce8b,MARK,.058f,122,29);
 w.turn({},{{9.71f,17.03f},{16.41f,17.05f},{25.54f,17.04f},{25.91f,17.19f}},0x6e391b,MARK,.063f,128);
 Rng r(18713);
 for(int i=0;i<30;i++){
  float a=i*.20944f+r(-.07f,.07f),end=r(4.77f,12.1f);
  V u(cosf(a),sinf(a));
  w.rod(u*9.81f+V(0,0,16.96f),u*(9.37f+(end-4.7f)*.037f)+V(0,0,end),r(.064f,.25f),r()>.33f?0x8d542f:0xf6c999,MARK,.05f,5);
 }
 // Keep a copy of the unsplit original for the two matching ends of the shot.
 for(auto&m:w.meshes){
  auto& parts=(m.mat==MARK||m.mat==BRASS)?jig.grip:jig.board;
  parts.push_back(std::move(m));
 }
 w.meshes.clear();
}

struct Measure{V p,a;};

Measure carry(float f){
 constexpr float table=deck-.14f;
 float lift=ss(62.17f,89.01f,f);
 float tug=ss(88.13f,95.8f,f);
 float u=sat((f-70.f)/24.f);
 float x=-63.1f+89.12f*sq(u);
 float y=-2.72f-16.4f*sq(sinf(pi*u));
 float z=table+88.81f*lift+11.45f*tug;
 float ax=-2.f*lift-6.21f*tug,ay=4.3f*lift-1.6f*tug,az=-4.9f*lift+2.66f*tug;
 return {{x,y,z},{ax,ay,az}};
}

// The block loses its support, hits on the near edge and tips forward.
// It cannot travel through the stock once the edge is down.
Measure board(float f){
 if(f<94) return carry(f);
 constexpr float table=deck-.14f;
 const auto release=carry(94);
 if(f<98){
  float dt=f-94.f;
  float land=sat((f-97.12f)/.88f);
  V a=release.a+V(-2.22f,-.74f,.764f)*dt;
  a*=1.f-land;
  float edge=abs(sinf(a.x*deg))*78.91f+abs(sinf(a.y*deg))*57.71f;
  float h=release.p.z-table+1.645f*dt-8.516f*dt*dt;
  float x=release.p.x+7.4266f*dt-1.8264f*sq(land);
  return {{x,-2.72f,table+max(h,edge)},a};
 }
 float rock=sinf(pi*sat((f-98)/3.82f));
 float bounce=sinf(pi*sat((f-101.82f)/1.37f));
 float curl=5.64f*rock-.85f*bounce;
 float rise=ss(125.73f,137.8f,f),leave=ss(129.f,151.6f,f);
 float tip=abs(sinf(deg*curl))*78.93f;
 V p(53.9f+leave*332.f,-2.72f-1.8f*rock+leave*105.f,table+tip+75.f*rise+42.f*leave);
 V a(curl+13.f*leave,-2.18f*rise-13.f*leave,1.8f*rise+14.2f*leave);
 return {p,a};
}

Measure knob(float f,const Measure& plate){
 if(f<94.f){
  // Let the joint begin to separate before it gives way.
  float strain=ss(88.7f,94.f,f);
  Measure k=plate;
  k.p+=V(.46f,.73f,8.32f)*strain;
  k.a+=V(1.36f,-.93f,.59f)*strain;
  return k;
 }
 if(f>=120.f)return plate;
 auto jump=carry(94.f);
 float air=sat((f-94.f)/6.3f),jerk=1-sq(1-air);
 float catchUp=ss(97.91f,104.2f,f),flinch=ss(101.1f,105.8f,f);
 float reach=ss(106.64f,116.1f,f);
 float thrust=sq(sat((f-108.37f)/11.63f));
 V p=jump.p+V(.46f,.73f,8.32f)+V(64.4f,8.4f,47.3f)*jerk+V(3,-8,-22)*catchUp+V(-5.8f,1,5.2f)*flinch;
 p.x=mix(p.x,53.9f,reach);p.y=mix(p.y,-2.72f,reach);
 p.z=mix(p.z,deck-.14f,thrust);
 V a=jump.a+V(1.36f,-.93f,.59f)+V(34.6f,-14.3f,22.4f)*jerk+V(-6,4.1f,-7.8f)*catchUp;
 a*=1.f-ss(106.01f,117.5f,f);
 return {p,a};
}

void pickup(World&w,float f){
 if(f<62.f||f>=168.f){w.transfer(f);return;}
 auto b=board(f),k=knob(f,b);
 w.page=f<98?1:2;
 w.printPressure=1-ss(56.2f,64.7f,f)+.84f*gauss((f-120.47f)/1.41f);
 int first=w.meshes.size();
 w.meshes.insert(w.meshes.end(),jig.board.begin(),jig.board.end());
 w.apply(first,b.p,b.a);
 int grip=w.meshes.size();
 w.meshes.insert(w.meshes.end(),jig.grip.begin(),jig.grip.end());
 float shock=.93f*gauss((f-98.36f)/4.67f)-.55f*gauss((f-120.41f)/1.22f);
 w.grasp({},shock,1.f,ss(68.6f,97.91f,f)-.41f);
 w.apply(grip,k.p,k.a);

 // The camera goes low with the first lift. Allow the block to run ahead
 // of it, then chase the noise down. A pause before seeing the result.
 float low=ss(62.17f,92.87f,f),across=ss(73.6f,104.2f,f);
 float slap=gauss((f-99.52f)/1.47f);
 float see=ss(119.f,165.f,f);
 float drift=ss(0,191,f);
 V target(-46.1f+84.37f*across,-3.9f-5.1f*low,22.9f+58.7f*low-55.f*ss(97.f,119.f,f));
 target+=V(.7f,1.05f,-3.4f)*slap;
 target=mix(target,V(-5.21f,-3.42f,5.72f),see);
 float width=mix(318.f,390.f,low)+22.41f*ss(90.f,106.f,f);
 width=mix(width,389.f,see)-26.f*ss(152,191,f);
 float tilt=mix(-29.51f,-11.7f,drift)-35.8f*low*(1.f-see);
 float pan=mix(-15.53f,-4.8f,drift)+7.4f*low*(1.f-see);
 float roll=-3.71f*(1.f-.69f*see)-.42f*slap;
 w.cam.set(w.W,w.H,target,width,tilt,pan,690.f+55.f*see,roll);
 V focal=mix(b.p+V(-6,-17,36),b.p+V(0,3,16),low);
 focal=mix(focal,V(11.6f,-31.f,deck),ss(125,144,f));
 w.focus=(w.cam.eye-focal).dot(w.cam.z);
 w.blur=.147f-.029f*see-.056f*low*(1.f-see);
 w.exposureTarget=V(0,0,23);w.shadowRange=574.f;w.hero=b.p;
}
