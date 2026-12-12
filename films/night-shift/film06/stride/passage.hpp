#pragma once
#include "camera.hpp"
#include "sky.hpp"
#include "focus.hpp"
namespace plate {
inline void through(const Lens& L,double edge){
 // Through the amber light we can just make out the bank on the other side of the track.
 flood(0x05917a);
 rect(-80,-5,2350,404,0x78ce9a);
 rect(-80,-5,2350,314,0xf9cd68);
 rect(-80,-5,2350,154,0xfdb353);
 cloud(968-L.X*19,60,952,84,451,0xffec9e,.81);
 double scroll=-L.X*17.;
 auto lineY=[&](double x){return 336.-.084*x+43.*sin(.0031*(x-scroll));};
 auto traverse=[&](double y){
  vector<V> path;
  for(int i=0;i<=50;i++){
   double x=-67+i*44.;
   path.push_back({x,lineY(x)+y+.058*x*y/320.});
  }return path;
 };
 auto pool=traverse(.0);pool.insert(pool.end(),{{2180,601},{-160,633}});
 poly(pool,0x178775);
 for(int j=0;j<33;j++){
  auto v=traverse(j*7.7+3.);
  line(v,j%8==0?6.5:3.7,j%8==0?0x056a64:0x32a27f,.76);
 }
 for(int i=0;i<12;i++){
  double x=i*229.+scroll;
  poly({{x,lineY(x)},{x+10,lineY(x)},{x+91,lineY(x)+268},{x+65,lineY(x)+268}},0x53c38b);
 }
 for(int j=-1;j<44;j++){
  double x=j*61.+scroll,y=lineY(x);
  flag({x,y},31.+8*u(93,j),16.+8*u(99,j),j+15,.3,.4);
 }
 for(int i=0;i<120;i++){
   int id=i*37+11;
   double x=275.+u(id,1)*2084+scroll,y=lineY(x)+u(id,9)*254;
   if(i%5==0)oval({x,y},4.,8.,0xffcb65,.73);
   else seg({x,y},{x+3,y+8},3.44,0x025b5d);
 }
 line(traverse(252),6.5,0xffc462);
 line(traverse(261),4.1,0x087864);
 poly({{-13,650},{2132,531},{2132,987},{-15,1060}},0xe06140);
 for(int j=0;j<6;j++){
  seg({-20,679.+j*47},{2100,563.+j*49},3.6,0xffce65);
 }
 // The lip flares pale green, then gold, across one continuous area of paper.
 poly({{edge-142,-180},{edge+1080,-204},{edge+416,971},{edge-394,1040}},0x18af91,.51);
 poly({{edge-123,-40},{edge+217,-96},{edge+674,970},{edge-94,1024}},0xffdc71,.82);
}
inline void passageWall(const Lens& L,const actor::Pose& p){
 save();L.set();
 auto X=[&](double world){return world-p.x;};
 // The relief is cut in the concrete, not a second picture behind him.
 rect(-8,-4,18,5.3,0x171835);
 poly({{-8,-3.4},{8,-2.32},{8,-.08},{-8,.22}},0x203261);
 poly({{-8,-3.4},{8,-2.32},{8,-1.56},{-8,-.67}},0x272157);
 poly({{-8,-.31},{8,-2.34},{8,-.25},{-8,-.16}},0x133854);
 poly({{X(.31),-1.79},{X(5.03),-2.33},{X(7.),-.627},{X(1.73),-.35}},0x144567);
 poly({{X(1.61),-1.86},{X(5.03),-2.33},{X(6.77),-.69},{X(3.22),-.48}},0x126371);
 poly({{X(2.11),-1.63},{X(5.03),-2.19},{X(6.64),-.68},{X(3.36),-.48}},0x105864);
 for(int j=0;j<5;j++){
  double z=-.094*j;
  seg({X(-1.7),-1.13+z},{X(7.1),-2.74+z},.036,j%2==0?0x364578:0x172142);
 }
 for(int j=-4;j<13;j++){
  double x=X(1.466*j+.36);
  seg({x-.17,-2.37},{x,-.125},.0055,night,.87);
  seg({x-.16,-2.37},{x+.01,-.125},.003,0x4c8b86,.63);
  for(int k=0;k<11;k++){
   int id=1251*j+k*93;
   double y=-2.03+k*.184;
   if(k%3==0){
    disc({x+.052+.07*y,y},.014,0x172447);
    disc({x+.056+.07*y,y-.003},.005,0x35a68d);
   }
   seg({x-.007+.072*y,y},{x+.073*y,y+u(id,9)*.16},.011,0x2d3971,.66);
  }
 }
 for(int j=-6;j<14;j++){
  int id=j*3619+67;
  double x=X(j*.746-.2);
  if(x< -5||x>5)continue;
  for(int i=0;i<96;i++){
   int k=id*31+i*736;
   double z=x+u(k,29)*.74,v=-.11-2.15*u(k,9);
   double d=.001+.016*sq(u(k,2));
   Ink c=pick({0x449982,0x272450,0x121832,0x126978},k);
   poly({{z,v},{z+d,v-.001},{z+.64*d,v+1.31*d},{z-.52*d,v+d}},c,.46);
   if(i%13==0)seg({z,v},{z+.003,v-.046-.18*u(k,5)},d*.68,c,.61);
  }
 }
 const double top=-actor::motion::railHeight;
 poly({{X(-5.),top},{X(4.68),top},{X(5.04),top+.276},{X(7.3),top+.276},{X(7.3),-.158},{X(-5.),-.158}},0x20335c);
 for(int j=-2;j<14;j++){
  double x=X(j*.82+.15);
  seg({x,-.86},{x-.029,-.155},.007,0x171937);
  seg({x+.011,-.86},{x-.019,-.155},.003,0x425479);
  for(int i=0;i<16;i++){
   int id=j*297+i*17;
   double y=-.19-u(id)*.65,z=x+u(id,9)*.704;
   seg({z,y},{z+.012+.086*u(id,2),y-.003},.006+.005*u(id,5),i%2?0x252449:0x385777,.51);
  }
 }
 // A cap with depth. The light from the mouth of the tunnel skims the
 // top, catches on chipped arrises, and leaves a dark return underneath.
 auto course=[&](double depth,double shift,double width,Ink col){
  double y=top+depth;
  line({{X(-5),y},{X(4.63+shift),y},{X(5.01+shift),y+.276},{X(7.3),y+.276}},width,col);
 };
 course(.130,-.036,.074,0x151835);
 course(.156,-.057,.010,0x344a6b);
 course(.060,-.036,.078,0x11505b);
 course(.084,-.042,.015,0x0e2b46);
 course(.053,-.038,.011,0x0e6867);
 course(-.006,0,.064,0x133555);
 course(-.001,.003,.047,0x278a7d);
 course(.015,-.023,.017,0x49b590);
 course(.024,-.040,.006,0x9bd2a9);
 for(int j=-4;j<6;j++){
  double x=X(j*.774+.351);
  seg({x+.031,top-.022},{x-.021,top+.023},.006,0x124657);
  seg({x-.021,top+.021},{x-.024,top+.094},.005,0x0e243f);
  seg({x-.014,top+.025},{x-.015,top+.071},.003,0x408977);
  for(int k=0;k<13;k++){
   int id=j*1019+k*57;
   double z=x+.039+.652*u(id,9),d=.006+.046*u(id,7);
   double y=top-.012+.032*u(id,17);
   seg({z,y},{z+d,y-.004},.002+.006*u(id,15),k%4?0x9fc991:0x123b58,.56);
  }
 }
 if(p.brace>0){
  // The first contact extinguishes the glint beneath the heel of the
  // hand. Project a second, looser shadow for the arm as the elbow sinks.
  double clearance=max(0.,top-p.palm[1].y);
  double grip=p.brace*(1.-E(0.,.086,clearance));
  double h=p.palm[1].x;
  oval({h-.063-clearance,top+.004},.166+clearance,.020,0x11203a,.64*grip);
  oval({h,top+.005},.096,.010,0x110f29,.94*grip);
  V bend=A(p.elbow[1]);
  double cast=grip*(1.-E(0.,.135,top-bend.y));
  oval({bend.x-.035,top+.011},.091,.015,0x131834,.67*cast);
 }
 rect(-8,-.247,16,.081,0x181535);
 rect(-8,-.187,16,.019,0x344e70);
 rect(-8,-.158,16,.031,0x13162c);
 restore();
}
inline void shadowBreak(const Lens&L,const actor::Pose&p){
 save();L.set();
 double fall=E(5.43,6.44,sec);
 double step=-.154,d=.43-.355*fall,a=step/d,sx=2.03-.48*fall,carry=.29,w=1.073;
 save();clip(-8,step,16,1);skew(1,0,sx,d,0,0);ink(0x111329);actor::paint(g,p,1);restore();
 save();clip(-8,-6,16,6.+step+.001);skew(1,0,carry,w,(sx-carry)*a,step-w*a);ink(0x111329);actor::paint(g,p,1);restore();
 for(int i:{0,1}){
  double z=1.-E(.0,.062,p.clearance[i]);
  if(z>.01)oval({p.sole[i].x+.05,.001},.115,.012,0x0e1024,z);
 }
 restore();
}
inline void gate(){
 double t=sec;
 auto p=actor::sample("gate",t),first=actor::sample("gate",5.4);
 double stop=E(-.32,2.54,t),rise=E(3.55,6.93,t),gaze=E(2.24,3.70,t);
 double m=354.+110.*stop+21*gaze-124*rise;
 double x=408.+382.*stop-24.*gaze+366*rise+119*E(5.86,7.11,t);
 double y=784.+96.*stop+24.*gaze-75*rise;
 Lens L{{x,y},m,-.023,p.x,.19,14,-.31};
 V eye=L.loc(A(first.eye));
 double z=p.x-first.x;
 double edge=lerp(1660.-117*stop-36*gaze,eye.x-z*m,E(3.52,5.39,t));
 double ground=y-.154*m;
 double topY=88.-132*rise;
 double leftBottom=edge+.41*(ground-eye.y),leftTop=edge+.41*(topY-eye.y);
 through(L,edge);
 focus(4.23,0xf5be5a,.032);
 // The corner of the passage occludes the vista until the lens clears the wall.
 save();path({{-210,-20},{leftTop-.41*(topY+20),-20},{leftBottom,ground},{leftBottom+20,1100},{-210,1100}});close();clip();
 passageWall(L,p);restore();
 for(int j=0;j<5;j++){
  double q=-10-j*15.3;
  seg({leftBottom+q,ground+8},{leftTop+q-.41*(topY+80),-80},j==0?13:6.8,j==0?0x44c58f:j==1?0x078d78:0x122746);
 }
 // Ground and light pool are projected with the same lens as the performer.
 V seam=L.loc({0,-.154});
 V a=seam-L.right()*3210.,b=seam+L.right()*3210.;
 poly({a,b,{3320,1240},{-1210,1240}},0x171633);
 poly({a,b,b+V{157.,53},a+V{157.,53}},0x253057);
 poly({{leftBottom-1,ground-7},{2350,ground-38},{2440,1180},{leftBottom-1730,1207}},0x086e69);
 poly({{leftBottom+61,ground+9},{2370,ground-9},{2400,1160},{leftBottom-1334,1149}},0x20a67f);
 poly({{leftBottom+95,ground+10},{2382,ground-18},{2432,1120},{leftBottom-978,1121}},0xf2c96a);
 for(int j=-1;j<=16;j++){
  double X=j*.733+.12;
  seg(L.world(X,.84),L.world(X-1.17,-3.3),1.9,0x18223d,.68);
  for(int i=0;i<29;i++){
   int id=9197*j+71*i;
   V v=L.world(X+u(id)*.71,-2.84+u(id,9)*3.43);
   double w=.7+2.*u(id,7);
   seg(v,v+L.right()*(2+u(id,6)*26),w,pick({0x205669,0xffb66b,0x131837,0x11696e},id),.37);
  }
 }
 shadowBreak(L,p);
 L.draw(p,3);
 // The near face of a second buttress falls away much faster than the far wall.
 double near=1861.+74*stop+467*E(3.86,6.37,t);
 poly({{near-104,-60},{2650,-60},{2650,1270},{near+163,1270}},0x121327);
 line({{near-102,-47},{near+154,1210}},21,0x1c2442);
 line({{near-117,-47},{near+141,1210}},6.1,0x066b6a);
 double dist=239.-p.x*169.;
 poly({{-1663,-52},{dist+66,-52},{dist-40,1100},{-1520,1100}},0x101124);
}
}
