#pragma once
#include "empyrean.hpp"
namespace album {
struct Plumage {C crown,breast,cover,primaries,tip,eye;};
constexpr Plumage aviary[]={
  {0xb77737,0xe5a15c,0x392b35,0x2f2733,0xf3e4c5,0xe2b368}, // a hoopoe
  {0x0a726b,0x57aaa3,0x297fb6,0x10335d,0x9fd8c3,0xead179}, // roller
  {0x3d4b7c,0xe8d2ad,0x354568,0x28314b,0x9caac2,0xffdc9a}, // swallow
  {0xe2d8bc,0xf3e7cb,0xd4d1bf,0x8b9995,0xf6edcd,0xafa08a}, // dove
  {0x942d49,0xf0c66e,0xa94747,0x2c243b,0xede2b4,0xffdaa3}, // bee eater
  {0x1a7370,0x235185,0x1d9d97,0x16617b,0xaec19b,0xffecbb}}; // long train
inline void quill(P a,P b,P bend,double w,C base,C lineC,C patch,double spec,bool detail){
    P d=b-a;P v=norm(d).perp();P c=mix(a,b,.56)+bend;
    Stroke h(a);h.B(mix(a,c,.72)+v*w*.72,c+v*w*.72,b,6).B(c-v*w*1.28,mix(a,c,.67)-v*w*.40,a,6);
    paint(h,base,lineC,.36);
    if(patch){
       P q=mix(a,b,spec)+bend*.47;
       blade(q,mix(q,b,.55)+bend*.34,b,w*.76,patch);
    }
    if(detail){
       pen(Stroke(a).Q(c,mix(b,a,.06),7),tint(base,leaf,.27),.31);
       line(mix(c,b,.46),mix(c,b,.42)+v*w*.44,shade(base,1.37),.29);
    }
}
inline void wing(P root,double a,double spread,double phase,double sweep,const Plumage &m,int kind,bool reverse){
    // Upper arm and wrist fold on the upstroke. Each primary lags slightly
    // behind the previous one, so that the fan folds before the wrist turns.
    double p=phase+(reverse?.091:0.);
    double b=cos(p),pull=step(-.08,.73,sin(p))*.79;
    double bend=sin(p+.46);
    double unroll=spread*(1-pull*.52);
    double span=spread*(reverse?.87:1.);
    double flex=.51*sweep*span;
    double off=reverse?6.1*spread:-3.51*spread;
    P upper={-5.51+4.75*spread+off+flex,-2.9-7.62*b*span};
    P wrist={mix(-9.67,4.4,unroll)+off+flex*1.9,-3.+(-11.67*b-1.4*bend-a*1.11)*span};
    P root2=root+P{-5.3,1.3};
    upper=upper+root;wrist=wrist+root;
    C edge=tint(ink,m.primaries,.25),cover=reverse?shade(m.cover,.82):m.cover;
    Stroke field(root);field.Q(upper+P{6,-1},wrist,8)
       .L(wrist+P{-5,2.7-3.27*b*span}).L(root2+P{-6,-1.4}).Q(root2+P{0,1},root,5);
    paint(field,m.primaries,edge,.56);
    for(int i=0;i<9;i++){
       double u=i/8.,q=p-(.19+.061*i)*spread;
       bool swift=kind==2;
       double reach=(swift?18.:15.9)*(1-.39*u)*(reverse?.91:1.);
       double tilt=(-.01-u*.94-.21*pull);
       P base=mix(wrist,upper,.86*u);
       P tip=base+P{reach*(-.21+tilt-.39*pull)+2.12*sin(q)*spread,reach*(-cos(q)*(.981-.34*u)+.21)};
       P a=mix(root+P{-14.3+4.1*u,-.92+u*3.26},tip,span);
       C f=i%2?m.primaries:shade(m.primaries,1.16);
       if(reverse)f=shade(f,.86);
       C patch=(kind==0||kind==3||i<5)?m.tip:0;
       quill(base,a,{.05,-1.71*span*std::cos(q)},1.91+.53*u,f,edge,patch,kind==0?.51:.72,screen(1)>1.);
    }
    for(int j=0;j<5;j++){
       double u=j/5.;
       P a=mix(root,wrist,.74*u),w=mix(upper,wrist,.15+.7*u);
       P d=mix(root+P{-10.3+2.34*u,1.66-u*4.3},w+P{-6.+2.31*u,-(3.+u*4)*cos(p-.186)},span*.96);
       quill(a,d,{-.38,-1.09},2.25,shade(cover,.86+.29*u),edge,kind==0?ivory:m.tip,.78,false);
    }
    Stroke cap(root2+P{0,-.18});
    cap.Q(root+P{4.7,-5.2},upper+P{3.3,1.1},6).Q(wrist+P{3,-.21},wrist,5).Q(mix(root2,wrist,.47)+P{.4,1.92},root2+P{0,-.18},6);
    paint(cap,shade(cover,reverse?.82:1.14),edge,.41);
    for(int i=0;i<4;i++){
       P p=mix(root,wrist,.14+i*.18)+P{-.43,-.78};
       disk(p,.53,i%2?m.tip:gold);
    }
}
inline void bird(P position,double size,double angle,bool left,int kind,int seed,double phase,double flying,double look=0.,double crest=0.){
    if(!visible(position,size*2.11))return;
    #ifdef BIRD_CENSUS
    census(br(position)/page.px,screen(size),angle,left,kind,seed);
    return;
    #endif
    Place body(position,size/40.,angle,left);
    auto coat=aviary[kind];C edge=tint(ink,coat.primaries,.21);
    double t=timeL+seed*4.11879;
    double tail=sin(5.4*t),breath=sin(t*5.17),push=sin(phase);
    double fly=sat(flying),stand=1.-fly;
    double roll=.051*push*fly;
    bool detail=screen(1)>.88;
    // Feet brought back under the tail on leaving a branch.
    for(int j:{-1,1}){
       P knee={-2.7+j*1.77,4.14},ankle=mix(P{-3.1+j*2.6,8.11},P{-6.55+j*1.24,5.1},fly);
       P toe=mix(P{-.56+j*2.64,11.55},P{-10.3+j*2.4,4.33},fly);
       pen({knee,ankle,toe},edge,1.03);pen({knee,ankle,toe},old,.54);
       for(int i=0;i<2;i++){
          P end=toe+P{(i==0?3.8:-1.84)*stand+fly*(-1.8),.59-.36*fly};
          pen(Stroke(toe).Q(mix(end,toe,.68)+P{0,-.56},end,4),edge,.69);
       }
    }
    Place birdbody({0,.12*breath+1.16*crest*stand},1,roll, false);
    for(int j=0;j<5;j++){
        double v=(j-2)*.5;
        double l=kind==2?13.+14.*sq(v):kind==5?24.+18.*(1.-sq(v)):14.1+2.3*(1.-v*v);
        double down=4*stand+2.54*tail+2.31*v;
        P q={-7.5-l,down+v*(2.8+4*fly)+1.16*sin(phase*.63)};
        P beam={-5.,1.18*v};
        quill(beam,q,{0,-1.9},1.61+.47*abs(v),j%2?coat.primaries:coat.cover,edge,coat.tip,kind==0?.65:.81,detail);
        if(kind==5){
           ellipse(mix(q,beam,.13),2.17,1.56,leaf,ink,.32,.13*v);
           disk(mix(q,beam,.12),.94,lapis);
        }
    }
    if(fly>.10)wing({2,-1},.35,fly,phase,tail,coat,kind,true);
    Stroke torso({-12.,-.06});
    torso.B({-8.9,-1.93},{-3.3,-5.1},{3.3,-4.44},9).Q({7.91,-4.8},{9.6,-8.91},7)
        .Q({13.12,-7.41},{12.43,-1.19},7).B({11.55,3.25},{4.11,7.53},{-1.35,6.06},9)
        .Q({-8.8,4.28},{-12.,-.06},8);
    paint(torso,coat.breast,edge,.93);
    Stroke breast({-6.24,3.6});breast.B({1.33,6.1},{4.6,3.05},{11.34,.73},9).Q({6.7,9.02},{-6.24,3.6},8);
    paint(breast,tint(coat.breast,white,.53));
    if(kind==2||kind==4)blade({11.,-3.1},{8.4,1.34},{4.6,1.81},3.39,kind==2?tulip:turquoise,edge,.28);
    for(int i=0;i<7;i++){
       double y=1.2+sin(1.6*i)*1.53;
       P b={.2+1.02*i,y};
       line(b,b+P{.78,.81},shade(coat.breast,.57),.38);
    }
    P head={10.3-.124*breath,-6.44-1.19*stand+.39*breath};
    {
       Place turn(head,1,look-.051*tail+.032*sin(phase));
       if(kind==0){
           for(int j=0;j<8;j++){
               P a={-.4,-3.2};
               double t=-pi+.08+j*(.087+.13*crest+.049*stand);
               P p=a+vec(t)*(8.-.38*j+.28*breath);
               quill(a,p,{.75,-.82},1.55,ochre,umber,ink,.60,false);
           }
       }else if(kind==5){
          for(int i=0;i<3;i++){
              P q={-9.+3*i,-10.1+i};
              pen(Stroke({-.9,-3.2}).Q({-2.14,-6.7},q,4),ink,.48);
              disk(q,1.24,jade,ink,.47);
           }
       }
       Stroke headshape({-6.24,2.49});
       headshape.Q({-5.01,-5.99},{.57,-5.03},9).Q({5.31,-4.40},{5.18,.86},8).Q({4.11,4.7},{-1.18,5.61},8);
       paint(headshape,coat.crown);pen(headshape,edge,.78);
       Stroke brow({-4.3,-1.11});brow.Q({.67,.78},{4.81,-1.13},5).Q({.72,1.71},{-4.3,-1.11},6);
       paint(brow,kind==1||kind==4?deep:tint(coat.crown,ivory,.53));
       P q={1.35,-.64};disk(q,1.31,coat.eye,ink,.36);disk(q+P{.12,0},.81,ink);disk(q+P{.38,-.31},.25,ivory);
       P tip={kind==0?15.2:(kind==1?12.7:9.61),kind==0?3.23:.74+.44*breath};
       Stroke beak({4.27,-.47});beak.Q({8.41,-1.49},tip,7).Q({8.1,.58},{4.01,1.93},7);
       paint(beak,kind==0?ink:gilt,ink,.44);
       line({5.32,.55},mix(tip,{5.4,.55},.35),umber,.34);
       pen(Stroke({1.41,3.62}).Q({-.9,2.04},{-2.73,3.31},5),kind==1?white:leaf,.64);
    }
    wing({3.1,-2.34},.2,fly,phase,tail,coat,kind,false);
}
struct Flight{
    P perch;
    double size;
    int kind,seed;
    double up,forward,lift;
    bool left;
};
struct FlightPose{P p;double tilt,phase,stretch,look,crest;};
inline FlightPose trajectory(const Flight& f){
    double d=timeL-f.up;
    bool high=f.up>=8.;
    double sign=f.left?-1.:1.;
    double s=f.size/40.;
    double stretch=step(-.036,.102,d),age=max(0.,d);
    double p=.67+f.seed*133.31;
    double crest=step(-.23,-.041,d)*step(.53,.04,d);
    double roll=sin(2.9*p+3.81*timeL);
    double pulse=3.34+2.11*rnd(f.seed,611);
    double phase=tau*(age*pulse+.13*sin(age*5.6+f.seed))+.2;
    double h=(age*(1.10+.063*sin(age*3.11+p)));
    double l=f.lift*(1.-exp(-h*(high?1.84:3.18)));
    // They pass through the high lights and then climb out of the frame.
    if(high)l+=sq(max(.0,age-1.9))*124.;
    double dx=f.forward*age*step(-.34,.47,age)+.21*age*age*f.forward+age*47.*sin(3.71*age+p);
    if(!high)dx=f.forward*age*step(-.28,.42,age)/(1.+.31*age)+sin(3.42*age+p)*min(1.,age)*13.;
    double yaw=-step(-.087,.163,d)*(.86-roll*.067)*step(1.08,.26,d)*(f.lift>0?1.:-.76);
    P root=f.perch+P{sign*dx,-11.6*s-l+stretch*(21.*sin(4.8*age+p)*step(.064,.71,d)+2.29*s*sin(phase-.47))+2.44*s*crest};
    if(f.seed==73){
        // The hoopoe has been helping himself. Both feet are still on the
        // top orange just before it too loses contact with the dish.
        auto a=oranges::point(min(0.,timeL-6.043),5);
        P q=land1+P{(head2.x-land1.x)*.864,-54.}+P{-a.x,a.y-6.31}*(170./169.);
        root=root+(q-f.perch)*step(.21,-.015,d);
    }
    if(f.perch.x>7490&&abs(f.perch.y-album::crest.y)<141.){
        double sx=f.perch.x+roofS-album::crest.x;
        double y=album::crest.y+terrace(sx)+goldLevel(sx);
        root.y+=(y-f.perch.y)*(1.-stretch);
    }
    double bank=stretch*(.082*cos(3.8*age+p)+.037*sin(phase))+.061*roll;
    double look=step(-.58,-.34,d)*step(.24,-.09,d)*(-.58+.19*sin(timeL*12+f.seed));
    return {root,(yaw+bank)*sign,phase,stretch,look+.13*stretch,crest};
}
inline void flush(const Flight& f){
    auto b=trajectory(f);
    bird(b.p,f.size,b.tilt,f.left,f.kind,f.seed,b.phase,b.stretch,b.look,b.crest);
}
const double roost=crest.y;
// The songbirds startle before the larger ring-doves. A second company
// already sitting on the cloud takes its cue from the first birds in flight.
const Flight flightsOfBirds[]={
    {{178,42},39,0,271,0.048,145,-126,true},
    {{544,-141},32,4,119,0.240,243,222,false},
    {{846,-117},41,3,407,0.490,223,206,false},
    {{936,94},52,3,108,0.873,136,-157,true},
    {{1598,-114},41,1,591,1.462,216,203,false},
    {{1960,-91},43,0,516,1.916,174,392,true},
    {{2264,-80},46,3,781,2.512,227,355,false},
    {{2350,-35},41,3,972,2.542,186,293,false},
    {{3412,-646},51,5,77,4.405,115,263,true},
    {{4368,land1.y-174},37,4,771,5.911,227,252,true},
    {{4462,land1.y-173},42,0,73,6.043,358,390,true},
    {{4913,-1485},37,1,732,7.400,227,323,true},
    {{5884,roost-157},47,5,189,9.065,351,226,true},
    {{6144,roost-17},46,3,289,9.023,266,343,false},
    {{6791,roost-141},45,0,257,9.955,217,429,false},
    {{6972,roost-35},48,1,428,10.121,270,586,false},
    {{7104,roost-54},49,3,131,10.293,225,557,false},
    {{7217,roost-15},67,0,417,10.313,223,566,false},
    {{7306,roost-76},47,4,871,10.610,237,434,false},
    {{7374,roost-137},56,2,979,10.474,254,494,false},
    {{7555,roost+h1-16},55,1,171,10.784,274,520,false},
    {{7662,roost+h1-12},48,4,450,10.810,232,329,false},
    {{7753,roost+h1-13},59,0,568,10.786,281,418,false},
    {{7791,roost+h1-20},47,1,151,10.982,375,287,false},
    {{7894,roost+h1-16},48,3,889,11.016,324,607,false},
    {{8027,roost+h1-13},46,2,459,11.289,362,593,false},
    {{8155,roost+h1-14},55,1,19,11.663,476,337,false},
    {{8276,roost+h1-12},61,0,441,11.626,297,452,false},
    {{8509,roost+h2-14},58,5,217,12.079,429,511,false},
    {{8597,roost+h2-12},59,1,147,11.984,435,525,false},
    {{8741,roost+h2-13},44,4,141,12.075,538,339,false},
    {{8875,roost+h2-16},56,2,157,12.317,485,320,false},
    {{9039,roost+h2-13},59,1,448,12.617,286,192,false},
    {{9283,roost+h3-12},53,3,678,13.138,397,355,false},
    {{9503,roost+h3-18},66,5,109,13.534,471,214,false},
    {{9639,roost+h3-16},49,0,711,13.667,497,368,false}
};
inline void courtBirds(){
    for(auto& b:flightsOfBirds)flush(b);
}
inline void skyBirds(){
    if(cam.right()<5620)return;
    double y=crest.y;
    for(int i=0;i<14;i++){
        double a=(timeL-11.3)*(.71+.18*rnd(i,77))+i*.93;
        double p=6.*(timeL-10.)+i*2.13;
        P o={7121+326.*i+241.*cos(a)+67.*(timeL-12.),y-433.-103.*sin(a*1.72)-82.*rnd(i,8)};
        bird(o,28.+12.*rnd(i,34),.13*cos(a*1.72),false,i%2?2:3,i+912,p*3.14,.89,0.);
    }
}
inline void nearFlight(){
   if(timeL<10.71||timeL>14.42)return;
   // A third, much closer group climbs from below and momentarily breaks the
   // gold lip. They reach the top corner on the opposite side of the lens.
   Place b(cam.camera(1,1,{},1.29));
   for(int i=0;i<3;i++){
      double d=timeL-13.075-i*.148,k=sin(tau*3.14*d+i);
      if(d<-.83||d>1.04)continue;
      double x=8861.+179*i+d*(i==1?-453.:-317.);
      P p={x,crest.y+100.-423*d+.177*i*198.+8.*k};
      bird(p,87.-11*i,.51+.13*cos(timeL*6.7+i),true,i==0?1:(i==1?0:5),617+i,tau*3.21*d+2*i,1.,.23);
   }
}
}
