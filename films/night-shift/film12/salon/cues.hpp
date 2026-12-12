#pragma once
// Blocking in the reference frame of the picture, millimetres. Immersive
// travel and the gilt surround share exactly one canvas coordinate system.
struct Cues {
 int frame=0;
 bool closing=false,freedom=false,home=false,morning=false,fish=false;
 bool inPicture=false;
 double sec=0;float t=0,open=0;
 float switchOn=1,torch=0,dawn=0,escape=0,hang=0;
 float g=368,carpetY=1250,rad=368*.1175f;
 float carry=0;
 V ball,irisFocus;
 Camera cam;
 dog::Pose p;
 dog::Cue a;
 float speed()const{return 4.25f*g*2.25f;}
 float location(float s)const{
   float u=max(0.f,s-14.5f),ramp=.45f;
   return 1470.f+speed()*(u<ramp?.5f*u*u/ramp:u-.5f*ramp);
 }
 V bounce(float s)const{
  constexpr float bounce0=12.18f;
  float y=carpetY-rad;
  if(s<11.5f){
   auto p=oils::ball(open);return V(p.x,p.y,0);
  }
  if(s<bounce0){
    float u=(s-11.5f)/.68f;
    return V(cubic(990.f,1025.f,1018.f,1028.f,u),861.f+24.48f*u+(y-861.f-24.48f)*u*u,0);
  }
  float d=s-18.f;
  if(s>=17.748f){
   auto b=dog::matchBall(0,d);
   return V(location(s)+g/288.f*(b.x-831),1250.f+g/288.f*(b.y-792),0);
  }
  static const float beats[]={12.18f,13.08f,13.96f,14.60f,15.37f,16.235f,17.014f,17.748f,18.42f};
  static const float H[]={590,335,136,360,450,238,271,215};
  int k=0;while(s>beats[k+1]&&k<6)++k;
  float f=(s-beats[k])/(beats[k+1]-beats[k]);
  float X;
  if(s<13.08f)X=cubic(1028.f,1061.f,1866.f,2226.f,f);
  else if(s<14.5f)X=cubic(2226.f,2450.5f,2532.f,2584.f,(s-13.08f)/1.42f);
  else{
   float lead=mix(1114.f,590.f,ease(14.55f,16.7f,s))+72.f*flash(s,15.27f,.29f)-127*flash(s,16.47f,.34f);
   lead=mix(lead,(508.f+245.f*d)*(g/288.f),ease(16.84f,17.728f,s));
   X=location(s)+lead;
  }
  return {X,y-4.f*H[k]*f*(1.f-f)};
 }
 void action(){
  using M=dog::Move;
  float u=sat((t-10.1f)/1.4f);
  open=u*u*(1.5f-.5f*u)*(1.f-ss(94.50f,95.18f,t));
  a=dog::chase(sec);
  a.x=1462;a.y=carpetY;a.g=g;a.face=-1;a.move=M::Sleep;
  a.phase=sec*1.09;
  ball=bounce(min(t,17.999f));
  if(closing||morning||fish){
    a.ears=0; // The actor supplies the three ear ticks.
    a.wag=0;
  }else if(freedom){
    if(t<12.086f){a.ears=pulse(t,11.55f,.24f,.31f)*.16f;}
    else if(t<12.374f){a.move=M::Wake;a.u=ss(12.096f,12.374f,t);a.ears=min(1.f,float(a.u)*1.4f);a.gaze=-.6*a.u;}
    else if(t<12.73f){a.move=M::Rise;a.u=ss(12.374f,12.73f,t);a.ears=1.f;a.wag=.63f;}
    else if(t<13.26f){a.move=M::Turn;a.u=ss(12.73f,13.26f,t);a.x+=8.f*a.u;a.wag=.89f;}
    else if(t<14.5f){a.move=M::Bow;a.face=1;a.x=1470;
      a.u=ss(13.26f,13.69f,t)*(1.f-ss(14.39f,14.712f,t));a.wag=.996;
      a.ears=.42+.47*pulse(t,13.99f,.13f,.11f);a.gaze=.4f;
    }else{
      a=dog::chase(sec);a.g=g;a.x=location(t);a.y=carpetY;
      a.phase=(a.x-location(18))/(4.25f*g);
      if(t<14.76f){
       dog::Cue bow=a;bow.move=M::Bow;bow.x=1470;bow.u=1.f-ss(14.39f,14.716f,t);bow.ears=.48;bow.wag=.99;
       p=dog::blend(bow,a,ss(14.50f,14.76f,t));return;
      }
    }
    if(t>12.06f&&t<14.5f){a.pitch=-.38f*pulse(t,12.566f,.26f,.305f)+.223f*pulse(t,13.229f,.21f,.382f);a.gaze=clamp((ball.y-811.f)/430.f,-.7f,.7f);a.ears=max(a.ears,.41);
      if(t>12.68f&&t<12.82f)a.ears=1.f-.59f*ss(12.68f,12.82f,t);}
  }else if(home){
   a=dog::match(4,sec-86.);a.x=1390;a.y=carpetY;a.g=g;
   a.wet=1.f-.89f*ss(88.3f,91.67f,t)-.11f*ss(93.f,95.95f,t);
   if(t<88.f){
      a.pitch=.127*pulse(t,87.28f,.7f,.7f);a.ears=.59*pulse(t,87.81f,.23f,.17f);
   }else if(t<=91.5f){a.move=M::Shake;a.u=(sec-88.)/3.5;}
   else{
     a.wag=.63f+.2f*sin(t*11);a.wag*=1.-ss(95.f,96.f,t);
     float step=ss(91.93f,93.52f,t);
     // Approaching the hand. Shift the weight as each pad comes up.
     a.x=1390-100.f*step;
     for(int i=0;i<4;i++){
      constexpr float feet[4]={92.54f,93.04f,92.81f,92.13f};
      float f=ss(feet[i]-.213f,feet[i]+.23f,t);
      if(t>91.67f&&t<93.79f)a.pad[i]={100.f*(f-step)/g,-(.053f+.009f*(i%2))*4*f*(1-f)};
     }
     float back=ss(94.672f,95.44f,t);
     a.x+=172.f*back;
     for(int i=0;i<4;i++)if(t>94.65f&&t<95.49f){
      float f=ss(94.676f+(i%2)*.096f,95.27f+(i%2)*.151f,t);
      a.pad[i]={172.f*(back-f)/g,-.061f*4*f*(1.f-f)};
     }
     a.pitch=.22*pulse(t,92.07f,.54f,1.91f);
     a.lift=-.205*pulse(t,92.61f,.91f,1.84f)-.029*ss(93.36f,94.40f,t)*ss(94.84f,94.6f,t);
     a.ears=.61*pulse(t,92.31f,.58f,.96f);
     a.carry=1.f-ss(94.5f,94.76f,t);
     a.gaze=-.34f*pulse(t,93.65f,.55f,1.f);
     if(t>=94.66f&&t<95.51f){a.move=M::Rise;a.u=1.f-ss(94.693f,95.51f,t);}
     if(t>=95.51f){a.move=M::Wake;a.u=1.f-ss(95.51f,96.f,t);}
     a.phase=t*1.09;
   }
  }
  p=dog::pose(a);
  carry=a.carry;
  if(home){
   CGPoint dest=oils::ball(open);V inHand(dest.x,dest.y);
   ball=mix(asPos(p.ball),inHand,ss(94.16f,94.5f,t));
  }else if(morning||fish){ball={930,847};}
 }
 void lens(int W,int H){
  switchOn=closing?1.f-ss(6.282f,6.365f,t):0.f;
  torch=closing?ss(2.9f,3.45f,t)*(1.f-ss(5.7f,6.23f,t)):0.f;
  dawn=morning?.66f+.34f*ss(96.f,98.9f,t):(fish?1.f:0.f);
  if(closing){
    if(t<6.895f){
     float d=ease(.28f,6.12f,t),slow=ss(.05f,6.53f,t);
     float width=948+3010*d+984*slow+223.f*ease(3.2f,6.327f,t);
     V at(mix(1123.f,1065.f,d)-143*flash(t,1.82f,1.12f),mix(1017.f,1117.f,d)-152*flash(t,2.8f,1.44f)-21.f*ease(3.4f,6.16f,t));
     cam.set(W,H,at,width,-12.2+21.8*slow,3.45f-5.4f*slow,1.35f-1.77f*d,1.42f);
     inPicture=false;
    }else{
     float u=ss(6.8f,9.15f,t);
     cam.set(W,H,V(1260+39*u,1112+9*u),620-56*u,-4.5f+3.8f*u,2.4f,-2.5f+.7f*u,1.54f);
     inPicture=true;
    }
  }
  if(freedom){
    inPicture=true;
    float field=577,az=-6.f,el=2.f,bank=1.3f;
    V q;
    if(t<13.1f){
     float drift=ss(8.8f,11.31f,t),out=ease(10.98f,12.15f,t),out2=ease(12.04f,13.54f,t);
     float anticip=ss(13.09f,12.76f,t)*(out-out2);
     q={817+107*drift+175*out+491*out2+56*anticip,837+31.f*drift+183*out-84.f*out2+3*anticip};
     field=677-128*drift+626*out+876*out2;
     az=-7.f+6.3f*drift;el=2.9f-4.2f*out;bank=1.f-2.2f*out;
    }else{
     float wide=ease(12.04f,13.54f,t),fast=ss(13.15f,14.41f,t);
     float chase=ss(14.5f,15.63f,t),rush=ss(15.5f,16.66f,t),home=ease(16.43f,17.74f,t);
     q={1099+491*wide+403*fast+(location(t)-1470.f)-119*chase-155*rush,1051-84*wide+27*fast-77*chase+73*rush};
     field=1175+876*wide+210*fast+335*chase-692*rush;
     az=-.7f+3.2f*chase-6.8f*rush;el=-1.3f-4.f*chase;bank=-1.2f+3.56f*chase-5.21f*rush;
     field=mix(field,1920.f*g/288,home);
     q=mix(q,V(location(t)+(960-831)*g/288.f,1250.f+(540-792)*g/288.f),home);
     az*=1.f-home;el*=1.f-home;bank*=1.f-home;
    }
    // A little headroom for the high first rising arc.
    float headroom=flash(t,12.61f,.395f);
    q.y-=51.f*headroom;
    field+=179.f*headroom;
    cam.set(W,H,q,field,az,el,bank,1.76f);
  }
  if(home){
    float creep=ss(86.f,88.f,t),push=ease(87.87f,89.62f,t),out=ease(89.41f,92.61f,t);
    float settle=ss(92.2f,95.79f,t);
    float field=mix(1920.f*g/423.f-80*creep-553*push,4170.f,out)-631*settle;
    V q=mix(V(1390+(960-1010)*g/423.f-47*creep-134*push,1250+(540-820)*g/423.f-63*creep-67*push),
      V(1135,1020),out);
    q+=V(-105,-64)*settle;
    inPicture=t<89.67f;
    cam.set(W,H,q,field,-8.3f*creep+14.51f*out,4.f*creep-6.2f*out,-1.7f*push+2.14f*out,1.41f);
    if(t>=93.125f){
     float look=ss(93.08f,94.98f,t),down=ease(94.5f,96.37f,t);
     cam.set(W,H,V(1030.f-50*look+218*down,865.f+44*look+86*down),764-101*look+801*down,
      5.6f-9.f*down,1.6f-2.8f*look,-1.83f+2.6f*down,1.75f);
    }
  }
  if(morning){
    float u=ss(96,102.01f,t),v=ease(96.93f,101.97f,t);
    float field=4490-3370*v-920*u-67.f*ss(99.65f,101.81f,t);
    V q(992+368*u,1009+693*v+3.f*ss(100.39f,101.93f,t));
    cam.set(W,H,q+V(0,0,62*v),field,-9.5f+23.7f*u,-1.5f+12.5f*u,.37f-2.4f*v,1.58f);
  }
 }
 void setup(string shot,int n,int W,int H){
  frame=n;closing=shot=="closing";freedom=shot=="freedom";home=shot=="return";
  morning=shot=="morning";fish=shot=="fish";
  sec=n/24.+(closing?0.:freedom?9.:home?86.:morning?96.:102.);
  t=sec;action();lens(W,H);
 }
};
