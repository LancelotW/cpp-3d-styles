#pragma once
namespace giants {
inline double angleAfter(P d,double previous){
    return previous+remainder(atan2(d.y,d.x)-previous,tau);
}

// The last three exchanges are low spurts across the water. They run
// inside the two existing shots, well below either rider or the plume.
struct Game {
    int side;
    double sip,send,stop;
    P spout;
    double tilt;
};
inline constexpr std::array<Game,3> game={{
    {1,166.62,170.12,170.42,{-50.,-100.},-.447},
    {-1,193.13,195.62,196.27,{44.,-138.},-.492},
    {1,194.91,197.14,197.63,{-51.,-128.},-.525}
}};
// At first the calves' feet are directly below their elders' feet. A
// return of the old, wild summer takes them back to the centre. The
// 132.416 second crossing is the one the title recalls.
inline double summerTime(double s){
    return track(s,{{197.69,131.08,.516},{198.55,131.61,.614},
       {199.22,131.96,.412},{200.65,132.4155625,.211},
       {202.17,132.772,.281},{204.73,133.91,.532},{209.,136.36,.262}});
}
inline double Pose::pulse(double rate,double offset)const{
    double a=sin(rate*s+offset);
    if(!calf||s<=197.69)return a;
    return mix(a,sin(rate*summerTime(s)+offset),step(197.69,199.22,s));
}
inline double driftTime(double q){
    double a=194.,b=213.;
    for(int j=0;j<17;j++){
        double c=(a+b)*.5;
        if(summerTime(c)<q)a=c;else b=c;
    }
    return (a+b)*.5;
}
inline void again(Pose& g,const Pose& small){
    double q=summerTime(g.s),f=step(197.69,199.22,g.s);
    Pose previous=g;
    if(f>=1.){
        g=small;g.s=previous.s;
    }else{
        auto blend=[&](auto& x,auto y){x=mix(x,y,f);};
        blend(g.shoulder,small.shoulder);blend(g.headMove,small.headMove);
        blend(g.headAngle,small.headAngle);blend(g.pitch,small.pitch);
        blend(g.ear,small.ear);blend(g.farEar,small.farEar);blend(g.toss,small.toss);
        blend(g.blink,small.blink);blend(g.breath,small.breath);blend(g.vigour,small.vigour);
        blend(g.wet,small.wet);blend(g.clinch,small.clinch);
        blend(g.tilt,small.tilt);blend(g.velocity,small.velocity);
        blend(g.blow,small.blow);blend(g.sip,small.sip);
        g.eye=g.world(g.face({115.7,46.6}));
        g.cheek=g.world(g.face({107,71}));
        g.crescent=g.world(g.face({130.,67.}));
        g.notch=g.world(g.earPoint({91.,62.}));
        g.mouth=g.world(g.face({121.,99.}));
        g.poll=g.world(g.face({111.,-20.}));
        g.brow=g.world(g.face({144.,23.}));
        double a=0.,b=0.;
        g.chain[0]=g.world(g.face({146.,52.}));
        for(int j=1;j<=g.rings;j++){
            P d=previous.chain[j]-previous.chain[j-1],e=small.chain[j]-small.chain[j-1];
            a=angleAfter({d.x*g.side,d.y},a);b=angleAfter({e.x*g.side,e.y},b);
            P l=vec(mix(a,b,f))*mix(length(d),length(e),f);
            g.chain[j]=g.chain[j-1]+P{l.x*g.side,l.y};
        }
        g.tip=g.chain.back();g.jet=norm(g.tip-g.trunk(.989));
    }
    double dur=g.side>0?.978:.956;
    for(int i=0;i<4;i++){
        auto& a=g.gait[i];
        double start=summerTime(197.69);
        double first=youngStep(start+.438*dur,g.side,i,g.scale).down+dur;
        a=small.gait[i];
        if(q<first){
            P old=previous.foot[i];
            P goal=youngStep(first+.003,g.side,i,g.scale).pad;
            double raise=first-.425*dur;
            double u=step(raise,first,q);
            double lift=(20.+13.*step(26.,68.,abs(goal.x-old.x)))*sin(pi*u);
            a.pad=mix(old,goal,u)-P{.0,lift*g.scale};
            a.lift=lift;a.cycle=u;a.weight=1.-step(.0,.15,u)*step(1.,.84,u);
            a.pitch=sin(pi*u)*(.41-.83*u);
            a.down=155.;a.up=driftTime(raise);
        }else{
            a.down=driftTime(a.down);a.up=driftTime(a.up);
        }
        g.foot[i]=a.pad;
    }
}
}
