#pragma once
// Film frames after the cut to daylight. The release and the first rebound
// keep the duration of FREEDOM to the nearest frame. Only the distance
// changes. The ball's track now passes between the two front paws.
namespace again {
constexpr float release=119, floor1=135, floor2=157, tap=171, stop=180,
                look=195, hook=213, nest=239, pillow=258, flutter=266, tail=313;
struct Action {
 float f;
 Cues c;
 float drawIn=0,press=0,rest=0,roll=0,handClock=0,footY=0,ry=0,rx=0;
 float S(float a,float b)const{return ss(a,b,f);}
 float E(float a,float b)const{return ease(a,b,f);}
 float peak(float a,float b,float d)const{return f<=b?S(a,b):1-S(b,d);}
 float hold(float a,float b,float d,float e)const{return S(a,b)*(1-S(d,e));}
 void lens(int w,int h){
   if(f<=24)return;
   if(f<74){
     // The same opening movement as the old morning, turned towards
     // the hand just as the first of the window bars reaches the sitter.
     float n=f/24.f,t=96.f+n;
     float u=ss(96.f,102.01f,t),v=ease(96.93f,101.97f,t);
     float travel=E(24,83),s=S(23,82);
     V q(992+368*u-121*s,1009+693*v-363*s);
     c.cam.set(w,h,q,4490-3370*v-920*u-917*travel,-9.5f+23.7f*u,
               -1.5f+12.5f*u-4*s,.37f-2.4f*v,1.58f);
   }else if(f<144){
     float near=S(73,118),follow=E(109,138),bounce=S(135,150);
     V q(817+108*near+185*follow+18*bounce,837+31*near+204*follow-77*bounce);
     c.cam.set(w,h,q,677-128*near+522*follow-71*bounce,
               -7+6.3f*near,2.9f-4.2f*follow,1-2.2f*follow,1.76f);
   }else if(f<156){
     // A single eye. The near ear slingshots up and the far one
     // turns a few frames later while the first is already on its way down.
     float s=S(142,161);
     c.cam.set(w,h,{1256+11*s,1141-23*s},346-24*s,-2.2f+s,1.4f,-1.1f,1.86f);
   }else{
     float opening=S(154,175),in=S(173,188),up=S(191,203);
     float lean=S(206,237),down=E(235,262),back=.95f*E(258,315)+.05f*S(280,340);
     // Widen only when his eyes turn to her. The empty outstretched
     // hand and the occupied paw answer each other across the diagonal.
     float invitation=E(185,204)*(1-E(208,237));
     float space=93*S(158,176)-16*up+16*lean-72*down-21*back+218*invitation;
     float width=691-69*opening-75*in+85*up-110*lean-49*down+1052*back+space;
     V q(1217+19*opening+11*in-21*up+37*lean-21*down+53*back+28*peak(282,301,329)-62*invitation,
         1153-38*opening+6*in-25*up+28*lean+30*down-126*back+14*peak(157,174,186)-54*invitation);
     c.cam.set(w,h,q,width,2.4f-3*lean-2.6f*back,-3.5f+4*down+.83f*back,
               -.68f+1.34f*up-.59f*down-.4f*back,1.77f);
   }
 }
 void lacquer(){
   // Opening mechanics are kept all the way to the last fingertip.
   handClock=clamp(11.5f+(f-release)/24.f,9.f,13.93f);
   float u=sat((f-85.f)/(release-85.f));
   c.open=u*u*(1.5f-.5f*u)-.072f*S(198,231)-.156f*S(264,299);
   drawIn=E(hook,nest);
   press=S(stop-.25f,stop+1)-.64f*S(stop+1,stop+4)-.36f*S(hook,hook+9);
   rest=S(257,259)+.32f*peak(257,259,263);
   // Squash through the bottom tangent. The ball gets a little wider
   // under the paw, then rounds out again as it rolls around the wrist.
   float compression=.119f*peak(floor1-.79f,floor1,floor1+2.3f)
       +.077f*peak(floor2-.72f,floor2,floor2+2.1f)
       +.040f*peak(tap-.87f,tap,tap+1.6f)+.107f*press+.048f*rest;
   ry=c.rad*(1-compression);rx=c.rad/sqrtf(1-compression);
   footY=c.carpetY+13*S(release,floor2)+4*S(floor2,stop)-9*drawIn;
   float bottom=footY-ry;
   if(f<release){
     auto b=oils::ball(c.open);
     c.ball={float(b.x),float(b.y)};
   }else if(f<floor1){
     float a=(f-release)/(floor1-release);
     c.ball={cubic(990,1025,1018,1028,a),861+24.48f*a+(bottom-861-24.48f)*a*a};
   }else if(f<floor2){
     float a=(f-floor1)/(floor2-floor1);
     c.ball={cubic(1028,1040,1043,1060,a),bottom-4*167*a*(1-a)};
   }else if(f<tap){
     float a=(f-floor2)/(tap-floor2);
     c.ball={cubic(1060,1071,1078,1094,a),bottom-4*63*a*(1-a)};
   }else if(f<stop){
     float a=(f-tap)/(stop-tap),hop=sat((f-tap)/5.f);
     c.ball={cubic(1094,1105,1128,1147,a),bottom-4*6.6f*hop*(1-hop)};
   }else{
     float run=5*S(stop,stop+1.6f)-1.95f*S(stop+1.6f,stop+4.8f);
     c.ball={1147+run+64*drawIn+2*peak(235,239,246)+.86f*peak(257,260,266),bottom};
   }
   roll=(c.ball.x-930.f)*.013f + S(tap,stop)*(c.ball.x-1094.f)*.009f;
 }
 // The lifted paw is positioned in carpet coordinates. Preserve the two
 // projected distances of the sleeping forearm and pastern. Roll the elbow
 // around the scapula instead of lengthening it to chase the ball.
 void foreleg(dog::Pose& p)const{
   if(f<=168)return;
   auto& l=p.rig.leg[0];
   using dog::P;
   double forearm=(l.elbow-l.ankle).len(),upper=(l.elbow-l.root).len();
   double pastern=(l.paw-l.ankle).len();
   P idle=p.at(l.paw);
   float lift=S(168,177),drop=powf(sat((f-177)/3),1.91f);
   float cup=S(214,234);
   float x=mix(float(idle.x),1169.f,S(170,176))-18.5f*S(175,180);
   float high=1129.f, onBall=c.ball.y-ry+4.85f;
   float y=mix(mix(float(idle.y),high,lift),onBall,drop);
   if(f>=stop){
     // As the pad rolls over the near flank, the ball is under the
     // wrist. The outside toes curl around it and settle into the pile.
     float turn=1.76f*cup;
     x=c.ball.x+3.5f-(55.f-12.f*S(228,242))*sinf(turn);
     y=onBall+(89+6*S(225,242))*(1-cosf(turn*.87f));
     x=mix(x,1175.3f,S(236,241));
     y=mix(y,1270.f,S(228,237));
   }
   l.planted=f>=240;
   l.weight=1-S(168,173)+S(179,181)-.35*S(212,220)+.35*S(230,239);
   l.toe=.26f*peak(169,174,179)-.09f*peak(177,180,186)+.49f*peak(212,225,238)+.025f*cup;
   l.paw=p.c.local({x,y});
   double angle=atan2(.051,.190)-.54*lift+.39*drop-.33*peak(214,223,235)+.13*cup;
   l.ankle=l.paw-dog::action::unit(angle)*pastern;
   // Shoulder turns a little towards us as he draws the ball in.
   // That brings the foreshortened humerus further into the picture.
   upper+=.012*hold(212,220,230,239);
   P v=l.ankle-l.root;
   double d=v.len(),u=(upper*upper+d*d-forearm*forearm)/(2*d);
   double height=sqrt(max(0.,upper*upper-u*u));
   l.elbow=l.root+v.unit()*u+v.unit().perp()*height;
   p.paw[0]=p.at(l.paw);p.elbow[0]=p.at(l.elbow);p.planted[0]=l.planted;
 }
 // Registration to the curved lower edge of the actual painted jaw.
 // Refit every sleeping exposure, leaving the contact point steady under
 // the minute rotary movement of a breathing ribcage.
 float clearance(const dog::Pose& p) const {
   dog::atelier::Brush b(p,dog::Style::Oil);b.chin();
   double gap=1e4;
   for(auto& plate:b.stack)if(!plate.detail){
     for(auto q:plate.points){
       double u=(q.x-c.ball.x)/rx;
       if(std::abs(u)<1)gap=min(gap,c.ball.y-ry*sqrt(1-u*u)-q.y);
     }
   }
   return float(gap);
 }
 void play(){
   if(f<140)return;
   auto& a=c.a;
   float first=hold(144,148,149,155),other=hold(146,150,152,158);
   float alert=hold(153,168,179,191),listen=hold(192,199,204,214);
   float drag=hold(211,218,230,241),blink=peak(203,206,211);
   float sink=S(238,258),breathe=sin((f-262)*.092f)*S(264,277);
   float height=6*S(144,153)+126*S(153,173)-10*S(181,191)+26*listen
          -15*S(208,225)+8*peak(217,225,237);
   float stretch=-.063f*S(153,171)+.022f*S(193,201)-.028f*S(212,232)+.024f*sink;
   float drop=.025f*peak(177,181,186)+.022f*peak(255,259,265);
   a.gaze=-.83f*hold(144,147,148,155)+.78f*S(150,158)-1.76f*hold(191,195,204,209);
   float eye=.50f*S(144,150)+.16f*peak(144,150,155)+.28f*S(155,160)-.23f*S(166,172)+.23f*S(191,196)
       -.19f*S(207,223)-.21f*S(230,239)+.094f*peak(243,246,251);
   a.blink=1-sat(eye)*(1-blink)*(1-S(245,256))*(1-.41f*peak(177,181,185));
   a.ears=.98f*first+.135f*alert+.28f*listen-.22f*peak(151,155,161)
        +.27f*peak(254,258,266)-.18f*peak(261,266,272);
   a.mouth=.105f*peak(201,208,218);
   a.pitch=.122f*alert-.329f*listen+.093f*drag-.057f*sink+drop+.011f*breathe;
   auto base=dog::action::evaluate(a);
   auto pose=[&](double dy){
     dog::action::Rig m=base;
     m.eye=m.eye+dog::P{stretch,-height/a.g+dy};
     m.s.y+=-.028*alert-.018*listen+.013*peak(178,181,185)+.005*breathe;
     m.leg[0].root.y=m.leg[1].root.y=m.s.y;
     m.s.x+=.023*peak(170,178,191)+.031*drag;
     m.leg[0].root.x=m.s.x+.034;m.leg[1].root.x=m.s.x-.015;
     m.head=.232;m.gaze=0;m.ear=-.621;
     dog::action::expression(m,a);
     m.earTip[0].x-=.047*first+.021*listen;
     m.earTip[0].y-=.039*first+.028*peak(251,258,264);
     m.earTip[1].y+=.134*first-.148*other-.032*peak(258,262,268);
     m.earTip[1].x-=.027*other;
     dog::action::tail(m,a);
     // A single knock against the rug, propagated from the tail base.
     float swing=peak(297,308,313)+.094f*peak(313,315,319);
     float across=hold(292,307,313,328);
     m.tail[1].y-=.024*peak(293,302,311);
     m.tail[2].x-=.045*across;m.tail[2].y-=.061*peak(295,305,312);
     m.tail[3].x-=.094*across;m.tail[3].y-=.124*peak(296,307,313);
     m.tail[4].x-=.211*across;m.tail[4].y+=.029*across-.176*swing;
     return dog::finishPose(a,m);
   };
   c.p=pose(0);
   if(f>239){
     float settle=powf(sat((f-239)/(pillow-239)),1.7f);
     c.p=pose((clearance(c.p)+4.1+1.8*peak(257,259,264))*settle/a.g);
   }
   foreleg(c.p);
 }
 Action(float frame,int w,int h):f(frame){
   c.setup("morning",int(f),w,h);
   c.t=c.sec=96.+f/24.;c.a.t=c.sec;
   lens(w,h);lacquer();play();
 }
};
}
