#pragma once
#include "cavalry.hpp"
namespace muster {
using namespace ford;
// Two covered copper vessels hang from a continuous strap on the saddle.
// The skin, mouth of the vessel and hammer contact all use this same frame.
struct Kettle{
    P top,impact;
    double rotation,scale;
    bool right;
    double pulse=0,age=0,last=0,attack=0;
    P point(P q)const {return top+spin(q*scale,rotation);}
};
inline Kettle kettle(const Mount& a,const Canter& c,double t,bool right){
    Kettle k;
    k.right=right;k.scale=right?1.:.696;
    k.top=c.barrel(right?P{37.44,-147.44+1.65*c.wind}:P{-29.58,-154.27-2.12*c.wind});
    k.rotation=c.body+(right?.064:-.081)+.058*c.wind;
    constexpr double cycle=.625;
    double origin=(right?16.125:16.4375)+.063*(a.id-32);
    double beat=(t-origin)/cycle,centre=origin+cycle*round(beat);
    double d=t-centre;
    k.last=origin+cycle*floor(beat+.0000001);
    if(!right&&a.id==32){
        // One light answer on the small skin fits between regular caesuras.
        // Cross at equal lift, and remember the new impact until the next beat.
        constexpr double extra=413./24.;
        double dd=t-extra;
        if(std::abs(dd)<std::abs(d))d=dd;
        if(dd>=0&&extra>k.last)k.last=extra;
    }
    k.age=t-k.last;
    double strike=d<0.?step(-.218,0.,d):step(.22,0.,d);
    double roll=step(39.4,37.11,t)+window(t,40.31,41.14,59.3,60.36)
        +.83*window(t,141.39,141.83,145.27,145.87);
    k.attack=strike*roll;
    k.pulse=roll*kick(t,k.last,78.,17.);
    k.impact={right?2.17:-.61,-.63+.71*k.pulse};
    return k;
}
struct Hammer {
    P root,tip;double phi;Reach arm;
    double length;
};
inline Hammer strike(const Mount& a,const Canter& c,const Stance& p,const Kettle& k,double t){
    bool upper=k.right;double sign=upper?1.:-1.,slack=step(59.21,60.84,t)-step(141.14,141.71,t)+step(145.11,146.,t);
    double J=k.attack;
    double length=upper?38.13:29.91;
    P at=k.point(k.impact);
    double close=upper?1.08:1.274;
    double pull=upper?-.53:-1.34;
    if(!upper)pull+=1.65*window(t,16.91,17.064,17.261,17.427);
    double angle=mix(pull,close,J)+.038*sin(t*4.+a.id)*(1.-J)-.09*k.pulse;
    double contact=upper?close:pi-close;
    double angleNow=upper?angle:pi-angle;
    P grip=at-vec(contact)*length;
    grip+=P{-sign*(upper?4.71:-13.84),-10.4}*(1.-J);
    grip+=P{sign*.68,1.81}*k.pulse;
    P rest=p.body({upper?26.1:-11.31,-17.11-2.1*c.flank});
    grip=mix(grip,rest,slack);
    angleNow=mix(angleNow,upper?-.16:pi+.27,slack);
    P tip=grip+vec(angleNow)*length;
    Reach r=reach(p,!upper,grip,angleNow,1.);
    return {grip,tip,angleNow,r,length};
}
inline void stick(const Dress& a,const Hammer& h,const Kettle&,int d){
    const Reach& r=h.arm;
    double angle=h.phi,L=h.length;
    grip(a,r,d,false);
    {
        Place at(h.root,1.,angle);
        Stroke wood({-7.31,-1.66});
        wood.Q({-2.43,-1.43},{5.41,-1.14},6)
            .B({11.14,-.43},{L-9.61,-2.44},{L,-1.13},8)
            .Q({L+1.17,.31},{L-.58,1.21},5)
            .B({L-8.61,.14},{14.84,1.64},{-7.31,1.46},9);
        paint(wood,0xa54e24,walnut,.36);
        quill({-5.71,-.77},{9.37,.26},{L-6.71,-1.31},{L,-.41},0xe7ad5d,.51,.19);
        for(int j=0;j<6;j++){
            double x=5.73+j*1.16;
            line({x-.26,-1.16},{x+.21,1.17},j%2?warmGold:0x6e3524,.71);
        }
        line({-6.51,-1.61},{-6.51,1.53},gilt,1.11);
        line({L-4.68,-1.44},{L-4.68,1.36},old,1.46);
        boss({L,.11},2.26,0x883228,walnut,d>=1);
        ellipse({L+.15,.11},1.21,1.99,0xbc5435,walnut,.28);
        ellipse({L+.36,-.44},.51,.99,0xe08c41);
    }
    grip(a,r,d,true);
}
inline void copper(const Kettle& k,const Mount& a,int d,double t){
    Place at(k.top,k.scale,k.rotation);
    constexpr C copper=0xc9b5652c,bowl=0xc4cd8637,rust=0x773a22;
    constexpr double R=35.13;

    Stroke pot({-R,.71});
    pot.B({-34.54,28.23},{-22.21,47.01},{-7.41,51.34},13)
       .Q({-1.04,53.49},{7.16,51.31},7)
       .B({22.76,47.31},{34.61,27.11},{R,.74},13)
       .Q({22.64,-9.53},{-5.04,-8.37})
       .Q({-26.73,-7.11},{-R,.71},8);
    paint(pot,copper,walnut,.53);
    {
        Clip field(pot);
        Stroke sun({-37.,11.61});
        sun.B({-22.19,14.41},{-8.17,9.61},{13.23,6.14})
           .Q({33.72,17.41},{40.91,17.31})
           .L({32.74,34.47}).Q({6.17,41.23},{-37.76,33.71});
        paint(sun,bowl);
        Stroke reflect({-32.73,2.47});
        reflect.B({-38.31,31.4},{-15.31,44.89},{4.43,52.61})
             .Q({-15.61,54.77},{-31.43,46.38}).L({-38.31,-1.21});
        paint(reflect,rust);
        // Reflections of textile, hot road and sky, broken by hammer marks.
        Stroke ground({-34.74,28.41});
        ground.Q({-.93,39.93},{35.74,25.79}).L({36.14,37.61})
            .Q({13.76,46.44},{-11.73,41.26}).L({-33.41,38.19});
        paint(ground,0xc9e3a24b);
        Stroke cold({-37.71,28.76});
        cold.Q({-17.43,35.21},{16.77,31.73}).Q({35.2,27.17},{37.11,22.34})
            .L({37.11,25.91}).Q({11.67,39.46},{-20.81,33.21}).L({-36.53,30.81});
        paint(cold,0xb880653f);
        for(int i=0;i<17;i++){
            double x=R*sin(-1.48+i*2.97/16.);
            P p={x,6.83-4.29*sq(x/R)},end={x*.176,50.9-1.63*abs(x/R)};
            P m={x*.93,23.64},n={x*.71,40.08};
            int row=i%4;
            quill(p,m,n,end,row==1?0xe2d38f3d:row==2?0xaca95a29:0xc4be702f,4.16+.71*sin(i*2.2),1.13);
            quill(p+P{1.74,0},m+P{1.93,0},n+P{1.16,0},end,0xc6854425,.737,.35);
            quill(p-P{1.24,0},m-P{1.41,0},n-P{.84,0},end,
                  i>=4&&i<=8?electrum:0xddebba68,.52+.38*cos(i*1.71),.18);
        }
        quill({-13.61,11.64},{-12.3,17.36},{-13.11,34.41},{-3.31,46.44},0xdff6c569,4.78,.63);
        quill({-11.41,12.64},{-10.11,19.41},{-11.33,31.21},{-4.8,41.71},glint,1.44,.1);
        quill({-8.41,16.23},{-7.11,21.74},{-7.43,32.41},{-2.41,40.31},electrum,1.79,.21);
        blade({28.47,10.17},{26.42,36.51},{9.37,48.94},8.3,0xb9934429);
        if(d>=2){
            Dice dent(78+k.right);
            for(int i=0;i<510;i++){
                double x=dent.f(-34.71,34.72),y=dent.f(8.24,48.63);
                P q={x,y};
                P u={dent.f(.31,.83),-x*.011};
                P v={-.131,dent.f(.14,.36)};
                arc(q,u,v,.51,2.41,dent.p(.5)?0xd7b45f2c:0xad93512a,.132,4);
                arc(q,u,v,3.74,5.73,dent.p(.7)?0xdfe7a750:0xd9ffc265,.12,4);
            }
        }
        // Hammered gold skirt above the lower retaining hoop.
        P m1={-25.71,32.39},m2={-13.2,38.31},m3={13.26,38.69},m4={25.81,32.34};
        ribbon(m1,m2,m3,m4,rust,5.74);
        ribbon(m1,m2,m3,m4,a.side==RED?lac:0x163851,4.66);
        for(int i=0;i<17;i++){
            P w=bez(m1,m2,m3,m4,(i+.5)/17.);
            if(d>=1)rosette(w,1.38,0xf3d59549,pink,0,5,.43*i);
            else disk(w,.76,gilt);
        }
        for(double z:{-2.12,2.12}){
            P f={0,z};ribbon(m1+f,m2+f,m3+f,m4+f,gilt,.49);
        }
    }
    P b1={-20.41,39.36},b2={-9.44,43.94},b3={12.61,43.68},b4={20.81,39.26};
    ribbon(b1,b2,b3,b4,walnut,3.19);ribbon(b1,b2,b3,b4,0xaf7740,2.16);
    ribbon(b1+P{0,-.47},b2+P{0,-.47},b3+P{0,-.48},b4+P{0,-.48},0xffdb95,.43);
    // Independent rawhide ties, fastened to the lower hoop. Their doubled
    // cords draw an unequal zigzag, tighter at the flanks in perspective.
    int count=12;
    for(int i=0;i<count;i++){
        double q=(i+.48)/count,angle=pi*(1.-q);
        P top={(R-.23)*cos(angle),7.71*sin(angle)+1.36};
        P a1=bez(b1,b2,b3,b4,i/double(count)),a2=bez(b1,b2,b3,b4,(i+1.)/count);
        for(P base:{a1,a2}){
            P m=mix(top,base,.42)+P{3.43*(q-.5),-.51},n=mix(top,base,.72)+P{4.41*(q-.5),-.61};
            ribbon(top+P{-.61,.33},m+P{-.71,.56},n+P{-.79,.71},base+P{-.37,.47},0x75381f,1.27);
            ribbon(top,m,n,base,0x60311c,1.64);
            ribbon(top,m,n,base,0xe3a65a,1.17);
            if(d>=1)ribbon(top+P{.14,-.11},m+P{.14,-.19},n+P{.14,-.21},base+P{.14,-.11},0xffd987,.43);
            if(d>=2)for(int z=0;z<9;z++){
                P p=bez(top,m,n,base,(z+.47)/9.);line(p-P{.31,.23},p+P{.44,.21},0xae673c,.128);
            }
        }
        boss(a1,.76,0xf0c69247,tea,d>=2);
        P cuff=mix(top,mix(a1,a2,.5),.3)+P{1.86*(q-.5),0};
        Place band(cuff,1.,.36*(q-.5));
        line({-1.4,.04},{1.4,.11},walnut,2.46);
        line({-1.41,0},{1.37,.16},0xb44827,1.86);
        line({-1.26,-.36},{1.31,-.21},leaf,.47);
        if(d>=2)line({-1.26,.47},{1.29,.59},old,.238);
    }
    ellipse({0,50.77},8.19,2.01,0x8f482b,walnut,.47);
    ellipse({0,51.17},7.31,1.44,0xbe7938,gilt,.34);
    rattle({-.31,52.08},1.46,.091*sin(4.1*t+a.id),gilt,d>=2);
}
inline void skin(const Kettle& k,const Mount&,int d,double){
    Place at(k.top,k.scale,k.rotation);
    // The raw vellum is double rolled over a low wooden hoop. The pale
    // flowers of wear follow the two sticks, all the way through the roll.
    C warm=0xffdfa6,border=0x65311f;
    ellipse({0,2.21},36.11,9.49,0x9a4d2b,border,.67);
    ellipse({0,1.43},36.19,9.26,0xe0984b,border,.56);
    ellipse({0,.01},35.91,9.27,0xf2c880,border,.54);
    ellipse({0,.09},34.43,8.1,0xd89858,0x804224,.41);
    ellipse({0,-.21},33.57,7.67,warm,border,.32);
    {
        Clip crop(Stroke().A({0,-.21},{33.57,0},{0,7.71},0,tau,50));
        ellipse({1.43,-.16},29.48,6.44,0xf5ce89);
        ellipse({.41,-.24},27.61,5.93,0xf9d899);
        ellipse({1.61,-.38},22.43,5.07,0xffe6b2);
        for(int i=0;i<6;i++)
            ellipse(k.impact+P{.81,.45},12.11-i*1.41,3.64-i*.46,
                  tint(0xf8d595,0xb28d65,.16+.14*i));
        if(d>=2) {
            Dice skin(k.right?211:729);
            for(int i=0;i<430;i++){
                double x=skin.f(-34,34),z=skin.f(-8.1,8.11);
                P p={x,z};
                if(i<213)p=k.impact+P{x*.45,z*.4};
                double u=skin.f(.13,.67);
                jet(p,p+P{u*.48,-.21},p+P{u*1.36,-.17},skin.p(.59)?0xd6ae70:0xffebba,
                    skin.f(.05,.19),.042,4);
            }
            for(int i=0;i<13;i++){
                double a=tau*(i+.23)/13.;P q={31.14*cos(a),7.26*sin(a)};
                P w={25.31*cos(a+.031),6.37*sin(a+.04)};
                quill(q,mix(q,w,.46),mix(q,w,.71)+P{-.31,.14},w,0xa98455,.21,.043,5);
            }
        }
        double age=k.age;
        if(age>0&&age<.245){
            double r=27.3*sat(age/.247);
            double alpha=step(.243,.033,age);
            Opacity wave(.52*alpha);
            arc(k.impact,{r,0},{0,r*.233},.73,3.34,0x7c6746,.34,16);
            arc(k.impact,{r*.76,0},{0,r*.18},3.93,6.23,rice,.51,14);
        }
    }
    for(int i=0;i<27;i++){
        double z=i*pi/26.;
        P p={35.06*cos(z),1.38+8.49*sin(z)};
        if(d>=1){
            ellipse(p,1.01,.67,0x653021,0x713326,.18);
            jet(p+P{-.47,-.57},p+P{.41,-.64},p+P{.77,.36},0xf0bd78,.24,.09);
            line(p,p+P{.13,1.24},0xeda359,.44);
        }else disk(p,.67,border);
    }
    arc({0.,1.74},{35.8,0},{0,9.05},.16,3.07,border,.63,34);
    arc({0.,1.74},{35.8,0},{0,9.05},.86,2.98,0xf4c57d,.27,24);
    if(k.age<.211&&d>=1){

        for(int i=0;i<28;i++){
            double dt=k.age-.017*rnd(i,8),dx=-69.+138.*rnd(i,6);
            if(dt<0)continue;
            double y=dt*(-26.-51.*rnd(i,93)+417.*dt);
            if(y>0)continue;
            P q=k.impact+P{dx*dt,y};
            disk(q,.053+.17*rnd(i,76),i%3?0xf6dfae:0xbb996f);
        }
    }
}
inline void percussion(const Mount& a,const Canter& c,int d){
    hooffalls(a,c,d);charger(a,c,d);girth(a,c,d);cloth(a,c,d);chest(a,c,d);
    auto m=horseman(a,c,timeL);
    auto A=kettle(a,c,timeL,false),B=kettle(a,c,timeL,true);
    m.p.hip.x-=10.31;
    m.p.twist=.128+.031*(A.attack+B.attack)+.36*c.body;
    m.p.head=.27+.11*B.attack+.031*c.wind-.37*c.respite;
    m.p.dip=1.41*B.attack-.73*B.pulse;m.face.glance=.71;
    auto far=strike(a,c,m.p,A,timeL),near=strike(a,c,m.p,B,timeL);
    riderLeg(m,c,d);
    sleeve(m.self,near.arm,d);
    torso(m.self,m.p,d);
    {Place at(m.p.ear(),1.,m.p.head);portrait(m.self,m.face,d);}
    reins(a,c,c.barrel({24.31,-161.61}),d);
    leather(A.point({-23.11,-1.71}),A.point({-3.61,-.54}),A.point({7.16,.46}),c.barrel({9.71,-153.1}),5.73,
           0x78402c,walnut,d);
    leather(B.point({-11.49,-.31}),B.point({-.56,-.31}),B.point({8.73,.96}),B.point({22.65,1.71}),5.61,
           0x663120,walnut,d);
    for(const Kettle& k:{A,B}){
        copper(k,a,d,timeL);skin(k,a,d,timeL);
    }
    stick(m.self,near,B,d);
    sleeve(m.self,far.arm,d);
    stick(m.self,far,A,d);
}
} // namespace muster
