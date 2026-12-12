#pragma once
#include "dhal.hpp"
namespace muster::overspray {
using namespace ford;

// The old mouthpiece and the old actor resume at u=1. The sleeve hinges
// continue to solve against the real handles, even when the wrists give.
constexpr double impact=.490;
inline Call pose(double u){
    Call c=herald(170.+u);
    auto& s=c.p;auto& eye=c.face;auto& h=c.bug;
    double up=step(-.115,.445,u), recoil=bell(u,.544,.667,.885);
    double heavy=bell(u,.49,.618,.859), awake=bell(u,.679,.789,.975);
    double recover=step(.728,.998,u), hold=1.-recover;
    double notice=window(u,.344,.478,.697,.876);
    double snap=kick(u,.518,24,7.4)*hold;
    s.twist+=(-.011-.023*up+.018*step(.48,.92,u))*hold-.071*recoil;
    s.hip.x-=.714*hold+.841*recoil;
    s.head+=(-.045-.061*up+.046*step(.36,.81,u))*hold+.205*recoil-.048*awake;
    s.dip+=(-1.08*up+.31)*hold+3.13*recoil-.56*awake;
    eye.proud-=.64*notice+.21*awake;
    eye.brow+=.544*notice+1.14*awake-.72*recoil;
    eye.glance+=-.75*notice+.27*awake;
    eye.gaze+=.263*notice+.23*awake;
    eye.awake*=1.-window(u,.558,.609,.68,.742);
    eye.wag+=.43*snap-.18*recoil+.18*awake;
    h.root=mix({7.9+2.47*up-3.31*recoil,-130.86-8.42*up+4.21*heavy+.23*snap},h.root,recover);
    h.angle=mix(-.144-.064*up+.092*heavy+.016*snap,h.angle,recover);
    h.roll=mix(.252+.095*up-.106*heavy+.026*snap,h.roll,recover);
    h.drag+=-.15*up*hold+.569*recoil-.27*kick(u,.61,19,3.)*hold;
    h.intake=step(impact,.638,u)+.286*bell(u,.54,.69,.878)+.055*kick(u,.732,27.,6.)*hold;
    h.tremble+=hold*(1.2*kick(u,.582,36.,4.8)-.535*kick(u,.699,29.,7.));
    c.arm[0]=reach(s,false,h.tube(45.23),h.angle+.24*sin(h.roll));
    c.arm[1]=reach(s,true,h.tube(16.43),h.angle-.11*sin(h.roll));
    return c;
}

constexpr C shadow=0x17494e,depth=0x297878,sea=0x4c9d99,aqua=0x7bc1b0,mist=0xa6dfc9;
constexpr C milk=0xf1f4d7,light=0x72fffbdf;

// Tiny curved flashes follow each bead. The streaks turn with its velocity,
// so on the return leg the pointed end trails behind the falling drop.
inline void pearlDrop(P p,P v,double r,double a,double stretch=1.){
    if(r<.024||a<=.02||!visible(p,r*7))return;
    Opacity wash(a);
    if(screen(r)<.7){ellipse(p,r*.93,r*1.07,milk);return;}
    P u=norm(v); if(u.len()<.2)u={0.,1.};
    Place place(p,u*r,u.perp()*r);
    double len=1.+std::min(2.25,v.len()*.0049)*stretch;
    Stroke bead({1.01,.0});
    bead.B({1.008,-.713},{.038,-1.218},{-len,.0},7)
        .B({.061,1.22},{1.026,.731},{1.01,.0},7);
    paint(bead,0x69afaa,shadow,.135);
    double dir=u.perp().y<0?1.:-1.;
    blade({-.73*len,.064*dir},{-.023,.951*dir},{.84,.19*dir},.41,light);
    blade({.016,-.586*dir},{.772,-.528*dir},{.798,-.111*dir},.23,mist);
    disk({.329,.273*dir},.192,milk);
}

// Cross sections of a falling film, labelled by arrival order. These
// pigment passes all use the same set of moving edges. The bright lip,
// rippled shadows and holes ride with the water instead of the camera.
template<class F>inline void enamel(F point,int n,double strength=1.,bool fine=true){
    if(strength<.016)return;
    auto strip=[&](double a,double b,C ink,double alpha,double wobble){
        Stroke s;s.p.reserve(n*2+2);
        for(int i=0;i<=n;i++){double q=i/double(n);s.L(point(q,a+wobble*sin(q*18.4+.47)));}
        for(int i=n;i>=0;i--){double q=i/double(n);s.L(point(q,b+wobble*sin(q*17.1+.19)));}
        Opacity dye(alpha*strength);paint(s,ink);
    };
    strip(-1,1,depth,.77,0);
    strip(-.984,.712,aqua,.64,.028);
    strip(.437,.958,shadow,.57,.043);
    strip(-.947,-.521,mist,.77,.049);
    strip(-.918,-.792,milk,.95,.049);
    strip(.68,.854,aqua,.92,.054);
    if(fine){
        strip(-.41,.203,sea,.57,.19);
        strip(-.14,.019,mist,.81,.17);
        strip(-.353,-.305,milk,.72,.17);
    }
    for(double a:{-1.,1.}){
        Stroke v;for(int i=0;i<=n;i++)v.L(point(i/double(n),a));
        Opacity glaze(.83*strength);pen(v,shadow,.188);
    }
}

// The only screen-space mask here is the mouth itself. The film covers
// the back edge of the bell, goes over the dark, empty bore, and is hidden
// by the near edge of the actual chased rim as the hands pitch down.
inline Stroke behindRim(const Trumpet& h){
    auto lip=h.section(86.,-1.78);
    Stroke limit(h.mouth(lip.c-lip.n*146.));
    for(int i=0;i<=46;i++)limit.L(h.mouth(lip.around(pi*(-.5+i/46.))));
    limit.L(h.mouth(lip.c+lip.n*146.));
    limit.L(h.mouth(lip.c+lip.n*146.+lip.t*149.));
    limit.L(h.mouth(lip.c-lip.n*146.+lip.t*149.));
    return limit;
}
struct Tail {
    P well;double u;
    struct Vein {
        double x,delay,life,radius,vx,vy,bend,phase;
        // A thin leading edge folds back and punches holes through the film.
        P section(P well,double u,double q,double k)const {
            double a=u-(impact+delay+life*q);
            double d=max(a,-.245), f=sin(pi*q);
            double y=vy*d+283.*d*d+(a-d)*(vy-138.67);
            double travel=(vx+9.8*f)*a;
            double sway=bend*f*(1.+.22*sin(7.1*q+phase));
            double lead=.134+.048*cos(phase);
            double nose=q<lead?sqrt(max(0.,1.-sq(1.-q/lead))):1.;
            double distort=.934+.113*sin(10.7*q+phase)+.051*sin(23.*q+phase)+.031*sin(33.*q+.32*phase);
            double taper=pow(1.-q,.43)*(.92+.172*sin(15.*q+phase+.89)+.27*step(.38,.12,q));
            double neck=.97+.268*sin(26.*q+phase)*step(.26,.634,q);
            double w=radius*nose*taper*distort*neck;
            P axis={.889,.488-.113*sin(6.28*q+phase)};
            return well+P{x+travel+sway,.42*x+y-.62+.19*sway}+axis*(k*w);
        }
    };
    void paintSheet(const Trumpet& h)const {
        if(u<.145||u>.844)return;
        Clip behind(behindRim(h));
        // Separate streams shed from the larger sheet. Their heads do not
        // arrive together and the rear edge separates into a comb of beads.
        constexpr Vein lanes[]={
           {-6.7,.024,.145,1.19,-75.,193.,-2.65,1.46},
           { 9.6,.021,.117,1.32,-99.,199., 2.37,3.91},
           {-5.4,.055,.193,1.81,-83.,211., 2.19,2.01},
           { 2.8,.014,.206,4.83,-94.,213., 1.49,2.27},
           {-1.2,.000,.208,5.16,-98.,203.,-1.36, .88},
           {-8.1,.074,.109, .69,-83.,204.,-1.24,4.92},
           { 5.6,.107,.148,1.26,-91.,231., 1.14,3.51},
           { .85,.138,.137,1.66,-89.,229., 2.48,1.46},
           {-1.7,.161,.096, .66,-70.,199.,-1.96,1.75},
        };
        for(const auto& b:lanes){
            if(u<impact+b.delay-.343||u>impact+b.delay+b.life+.107)continue;
            double cut=.708+.117*cos(3.11*b.phase);
            auto lane=[&](double t,double a){
                double cap=sqrt(max(0.,1.-sq(step(.851,1.,t))));
                return b.section(well,u,t*cut,a*cap);
            };
            enamel(lane,49,.927,false);
            int seed=int(b.phase*214.57);
            Dice dice(seed);
            // Rubbed silver reappears in short, broken scallops at each fold.
            for(int k=0;k<12;k++){
                double j=dice.f(.02,.74),end=min(1.,j+dice.f(.063,.233));
                double a=dice.f(-.722,.419),side=k%2?1.:-1.;
                P start=lane(j,a),middle=lane(j*.64+end*.36,a+side*.283);
                P high=lane(j*.35+end*.65,a+side*.111),tip=lane(end,a+side*.19);
                C pigment=k%5==2?shadow:(k%3?milk:mist);
                double width=dice.f(.033,.172)*b.radius;
                Opacity soft(.77);quill(start,middle,high,tip,pigment,width,.024);
            }
            for(int k=0;k<20;k++){
                double q=dice.f(.032,.943),across=dice.f(-.94,.88);
                P p=lane(q,across);
                double width=dice.f(.061,.337);
                if(k%3==0) disk(p,width,light);
                else if(b.radius>2.) {
                    double radius=dice.f(.154,.574)*(1.-.43*q);
                    ellipse(p,radius*.813,radius,mist,depth,.126,.39);
                    disk(p+P{-.36,-.59}*radius,radius*.339,milk);
                }
            }
            for(int k=1;k<=6;k++){
                double x=cut+(1.-cut)*(k-.27)/6.;
                P p=b.section(well,u,x,.21*cos(6.7*k+b.phase));
                double angle=(.77+.24*sin(2.37*k))*k;
                p+=P{.31*sin(b.phase+k),.092}*angle;
                double r=b.radius*(.089+.18*sq(sin(1.7*k+4.*b.phase)));
                pearlDrop(p,{b.vx,b.vy},r,.973,.78);
            }
            // Rounded, drooping end to each tongue. Carry a glint into it.
            P l=lane(.057,-.89),m=lane(.001,.0),r=lane(.054,.85);
            quill(l,m+P{-.43,.26},m+P{.13,.66},r,milk,.46,.074);
            for(int j=0;j<3;j++){
                double q=.043+.061*j,side=j==1?1.:-1.;
                P p=lane(q,side*(.98+.11*j));
                pearlDrop(p,{b.vx,b.vy},.143*b.radius*(1.-.23*j),.82,.36);
            }
        }
    }
};

// The plume does not come out of the bell. The large leading strand and
// the loose beads are visible above the empty brass before the collision.
inline void outriders(const Tail& film,double u){
    // Five lead drops. They cross the image boundary at slightly different
    // times, on their way to the far lip, before the broad sheet arrives.
    for(int k=0;k<5;k++){
        double launch=.141+.018*k,land=.48+.016*k,dt=u-launch;
        if(dt<0.||u>land+.019)continue;
        P start={112.-2.32*k,-204.26-.55*k};
        P end=film.well+P{-9.31+2.57*k,-4.11+.92*k};
        double a=dt/(land-launch);
        P p=mix(start,end,a)+P{0,23.*a*(a-1.)};
        P v=(end-start+P{0,23.*(2.*a-1.)})/(land-launch);
        pearlDrop(p,v,.66+.21*sin(3.4*k+.5),step(land+.014,land-.003,u),.91);
    }
    for(int k=0;k<96;k++){
        double m=k&1?1.:-1.;
        double touch=impact-.033+.347*rnd(k,153),age=u-touch;
        if(age<-.371||age>.34)continue;
        double across=5.77+22.24*sq(rnd(k,1129));
        double vx=-111.+66.*(rnd(k,4)-.5),vy=225.+61.*(rnd(k,112)-.5);
        double d=max(age,-.254);
        P p=film.well+P{m*across+vx*age,vy*d+311.*d*d+(age-d)*(vy-158.)};
        P v={vx,vy+622.*d};
        if(p.y> -98.)continue;
        double r=(.139+1.072*sq(rnd(k,71)))*step(.981,.912,u);
        double keep=across<13.?step(.013,-.008,age):1.;
        pearlDrop(p,v,r,.93*keep*step(.145,.169,u));
    }
}
// The edge pressure throws a crescent out of the cup. Its torn tongues
// rise independently, then pitch over and break into travelling droplets.
inline void rimSplash(const Call& c,double u){
    if(u<impact||u>.861)return;
    auto& horn=c.bug;
    auto aperture=horn.section(86.,-2.34);
    P rim=horn.tube(86.),across=spin(aperture.n,horn.angle);
    P centre=rim+P{.41,-1.42};
    struct Throw {double launch,time,x,vx,vy,size;};
    constexpr Throw spray[]={
        {.493,.077,-5., -138.,-99.,1.11},
        {.497,.123,-4., -119.,-134.,2.69},
        {.502,.084,-2.3, -76.,-176.,1.51},
        {.515,.115,-4.8,-153.,-71.,.839},
        {.526,.082, .3, -94.,-127.,1.08},
        {.535,.122, 4.1, 73.,-163.,2.17},
        {.557,.087, 5.6, 121.,-106.,1.55},
        {.566,.092, 7.3, 138.,-54.,.952},
        {.588,.091, 1.7, 63.,-118.,.92},
        {.617,.052,-1.1, -46.,-155.,.81},
    };
    // A folded lamella rises on the upstream side, shearing at its top.
    // Its mass stays low. Thinner and faster fingers escape over the edge.
    double mass=bell(u,.498,.595,.737);
    if(mass>.038) {
        auto fan=[&](double q,double a){
            double h=(.32+sin(pi*q)*(.83+.116*sin(19*q-1.14)+.087*cos(q*33.21)));
            P base=centre+across*((q-.5)*13.);
            return base+P{-9.45+5.21*(q-.5),-7.38-1.61*q}*(mass*h*.5*(a+1.));
        };
        auto patch=[&](double l,double r,C colour,double wet){
            Stroke p;
            for(int i=0;i<=63;i++)p.L(fan(i/63.,l));
            for(int i=63;i>=0;i--)p.L(fan(i/63.,r));
            Opacity o(wet);paint(p,colour);
        };
        patch(-1.,1.,depth,.77);patch(-.66,.71,aqua,.62);
        patch(.24,.932,mist,.67);patch(.813,.963,milk,.96);
    }
    for(const auto& j:spray){
        double dt=u-j.launch;
        if(dt<=.001||dt>j.time+.216)continue;
        double plume=step(j.time+.087,j.time-.012,dt)*step(0.,.028,dt);
        double m=max(0.,dt-j.time),end=min(dt,.121);
        P from=pose(j.launch).bug.tube(86.)+across*j.x;
        P last=pose(j.launch+j.time).bug.tube(86.)+across*j.x;
        // A parcel already in the air keeps its launch velocity, including
        // the motion of the arm. The base stays at the moving waterline.
        auto parcel=[&](double age){
            double order=sat((dt-age)/j.time);
            P root=mix(from,last,step(-.07,1.08,order));
            P v={j.vx*(.887+.141*cos(3.6*order+1.83*j.x)),
                 j.vy*(.974+.13*sin(3.*order+j.x))};
            return root+v*age+P{0,460.*age*age};
        };
        if(plume>.043&&end>m+.003){
            auto finger=[&](double q,double edge){
                double age=mix(m,end,q),order=sat((dt-age)/j.time);
                double speck=sin(6.7*order+j.x);
                double width=(.26+.46*(1.-q)+.36*sq(speck))*j.size;
                double head=sqrt(step(1.,.832,q));
                double tail=m>.001?sqrt(step(.0,.226,q)):1.;
                P normal=norm(parcel(age+.002)-parcel(age-.002)).perp();
                return parcel(age)+normal*(edge*width*head*tail*plume);
            };
            enamel(finger,21,plume,false);
        }
        // Surface tension pinches the free end into separate diamonds,
        // breaking each ribbon into a wake of increasingly fine beads.
        for(int k=0;k<8;k++){
            double id=(k+.15*rnd(k,int(j.x*100)))/8.;
            double age=dt-id*j.time;
            if(age<0.||age>.211)continue;
            double alpha=step(.21,.12,age)*step(.011+.042*id,.055+.047*id,age);
            P v={j.vx,j.vy+920.*age};
            double radius=k?.194+.478*sq(cos(k*.851+j.x)):.61;
            pearlDrop(parcel(age),v,radius*j.size*(k?.71:1.),alpha,.58);
        }
    }
    double spit=window(u,impact,.557,.713,.827);
    if(spit>.02){
        Clip clip(behindRim(horn));
        for(int k=0;k<24;k++){
            double j=rnd(k,270);
            P pos=centre+across*((j-.47)*14.85)+P{.68*sin(18*u+31.*j),2.05*cos(35*u+k)};
            disk(pos,(.28+.70*rnd(k,678))*spit,k%3?mist:milk);
        }
    }
}
inline void scatter(double u){
    if(u<impact)return;
    for(int i=0;i<137;i++){
        double born=.493+.184*sq(rnd(i,809)),dt=u-born;
        if(dt<0.||dt>.421)continue;
        int side=i%3==0?1:-1;
        double x=rnd(i,42);
        auto then=pose(born).bug;
        P start=then.tube(86.)+spin(then.section(86.).n,then.angle)*((x-.5)*14.89);
        double j=rnd(i,467);
        double vx=side*(37.+149.*j)-31.;
        double vy=-(27.+153.*rnd(i,43));
        P p=start+P{vx*dt,vy*dt+483.*dt*dt},v={vx,vy+966.*dt};
        double size=.128+1.026*sq(sq(rnd(i,413)));
        double life=step(.446,.29,dt)*step(.998,.92,u);
        if(vy*dt+483.*dt*dt>1.&&abs(p.x-start.x)<11.)continue;
        pearlDrop(p,v,size,life,.68);
    }
}

// A few big drops shear off to the left and hit the turban and cheek.
// Follow the moving face at impact. Each subsequent bead rolls on skin.
inline void sting(const Call& c,double u){
    if(u<impact)return;
    for(int k=0;k<10;k++){
        double depart=impact+.008+.032*rnd(k,44);
        double land=.602+.071*rnd(k,311);
        double r=.297+.71*sq(rnd(k,23));
        if(u<depart)continue;
        P skin=k<4?P{2.01+k*1.92,-8.9-2.7*rnd(k,36)}:P{10.39-5.*rnd(k,224),1.54+3.01*rnd(k,17)};
        if(u<land){
            auto prev=pose(land).p;
            P a=pose(depart).bug.tube(86.)+P{-2.84-rnd(k,23)*6.,-1.82};
            P b=prev.ear()+spin(skin,prev.head);
            double t=(u-depart)/(land-depart);
            P sag={0,-(5.8+16.71*rnd(k,331))};
            P p=mix(a,b,t)+sag*(t*(1-t));
            P v=(b-a+sag*(1.-2.*t))/(land-depart);
            pearlDrop(p,v,r,.91,.77);
        }else{
            double s=u-land;
            P v={.16*sin(13.*s+k)-.14,s*s*(31.+k)};
            P p=c.p.ear()+spin(skin+v,c.p.head);
            pearlDrop(p,{.17,44.*s},r*.81,step(.993,.862,u),.62);
            if(k%2&&s<.081){
                P d={-21.-26.*rnd(k,59),-57.+38.*rnd(k,601)};
                pearlDrop(p+d*s+P{0,s*s*476.},d+P{0,s*952.},r*.58,step(.081,.054,s));
            }
        }
    }
}
inline void draw(const Call& c,double u){
    if(u<.125)return;
    Tail film{pose(impact).bug.tube(86.),u};
    outriders(film,u);film.paintSheet(c.bug);
    rimSplash(c,u);scatter(u);sting(c,u);
}
} // namespace muster::overspray
