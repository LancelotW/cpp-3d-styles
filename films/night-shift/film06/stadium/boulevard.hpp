#pragma once
#include "city.hpp"
namespace plate {
inline void poster(V corner,double W,double tilt,int id){
 save();translate(corner.x,corner.y);turn(tilt);scale(W/100.,W/100.);
 Ink board=id%3==1?corn:id%3==0?red:paper,a=id%3==1?track:blue,b=id%3==1?blue:red;
 poly({{-1,1},{100,-2},{100,148},{91,149},{84,143},{82,151},{-3,151}},night,.82);
 vector<V> shape={{.0,.0},{99,-1},{100,104},{95,116},{99,121},{96,139},{74,144},{67,139},{50,146},{41,141},{39,146},{12,148},{5,145},{.0,142}};
 poly(shape,board);save();path(shape);clip();
 if(id%3==0){
   for(int i=0;i<12;i++){
    double r=1.+5*i;
    line({{8.+5*i,151},{8.+5*i,109}},2.4,paper);
    begin();move({8.+5*i,109});
    thru({8.+5*i,71+r*.5},{39,-19},{126,-21+r*.86});stroke(paper,2.4);
   }
   disc({72,94},30,corn);disc({66,88},14,blue);
   poly({{65,99},{82,106},{79,130},{68,119},{60,132},{60,112},{46,108}},pine);
 }else{
   for(int k=0;k<14;k++){
    double r=6.+k*5.6;
    ring({36,63},r,2.75,k%4==0?b:a);
   }
   for(int i=0;i<3;i++){
    line({{-6,108.+i*4},{52,108.+i*4},{73,87.+i*4},{118,87.+i*4}},2.,b);
   }
   disc({36,63},14,board);disc({36,63},10,b);
   poly({{14,145},{63,116},{79,47},{83,80},{104,66},{81,137},{46,155}},b);
   for(int j=0;j<4;j++)seg({12,131.+j*2},{50,131.+j*2},1.1,a);
 }
 for(int j=0;j<46;j++){
   int k=417*j+37*id;
   V p{u(k,3)*100,u(k,4)*150};
   seg(p,p+V{2+u(k,51)*12,-.6},.9,paper,.7);
 }
 poly({{72,144},{96,121},{84,127},{78,132}},0xfce3bd);
 restore();restore();
}
inline void column(V root,double height,double width,double shear,int id,bool pasted){
 save();translate(root.x,root.y);skew(width/165.,0,shear*width/165.,height/650.,0,0);
 std::initializer_list<V> surface={{-81,4},{-66,-394},{-89,-497},{-178,-631},{-173,-653},{180,-653},{189,-626},{91,-486},{65,-384},{77,0}};
 poly(surface,0x201a3b);
 poly({{-68,0},{-52,-392},{-75,-499},{-154,-629},{-123,-640},{-23,-529},{5,-402},{7,3}},0x352052);
 poly({{36,0},{30,-401},{54,-501},{144,-636},{183,-632},{89,-483},{65,-390},{77,0}},0x18162d);
 poly({{-81,-2},{-67,-403},{-89,-497},{-178,-631},{-165,-621},{-75,-490},{-60,-398},{-73,-66}},0xa93962);
 poly({{65,-398},{79,-460},{167,-603},{177,-610},{86,-454},{70,-371},{77,-5},{69,4}},0xeb604f);
 line({{-60,-417},{-21,-395},{62,-413}},4.7,night);
 for(int i=0;i<11;i++){
  double y=-35-33*i;
  double h=3+11*u(id,i);
  seg({-65,y},{62-14*u(id+5,i),y+h},1.53,night);
  for(int k=0;k<8;k++) {
   int f=411*id+39*i+63*k;
   rect(-56+103*u(f,29),y+u(f,3)*19,3+u(f,11)*5,2.3,pick({0x48316e,night,0x743066},f),.58);
  }
 }
 for(int i=0;i<46;i++){
  double x=-54+u(id*751,i)*110;
  double y=-72-479*u(id*3,i+33);
  seg({x,y},{x-.5,y+u(id*599,i)*50},.56+1.82*u(id*913,i),i%4?0x332153:0x894064,.64);
 }
 if(pasted){
   poster({-60,-252},84.,-.126,id+4);poster({-13,-222},73,.024,id);
   poster({-68,-149},51,-.036,id-2);
   poly({{-65,-50},{10,-59},{14,-43},{-1,-39},{-17,-44},{-32,-36},{-61,-38}},0x753257);
 }
 poly({{-99,6},{-96,-24},{75,-30},{104,-15},{108,15}},night);
 restore();
}
inline void overpass(double shift,double tilt){
 // A forked concrete flyover and the darker counter-diagonal of a second deck.
 save();translate(-shift,tilt);
 column({338,644},472,99,-.24,3,true);
 column({1380,636},488,73,.085,7,false);
 column({2012,651},585,108,.156,9,true);
 poly({{-176,-221},{2473,18},{2491,142},{-180,213}},0x2f2153);
 poly({{-230,-66},{2490,54},{2481,114},{-240,188}},0x14142d);
 poly({{-180,159},{2410,109},{2484,132},{-200,205}},0x491c4b);
 for(int i=0;i<6;i++)seg({-230.,27.+i*27},{2531,103.+i*5},i==5?8:3,0x25204a);
 seg({-208,201},{2470,130},4.8,0xd64168);
 for(int i=0;i<41;i++){
  double x=-193+i*64.,y=202-.027*(x+208);
  line({{x,y},{x-2.4,y-16},{x+46,y-24}},3.2,night);
 }
 restore();
}
inline void parked(V a,double W){
 save();translate(a.x,a.y);scale(W/450,W/450);
 oval({2,2},236,17,night);
 auto tyre=[&](double x,double y,double rx){
  oval({x,y},rx,43,night);oval({x,y},rx*.73,33,0x42204b);
  oval({x+1,y},rx*.52,24,0xeda960);oval({x+2,y-2},rx*.38,19,bruise);
  oval({x+1,y-3},rx*.23,11,0x884062);oval({x-2,y-8},rx*.14,5,0xf5d495);
 };
 tyre(-132,-32,42);tyre(134,-32,42);tyre(194,-33,26);
 begin();move({-223,-40});thru({-220,-101},{-190,-92},{-151,-116});
 thru({-112,-144},{-80,-187},{-17,-189});thru({56,-195},{77,-173},{122,-119});
 thru({175,-103},{233,-100},{238,-74});to({230,-36});to({178,-31});
 thru({171,-99},{91,-103},{89,-33});to({-84,-29});thru({-94,-97},{-173,-97},{-181,-34});close();fill(0xe45d3e);
 poly({{-215,-66},{-145,-103},{102,-104},{112,-86},{-41,-81},{-179,-66}},0xfca554);
 begin();move({-141,-112});thru({-95,-153},{-83,-177},{-23,-178});to({-9,-113});close();fill(0x191c3a);
 begin();move({-15,-178});thru({58,-184},{72,-161},{107,-113});to({0,-113});close();fill(0x232247);
 poly({{40,-175},{68,-161},{100,-115},{72,-116}},0x65305b);
 poly({{-123,-111},{-74,-158},{-45,-169},{-91,-111}},0x553161);
 line({{-211,-71},{-88,-94},{105,-94},{222,-85}},3.4,paper);
 line({{-6,-106},{-9,-49},{77,-50},{96,-90}},2.7,0x9e2c45);
 seg({16,-93},{34,-93},3,paper);
 poly({{157,-92},{231,-86},{234,-50},{176,-45}},0x39183d);
 for(int j=0;j<5;j++)seg({177,-76.+j*6},{229,-75.+j*6},1.9,corn);
 line({{162,-40},{237,-45},{243,-54}},8,paper);
 seg({-229,-33},{-185,-33},7,0xe3a95a);
 for(V p: {V{164,-80},V{225,-82}}){
  disc(p,16,night);disc(p,13,corn);disc(p,9,paper);spark(p,34,1,paper,.87);
 }
 rect(-223,-69,6,15,red);restore();
}
inline void pavement(const Lens& L,double top){
 rect(-3,top,2006,1210-top,0x462048);
 poly({{-50,top-4},{2160,top-43},{2181,top+8},{-10,top+53}},0x181930);
 seg({-53,top+52},{2032,top+6},4,dye(red,fire,.7));
 poly({{-70,top+62},{2214,top-1},{2129,top+94},{-64,top+213}},0x7a294c);
 poly({{-40,top+144},{2150,top+2},{2120,top+42},{-72,top+194}},0xbd354c);
 for(int i=-1;i<29;i++){
  double x=91*i-fmod(L.X*36,91.),y=top+48-.022*x;
  seg({x,y},{x-24,y-28},2.26,0x382147);
 }
 for(int i=0;i<700;i++){
  int s=i*367+11;
  double x=-5.+u(s,9)*31.;
  double d=1.38-7.6*u(s,2);auto q=L.world(x,d);
  if(q.y>1010||q.y<top+9||q.x< -160||q.x>2040)continue;
  double w=L.m*(.008+.121*u(s,6));
  seg(q,q+L.right()*w,max(.61,L.m*(.003+.011*u(s))),pick({0xe2534b,0x181833,0x5e2451,0xfd935c},s),.65);
 }
}
inline void road(){
 auto p=actor::sample("road",sec);
 double x=p.x,t=sec,s=x/16.4674;
 double m=97./(1.-.0487*x);
 double X=89.+40.3*x/(1-.0373*x)+483*E(6.8,8.8,t);
 double y=709+63*s+123*pow(s,4);
 Lens L{{X,y},m,-.043,x,.218,21,-.62};
 double drift=35*E(.0,8.,t);
 sky(-x*1.78,.923,558,drift*.16);
 diskSun({1418.-x*2.1,323.+drift*.18},113,0xffd86b);
 cloud(1183.-x*2.8,340.+drift*.15,443,27,13,0xff9161,.87);
 mountain({-282.-x*3.6,277+drift*.25},1254,285,9,false,0x9b3e76,0xc55074);
 mountain({651.-x*4.2,211+drift*.23},1329,352,12,true,0x7b3167,0xb23f74);
 mountain({1358.-x*5.3,376+drift*.24},1390,226,81,false,0x702763,0x9e3965);
 muralCity(x*6.8,drift*.42);
 mosaicTower({820.-x*7.2,634+drift*.43},.856,51);
 treeBand(x*12.,639+drift*.17);
 overpass(x*19.7,drift*.47);
 pavement(L,631.+drift*.22);
 double cw=345.+s*135;
 V car={363.-x*46.1,692.+s*31};
 V lamp=car+V{cw*.458,-cw*.181};
 poly({lamp+V{0,-4},{lamp.x+2101,lamp.y+74},{lamp.x+1865,lamp.y+248},{lamp.x,lamp.y+12}},0xffbe55,.25);
 poly({lamp,{lamp.x+1556,lamp.y+155},{lamp.x+1022,lamp.y+178},lamp+V{0,9}},0xffcb5a,.31);
 poly({lamp+V{2,8},lamp+V{967,133},lamp+V{796,155}},0xffdb71,.24);
 for(int i=0;i<13;i++){
  double d=181+u(179,i)*1107,ang=.092+sym(473,i)*.063;
  V a=lamp+V{d,d*ang},b=a+V{191+173*u(79,i),ang*(191+173*u(79,i))};
  brush(a,b,1.2+u(531,i)*6,i+908,0xffda7d,.18);
 }
 for(int i=0;i<151;i++){
  auto q=L.world(-.2+u(97,i)*16.1,-.48+.67*sym(38,i));
  if(q.x<lamp.x||q.x>lamp.x+1761||q.y<lamp.y+(q.x-lamp.x)*.075||q.y>lamp.y+(q.x-lamp.x)*.18)continue;
  seg(q,q+L.right()*(1.7+.054*L.m*u(193,i)),.7+u(83,i)*1.62,0xffc458,.74);
 }
 parked(car,cw);
 for(int n=0;n<12;n++){
  auto a=L.world(n*3.,-2.17),b=L.world(n*3.+1.76,-2.17);
  if(a.x< -850||a.x>2150)continue;
  brush(a,b,m*.035,n*371,paper,.69);
 }
 for(int i=0;i<3;i++){
  double a=(i*1432.-580.)-77.*x;
  poly({{a,1020},{a+302,1020},{a+669,654},{a+561,646}},0x231932,.79);
 }
 L.shade(p,2.75,.19,0x2b1538);
 L.draw(p,4);
 double wake=E(2.77,4.08,t)*(1.-E(6.36,7.65,t));
 if(wake>.01)for(int i=0;i<2;i++){
  V h=L.loc(A(p.heel[i]));
  V e=L.loc(A(p.heel[i])+V{-.018,-.049});
  double s=E(.0,.078,p.clearance[i]);
  seg(h+V{-1,-1},e,max(.77,L.m*.005),0xffcb5b,wake*.83);
  if(s>.05)spark(e,3.9+wake*3.1,2,corn,.36*s*wake);
 }
 double q=88.-x*98.;
 column({q,924+drift},1034.,333.,-.116,2,true);
 column({2210.-x*128.,991+drift},1175.,181.,.125,10,true);
 for(int i=0;i<5;i++){
  double a=-49.+i*104.-123.*x;
  if(a> -160)agave({a,1024.},140+85.*u(i,47),38+i,night,0x133955);
 }
}
} // namespace plate
