#pragma once
#include "birds.hpp"
namespace album {
// A peacock does the only sensible thing when startled and makes himself
// very splendid. The coverts open from back to front around a common hip.
inline void train(P p,double span,double opening,int seed){
    if(!visible(p,span*1.11))return;
    Dice dice(seed);double tremor=.5*sin(12.3*timeL)+.5*sin(17.5*timeL);
    for(int tier=0;tier<3;tier++){
       int n=23-tier*5;
       for(int index=0;index<n;index++){
          int j=(index%2?index/2:n-1-index/2);
          double u=j/double(n-1);
          double lift=step(.0,1.,sat((opening-.064*tier-.063*abs(2*u-1))*1.33));
          double tease=.021*sin(7.7*timeL+j*.57)+.015*tremor;
          double angle=mix(-pi+.17+.25*u, -pi+.15+2.17*u,lift)+tease;
          double length=span*(.74+.18*sqrt(1.-sq(2.*u-1)))*(1.-tier*.207)*dice.f(.96,1.04);
          P a=p;
          P v=vec(angle),q=v.perp();
          P tip=p+v*length;
          P bend=mix(a,tip,.53)+q*(.017*span*(1.-.46*tier)*cos(timeL*3.7+j*.66));
          C base=shade(tier%2?0x1a6965:0x187b71,dice.f(.76,1.16));
          double width=span*(.058+.017*lift)*(1.-.096*tier);
          Stroke plum(a);
          plum.B(bend-q*width*.83,tip-q*width*1.35-v*span*.062,tip+v*(width*.56),10)
              .B(tip+q*width*1.35-v*span*.062,bend+q*width*.83,a,10);
          paint(plum,base,hunter,.57);
          pen(Stroke(a).Q(bend,tip,9),tint(leaf,base,.5),.56);
          for(int k=0;k<10;k++){
             double t=.19+.06*k;
             P y=mix(mix(a,bend,t),mix(bend,tip,t),t);
             for(int s:{-1,1}){
                P z=y+q*(s*width*t*1.01)+v*(span*.069);
                pen(Stroke(y).Q(mix(y,z,.52)-q*s*.61,z,4),k%2?shade(base,1.34):jade,.43);
             }
          }
          P eye=tip-v*(width*.67);
          Place ocellus(eye,{q.x*width,q.y*width},{v.x*width,v.y*width});
          ellipse({0,0},.727,1.145,old,ink,.066);
          ellipse({0,.14},.64,.90,leaf);
          ellipse({0,.18},.542,.70,0x1fa3a0,ink,.038);
          ellipse({0,.15},.374,.543,lapis,gold,.045);
          ellipse({0,.042},.288,.36,night);
          ellipse({.081,-.006},.108,.163,0x83c8bd);
          arc({0,.19},{.37,0},{0,.46},.46,2.69,white,.052,8);
       }
    }
}
inline void peafowl(P foot,double size){
    if(!bounds(foot.x-size*1.37,foot.y-size*1.12,foot.x+.65*size,foot.y+13))return;
    Place stage(foot,size/132.);
    double wake=step(.94,1.42,timeL)*step(2.56,1.94,timeL);
    double fan=step(1.248,1.712,timeL)*step(2.75,2.16,timeL);
    double jolt=step(1.10,1.37,timeL)*step(1.71,1.38,timeL);
    double t=timeL*6.41;
    for(int i:{-1,1}){
        P joint={i*4.7,-30.43},heel={i*5.7-1.66,-14},ankle={i*8.1,0.};
        Stroke b({joint});b.L(heel).L(ankle);pen(b,ink,3.1);pen(b,old,1.6);
        for(int j=-1;j<2;j++){
            Stroke toe(ankle);toe.Q({ankle.x+3.1,ankle.y-2.3},{ankle.x+9.4-j*2.1,ankle.y+j*1.11},4);pen(toe,ink,1.63);pen(toe,old,.7);
        }
    }
    train({-14.,-33.},115.,fan,739);
    P head={29.-10.31*wake, -71.-13.3*wake+2.41*sin(t)+4.1*jolt};
    Stroke body({-33,-38});
    body.B({-21,-47},{3,-50},{11,-45}).B({23.7,-44},{18.2,-55.8},head+P{-7.81,3.54})
        .Q(head+P{-3.4,-.86},head+P{4.2,4.42},6).B({head.x+4.34,head.y+18.33},{35.69,-45.32},{22.32,-32.38})
        .B({21,-18.2},{-7.41,-13.4},{-33,-38});
    paint(body,0x215a8c,ink,1.08);
    ribbon({-15.,-23.1},{28.1,-7.55},{30.6,-42.6},head+P{2.,5.21},turquoise,2.13,17);
    for(int i=0;i<13;i++){
       P p=bez({-17.,-23.1},{27.1,-7.55},{28.16,-42.6},head+P{.21,5.21},(i+.25)/13.);
       blade(p,p+P{-4,1.},p+P{-4.62,4.},1.89,i%2?turquoise:cobalt,night,.43);
    }
    for(int i=0;i<11;i++){
       double v=i/10.;
       P q={-22.+30.*v,-38.44-6.13*sin(pi*v)};
       quill(q,q+P{-11.3+v*3.1,12.61+3.12*std::sin(pi*v)},P{-3.2,0},5.4,i%2?0x80975e:0x2c796b,ink,ivory,.76,true);
    }
    for(int j=0;j<3;j++)for(int i=0;i<7-j;i++){
       P o={-12.83+i*4.41+j,-39.+j*4.+1.37*cos(i)};
       blade(o,o+P{-4.2,1.92},o+P{-3.37,6.11},4.87,j%2?0x668c58:jade,ink,.47);
       disk(o+P{-2.1,3.33},.81,gold);
    }
    Place look(head,1,-.08-.41*jolt+.103*cos(t));
    for(int i=0;i<6;i++){
        P v=vec(mix(-2.72,-1.61,i/5.)+.06*sin(2*t))*15.;
        pen(Stroke({-.11,-3.2}).Q({-4.8,-8.3},v,6),ink,.77);
        ellipse(v,1.71,3.67,0x22908d,ink,.63,atan2(-v.x,v.y));disk(v,1.26,lapis,old,.31);
    }
    ellipse({0,0},8.9,6.98,0x1b558c,ink,.91);
    blade({-.46,-2.22},{2.22,-4.29},{8.,-.35},4.16,white,ink,.36);
    blade({.04,.00},{1.71,2.6},{-4.66,4.},3.37,ivory);
    disk({3,-.7},2.12,gold,ink,.56);disk({3.47,-.89},1.36,ink);disk({3.77,-1.34},.49,white);
    paint({{7.,-1.8},{15.2,.83},{8.3,2.3},{6.4,1.1}},gold,ink,.59);
    line({7.64,.44},{15.2,.82},umber,.5);
}
// The scalloped awning is viewed from above. Fine ribs hold the sewn silk
// in alignment even as the lower tassels twist independently in the wind.
inline void awning(P apex,double width,double height,int seed){
    if(!bounds(apex.x-width*.66,apex.y-height*.46,apex.x+width*.66,apex.y+height*2.89))return;
    Place roof(apex);
    silkHouse(width,height,seed);
    double t=seed+timeL*3.22;int n=11;
    auto q=[&](double u,double v){
       double tilt=mix(-.5,.5,u);
       double hem=(.89+.21*(1-sq(tilt*2))+.016*sin(t-u*5.5))*height;
       double luff=.009*width*sin(u*11+t)*sq(v);
       return P{tilt*width*pow(v,1.33)+luff,hem*v};
    };
    for(int j=0;j<n;j++){
       double u=j/double(n),du=1./n;
       Stroke textile({0,0});
       for(int k=1;k<=18;k++)textile.L(q(u,k/18.));
       P a=q(u,1),b=q(u+du,1),c=mix(a,b,.5)+P{0,height*.125};
       textile.Q(c,b,7);
       for(int k=17;k>=0;k--)textile.L(q(u+du,k/18.));
       paint(textile,j%2?0xad4451:0xe69f67,claret,.96);
       Clip trim(textile);
       for(int k=0;k<6;k++){
          double v=.41+k*.092;
          P p=q(u+.52*du,v);
          double r=width/n*.21*pow(v,.73);
          if(k%2)lotus(p,r,pi+.43*(u-.5),k%3?ivory:jade,carmine,gold,false);
          else floret(p,r*.51,k%3?gold:pink,claret,6);
       }
       pen(Stroke(a).Q(c,b,9),night,11.31);
       pen(Stroke(a).Q(c,b,9),gold,6.7);
       pen(Stroke(a).Q(c,b,9),claret,2.08);
    }
    for(int j=0;j<=n;j++){
       double u=j/double(n);
       Stroke seam({0,0});for(int k=1;k<=22;k++)seam.L(q(u,k/22.));pen(seam,claret,4.2);pen(seam,leaf,1.37);
       P a=q(u,1.);P b=a+P{3.1*sin(t*1.73+j*1.4),10.7};line(a,b,goldink,1.19);
       for(int i=0;i<4;i++)line(b,b+P{(i-2)*2.23+1.8*sin(t*1.21+j),9.5},i%2?gold:claret,1.52);
       disk(b,3.71,gold,ink,.72);
    }
    boss({0,2.},height*.327,primrose,1);
}
inline void closeGarden(){
   Place rail(cam.camera(1,1,{},1.294));
   if(bounds(-475,-114,3092,526)){
      herbaceous({-230,144},1.15,251,0xae415b);
      eglantine({303,163},117.,224,0xc94851);
      iris({357,166},128.,711,lilac);
      herbaceous({719,164},1.17,17,0xa34768);
      eglantine({997,214},146.,187,0xc54555);
      peafowl({1348,171},135.);
      herbaceous({1621,201},1.11,4,0x8a405e);
      iris({1730,209},131.,718,0x675193);
      herbaceous({2275,261},1.41,61,0x8f344e);
      eglantine({2468,208},142.,739,0xad3951);
      openBranch({2781.,287.},1.27,817,-.063,true,0xfff0cb,rose);
   }
   if(bounds(2880,-968,5580,695)){
      cypress({3097,449},378.,106.,781,pine);
      fruitTree({3479,553},584.,453.,179,0xffefe3,pink);
      cypress({3767,466},551.,135.,692,0x125753);
      dome({4237,-125},236.,296.,lapislord,489,false);
      pavilion(3991,189,538,306,3,almondwall,51,1,true,true);
      feathervane({4239.,-428.},161,207,claret,17);
      cypress({4861,-71},434.,99.,629,0x193f39);
      fruitTree({5107,-139},534.,453.,876,0xfbe9c4,pink);
   }
   if(bounds(5050,-1870,7120,-402)){
      cypress({5378,-681},571.,129.,444,0x124d46);
      fruitTree({5537,-672},628.,468.,512,0xecd1b8,0xda8b94);
      awning({5889,-1442},526.,191.,386);
      feathervane({5888.,-1482.},155.,166.,jade,618);
      cypress({6387,-965},563.,164.,436);
      fruitTree({6556,-936},595.,541.,168,0xeed3c1,pink);
   }
}
}
