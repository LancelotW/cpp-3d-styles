#pragma once
#include "physical.hpp"
#include "clock.hpp"

namespace water {
// A pocket of air pinched off by a falling drop. Radius is in millimetres.
// The fast wet contact excites the cavity. A small, shrinking pocket bends
// upwards while the more heavily loaded bass bubbles live several times longer.
inline void pocket(Mix& m,double at,double radius,double amp,double pan,uint64_t seed){
    Random r(seed);double f=3260./radius,decay=clamp(.004+radius*.00105,.004,.040)*r.between(.56,1.34);
    double life=6.*decay,p=0.,lift=r.between(.065,.23),swirl=r.unit();
    Band lip(min(6900.,f*1.38),.9),edge(min(8200.,f*2.1),.63);
    m.source(at,life,pan,amp,Bus::World,.14,[&](double t){
        double u=t/decay,e=exp(-u);
        p+=f*dt*(1.+lift*(1.-e)+.009*wave(swirl+.71*u));
        double n=r.noise(),sputter=.37*norm(lip,n)+.13*norm(edge,n);
        double cavity=wave(p)+.21*wave(1.63*p+swirl);
        return (cavity+sputter*exp(-2.35*u))*e*window(t,life,min(.0014,.58/f),decay);
    });
}

// A fan of returning droplets. Each height gives a different ballistic
// return time. Larger clusters strike off-centre on the two shoulders of
// the wave. Do not quantise the spray to the frame grid.
inline void fan(Mix& m,double at,double span,double pan,double width,int count,
                double amp,double size,uint64_t seed){
    Random r(seed);
    for(int j=0;j<count;j++){
        double v=r.unit(),side=r.noise(),depth=r.unit(),q=.14+.86*v;
        double radius=clamp(size*std::exp2(r.between(-1.15,1.78))*(1.14-.33*v),.62,29.);
        double spread=pan+width*(side*(.3+.7*q)+.15*r.noise());
        double a=amp*r.between(.39,1.47)*(.47+.53*depth)*(1.-.62*v);
        pocket(m,at+span*v,radius,a,spread,r.bits());
    }
}
// Continuously aerated water between the attack, the rims and the return.
// The bands are driven independently, with intermittent caps of finer spray.
inline void froth(Mix& m,double at,double len,double crest,double pan,
                  double level,double scale,uint64_t seed,double spray=1.){
    Random r(seed);
    Band surge(145.*scale,1.1),roll(405.*scale,.82),skin(1020.*scale,.78),fizz(3150.*scale,.84);
    Low movement(15.),flutter(39.),round(5900.*scale);
    m.source(at,len,pan,level,Bus::World,.29,[&](double t){
        double q=t/len,decay=clamp((t-crest)/(len-crest));
        double e=smooth(t/crest)*sq(1.-decay)*smooth((len-t)/.08);
        double swell=clamp(.79+movement(r.noise())*6.,.26,1.42);
        double lacing=clamp(.55+flutter(r.noise())*9.,.01,1.49);
        double bottom=.43*norm(surge,r.noise())+.62*norm(roll,r.noise());
        double top=.57*norm(skin,r.noise())+.24*norm(fizz,r.noise());
        return e*round(bottom*swell+top*spray*lacing*(1.-.48*q));
    });
}
inline void flight(Mix& m,double at,double len,double strength,double pan,uint64_t seed){
    Random r(seed);Band chest(211.,.92),cloth(665.,.73),air(1250.,.68);Low buffeting(13.);
    m.source(at,len,pan,.0068*strength,Bus::World,.15,[&](double t){
        double q=t/len,k=.06+.94*q*q*q,pressure=.87+5.*buffeting(r.noise());
        double n=r.noise(),v=.73*norm(chest,n)+.42*norm(cloth,n)+.15*norm(air,n);
        return v*k*pressure*window(t,len,.10,.023);
    });
}
// The two clean exhibition entries cut a slit. The family jump displaces
// a much wider volume and leaves two separate air columns behind it.
inline void exhibition(Mix& m,double at,double pan,bool gold){
    uint64_t seed=gold?212025:211000;double s=gold?.87:1.;
    flight(m,at-1.04,1.06,.66,pan,seed+1);
    froth(m,at,.32,.027,pan,.023*s,1.28,seed+2);
    froth(m,at+.064,.73,.088,pan+.08,.012*s,1.07,seed+3);
    froth(m,at+.27,.86,.16,pan-.08,.0058*s,1.23,seed+4);
    fan(m,at+.015,.50,pan,.21,95,.0068*s,2.2,seed+5);
    fan(m,at+.21,.81,pan,.39,116,.0045*s,1.47,seed+6);
    pocket(m,at+.13,11.,.012*s,pan,seed+7);
    pocket(m,at+.172,17.,.008*s,pan+.06,seed+8);
    if(!gold){
        froth(m,10.90,2.29,.32,-.21,.0037,.54,seed+9,.30);
        fan(m,11.01,1.87,-.13,.29,119,.0027,4.3,seed+10);
    }
}
inline void plunge(Mix& m,double at,bool father,double pan,uint64_t seed){
    Random r(seed);double mass=father?1.:.68,scale=father?.87:1.22;
    const double* contacts=father?together::dadWater:together::miloWater;
    // Feet, hips, shoulders. The broadest pressure arrives as the torso
    // enters, well after the first narrow crack of the surface.
    froth(m,at,.26,.012,pan,.025*mass,1.17*scale,seed+1);
    froth(m,contacts[0],.45,.039,pan,.031*mass,.87*scale,seed+2);
    froth(m,contacts[1],.75,.083,pan,.023*mass,scale,seed+3);
    froth(m,contacts[2],.93,.12,pan*1.63,.013*mass,.97*scale,seed+4);
    Mode chest(81.*scale,.087,.48,.32),shock(142.*scale,.041,.35,.7);
    Band throat(110.*scale,1.45);
    m.source(contacts[0],.56,pan,.056*mass,Bus::World,.23,[&](double t){
        return (chest()+shock()+.57*norm(throat,r.noise())*exp(-t/.105))*window(t,.56,.009,.15);
    });
    fan(m,at+.006,.39,pan,.45,142,.0085*mass,2.37/scale,seed+5);
    fan(m,contacts[1],.71,pan,.63,185,.0068*mass,1.51/scale,seed+6);
    // The pinching tube sheds a collar of air, then progressively smaller pockets.
    for(int k=0;k<14;k++){
        double u=sq(r.unit()),a=r.between(.65,1.2);
        pocket(m,contacts[3]+.24*u,(father?32.:19.)*a/(1.+5.*u),
               .013*mass*a*(1.-.56*u),pan+.075*r.noise(),r.bits());
    }
}
inline void curtain(Mix& m){
    using namespace together;
    // Both rims break up as they fold in. The centre lands last.
    froth(m,curtainStart-.08,.83,.20,-.46,.014,1.06,219915);
    froth(m,curtainStart-.05,.93,.23,.42,.018,.90,219916);
    froth(m,curtainStart,.85,curtainCrest-curtainStart,.01,.022,.73,219917);
    fan(m,curtainStart-.055,.56,-.30,.60,218,.0063,2.78,219918);
    fan(m,curtainStart+.020,.61,.36,.65,223,.0066,2.14,219919);
    // Below the surface the returning sheet continues to push water down.
    froth(m,submerge-.075,1.86,.18,.12,.0082,.51,219920,.27);
    froth(m,submerge+.22,1.91,.49,-.17,.0047,.62,219921,.21);
    fan(m,submerge,1.64,.18,.50,159,.0037,5.3,219922);
    fan(m,submerge+.53,1.62,-.17,.47,110,.0031,4.6,219923);
}
inline void belch(Mix& m,double at){
    const double delay[]={0.,.052,.119,.186,.274};
    const double radius[]={20.6,29.,35.,18.,13.};
    const double strength[]={.019,.027,.021,.017,.010};
    for(int k=0;k<5;k++){
        pocket(m,at+delay[k],radius[k],strength[k],.19,219992+k);
        pocket(m,at+delay[k]+.022,.42*radius[k],.44*strength[k],.155,220092+k);
    }
}
inline void emergence(Mix& m,double at,bool father,double pan,uint64_t seed){
    double mass=father?1.:.67;
    froth(m,at-.092,father?.53:.44,father?.16:.12,pan,.011*mass,.83,seed+1);
    froth(m,at+.026,.47,.085,pan*1.41,.0074*mass,1.23,seed+2,.87);
    fan(m,at-.016,.44,pan,.27,59,.0042*mass,3.2,seed+3);
    // Water off the rubber cap and then the chin.
    fan(m,at+.16,.68,pan,.24,73,.0037*mass,1.79,seed+4);
    pocket(m,at+.07,father?14.:8.,.0081*mass,pan,seed+5);
}
inline void kick(Mix& m,double at,double strength,double pan,uint64_t seed){
    froth(m,at,.52,.082,pan,.015*strength,.60,seed,.17);
    fan(m,at+.021,.30,pan,.15,32,.0036*strength,5.3,seed+1);
}
inline double submerged(double t){
    using namespace together;
    return rise(11.,11.047,t)*(1.-rise(13.21,13.256,t))+
           rise(submerge,submerge+.045,t)*(1.-rise(above,above+.046,t));
}
inline void perspective(Track& track){
    Low left(1120.),right(1120.),deepL(925.),deepR(925.);
    for(int i=0;i<int(track.size());i++){
        double t=i*dt,l=track[i].l,r=track[i].r,lf=deepL(left(l)),rf=deepR(right(r));
        double under=submerged(t);
        track[i].l=float(l+(lf-l)*under);track[i].r=float(r+(rf-r)*under);
    }
}
}
