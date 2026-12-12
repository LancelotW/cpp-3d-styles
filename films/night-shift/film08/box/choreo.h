// Concerto for Cellophane. Shot-specific poses are stepped in twos, except
// for the presto. The carriage, focus helical and light are on film time.
inline float bloom(float f,float a,float b,float c){return ss(a,b,f)*(1-ss(b,c,f));}
inline float ta(float f,float a,float reach,float follow){return bloom(f,a-reach,a,a+follow);}
inline float hang(float f,float a,float b,float c,float d){return ss(a,b,f)*ss(d,c,f);}
inline float stream(float f,float start,float len){return ss(start,start+len,f);}
inline float jig(float f,float a,float period,float decay){
 float age=max(0.f,f-a);return sinf(2*pi*age/period)*expf(-age/decay)*ss(a-1.f,a+.1f,f);
}
struct Cue {float f; V value;};
inline V play(float f,std::initializer_list<Cue> events) {
 auto h=events.begin(),e=events.end();
 if(f<h->f)return h->value;
 for(auto i=h;i+1<e;i++){
  if(f<(i+1)->f){
   const auto& l=*i;const auto&r=*(i+1);
   float w=(r.f-l.f),m=(f-l.f)/w;
   V a=i==h?V():(r.value-(i-1)->value)*(w/(r.f-(i-1)->f));
   V b=i+2==e?V():((i+2)->value-l.value)*(w/((i+2)->f-l.f));
   return mix(l.value,r.value,smooth(m))+a*(m*sq(1-m))-b*(m*m*(1-m));
  }
 }
 return (e-1)->value;
}
struct Lens {
 V target={0,0,0},sharp={0,0,3};
 float field=156,tilt=-4.f,yaw=-3.3f,dist=409.f,bank=0,stop=.38f;
};
struct Take {
 Pose root;
 foil::Pose candy;
 Glove l,r;
 Lens lens;
 float f=0,time=0,drawSweet=1,drawWrap=1;
 bool freeL=false,freeR=false,freeSweet=false,bag=false;
 V drop,angle;
 float squeeze=0;
 Pose carrier;
 Glove black;
 Take(float pose,float film):f(pose),time(film) {
  l.side=-1;r.side=1;l.pearl=true;
  l.slant=.492f;r.slant=.276f;l.turn=.139f;r.turn=-.25f;
  r.fan=.137f;l.fan=.03f;r.pinky=.24f;
  candy.L={-16.58f,.54f,.83f};candy.R={17.28f,-.51f,-.61f};
  candy.twistL=-.125f;candy.twistR=.074f;
  root.z=-.076f;root.y=.021f;
  float breath=.32f*sinf(.13f*f)+.67f*sinf(.071f*f);
  l.breath=breath;r.breath=-breath;
  black.black=true;black.side=1;
 }
 void restore() {
   if(!freeR){r.pos=candy.R;r.roll=.72165f+candy.twistR;r.frame=root;r.force=candy.gripR;}
   if(!freeL){l.pos=candy.L;l.roll=.72165f+candy.twistL;l.frame=root;l.force=candy.gripL;}
 }
 void offence(){
  l.breath=r.breath=0;
  float turn=ss(10.f,21.4f,f);
  float tiny=ss(24.1f,28.3f,f);
  float wick=ss(66.1f,72.1f,f);
  float start=ss(-2.f,11.5f,f);
  float release=ss(65.5f,74.f,f);
  float tense=ta(f,15.7f,5,6.3f)+.67f*ta(f,27.4f,3.9f,6.8f);
  float gasp=ta(f,29.f,4.f,7.1f);
  float drift=sin(.048f*min(f,34.f)+.04f);
  root.shift={mix(-4.8f,.0f,start)-1.21f*tense+.28f*drift+1.61f*tiny,
      3.64f*(1.f-start)+1.3f*turn-2.73f*gasp+.31f*drift+1.34f*wick,.83f*start+.71f*gasp};
  root.z=-.084f+.091f*start+.174f*turn-.089f*tiny-.039f*tense+.048f*wick+.02f*jig(f,27.5f,7.73f,3.41f);
  root.x=-.099f*turn+.072f*tiny;root.y=.167f*(1-start)-.046f*turn;
  candy.openR=.18f*turn+.083f*tiny;
  candy.twistR=.163f-.563f*turn-.169f*tiny+.128f*wick+.037f*jig(f,27.84f,7.53f,3.7f);
  candy.twistL=-.088f-.14f*tense-.082f*turn+.04f*release;
  candy.L+=V(.34f*turn,.77f*turn+.71f*tense,-.82f*gasp);
  candy.R+=V(1.41f*turn+.82f*tiny,-1.38f*tense-1.1f*gasp+.89f*wick,1.64f*turn+.9f*gasp);
  candy.gripR=1.f-.34f*release;
  candy.crush=.17f*tense;
  r.slant+=.197f*turn-.093f*tense-.12f*tiny-.04f*release;
  r.turn-=.047f*turn+.11f*gasp;
  r.raised=.25f*(1-start)+.75f*release+.19f*ta(f,70,2.8f,6.8f);
  r.spread=.27f*turn+.1f*release;
  r.pulse=tense;r.fan+=.36f*release+.17f*tense+.17f*gasp;
  r.pinky=.137f+.31f*turn+.47f*release;
  l.slant-=.095f*turn+.106f*gasp;l.fan+=.14f*gasp+.08f*tense;
  float t=ss(.0f,92.f,time),snap=ta(time,30,4.36f,9.2f);
  lens.target={-4.36f+6.26f*t+1.37f*ss(55,84,time),.31f-.62f*t-.73f*snap,.7f};
  lens.field=148.f-34.2f*ss(-16,74,time)+1.47f*snap;
  lens.tilt=2.1f-6.74f*t;lens.yaw=-10.6f+6.01f*t;lens.bank=.81f-1.78f*t;
  lens.sharp={6.8f+11.4f*ss(57,77,time),-2.7f*wick,3.21f};
  lens.stop=.424f;
 }
 void chance(){
   // The click in the music is a metronome this time. Each pinching
   // gesture relaxes much more slowly than it attacks.
   float a=ta(f,12,6,8),b=ta(f,24,6,8),c=ta(f,36,6,9);
   float d=ta(f,64,7,10),blow=ta(f,70,5,7);
   float lift=ss(54,65,f),held=ss(68,72,f);
   float recoil=jig(f,66,9.67f,4.39f);
   float n1=ss(10,14,f),n2=ss(22,26,f),n3=ss(34,39,f);
   float wide=ss(38.1f,56.f,f),reach=ss(61,68,f);
   if(f>73.f)l.breath=r.breath=0;
   float gather=a+b+c+d,open=.275f+.094f*n1+.092f*n2+.118f*n3+.246f*reach;
   root.shift={-4.21f+3.61f*wide+.71f*n1-1.18f*b+2.3f*reach+2.94f*recoil,
      .84f-2.91f*a+2.26f*b-3.4f*c-.93f*wide+4.13f*d-6.61f*blow-2.61f*held+2.37f*recoil,
      1.25f+1.3f*b-1.7f*c+3.82f*lift};
   root.z=.141f+.134f*a-.216f*b+.196f*c-.244f*reach+.229f*d-.11f*blow+.072f*recoil;
   root.y=-.15f+.141f*lift+.096f*a-.072f*c;
   root.x=.083f+.116f*b-.077f*c;
   candy.openR=open;
   candy.twistL=.038f-.138f*gather-.06f*held;
   candy.twistR=-.22f-.47f*a+.41f*b-.501f*c+.17f*wide-.63f*d+.299f*held+.281f*recoil;
   candy.L+=V(-.79f*gather,1.37f*gather,-1.46f*a+2.11f*b);
   candy.R+=V(.74f*n1+.57f*n2+.49f*n3+3.34f*d+1.62f*held,-.59f*a+.91f*b-.97f*c+2.67f*d-.75f*held,-1.14f*gather+1.76f*held);
   candy.crush=.21f*gather;
   candy.gripR=1.f-.13f*(1-sat(gather))-.24f*blow;
   r.raised=.71f*(1-ss(3,9,f))+.097f*(1-sat(gather))+.26f*blow;
   l.slant+=.067f*gather-.319f*held;l.turn+=.149f*held;
   l.fan=.13f*a-.06f*b+.19f*c+.31f*blow;
   r.fan=.12f+.29f*gather+.28f*blow;r.pinky=.36f+.47f*a-.34f*b+.51f*c+.61f*held;
   r.wrist=-.63f*d-.16f*blow;r.slant=.31f+.16f*a-.14f*b+.192f*c+.064f*wide-.297f*reach-.19f*recoil;
   r.turn=-.147f-.31f*blow;
   float t=ss(-4,96,time);
   float flinch=ta(time,69.f,6.f,13.f);
   lens.target=V(.88f+1.84f*t,-1.64f+1.7f*t-2.68f*flinch,2.8f);
   lens.field=143.f-28.f*ss(10,65,time)+4.2f*flinch;
   lens.tilt=10.3f-1.1f*t;lens.yaw=14.13f-13.61f*t;lens.bank=1.38f+.42f*t;
   lens.sharp=V(14.21f-7.44f*ss(59,74,time),.0f,4.f);
   lens.stop=.453f;
 }
 void dictate(){
   l.breath=r.breath=0;
   float hide=ss(6,20,f),stick=ss(18,30,f),last=ss(29,36,f);
   float squeak=0;
   for(float n:{10.f,14.f,18.f,22.f,28.f,32.f,36.f})squeak+=ta(f,n,2.7f,3.2f)*(1.f-.025f*(n-10.f));
   float tick=ss(79.65f,82.1f,f)+.17f*ta(f,82,2,3.4f)-.12f*ta(f,84,2,3.6f);
   float tremor=jig(f,80.2f,7.f,3.6f);
   candy.openR=.79f-.067f*hide;
   candy.twistR=.206f+.69f*hide-.19f*stick-.16f*last-.098f*squeak;
   candy.twistL=-.049f+.281f*hide+.164f*stick+.076f*last;
   candy.crush=.56f*hide+.27f*stick+.16f*last+.11f*squeak;
   candy.L+=V(3.31f*hide+1.41f*stick,2.43f*hide,-.59f*stick);
   candy.R+=V(-2.14f*hide-1.27f*stick,-2.91f*hide-1.81f*stick-.41f*last,2.94f*hide+.84f*stick);
   candy.tick=tick;
   root.shift={1.3f-2.38f*hide+.33f*squeak,-2.f+4.38f*hide-.73f*stick-.23f*squeak+.42f*tremor,5.1f*hide+1.f*stick};
   root.y=-.066f-.19f*hide;root.z=-.08f-.195f*hide-.093f*stick+.02f*squeak;
   root.x=.183f*hide-.094f*stick;
   r.hide=hide+.31f*stick;r.fist=hide;r.fan=-.051f*hide;r.slant=.126f+.38f*hide+.13f*stick;
   r.pinky=.31f-.31f*hide-.14f*stick;r.dip=.82f*stick;
   r.turn=-.19f-.371f*hide;r.spread=.16f*hide;r.pulse=squeak;
   l.hide=hide+.24f*stick;l.turn=.07f-.15f*hide;
   l.slant=.17f+.57f*hide;l.fan=.21f*(1-hide);l.fist=hide;
   float tuck=ss(6,28,time),hold=ss(28,84,time);
   lens.target=V(.21f+3.51f*tuck+6.13f*hold,-1.97f-1.2f*tuck-3.21f*hold,5.f*tuck);
   lens.field=127.f-17.34f*tuck-25.4f*hold;
   lens.tilt=9.21f-4.16f*hold;lens.yaw=9.61f+8.5f*hold;lens.bank=-1.71f;
   lens.sharp=mix(V(1.5f,-1.f,4.f),V(17.8f,-11.8f,16.1f),ss(22,69,time));
   lens.stop=.51f;
 }
 // The question. The rest of the house disappears behind a gesture no
 // larger than the string of pearls nestling in the black silk neckline.
 void who(){
   float out=ss(3.2f,19.61f,f),back=ss(56,78,f);
   float away=out*(1-back),pose=ss(9,28,f)*(1-ss(56,73,f));
   float contact=hang(f,23,34,49,61);
   float doubt=ta(f,42,4,5);
   float tap=ta(f,35,5,5)+.63f*ta(f,49,5,6);
   float ready=ss(74,87,f);
   candy.openR=.76f;
   candy.crush=.84f*(1-out);candy.tick=1.f-.73f*ss(56,78,f);
   candy.twistR=.66f*(1-out)+.081f-.28f*ready;
   candy.twistL=.43f*(1-out)-.14f*ready+.17f*away;
   candy.L+=V(4.69f*(1-out),2.43f*(1-out),-.46f*(1-out));
   candy.R+=V(-3.11f*(1-out)+1.54f*away,-4.71f*(1-out)+1.51f*away,3.23f*(1-out));
   candy.gripR=1.f-ss(4,11,f)*(1-ss(72,84,f));
   root.shift={-2.f-37.7f*away+4.5f*contact-.31f*tap,2.f+1.83f*away-5.21f*contact-3.1f*ready,6.f-.87f*away};
   root.z=-.31f+.61f*away-.17f*contact+.22f*ready;
   root.y=-.19f+.28f*away+.11f*ready;root.x=.1f-.12f*away;
   l.slant=.402f+.108f*out+.24f*contact-.13f*ready;
   l.turn=.014f+.29f*(1-out)-.24f*away;l.hide=.97f*(1-out);l.fist=.93f*(1-out);l.pinky=.19f+.29f*contact;
   r.hide=1.f-out;r.fist=.8f*(1-out)+.83f*pose;
   r.slant=.61f-.37f*out+.051f*ready;
   r.pinky=.21f+.33f*ready;
   restore();freeR=true;
   // Solve the fair curve of the wrist around the second finger; her
   // elbow never reaches across the other arm.
   V entry=r.frame.op(r.pos);
   float direct=hang(f,8,26,52,74);
   V tip=play(f,{{0,{18,-7,4}},{10,{35,-4,13}},{19,{55,17,31}},{26,{30,32,18}},{34,{17,59.43f,3.5f}},{41,{16,49.71f,7.6f}},{49,{16.32f,59.24f,3.5f}},{57,{26,42,11}},{66,{36,17,28}},{78,{18,-1,3}}});
   r.frame=Pose();r.pos={};
   r.frame.x=root.x*(1-away);r.frame.y=root.y*(1-away);r.frame.z=root.z*(1-away);
   r.point=pose;r.crook=.054f*pose+.51f*tap+.08f*contact;
   r.roll=mix(r.roll,.921f,direct);
   r.turn=mix(-.19f,.064f+.11f*contact,direct);r.slant=mix(r.slant+root.z*away,-.381f-.29f*contact+.067f*doubt,direct);
   r.wrist=-.64f*direct;r.swivel=.54f*direct;
   r.raised=.63f*ta(f,69,8,9);
   V lead=r.loc({-28.25f+1.84f*r.crook,-9.32f+3.35f*r.crook,-3.07f-5.18f*r.crook});
   V catchPos=entry+V(21.87f*away,3.45f*away,18.76f*away);
   V wrist=mix(catchPos,tip-lead,direct);
   r.pos=yaw(wrist.rot(-r.frame.z),-r.frame.y).rotx(-r.frame.x);
   float draw=ss(0.f,33.f,time),returning=ss(54,92,time);
   lens.field=156.f+82.f*draw-77.f*returning;
   lens.target=V(-1.32f+3.63f*draw-2.7f*returning,.32f+18.71f*draw-19.87f*returning,2.6f);
   lens.tilt=5.4f+1.8f*draw-11.1f*returning;lens.yaw=10.f-9.3f*draw-9.6f*returning;
   lens.sharp=mix(V(9,-3,8),tip,hang(time,9,29,52,77));
   lens.stop=.287f;lens.bank=-1.38f+2.66f*draw-1.49f*returning;lens.dist=496.f;
 }
 // The sweet stops being an embarrassment.  The line of its axis
 // becomes the conducting baton.  Shaping the pause as well as the note.
 void solo(){
  float t=sat(time/143.f);
  const float accent[]={0,12,24,36,54,60,72,84,90,96,108,120,132};
  const float voice[]={1,-.74f,.62f,-1.1f,.64f,-.58f,1.11f,-.61f,.76f,-.98f,1.14f,-.96f,1.44f};
  float left=0,right=0,swing=0,gain=0,vib=0;
  for(int i=0;i<13;i++){
   float n=accent[i],v=voice[i];
   float shortNote=i==4||i==7||i==8;
   float h=ta(f,n,shortNote?2.71f:3.86f,shortNote?3.85f:6.36f);
   float after=jig(f,n-.3f,7.3f,2.81f);
   left+=max(.0f,-v)*h;right+=max(.0f,v)*h;
   swing+=v*h;gain+=fabsf(v)*h;vib+=after*v;
  }
  float rips=ss(29,39,f),breathe=hang(f,37,48,50,62);
  float licks=ss(61,104,f),grand=ss(94,120,f);
  float tension=ss(124,132,f)-.203f*ss(132,139,f);
  V motion=play(f,{{0,{-1,1,2}},{7,{-6,-4,1}},{12,{-5,0,-2}},{19,{2,-5,0}},{24,{7,-1,2}},{33,{6,-7,3}},{36,{2,-1,3}},{49,{-10,-6,6}},{54,{-12,0,5}},{60,{-5,4,2}},{68,{6,-3,3}},{72,{9,1,2}},{81,{-1,-9,1}},{84,{-8,-5,-2}},{90,{-4,2,-1}},{96,{5,5,1}},{104,{13,-8,5}},{108,{8,-2,4}},{116,{-11,-8,6}},{120,{-16,1,5}},{127,{-3,6,1}},{132,{4,-2,0}},{140,{1,-6,4}}});
  motion.x*=1.36f;motion.y*=1.32f;
  root.shift=motion+V(.75f*vib,1.68f*gain+.81f*vib,-1.76f*swing);
  V angle=play(f,{{0,{.09f,-.07f,-.09f}},{12,{-.02f,.12f,.13f}},{24,{.06f,.19f,.24f}},{36,{-.11f,.26f,-.31f}},{49,{-.21f,.19f,-.44f}},{60,{-.1f,-.31f,.18f}},{72,{.09f,-.22f,.37f}},{84,{.14f,.26f,-.23f}},{96,{-.09f,-.26f,.24f}},{108,{-.19f,-.16f,.52f}},{120,{.09f,.23f,-.47f}},{127,{.22f,-.08f,-.22f}},{132,{-.03f,-.07f,.08f}},{142,{.01f,.12f,.16f}}});
  root.x=angle.x+.14f*swing;root.y=angle.y;root.z=angle.z+.118f*swing+.048f*vib;
  candy.openR=.76f+.076f*ss(-3,1,f)+.08f*ss(20,28,f)+.084f*rips;
  candy.openL=.13f*ss(9,14,f)+.19f*ss(32,39,f)+.13f*ss(57,63,f)+.24f*licks+.16f*ss(94,98,f)+.15f*ss(115,121,f);
  candy.tick=.26f*(1-rips)+.39f*breathe+.17f*left;
  candy.twistR=-.095f-.43f*right+.392f*left+.28f*breathe+.069f*vib;
  candy.twistL=-.13f+.37f*right-.441f*left-.14f*tension-.074f*vib;
  candy.crush=.235f*gain+.087f*licks;
  candy.L+=V(-1.28f*left-2.73f*licks-3.1f*tension,1.83f*swing+.68f*vib,-1.09f*left-1.64f*breathe);
  candy.R+=V(.86f*right+2.31f*rips+3.41f*tension,1.48f*right-.9f*left-.96f*vib,-1.17f*right+1.41f*breathe);
  candy.gripR=.96f+.04f*sat(gain)-.22f*breathe;
  candy.gripL=.887f+.113f*sat(gain);
  r.raised=.134f*(1-sat(gain))+.746f*breathe+.176f*left;
  l.raised=.091f*right+.17f*(1-sat(gain))*grand;
  r.pulse=right;l.pulse=left;
  r.fan=.14f+.45f*right+.79f*breathe+.24f*grand;
  l.fan=.068f+.36f*left+.3f*licks+.12f*grand;
  r.pinky=.31f+.491f*breathe+.32f*right+.28f*grand;
  l.pinky=.11f+.39f*left+.34f*grand;
  r.wrist=-.17f-.37f*right+.43f*left-.65f*breathe;
  l.wrist=.14f+.39f*right-.42f*left;
  r.slant=.27f+.106f*swing-.138f*licks-.098f*tension;
  l.slant=.39f-.124f*swing-.16f*grand-.13f*tension;
  r.turn=-.184f-.186f*left+.1f*right-.197f*breathe;
  l.turn=.114f+.11f*right-.084f*left;
  float flourish=hang(time,9,51,90,140);
  lens.target=V(.1f+.21f*motion.x,-1.f+.26f*motion.y-1.2f*tension-9.8f*flourish,2.1f);
  lens.tilt=-3.63f+11.31f*t-10.63f*flourish-4.63f*tension;
  lens.yaw=-14.01f+28.83f*t;lens.dist=436.f+81.f*flourish;
  lens.bank=-.67f-1.79f*flourish+1.84f*grand;
  lens.field=153.f+96.4f*flourish-26.71f*ss(111,142,time);
  lens.sharp=motion+V(9.8f-20.f*ss(33,68,time)+10.2f*grand,-1.f,3.f);
  lens.stop=.328f;
 }
 void palm(V centre,float u=0.f,float response=0.f){
  freeL=true;
  l=Glove();l.side=-1;l.pearl=true;l.cup=1;l.roll=2.95f+.019f*response;
  l.slant=.31f-.038f*response;l.turn=-.08f+.016f*response;
  l.force=.67f;l.wrist=.26f;l.pinky=.2f;
  l.pos=centre-l.rest(u);
 }
 void release(){
  float stacc=0,mot=0,trill=0,pulse=0;
  for(float n:{0.f,8.f,16.f,24.f}){
    float a=ta(f,n,3.56f,4.78f);stacc+=a;mot+=a*(int(n/8)%2==1?-1:1);
  }
  for(int i=0;i<16;i++){
   float a=ta(f,29.f+2*i,1.72f,2.02f);
   trill+=(i%2?-.68f:1.f)*a;pulse+=a*(i%2?.53f:.92f);
  }
  float begin=ss(8,27,f),escape=ss(31,47,f);
  float windup=ss(56.5f,62,f),breakout=ss(62.1f,66,f);
  float flick=jig(f,63.9f,9.71f,5.39f);
  float pull=ss(60.9f,64.2f,f);
  float rise=ss(12,56,f);
  V path=play(f,{{0,{1,1,2}},{4,{3,-4,4}},{8,{8,1,2}},{12,{2,-6,1}},{16,{-5,0,3}},{20,{-8,-7,2}},{24,{-13,-2,3}},{30,{-9,-9,3}},{39,{-5,-13,5}},{52,{-.5f,-17,8}},{58,{1,-19,6}},{62,{-5,-12,3}},{63,{-5,-14,5}},{64,{-3,-19,5}},{68,{29,-43,-3}},{76,{75,-69,-4}},{87,{129,-86,6}},{100,{168,-83,8}}});
  root.shift=path+V(.94f*stacc-.61f*trill,1.57f*mot-.88f*trill,-1.1f*trill);
  root.z=.09f+.214f*mot-.316f*rise+.068f*trill+.37f*windup-.67f*breakout+.26f*flick;
  root.x=-.08f+.18f*mot-.12f*trill+.26f*pull;
  root.y=.061f-.213f*mot-.15f*rise+.19f*breakout;
  candy.openR=1;candy.openL=1;
  candy.twistR=.06f-.41f*mot+.4f*trill+.213f*windup-.59f*pull+.22f*flick;
  candy.twistL=-.19f+.33f*mot-.24f*trill*(1-escape);
  candy.L=V(-21.f-1.3f*stacc+2.21f*escape,1.34f*stacc+3.38f*escape-1.86f*flick,.87f-3.f*escape+1.1f*trill);
  candy.R=V(21.f+1.21f*stacc+.83f*pulse,1.3f*mot-.91f*trill,1.f+1.41f*trill);
  candy.unveil=.089f*ss(-1,2,f)+.071f*ss(6,10,f)+.083f*ss(14,19,f)+.071f*ss(21,26,f)
    +.104f*ss(28,53,f)+.073f*ss(48,62,f)+.013f*trill+.509f*ss(61,67,f);
  candy.crush=.16f*stacc+.16f*pulse;
  candy.gripL=1.f-ss(28,40,f);
  r.slant=.15f+.21f*mot+.17f*trill+.47f*breakout;
  r.fan=.39f+.41f*stacc+.42f*rise+.13f*trill;
  l.fan=.29f+.15f*stacc;
  r.pinky=.37f+.43f*stacc+.34f*rise;
  l.pinky=.36f+.29f*stacc;
  r.wrist=.41f*mot-.56f*trill;r.turn=-.31f+.097f*mot;
  r.pulse=pulse+.74f*stacc;l.pulse=.59f*stacc;
  l.raised=.46f*escape;
  l.slant=.22f-.17f*mot;l.turn=.13f;
  restore();
  if(f>30.f){
   float turn=ss(32,60,f),letgo=ss(30,47,f),up=ss(32,59,f);
   Glove grip=l;
   float tap=ta(f,82,2.8f,4.72f)+.28f*ta(f,87,1.74f,3.1f);
   V palmPath=play(f,{{0,{-84,20,-10}},{31,{-81,19,-14}},{38,{-78,39,-32}},{43,{-67,52,-42}},{51,{-40,56,-42}},{60,{-15,54,-39}},{67,{-14,50,-34}},{73,{-12,41,-23}},{77,{-10,26,-3}},{80,{-11,18,7}},{85,{-8,17,7}},{91,{-7,14,8}},{103,{-5,11,8}},{116,{-5,10,8}}});
   palmPath+=V(-.49f*tap,2.56f*tap,.43f*tap);
   freeL=true;
   l.frame=Pose();l.pos=V();
   l.frame.x=root.x*(1-letgo);l.frame.y=root.y*(1-letgo);l.frame.z=root.z*(1-letgo);
   l.roll=mix(grip.roll+root.x*letgo,2.95f+.019f*tap-.14f*ss(80.f,60.f,f),turn);
   l.cup=up;l.turn=mix(grip.turn,-.08f+.016f*tap,turn);
   l.slant=mix(grip.slant-root.z*letgo,.31f-.038f*tap-.232f*ss(79.f,54.f,f),turn);
   l.force=mix(grip.force,.67f,turn);l.wrist=.26f*up;l.pinky=.2f;
   V contact=grip.frame.op(grip.pos);
   V fingerRoot=mix(contact+V(-18,9,-2)*escape,palmPath-l.rest(),letgo);
   l.pos=yaw(fingerRoot.rot(-l.frame.z),-l.frame.y).rotx(-l.frame.x);

   float rebound=ta(f,83,3,3);
   V onPalm=l.rest(.63f*ss(92.f,80.f,f));
   if(f>=64){
    freeSweet=true;
    float u=sat((f-64.f)/16.f);
    V arrive=V(2.25f,9.74f,9.01f);
    V p0(-3,-19,5);
    drop=V(mix(p0.x,arrive.x,u)+9.29f*u*(1-u),p0.y-(28.74f*(1-u))*u+(arrive.y-p0.y)*u*u,mix(p0.z,arrive.z,u)+18.14f*u*(1-u));
    drop=mix(drop,onPalm,ss(77,80,f));
    if(f>=80)drop=onPalm+V(.73f*rebound,-2.61f*rebound,2.62f*rebound);
    angle=V(481.61f*u+41.13f*ss(80,92,f),31.74f*u-22.6f*ss(80,89,f),143.22f*u+20.32f*ss(80,90,f));
   }
  }
  if(f>85)drawWrap=0;
  float follow=ss(62,83,time);
  float close=ss(74,113,time);
  lens.field=146.f+43.f*ss(19,60,time)-73.6f*close;
  lens.target=V(-2.1f-5.8f*ta(time,27,16,18)+2.4f*follow-.5f*close,-.12f-2.81f*rise+16.55f*follow-3.5f*close,2.1f+5.1f*follow);
  lens.tilt=7.13f-8.02f*follow-2.01f*close;
  lens.yaw=9.67f-7.44f*follow-6.32f*close;lens.bank=1.31f-2.13f*follow;
  lens.sharp=freeSweet?drop:root.shift+V(.8f,-1.4f,4.f);lens.dist=478.f;lens.stop=.327f+.092f*close;
 }
 void encore(){
   drawWrap=0;bag=f>=12;freeSweet=true;
   float aside=ss(18,57,f);
   float movement=ss(14,57,time);
   float jolt=ta(f,66,2.69f,4.67f);
   float ringing=jig(f,66,9.8f,5.2f);
   float retreat=ss(68,78,f);
   palm(V(-5.f-7.2f*aside-24.2f*retreat,10.f+5.6f*aside+5.7f*retreat,8.f+.17f*aside+3.8f*retreat),0,retreat);
   l.guard=.9f*retreat+.19f*ta(f,74,6,6);
   drop=l.rest();angle={522.74f,9.14f,163.54f};
   squeeze=.12f*ss(36,55,f)+.78f*ss(63.9f,66.2f,f)+.09f*jolt-.093f*ss(66.3f,75,f);
   carrier.shift=play(f,{{0,{232,211,-86}},{12,{224,179,-75}},{22,{200,138,-53}},{36,{151,62,-24}},{46,{141,13,-10}},{53,{137,-5,13}},{58,{136,-3,16}},{63,{136,-3,16}},{66,{130,-4,14}},{71,{135,-3,16}},{80,{133,-3,15}}});
   carrier.shift+=V(2.27f*ringing,1.36f*ringing,.39f*ringing);
   carrier.z=.23f-.306f*ss(13,54,f)+.068f*jolt+.018f*ringing+.028f*retreat;
   carrier.y=-.19f+.268f*ss(8,58,f)-.061f*jolt;
   carrier.x=-.18f+.106f*ss(24,52,f)+.034f*ringing;
   V front=foil::bagPoint(.955f,.64f,squeeze),back=foil::bagPoint(.955f,.64f,squeeze,false);
   black.frame=carrier;black.pos=(front+back)*.5f;black.roll=1.26f;black.slant=.23f-.067f*jolt;
   black.turn=-.219f-.14f*squeeze;black.force=1.f;black.gap=(front.z-back.z)*.5f-1.49f;
   black.wrist=.18f;black.fan=.14f;black.pinky=.237f;black.pulse=jolt;
   lens.target=mix(V(.2f,10.1f,6.8f),V(99.7f,-4.6f,9.f),movement)+V(1.7f*ss(62,87,time),0,0);
   lens.field=117.5f+218.f*movement-3.88f*ss(58,93,time);
   lens.tilt=-2.9f+8.41f*movement;lens.yaw=-4.1f+7.68f*movement;lens.dist=478.f+193.f*movement;
   lens.bank=-.82f+.93f*movement-.36f*ss(59,89,time);
   lens.stop=.405f-.17f*movement;
   lens.sharp=mix(drop,carrier.op(V(0,-18.1f,32.3f)),ss(28,52,time));
 }

};
void World::scene(float frame){
 float gesture=(release&&frame<89.f)||(solo&&frame>82.f)?frame:2.f*floorf(frame*.5f);
 Take a(gesture,frame);
 if(who){
   float press=ta(gesture,34,6,6)+.81f*ta(gesture,48,5,7);
   float sway=jig(gesture,34,9.87f,4.9f)+.66f*jig(gesture,49,8.76f,5.1f);
   for(int k=0;k<staticCount;k++)if(meshes[k].group==2){
    for(auto&v:meshes[k].v){
      float d=gauss((v.rest.x-16.f)/34.f);
      v.p=v.rest+d*V(.69f*press+.31f*sway,1.26f*press+.36f*sway,-1.31f*press+.41f*sway);
    }
   }
 }
 auto act=[&](Take& b){
  if(offence)b.offence();if(chance)b.chance();if(dictate)b.dictate();if(who)b.who();
  if(solo)b.solo();if(release)b.release();if(encore)b.encore();
 };
 act(a);
 if(frame!=gesture){Take dolly(frame,frame);act(dolly);a.lens=dolly.lens;}
 a.restore();int k=meshes.size();sugar.amount=0;
 if(a.drawWrap){foil::paper(*this,a.candy);apply(k,a.root);}
 if(a.drawSweet){
  k=meshes.size();foil::sweet(*this,a.candy);
  if(a.freeSweet){
   apply(k,a.drop,a.angle);
   sugar.amount=encore?1.f:ss(75,80,frame);
   if(sugar.amount>0){
    V n=a.l.vec(V(0,0,-1)).unit();
    V point=a.l.rest(.63f*ss(92.f,80.f,frame)*(!encore))-n*5.94f;
    sugar.cast(meshes[k],keyDir,a.drop,a.angle,n,point);
   }
  }else apply(k,a.root);
 }
 hand(a.l);if(!encore&&a.drawWrap)hand(a.r);
 if(a.bag){k=meshes.size();foil::bag(*this,a.squeeze);apply(k,a.carrier);hand(a.black);}
 const Lens& o=a.lens;
 cam.set(W,H,o.target,o.field,o.tilt,o.yaw,o.dist,o.bank);
 focus=(cam.eye-o.sharp).dot(cam.z);blur=o.stop;
 exposureTarget=o.target;shadowRange=max(145.f,o.field*1.38f);
}
