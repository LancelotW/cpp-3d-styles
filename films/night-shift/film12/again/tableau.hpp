#pragma once
namespace again {
// The red passes behind the white sock, in front of the far paw, and
// finally underneath the muzzle. Paint and scumble them as a single group.
inline void dogAndBall(CGContextRef g,const Action& a){
 const Cues& c=a.c;
 auto& p=c.p;
 oils::neck(g,p);
 dog::atelier::Painter b(p,dog::Style::Oil);
 auto print=[&](){dog::paint(g,b.stack);b.stack.clear();};
 b.tail();b.drawLeg(3);b.drawLeg(1);b.torso();b.backMarks();
 dog::atelier::Pigment(b).body();b.drawLeg(2);
 print();
 V ball=c.ball;
 if(a.f>152){
   // A warm glancing reflection on the linen of the far paw.
   wash(g,ball+V(28,9),76,53,0x682413,.29f*ss(154,166,a.f));
 }
 CGContextSaveGState(g);
 CGContextTranslateCTM(g,ball.x,ball.y);CGContextScaleCTM(g,a.rx/c.rad,a.ry/c.rad);
 RedBall::lay(g,{0,0},c.rad,a.roll,c.t);
 if(a.f>174){
   CGContextBeginPath(g);
   CGContextAddEllipseInRect(g,CGRectMake(-c.rad,-c.rad,2*c.rad,2*c.rad));CGContextClip(g);
   float load=ss(177,180,a.f)*(1-ss(214,233,a.f));
   // Contact occlusion follows the pad over the round red surface.
   V s=asPos(p.paw[0])-ball;
   wash(g,{s.x+2,s.y-2},52,21,0x4a1108,.76f*load,-.025);
   wash(g,{-31,-8},26,53,0x981006,.46f*ss(216,231,a.f),-.32);
   wash(g,{1,-40},59,28,0x490711,.69f*ss(238,258,a.f),-.13);
   wash(g,{-4,-40},42,11,0x280618,.81f*ss(253,258,a.f),-.137);
   wash(g,{15,36},31,15,0xff6938,.28f,.21);
 }
 CGContextRestoreGState(g);
 b.drawLeg(0);
 // Tint the white sock locally, preserving the little broken streaks of
 // reflected light along its lower edge.
 float amount=ss(176,180,a.f);
 if(amount>0){
   for(auto& mark:b.stack)if(mark.part==dog::Part::Sock||mark.id/10000==30){
     dog::P centre{};
     for(auto q:mark.points)centre=centre+q;
     centre=centre/double(mark.points.size());
     float d=len(float(centre.x-ball.x),float(centre.y-ball.y));
     float tint=.14f*amount*ss(123,38,d);
     mark.rgb=dog::atelier::tint(mark.rgb,0xde7551,tint);
   }
 }
 print();
 b.collar();b.enamel();b.ear(1);b.chin();b.tongue();b.head();b.ear(0);
 b.muzzle();b.eye();b.faceMarks();dog::atelier::Pigment(b).face();
 print();
}
// Shadows are cast in the coordinates of the carpet, independently of
// both the reflected light and the moving camera.
inline void ground(CGContextRef g,const Action& a){
 auto& c=a.c;auto& p=c.p;float Y=c.carpetY;
 V foot((p.hip.x+p.shoulder.x)*.5f,Y);
 wash(g,foot+V(63,4),470,69,0x230e0c,.49f,-.014f);
 wash(g,foot+V(-117,-12),511,81,0x1c0b08,.79f);
 wash(g,foot+V(18,-8),383,26,0x120904,.96f);
 wash(g,foot+V(-212,-5),343,19,0x180908,.86f);
 float jaw=ss(231.f,66.f,Y-p.nose.y);
 wash(g,{float(p.hip.x)+37,Y-20},161,41,0x1b0d07,.88f);
 wash(g,{float(p.nose.x)+24,Y-4},160-36*jaw,76-23*jaw,0x240f05,.59f*jaw,-.09f);
 for(int k=0;k<4;++k){
   V paw=asPos(p.paw[k]);
   float floor=k==0?Y+20*ss(208,238,a.f):k==1?Y-5:Y,d=sat((floor-paw.y)/c.g);
   wash(g,{paw.x+27*d,floor+4},47+181*d,12+57*d,0x2e0d06,.916f-.61f*ss(.006f,.18f,d)-.16f*d,-.025f);
   if(p.planted[k]&&d<.022f) {
     wash(g,{paw.x,floor+1},37,6.8f,0x110808,.56f);
     if(k<2)wash(g,{paw.x-4,floor-.4f},40,4.7f,0x180904,.88f);
   }
 }
 float rise=max(0.f,a.footY-a.ry-c.ball.y),d=sat(rise/c.g);
 wash(g,{c.ball.x+69*d,a.footY+3},63+61*d,13+31*d,0x290905,.78f-.51f*d,-.018f);
 wash(g,{c.ball.x+4,a.footY-1},41+10*d,7+15*d,0x170909,.87f*ss(65.f,0.f,rise),-.017f);
 wash(g,{c.ball.x-12,a.footY+7},29,5,0xad2912,.17f*ss(35.f,0.f,rise));
}
inline void paintGroup(CGContextRef g,const Action& a,oils::Box crop,double scale){
 const auto& c=a.c;auto& cam=c.cam;
 double density=clamp(scale*.9,1.26,2.88);
 density=min(density,sqrt(2.14e6/(crop.w*crop.h)));
 crop.x=floor(crop.x*density)/density;
 crop.y=floor(crop.y*density)/density;
 oils::Board board(crop,density);
 float f=a.f;
 float duration=.17f*a.hold(119,128,140,144)+.11f*a.hold(144,147,156,166)
        +.135f*a.hold(168,171,180,182)+.086f*a.hold(214,219,226,232);
 // Repaint all the bones five times through the fastest part of the
 // swing. Each sample is registered through its own perspective.
 if(duration>.033f&&f!=144&&f!=156){
   Shutter exposure(c);vector<Action> moments;
   int N=duration>.12f?5:3;
   moments.reserve(N);
   for(int i=0;i<N;++i){
     float dt=(float(i)/(N-1)-.5f)*duration;
     auto& take=moments.emplace_back(f+dt,cam.W,cam.H);
     auto& sample=exposure.sequence.emplace_back();sample.c=take.c;
     sample.weight=(i==0||i==N-1)?3:5;
     auto project=[&](V pos){V s=take.c.cam.proj(pos);return cam.plane(s.x,s.y);};
     V root(1250,1140);
     V o=project(root),X=(project(root+V(417,0))-o)/417,Y=(project(root+V(0,417))-o)/417;
     V off=o-X*root.x-Y*root.y;
     sample.placement=CGAffineTransformMake(X.x,X.y,Y.x,Y.y,off.x,off.y);
   }
   int i=0;exposure.paint(board,[&](CGContextRef cg,const Cues&){dogAndBall(cg,moments[i++]);});
 }else dogAndBall(board.cg,a);
 board.scumble(.64,.97,2);
 oils::Panel plate;plate.adopt(board);plate.draw(g);
}
inline void art(Canvas& pane,const Action&a){
 auto& c=a.c;auto& cam=c.cam;
 float left=2000,right=0,top=1500,bottom=0;
 for(float x:{-.02f,1.02f})for(float y:{-.02f,1.02f}){
   V q=cam.plane(x*cam.w,y*cam.h);
   left=min(left,q.x);right=max(right,q.x);top=min(top,q.y);bottom=max(bottom,q.y);
 }
 left=max(0.f,floorf(left));right=min(2000.f,right);top=max(0.f,floorf(top));bottom=min(1500.f,bottom);
 float scale=min(5.2f,cam.scale*1.18f);
 int w=max(16,int(ceilf((right-left)*scale))+3),h=max(16,int(ceilf((bottom-top)*scale))+3);
 pane.image.setup(w,h,left,top,scale);
 auto g=pane.image.g;
 oils::paint(g,c.open,a.handClock,cam.aim.x);
 ground(g,a);
 float l=max(857.f,left-24),r=min(2010.f,right+24),t=max(766.f,top-24),b=min(1327.f,bottom+24);
 if(l<r&&t<b)paintGroup(g,a,{l,t,r-l,b-t},scale);
 oils::fingers(g,c.open,a.handClock);
 oils::foreground(g,c.sec,cam.aim.x);
 pane.image.finish();pane.linen.prepare();
}
struct Studio {
 Gallery gallery;
 void shoot(const Action& a){
   auto& c=a.c;
   if(a.f<74){
     gallery.setup(c);
     gallery.paint();
     brine::Pendant().draw(gallery);
     optics::kernel(gallery.screen,c);
   }else{
     auto& cam=c.cam;
     gallery.c=c;gallery.light.set(c);
     gallery.screen.fresh(cam.W,cam.H);
     art(gallery.pane,a);
     if(a.f<284){
       // Here we remain on the varnished surface. Keep the museum light
       // including the moving edges of the reflected window panes.
       for(int j=0;j<cam.H;j++)for(int i=0;i<cam.W;i++){
         V ray=cam.ray(i,j);float dep=cam.focus;
         int k=j*cam.W+i;
         gallery.screen.rgb[k]=gallery.panel(projectZ(cam.origin,ray,0),ray,dep);
         gallery.screen.z[k]=dep;
       }
     }else{
       gallery.frame.prepare(false);gallery.label.make();gallery.paint();
       auto focus=c;focus.t=99;optics::kernel(gallery.screen,focus);
     }
   }
   optics::dust(gallery.screen,c,gallery.light);
   gallery.screen.write();
 }
};
}
