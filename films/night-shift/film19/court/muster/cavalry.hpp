#pragma once
#include "saddlery.hpp"
#include "arms.hpp"
namespace muster {
using namespace ford;
struct Cavalier {
    Stance p;
    Thought face;
    Reach arm[2];
    Dress self;
    double fan=0,call=0,rest=0;
};
inline Cavalier horseman(const Mount& a,const Canter& c,double t){
    Cavalier m;
    m.self=livery(1210+a.id,a.side,a.leader);
    if(a.id==31){
        m.self.coat=0xb92723;m.self.sash=0xdf992d;m.self.cap=0xf1e0b8;m.self.beard=4;m.self.skin=0xb76c3e;
    }
    if(a.drum&&a.side==RED){
        m.self.coat=0x8e2524;m.self.sash=0x269275;m.self.cap=0xe76523;m.self.scarf=0xf5cd6a;m.self.pants=0xffe8b2;
    }
    if(a.drum&&a.side==BLUE){
        m.self.coat=0x123866;m.self.sash=0x7ccdc2;m.self.cap=0x2b5b95;m.self.scarf=0xbee0c6;m.self.pants=0xf7d8a7;
    }
    double id=a.id, wave=bell(t,a.side==RED?41.6:43.52,a.side==RED?42.21:44.01,a.side==RED?44.61:46.73);
    Stance& p=m.p;
    double s=.71*sin(t*2.63+.715*id)+.31*sin(t*3.83+1.36*id);
    p.hip=c.seat+P{a.drum?-11.4:-3.1,1.27+.75*c.speed*cos(tau*c.phase*2+.9)};
    p.gait=c.speed;p.cycle=c.phase;p.breathe=s;
    p.twist=.032+.018*s+.046*c.speed*cos(tau*c.phase*2+.32)-.051*wave+.068*c.respite+.094*c.alarm;
    p.head=p.twist*.37+.028*s-.14*wave+.159*c.respite+.073*c.paw;
    p.dip=.74*c.speed+.64*s+.42*c.respite;
    m.rest=c.respite;m.face.gaze=.63;m.face.awake=blinker(t,a.id*3+1);m.face.wag=c.wind*.11;
    m.face.proud=1.-c.respite;m.face.smile=.61*c.respite;m.face.glance=.53*c.respite;
    m.call=wave;
    m.fan=-.81-.08*sin(id*.74)-.54*wave+.48*c.respite+.067*s;
    m.arm[0]=reach(p,false,p.body({32.26,-32.47+2.31*s-17.48*wave}),m.fan);
    m.arm[1]=reach(p,true,p.body({26.7,-24.31+1.24*c.wind-3.87*c.alarm-2.18*c.paw}),-.23-.16*c.wind);
    return m;
}
inline void riderLeg(const Cavalier& m,const Canter& c,int d) {
    P hip=m.p.hip;
    P foot=hip+P{12.01-4.44*c.wind,71.98+.57*c.speed*sin(2*c.phase*tau)};
    Step leg{};leg.sole=foot;leg.ankle=foot-P{-.47,7.31};leg.tilt=.108+.069*c.wind;
    P knee=limbJoint(hip-P{2.7,0},leg.ankle,42.96,40.52,-1.);
    leg.knee=knee;
    Stance rider=m.p;rider.foot[1]=leg;
    Dress a=m.self;
    leather(hip+P{4.4,.57},hip+P{8.79,13.94},foot-P{-3.1,23.1},foot-P{-6.61,4.13},
            3.77,0x714327,walnut,d,4);
    oneLeg(a,rider,1,d);
    P stirrup=foot+P{7.82,.87};
    Stroke iron(stirrup-P{7.64,0});
    iron.Q(stirrup+P{-6.89,-19.94},stirrup+P{-.77,-19.84})
        .Q(stirrup+P{6.13,-19.06},stirrup+P{7.33,.87})
        .L(stirrup-P{7.64,0});
    pen(iron,walnut,2.91);pen(iron,gilt,1.86);
    if(d>=1){
        boss(stirrup+P{-.81,-19.47},1.9,gilt,tea);
        jet(stirrup+P{-6.81,-7.4},stirrup+P{-6.46,-15.6},stirrup+P{-.61,-18.56},glint,.56,.13);
    }
    P left=hip-P{15.31,14.76},right=hip+P{11.24,-11.1},corner=knee+P{2.79,.43};
    P skirt=hip+P{-14.11-4.84*c.speed+1.87*c.wind,25.34};
    Stroke lap(left);
    lap.L(right).B(hip+P{15.4,-.14},knee+P{8.49,-19.87},corner)
       .Q(knee+P{-.13,8.74},knee+P{-10.88,8.81}).Q(hip+P{-.17,26.61},skirt)
       .B(skirt+P{-11.2,-8.81},left+P{-4.13,11.11},left);
    paint(lap,a.coat,walnut,.51);
    if(d>=1) {
        Clip fabric(lap);
        for(int j=0;j<11;j++){
            P q=mix(skirt,corner,j/10.);
            quill(mix(left,right,j/10.),hip+P{14.18,8.43},mix(hip,q,.7)+P{-2.07,4.39},q,
                 j%2?shade(a.coat,.68):shade(a.coat,1.23),2.8,.24);
        }
        if(d>=2){
            for(int i=0;i<8;i++)for(int j=0;j<9;j++) {
                P p=left+P{6.81*j+(i%2)*3.16,6.06*i};
                rosette(p,1.32,tint(a.trim,a.coat,.41),shade(a.coat,1.29),0,5,j*.72);
            }
        }
        pen(lap,shade(a.coat,.43),8.41);pen(lap,a.trim,6.34);pen(lap,a.coat,4.41);pen(lap,gilt,2.08);
    }
    flyingHem(hip+P{-8.16,-10.71},10.44,42.44,a.sash,gilt,-20.17-5.43*c.speed+.41*c.wind,.7,13,d);
    bladeAndHilt(hip+P{12.14,-6.57},2.41+.05*c.wind,.84,a.side,d,true);
}
inline void cavalier(const Mount& a,const Canter& c,const Cavalier& m,int d){
    auto& p=m.p;auto& suit=m.self;
    riderLeg(m,c,d);
    arrows(p.body({-15.,-39.18}),suit,d,-.4+c.wind*.046);
    sleeve(suit,m.arm[0],d);
    grip(suit,m.arm[0],d,false);
    bow(m.arm[0].fist,.213+.187*c.wind+.33*m.call-.12*c.respite,.26,suit,d);
    grip(suit,m.arm[0],d,true);
    torso(suit,p,d);
    {Place at(p.ear(),1.,p.head);portrait(suit,m.face,d);}
    buckler(p.body({-12.11,-30.3}),20.,.61,p.twist-.29,a.side,a.id,d);
    sleeve(suit,m.arm[1],d);
    grip(suit,m.arm[1],d,false);
    reins(a,c,m.arm[1].fist,d);
    grip(suit,m.arm[1],d,true);
}
inline void hooffalls(const Mount& a,const Canter& c,int d){
    if(!bounds(-151,-54,126,25))return;
    // The shadow has a little penumbra at the chest. Near the shoe all
    // three rays meet at the same tread. Fill the leg in one silhouette so
    // its separate joints never leave dots in the dust.
    int soft=d>=2?1:0;
    for(int j=-soft;j<=soft;++j){
        Opacity shadow(soft?.049:.141);
        Place plane(P{},P{1.,.041},P{-.246+.012*j,-.114+.009*j});
        Stroke body({-97.81,-112.1});
        body.B({-92.16,-184.1},{-3.81,-137.41},{27.64,-153.81})
            .Q({76.14,-205.22},c.poll).L(c.head({21.31,7.21})).L(c.lip())
            .Q(c.head({20.73,34.11}),c.head({-3.41,39.14}))
            .Q({91.72,-89.74},{55.9,-89.63})
            .Q({-31.43,-65.71},{-97.81,-112.1});
        paint(body,0x62492d);
        for(auto& leg:c.hoof){
            P h=mix(leg.root,leg.joint,.38);
            P k=leg.knee,b=leg.joint,t=leg.ankle;
            P lo=leg.sole+spin({-5.88,0},leg.tilt),hi=leg.sole+spin({10.17,-.54},leg.tilt);
            Stroke shadow(h+P{-12.61,-2.1});
            shadow.Q(b+P{-10.81,1.41},k+P{-6.82,-2.74},5)
                  .Q(k+P{-7.16,3.53},t+P{-4.93,-3.03},5)
                  .Q(t+P{-6.59,1.36},lo,4)
                  .L(hi).L(hi-P{1.92,5.61})
                  .Q(t+P{4.7,1.91},t+P{5.13,-2.01},4)
                  .Q(k+P{6.03,8.33},k+P{6.56,1.42},4)
                  .Q(b+P{13.11,-1.14},h+P{12.76,.61},5);
            paint(shadow,0x654a30);
        }
    }
    for(int i=0;i<4;i++){
        auto& f=c.hoof[i];if(!visible(f.sole,64.))continue;
        P q=f.ground+P{2.4,.46};
        double weight=step(34.,0.,f.air);
        {
            int layers=d>1?9:5;
            for(int k=0;k<layers;k++) {
                double m=k/double(layers);
                Opacity shade((1.13-.71*m)*weight/layers);
                ellipse(q+P{3.44*m-.36,.16+.27*m},7.37+m*8.38,.49+m*3.36,0x584025,0,0,.051);
            }
            Opacity ink(.27*weight*weight);
            ellipse(q+P{-.45,.17},7.14,.97,0x291a19,0,0,.051);
        }
        if(d<1||c.speed<.14)continue;
        double dt=(f.step>.82?f.step-1:f.step)*1.47;
        if(dt<-.09||dt>.51)continue;
        // A few kicked grains stay with the actual contact, below the dust
        // envelope painted by the camera unit.
        for(int k=0;k<(d>=2?44:17);k++){
            double s=dt-.096*rnd(a.id+i,k,19);
            if(s<0)continue;
            double dx=s*(-74.+107.*rnd(a.id+i,k,32));
            double dy=s*(455.*s-53.-105.*rnd(a.id+i,k,44));
            if(dy>0)continue;
            P y=q+P{dx+16.31*rnd(a.id+i,k,109)-9.41,dy};
            Opacity particle(.36+.41*rnd(i,k));
            ellipse(y,.17+.41*rnd(i,k,7),.21+.48*rnd(i,k,1),k%3?0x996537:0xffd497);
        }
    }
}
inline void warhorse(const Mount& a,const Canter& c,int d){
    hooffalls(a,c,d);
    charger(a,c,d);
    girth(a,c,d);
    cloth(a,c,d);
    chest(a,c,d);
    auto m=horseman(a,c,timeL);
    cavalier(a,c,m,d);
}
} //namespace muster
