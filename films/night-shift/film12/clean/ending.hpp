#pragma once
#include "objects.hpp"

// FETCH pickup: the ball comes back; the tired whippet politely vetoes it.
// All clocks are absolute 24 fps picture clocks. Original buses and random
// streams have already been rendered; only the obsolete ending is replaced.
namespace fetchending {
constexpr double atframe(int frame){return frame/24.;}

inline void distantBird(Mix&m,double at,double len,double v,double pan,int seed){
    Random r(seed); Band air(3400.,.8); Low distance(2500.); double phase=0;
    m.source(m.picture.at(at),m.picture.span(len),pan,.0008*v,Bus::Studio,.52,[&](double time){
        double t=time*114./m.picture.duration,u=t/len;
        double pitch=(2110.+730.*sin(pi*(.10+.79*u))-530.*u+100.*sin(48.*t))*(1.+.034*(seed%3-1));
        phase+=pitch*dt;
        double call=(wave(phase)+.13*wave(2*phase+.19)+.13*air(r.noise()));
        return distance(call)*window(t,len,.019,.057);
    });
}

inline void roll(Mix&m,double at,double len,double v,double pan,bool drawnIn){
    // Excite the pile in distance, not time. The last little hop
    // leaves the floor for five frames. Under the paw, the actual
    // quintic 64 mm draw determines both the rate and force of contact.
    Random r(drawnIn?0x5469726564506177ULL:0x526564526f6c6cULL);
    Mode rug(167.,.011,0.),rubber(291.,.006,0.),thread(612.,.0045,0.);
    Low round(1110.);double next=0.;
    m.source(m.picture.at(at),m.picture.span(len),pan,.0127*v,Bus::Studio,.096,[&](double time){
        double t=time*114./m.picture.duration,u=clamp(t/len);
        double x=drawnIn?64.*u*u*u*(10.-15.*u+6.*u*u):27.*u;
        double speed=drawnIn?16.*sq(u*(1.-u)):.92+.08*u;
        if(x>=next){
            double force=r.between(.45,1.)*sqrt(speed);
            rug.x+=.145*force*r.noise();rubber.x+=.103*force*r.noise();thread.x+=.105*force*r.noise();
            next=x+r.between(.12,.44);
        }
        return round(rug()+rubber()+thread())*window(t,len,.019,drawnIn?.11:.007);
    });
}

inline void pawStop(Mix&m){
    Random r(0x4e6f4d6f7265ULL); Mode pad(106.,.013,.73),skin(241.,.006,.16);
    Band fibres(1190.,.62); Low pressure(245.),shade(1550.);
    m.source(m.picture.at(103.5),m.picture.span(.098),-.15,.043,Bus::Studio,.065,[&](double time){
        double t=time*114./m.picture.duration;
        double n=r.noise(),contact=.48*pressure(n)*exp(-t/.010)+.22*fibres(n)*exp(-t/.005);
        // Weight rather than rubber recoil: there is no bounce after this.
        return shade(pad()+skin()+contact)*window(t,.098,.0007,.034);
    });
}

inline void pickup(Mix&m){
    // Keep the morning opening through 99 seconds, with a one-frame gentle
    // end to the distant wheel trail. Clearing sends here also removes the
    // old fish's reverberation before the original gallery is calculated.
    const int first=samples(m.picture.at(99.));
    const int fade=max(1,samples(m.picture.span(1./24.)));
    for(int i=first;i<m.n;i++){
        double a=1.-smooth(double(i-first)/fade);
        m.studio[i].l*=a;m.studio[i].r*=a;
        m.foleySend[i].l*=a;m.foleySend[i].r*=a;
    }

    if(m.use("museum")){
        distantBird(m,96.80,.173,.64,.66,9601);
        distantBird(m,97.012,.115,.45,.66,9602);
        distantBird(m,98.09,.195,.49,-.47,9603);
        distantBird(m,98.34,.137,.34,-.47,9604);
    }

    // These are the same first two elastic contacts, using the very same
    // random seeds as the opening; the second arrives softer this time.
    Objects ball{m};
    ball.ball(atframe(2439),Rug,1.25,-.04);
    ball.ball(atframe(2461),Rug,.78,-.19);
    ball.ball(atframe(2475),Rug,.20,-.18);
    if(m.use("ball"))roll(m,atframe(2480),103.5-atframe(2480),.47,-.15,false);

    Objects dog{m};dog.hand=Random(0x506f6c6974654e6fULL);
    if(m.use("dog")){
        fetchclean::release(m,dog.hand,atframe(2389),.26,.54,-.34);
        fetchclean::release(m,dog.hand,atframe(2423),.055,.61,-.30);
        dog.flap(102.,.22,.15);
        dog.breath(104.125,.60,.72,-.055,false,true);
        roll(m,atframe(2517),atframe(2543)-atframe(2517),.57,-.12,true);
        fetchclean::pad(m,dog.hand,106.75,.244,-.04,.091,96.);
        dog.flap(atframe(2570),.105,.15);
        dog.breath(107.38,.66,.075,-.055);
        dog.breath(108.72,.81,.061,-.055);
        fetchclean::pad(m,dog.hand,atframe(2617),.255,.48,.16,153.);
    }
    if(m.use("paws"))pawStop(m);

    if(m.use("museum")){
        // The original brass nameplate retains its seawater bead. This is
        // only the tiny capillary release at frame 69 of that shot: no
        // offscreen landing, plop, gallery puddle or fish remains.
        Objects plate{m};plate.hand=Random(0x4272617373426561ULL);
        plate.drop(112.875,.105,.13,1370.,false);
    }
}
}
