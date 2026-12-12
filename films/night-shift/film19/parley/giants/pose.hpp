#pragma once
#include "track.hpp"

namespace giants {
// Public coordinates are in centimetres, +Y down. All local frames look
// to the right. Positive angles turn the nose toward the river.
struct Pose {
    static constexpr int rings=28;
    int side=1;
    double s=0,scale=1,angle=0,driveAngle=0,headAngle=0,pitch=0;
    bool calf=false;
    P shoulder,eye,notch,crescent,mouth,poll,driver,seat,rail,tip,jet;
    P foot[4],headMove,cheek,brow,tusk,farTusk,driverPalm;
    Print gait[4];
    double phase=0,velocity=0,vigour=0,tilt=0,blink=0,ear=0,farEar=0;
    double toss=0,pull=0,call=0,breath=0,reach=0,knot=0,wet=0;
    double blow=0,sip=0,pendulum=0,clinch=0;
    std::array<P,rings+1> chain;
    P vectorToWorld(P p)const{return {side*scale*p.x,scale*p.y};}
    P world(P p)const{return shoulder+vectorToWorld(p);}
    P local(P p)const{p=(p-shoulder)/scale;return {p.x*side,p.y};}
    P royal(P p)const{return seat+vectorToWorld(spin(p,angle));}
    P neck(P p)const{return driver+vectorToWorld(spin(p,driveAngle));}
    P back(P p)const{return spin(p,pitch);}
    P face(P p)const{
        P pivot={59,27};
        if(calf){
            double round=step(105.,106.68,s);
            p=pivot+P{(p.x-pivot.x)*(1.+.023*round),(p.y-pivot.y)*(1.+.032*round)};
        }
        return pivot+headMove+spin(p-pivot,headAngle);
    }
    P earPoint(P p,bool far=false)const{
        double opening=far?farEar:ear;
        if(far){
            // The far pinna is seen end-on, briefly above the shoulder.
            // It has its own delayed flap and folds back when at rest.
            P q=p-P{83.,32.};
            q.x*=.841+.077*opening;
            q.y*=.903+.037*opening;
            return face(P{79.63,31.31-7.33*opening}+spin(q,.126+.209*opening));
        }
        P pivot(87,24);
        P q=p-pivot;
        q.x*=.954+.193*opening;
        q.y+=opening*step(16.,105.,p.y)*(4.+.087*q.x);
        // A soft return along the free lower rim, after the hinge reverses.
        double flex=step(42.,112.,p.y)*step(87.,54.,p.x);
        q.x+=flex*(.52*farEar-.617*opening+.361*pulse(4.59,.157*p.y+.71*side));
        q.y+=flex*(.82*farEar+.31*pulse(5.1,-.092*p.x+side));
        return face(pivot+spin(q,opening*.102));
    }
    double pulse(double rate,double offset)const;
    P trunk(double u)const;
    double width(double u)const;
};
inline Pose pose(double s,int side,bool calf=false);
}
#include "after.hpp"
#include "../../court/giants/burden.hpp"
#include "coil.hpp"

namespace giants {
inline double flap(double t,double q){
    return step(q-.43,q+.04,t)*step(q+1.21,q+.17,t)
         -.287*step(q+.42,q+.91,t)*step(q+1.82,q+1.,t);
}
inline double lid(double t,double at,double r=1.){
    return step(at-.105*r,at-.02*r,t)*step(at+.194*r,at+.021*r,t);
}
inline Pose pose(double s,int side,bool calf){
    Pose g;
    g.s=s;g.side=side;g.calf=calf;
    bool red=side>0;
    double scale=(red?1.:.972)*(calf?.48:1.);
    g.scale=scale;
    double b=arrest(side),delay=s-b;
    double key=red?86.2:90.;
    double voice=calf?(red?109.32:112.28):key;
    double spray=calf?(red?121.75:126.4):(red?151.25:162.50);
    double reply=calf?(red?127.03:122.29):(red?163.38:152.08);
    double drink=calf?(red?120.16:124.85):(red?146.25:156.03);
    double travel=calf&&s<142.?juvenile(s,side):bodyAdvance(s,side);
    auto station=[&](double t){return calf&&t<142.?juvenile(t,side):bodyAdvance(t,side);};
    double speed=(station(s+.04)-station(s-.04))/.08;
    double moving=step(2.,49.,abs(speed));
    if(!calf&&s>63.)moving*=.167;
    double gait=calf&&s<142.?(s-117.)/(red?.978:.956):beatCount(s,side);
    double walk=tau*gait;
    double cadence=moving*(calf?1.:.874+.126*step(83.,220.,abs(speed)));
    double idle=s*(red?1.316:1.128)+(red?.713:2.81);
    double stop=window(s,b-.614,b+.124,b+.165,b+1.629);
    double rock=delay>0?sin(delay*6.8)*exp(-1.698*delay):0.;
    double answer=window(s,voice-.18,voice+.134,voice+.767,voice+1.403);
    double joy=window(s,190.01,191.6,205.53,208.12);
    if(calf&&s<141.)joy=window(s,116.51,118.67,139.4,141.12);
    double throwHead=window(s,spray-.811,spray+.076,spray+.581,spray+1.81);
    double retreat=window(s,reply-.081,reply+.267,reply+.37,reply+1.171);
    double drinking=window(s,drink-.978,drink,drink+(calf?.45:1.91),spray-.477);
    double spurt=0.;
    for(auto& play:game)if(play.side==side){
        drinking+=.641*window(s,play.sip-.991,play.sip,play.send-1.161,play.send-.04);
        spurt+=window(s,play.send-.78,play.send+.034,play.stop,play.stop+.971);
    }
    throwHead+=.377*spurt;
    double recoil=retreat*(calf?1.2:.6);
    double surge=throwHead*(calf?1.35:1.);
    g.wet=step(reply,reply+.21,s)*step(reply+45.,reply+3.,s);
    g.toss=surge+recoil;
    g.blow=window(s,spray-.454,spray-.011,spray+(calf?.46:1.14),spray+(calf?1.19:2.48));
    g.blow+=.6*spurt;
    g.sip=drinking;g.call=answer;g.velocity=speed*scale;g.phase=walk;
    g.vigour=cadence;
    g.breath=.82*sin(idle)+.18*sin(idle*1.89-.42);
    double brake=calf?0.:stop;
    double pull=brake-.41*rock;
    // At the wet eye the camera is a few hand spans away. Keep the
    // vibration in the lip and eyelid, with little left in the skull.
    double hum=(.039*sin(29.71*(s-voice))+.011*sin(47.3*s))*answer;
    double bounce=(2.96*cos(2*walk+.32)+.79*sin(walk+.82))*cadence;
    double sway=1.83*sin(idle*.72)+1.03*g.breath;
    double dash=red?.34:-.47;
    double chest=calf?32.:mix(bed(travel*side),bed((travel-232.)*side),.16);
    double motor=calf&&s>=190.?1.:0.;
    double swish=joy*sin(2.217*s+dash)*(.6+.4*motor);
    g.pull=pull;
    g.shoulder={side*(travel*(calf?.48:1.)+scale*(1.65*sin(walk+.24)*cadence+
                7.6*pull+1.1*sway+3.87*swish)),chest+scale*(-298.+bounce+
                .826*g.breath+9.76*pull+.817*hum-3.54*surge-1.73*recoil+1.57*drinking)};
    if(calf&&s>=105&&s<117.5){
        double disp=window(s,105.84,109.7,116.67,117.5);
        g.shoulder.y+=scale*disp*(5.4*sin(1.59*s+dash)+3.3);
    }
    g.pitch=.0136*sin(walk+.24)*cadence+.0057*sin(idle+.03)+.035*pull+.003*swish;
    g.tilt=sin(walk-.42)*cadence;
    g.headAngle=.012*sin(idle*.758+.65)+cadence*(.029*sin(walk+.28)+.018*cos(2*walk-.5))
        +.149*pull-.052*rock+.011*hum-.036*answer-.205*surge-.268*recoil+.084*drinking
        +.039*swish+.009*g.breath;
    if(!calf){
        g.headAngle-=.048*window(s,78.1,84.66,88.51,92.34)*(red?1.:-.52);
        g.headAngle+=.023*window(s,93.33,94.,95.81,97.44)*(red?.46:1.);
        g.headAngle+=.04*window(s,98.53,101.04,141.81,145.63);
    }else{
        g.headAngle+=.04*window(s,96.23,101.04,109.81,116.08);
        // One dips a shoulder and one lifts the chin. Each time the first
        // leans harder the second gives a little, then presses back.
        if(s>129.41&&s<141.7){
            double nod=red?
              track(s,{{129.41,0},{130.63,.11},{131.36,-.092},{132.26,-.047},
                {133.28,.117},{133.96,.172},{134.78,-.114},{135.62,-.172},
                {136.65,.076},{137.4,.109},{138.65,-.149},{139.72,.142},{141.7,0}}):
              track(s,{{129.41,0},{130.33,-.047},{131.63,.095},{132.65,-.121},
                {133.8,-.089},{135.32,.173},{136.29,-.15},{136.88,-.076},
                {138.12,.182},{139.38,-.12},{140.37,-.041},{141.7,0}});
            g.headAngle+=nod;
            g.pitch+=.219*nod;
            g.shoulder.y+=scale*nod*38.1;
            g.clinch=max(window(s,131.67,132.93,136.77,138.39),
                         window(s,138.39,139.882,140.78,141.83));
        }
    }
    g.headMove={1.81*sin(walk-.46)*cadence+4.69*pull+1.4*g.breath+1.21*answer+.65*hum
                +4.18*surge-5.63*recoil,
                2.75*cos(2*walk-.56)*cadence+6.25*pull-2.39*rock-6.92*surge-7.67*recoil
                +3.31*drinking+1.09*sin(idle+.71)+2.3*swish};
    double rhythm=s+(red?0.:1.419);
    double awake=.15*sin(2.967*rhythm)+.048*sin(6.1*rhythm+.68);
    double fan=.786*flap(s,red?77.61:81.03)+.83*flap(s,red?89.84:86.62)+
               .44*flap(s,red?97.2:95.12)+.82*flap(s,reply+.13)+.631*flap(s,red?113.:109.29);
    if(calf)fan+=.731*flap(s,red?118.88:117.91)+.558*flap(s,red?132.47:131.88)
        +.61*flap(s,red?135.34:134.33)+.94*flap(s,red?137.53:136.76);
    g.ear=awake+.168*cadence*sin(walk-.8)+fan+.483*brake+.367*surge+.541*recoil;
    g.farEar=.118*sin(2.43*s+side)+.227*cadence*sin(walk+2.23)+.347*brake+
        .557*flap(s,(red?87.34:89.6))+.57*flap(s,reply+.46)+
        .43*flap(s,spray+.29)+.44*flap(s,red?78.4:81.48);
    if(calf)g.farEar+=.533*flap(s,voice+.29)+.512*flap(s,red?117.74:118.64)
        +.733*flap(s,red?134.96:133.11)+.524*flap(s,red?136.64:137.49);
    g.blink=max({lid(s,red?78.7:82.01,1.21),lid(s,red?87.43:88.27,1.69),
        lid(s,red?91.616:90.81,1.13),lid(s,red?99.92:100.73,1.52),
        lid(s,red?109.743:112.93,1.4),lid(s,reply+.024,1.98),lid(s,spray+.48,1.52),
        lid(s,red?146.14:144.19),lid(s,red?187.09:189.17)});
    int turn=int(floor((s+3.73*side)/7.42));
    if(s<75||s>119)g.blink=max(g.blink,lid(s,(turn+.23+.51*rnd(136,turn,side))*7.42-3.73*side));
    for(int i=0;i<4;i++){
        auto& a=g.gait[i];
        a=calf?youngStep(s,side,i,scale):footfall(s,side,i,scale);
        if(calf&&s>=142.){
            auto prev=footfall(s,side,i,scale/.48);
            a=prev;a.pad=P{.48*prev.pad.x,32.+.48*(prev.pad.y-32.)};
        }
        g.foot[i]=a.pad;
    }
    takeWeight(g);
    g.angle=g.pitch+.012*g.tilt-.012*cos(walk*2-.75)*cadence+.052*pull+.026*rock
                 -.021*surge-.019*recoil;
    g.driveAngle=.67*g.headAngle+.33*g.pitch;
    g.seat=g.world(g.back({-119.,-110.})+P{.97*g.tilt,.774*pull-.746*cadence*cos(2*walk)});
    g.driver=g.world(g.face({46.,-2.}));
    g.rail=g.royal({40.,-27.});g.driverPalm=g.world(g.face({86.5,-10.7}));
    g.eye=g.world(g.face({115.7,46.6}));
    g.cheek=g.world(g.face({107,71}));
    g.crescent=g.world(g.face({130.,67.}));
    g.notch=g.world(g.earPoint({91.,62.}));
    g.mouth=g.world(g.face({121.,99.}));
    g.poll=g.world(g.face({111.,-20.}));
    g.brow=g.world(g.face({144.,23.}));
    g.tusk=g.world(g.face(red?P{274.,65.}:P{263.,62.}));
    g.farTusk=g.world(g.face(red?P{280.,57.}:P{279.,71.}));
    g.pendulum=cadence*(.124*sin(walk-1.15)+.063*sin(2*walk-.32))+
        -.39*pull+.23*rock+.084*swish+.017*sin(idle)-.13*surge+.19*recoil;
    drawPath(g,spray,drink,reply);
    if(calf&&s>197.69&&s<216.)again(g,pose(summerTime(s),side,true));
    return g;
}
}
