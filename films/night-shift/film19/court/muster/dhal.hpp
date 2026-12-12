#pragma once
#include "call.hpp"
namespace muster {
using namespace ford;
constexpr Seat neighbour{RED,-2067.31,-319.};
struct Catch {
    P at{107.69,17.64};
    Stance p;
    Thought face;
    Reach arm[2];
    double up=0,laugh=0,finger=0;
    P shield{};
    double tilt=0, depth=1.;
    P local(P w)const {return {at.x-w.x,w.y-at.y};}
    P world(P w)const {return {at.x-w.x,w.y+at.y};}
    P dish(P q)const {return shield+spin(q,tilt);}
};
inline Catch catchWater(double t,P at={107.69,17.64}) {
    Catch g;g.at=at;
    Stance& p=g.p;Thought& e=g.face;
    p=walk(t,12,0.,0.,75.,-.041);
    double u=step(173.43,174.01,t),
      lift=step(173.54,174.145,t),
      weight=step(174.26,174.86,t),
      impulse=kick(t,174.285,27,5.4),
      late=kick(t,175.32,26,8.),
      joy=step(175.38,175.61,t),
      arc=bell(t,175.44,175.72,175.99)+.69*bell(t,175.95,176.12,176.28)+
          .61*bell(t,176.29,176.45,176.69)+.41*bell(t,176.74,176.93,177.26);
    g.up=u;g.laugh=joy;g.finger=step(175.68,176.21,t)-step(176.85,177.91,t);
    p.hip.y=mix(-29.81,-84.43,u)+1.2*impulse+.67*late+1.19*arc;
    p.hip.x=mix(1.4,-2.1,u)+.55*arc;
    for(int k=0;k<2;k++){
        Step& f=p.foot[k];
        f.knee=limbJoint(p.hip+P{k?-2.7:1.64,0},f.ankle,44.,43.,-1.);
    }
    p.twist=-.041-.245*u+.063*weight-.079*arc-.035*joy+.03*impulse;
    p.head=-.08+.675*u-.455*joy-.37*arc+.037*impulse+.084*late;
    p.dip=2.61*(1.-u)-2.98*arc+1.79*impulse+1.04*late;
    e.wet=1;e.wag=.18*impulse+.16*arc+.15*late;
    e.awake=1.-.3*step(173.51,173.85,t)+.26*weight-.83*arc;
    e.awake*=1.-max({bell(t,174.21,174.3,174.4),bell(t,175.29,175.38,175.49),.74*bell(t,176.57,176.69,176.84)});
    e.gaze=.73-.87*step(173.93,174.26,t)+.79*joy;
    e.glance=.27+1.23*u-.93*joy-.26*arc;
    e.proud=.71-.49*weight-.22*joy;
    e.brow=.68*u+.41*bell(t,175.27,175.38,175.49)-.94*joy;
    e.smile=.067*weight+.07*step(175.,175.28,t)+.86*joy;
    e.laugh=sat(arc+.16*joy);
    g.shield={mix(151.14,81.8,lift)+2.16*arc+5.39*joy,
          mix(-21.97,-72.81,lift)+2.66*impulse+1.74*late+4.29*weight+2.34*arc+2.16*joy};
    g.tilt=mix(-1.14,.027,lift)-.08*impulse-.14*late-.13*arc+.27*step(176.54,177.81,t);
    g.depth=mix(.48,.98,lift);
    P gripRim=g.local(g.dish({16.42,1.22})),nearRim=g.local(g.dish({7.96,5.49}));
    P heart=p.body({11.37,-37.34+2.63*arc});
    // His forearms come down over the rim. The two visible sets of
    // fingers keep their own angle on it while the wrists turn above them.
    auto toward=[&](P aim,bool near){
        P delta=aim-p.shoulder(near);
        return atan2(delta.y,delta.x)+pi/3.;
    };
    double turn=mix(toward(nearRim,true),-.64,step(.045,.88,g.finger));
    g.arm[0]=reach(p,false,gripRim,toward(gripRim,false),-1.);
    g.arm[1]=reach(p,true,mix(nearRim,heart,g.finger),turn,1.);
    return g;
}
inline void stillLaughter(const Dress& a,const Reach& r,int d,double open) {
    Place at(r.fist,1.,r.angle);
    C skin=a.skin,sh=shade(skin,.69),bright=shade(skin,1.19),edge=0x42201f;
    Stroke palm({-6.92,5.24});
    palm.L({-7.03,1.21}).Q({-6.94,-1.76},{-5.87,-3.07})
        .Q({-5.37,-4.46},{-4.42,-3.83},5).Q({-3.24,-3.98},{-3.97,-2.47},5)
        .L({-3.86,-1.13}).L({3.01,-3.14}).Q({5.89,1.62},{1.76,4.23},5)
        .Q({-.47,5.99},{-1.04,7.84},5);
    paint(palm,skin);pen(palm,edge,.34);
    for(int k=0;k<4;k++){
        P start={.39-.65*k,-1.53+.96*k};
        P end={4.69+.69*sin(k*1.7)+open*(1.09-.26*k),-4.73+1.41*k+open*(-1.96+.64*k)};
        P knuckle=mix(start,end,.55)+P{.71,.11};
        Stroke whole(start);whole.Q(knuckle,end,6);
        pen(whole,walnut,2.09);pen(whole,skin,1.72);
        ellipse(end+P{-.13,.14},.44,.61,tint(skin,pink,.64),sh,.13,.88);
        jet(knuckle+P{-.48,-.73},knuckle+P{.16,0},knuckle+P{.46,.43},sh,.21,.089,4);
        if(d>=2)jet(start+P{.47,-.54},knuckle+P{-.31,-.4},end+P{-.66,.11},bright,.29,.089,4);
    }
    quill({-5.36,-1.09},{-5.31,3.14},{-.41,1.73},{.8,3.29},sh,.26,.071);
    quill({-5.51,-1.63},{-5.45,-.91},{-1.24,.66},{-.68,-1.21},bright,.27,.091);
}
inline void catchman(const Catch& g,int d){
    Place at(g.at,1.,0,true);
    auto a=livery(12,RED); const Stance& p=g.p;
    if(bounds(-71,-118,68,14)){
        oneLeg(a,p,0,d);oneLeg(a,p,1,d);jama(a,p,d);
    }
    sleeve(a,g.arm[0],d);grip(a,g.arm[0],d,false);
    torso(a,p,d);
    {Place face(p.ear(),P{1.063,0},P{0,.984});Place turn(P{},1.,p.head);portrait(a,g.face,d);}
    sleeve(a,g.arm[1],d);
    if(g.finger<.1)grip(a,g.arm[1],d,false);
    else stillLaughter(a,g.arm[1],d,g.finger);
}
// A round hollow. If the hand tips it by a, the circle cut by level
// water moves downhill by R² tan(a) / (2 depth). The first laugh sends
// a little over one edge, lowering the shield sends more over the other.
// What remains on the step is just a quiet, thumb-sized patch of sky.
inline void catchPool(const Catch& g,double t,double e){
    if(t<=174.282)return;
    double poured=step(174.282,175.091,t);
    double lag=g.tilt;
    if(t<179.)lag=mix(g.tilt,catchWater(t-.076).tilt,.41);
    double lean=59.1*tan(lag);
    double entered=step(174.321,174.682,t);
    double loss=1.61+4.17*step(175.571,175.748,t);
    if(t>=177.)loss=max(loss,abs(lean));
    if(t>=177.89)loss=18.1;
    double w=min(22.98*pow(poured,.318),25.34-loss);
    if(w<.33)return;
    double centre=mix(6.34,lean,entered)+.67*kick(t,175.32,27.,5.6);
    double h=w*.17;
    Clip inside(Stroke().A({0,-.27},{24.97,0},{0,e-.67},0,tau,36));
    Place water(P{centre,-.56},1.,-.94*g.tilt);
    ellipse({0,0},w,h,0x236c6a,0x81c8b2,.43);
    Clip puddle(Stroke().A({0,0},{w,0},{0,h},0,tau,38));
    ellipse({1.66,.66},w*.96,h*.93,0x358981);
    double dx=w*(.42+.064*sin(3.7*t)*step(178.44,176.,t));
    quill({dx,-h},{w*.8,-h*.21},{w*.47,h*.19},{w*.49,h},0x4d9890,3.81,.61);
    arc({0,0},{w-.37,0},{0,h-.16},2.08,3.88,0xa6cbb4,.39,12);
    arc({0,0},{w-.53,0},{0,h-.19},4.19,5.61,0x90cec1,.29,11);
    if(t>178.12)return;
    // Separate waves for the main stream, the last drop and each spasm
    // of laughter. A wave dies against the far wall and does not loop.
    for(int k=0;k<18;k++){
        double launch=k<10?174.285+.088*k:k<12?175.322+.097*(k-10):
                      k<15?175.649+.38*(k-12):176.926+.217*(k-15);
        double age=t-launch;
        if(age<=0||age>.583)continue;
        double mag=k<12?1.:.69;
        double a=k<10?7.74-centre:k<12?1.69-centre:
                  k<15?-w*.72:w*.54;
        double r=age*(72.+6.1*sin(k*2.1));
        P at={a,-.13+.23*sin(2.38*k)};
        Opacity glow(mag*window(age,0.,.032,.242,.583));
        double phase=.16*cos(1.84*k);
        arc(at,{r,0},{0,.167*r},.46+phase,3.1+phase,0xd7e6ca,.39,17);
        arc(at,{r,0},{0,.167*r},3.47-phase,5.63+phase,0x96d0c4,.25,12);
    }
}
inline void shield(const Catch& g,int d,double t){
    Place at(g.shield,1.,g.tilt);
    const double R=26.82,height=12.1-4.4*g.depth,e=4.76*g.depth+1.;
    C midnight=0x232633;
    Stroke dome({-R,0});
    dome.B({-R+4.31,height*.56},{-R*.48,height},{-.42,height},12)
        .B({R*.58,height},{R-3.4,height*.53},{R,.07},12)
        .B({R*.68,-height*.8},{-R*.68,-height*.8},{-R,0},12);
    paint(dome,midnight,walnut,.47);
    if(d>=1){
        arc({.06,-1.94},{R-1.36,0},{0,height+1.02},.35,2.95,warmGold,.93,22);
        arc({.06,-1.67},{R-1.09,0},{0,height-.71},.2,3.03,0x97632b,.39,22);
    }
    ellipse({.14,-.47},R,e,0x2d4d47,walnut,.72);
    ellipse({.14,-.41},R-1.14,e*.83,0x1f3135,0xe6c062,1.03);
    if(d>=1){
        ellipse({0,-.31},R*.78,e*.56,0x51362b,0xce8d46,.44);
        ellipse({0,-.27},R*.62,e*.43,0x221e27,0xc6985e,.26);
        for(int k=0;k<4;k++){
            double q=tau*(k+.5)/4.;
            ellipse({R*.52*cos(q),e*.53*sin(q)},2.91,1.18,0x916638,tea,.32);
            ellipse({R*.52*cos(q),e*.53*sin(q)-.33},2.02,.69,warmGold,tea,.16);
        }
    }
    catchPool(g,t,e);
    arc({0,-.51},{R,0},{0,e},.0,pi,0x623b29,1.26,26);
    arc({0,-.51},{R,0},{0,e},.0,pi,leaf,.763,26);
    if(d>=1) {
        for(int j=0;j<28;j++){
            double u=pi*(j+.5)/28.;
            disk({(R-.4)*cos(u),-.46+e*sin(u)},.279,j%2?cream:0xa26722);
        }
        for(int j=0;j<10;j++){
            double x=mix(-19.,19.,j/9.),y=.73*(height+1.2)-sq(x/R)*4.14;
            disk({x,y},.54,0xeca944,tea,.15);
        }
    }

}
inline void hookRim(const Catch& g,int){
    Place at(g.at,1.,0,true);
    auto a=livery(12,RED);
    {Place thumb(g.arm[0].fist,1.,-g.tilt);
        Stroke hand({-3.8,3.08});
        hand.Q({-5.1,-3.07},{-.12,-2.31},5).Q({2.36,-2.59},{3.07,-1.93},4)
            .Q({4.22,-.79},{3.37,.02},5).Q({2.81,.67},{-.93,.27},4).Q({-1.6,3.71},{-3.8,3.08},4);
        paint(hand,shade(a.skin,.83),walnut,.28);
        ellipse({2.13,-1.13},1.11,.66,tint(a.skin,peach,.42),shade(a.skin,.58),.16);
        jet({.16,-2.01},{-.03,-1.46},{-.32,-1.15},shade(a.skin,.51),.21);
    }
    if(g.finger<.1){
        Place hook(g.arm[1].fist,1.,-.104-g.tilt);
        for(int k=0;k<4;k++){
            P from={-4.+k*2.03,1.21+.36*cos(k)},to={-3.69+k*2.13,-1.83-.39*sin(k*1.32)};
            line(from,to,walnut,2.44);
            line(from,to,a.skin,1.98);
            ellipse(to+P{0,.38},.59,.82,tint(a.skin,pink,.55),shade(a.skin,.61),.156);
            line(from+P{-.67,-.6},from+P{.41,-.59},shade(a.skin,.62),.19);
        }
    }
}
} // namespace muster
