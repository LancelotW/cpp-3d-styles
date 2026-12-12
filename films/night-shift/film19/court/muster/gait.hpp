#pragma once
#include "figures.hpp"
namespace muster {
using namespace ford;
struct Mount {
    int id,side;
    C hide,mid,flash,ink,mane,stocking,muzzle,cloth,thong,stones;
    bool drum=false,leader=false;
};
inline Mount horsecoat(int id,int side,bool lead=false){
    Dice d(id);
    constexpr C stock[]={0x8c4428,0xb46742,0x733a26,0x60302a,0xa84c27,0xb49466,0xc39a66,
        0xeaddb7,0xe5d9c2,0x938076,0x373034,0x392a27,0x8d492f,0x835231,0xb76843,0x552e29};
    C c=stock[d.pick(16)];
    bool drum=id==32; if(id==31)c=0x854126;if(drum)c=0xe4dfc8;
    bool light=green(c)>143;
    C shadow=shade(c,light?.73:.67),shine=shade(c,light?1.41:1.27);
    C dark=light?0x573d32:0x321d1f;
    C mane=light?(d.p(.5)?0xa39a86:0x55494b):0x231b20;
    if(drum)mane=0x676471;
    C sock=light?0xe7dbc1:(d.p(.54)||id==31?0xf2e4bc:shade(c,.51));
    C mu=light?0x93827c:0x462824;
    C caparison=side==RED?(d.p(.6)?madder:0xbc4323):(d.p(.59)?lapisblue:sapphire);
    C strap=side==RED?0xc63b20:0x1a5069, stone=side==RED?0x176b5e:0x6cc3b5;
    return {id,side,c,shadow,shine,dark,mane,sock,mu,caparison,strap,stone,drum,lead};
}
struct Hoof {
    P root,joint,knee,ankle,sole,ground;
    double tilt=0,step=0,reach=0,air=0;
    bool planted=true;
};
struct Canter {
    P offset,poll,seat;
    double phase=0,body=0,yaw=0,nod=0,ear=0,blink=1,flank=0,
          stride=0,speed=0,wind=0,snort=0,alarm=0,respite=0,paw=0;
    Hoof hoof[4];
    P barrel(P p)const{return offset+spin(p,body);}
    P head(P p)const{return poll+spin(p,nod);}
    P eye()const{return head({16.83,14.38});}
    P lip()const{return head({34.78,46.69});}
    P bit()const{return head({27.9,43.2});}
};
struct Address {
    double x=0,h=0,roll=0,swing=0;
    bool contact=false;
};
// The last two cycles share the distance that used to take a single
// stride. Time continues to run around the four feet at walking tempo
// while each successive footprint lies closer to its predecessor.
inline double countBack(double cm,double stride){
    double r=max(0.,cm/stride);
    return r>=1.?r+1.:2.*sqrt(r);
}
inline double covered(double cycle){return cycle>=2.?cycle-1.:.25*cycle*cycle;}
inline Address placement(double remaining,double stride,double endPhase,double finalX,bool fore,double fire){
    constexpr double support=.607;
    Address a;
    double left=countBack(remaining,stride);
    if(left<=endPhase) {
        a.x=remaining+finalX;
        a.contact=true;
        return a;
    }
    // The footprint itself is a constant world position throughout a
    // stance. Expressing both ends of the swing in the same ground chart
    // also gives zero horizontal speed exactly as it lifts and lands.
    double k=ceil(left-endPhase),last=endPhase+k;
    double p=last-left;
    auto mark=[&](double m){return -.5*stride*(covered(m)+covered(m-support));};
    double here=mark(last);
    if(p<=support){
        a.contact=true;a.x=remaining+here;
        a.roll=-.184*step(.082,0.,p)+.407*step(.521,support,p);
    }else {
        double u=a.swing=sat((p-support)/(1.-support));
        double next=k<=1.?finalX:mark(last-1.);
        double reach=sat((next-here)/stride);
        a.x=remaining+mix(here,next,u*u*(3.-2.*u));
        double lift=fore?15.7+18.21*fire:12.79+9.84*fire;
        a.h=sin(pi*u)*lift*(1.21-.39*u)*(.18+.82*sqrt(reach));
        a.roll=.407+(.59+.31*fire)*bell(u,0.,.29,.66)-.591*step(.34,.8,u)
                 -.119*bell(u,.71,.86,1.);
        if(k<=1.)a.roll*=step(1.,.81,u);
    }
    return a;
}
inline Canter gallop(const Mount& a,double t,double remaining,double speed,double slope=.041,double start=0.,P drift={}) {
    Canter c{};
    const int id=a.id;
    double d=rnd(id,11),alert=a.side==RED?42.21:44.04;
    double width=c.stride=(id==31?160.79:(a.drum?164.3:151.+19.*d));
    const double phaseAtEnd=id==31?.082:fract(start+.076+.85*rnd(id,23));
    double cycles=countBack(remaining,width);
    c.phase=fract(phaseAtEnd-cycles);
    c.speed=speed;
    double beat=tau*c.phase;
    double breath=.63*sin(t*2.21+id*.423)+.37*cos(t*3.17+id*1.44);
    double easy=step(175.71+1.6*d,178.53+1.9*d,t);
    double toss=bell(t,alert-.2+d,alert+.21+d,alert+1.44+d)+
                .45*bell(t,58.93+d,59.56+d,60.64+d);
    if(id==31)toss+=.45*bell(t,8.5,8.96,9.63);
    double wet=a.side==RED?164.03:152.95;
    c.alarm=toss+.77*bell(t,wet+d,wet+.34+d,wet+1.17+d);
    c.respite=easy;
    c.flank=breath;
    c.offset={.63*breath+.57*speed*sin(beat),speed*(1.81*cos(beat*2-.74)+.45*sin(beat))-.54*breath-.81*toss};
    c.body=.014*speed*sin(beat*2+.44)+.005*breath-.0061*toss;
    c.nod=.042*speed*sin(2*beat-.12)+.014*breath-.12*c.alarm+.128*easy;
    c.wind=.54*speed*sin(beat+.33)+.39*cos(t*2.26+.61*id)+.13*sin(t*4.41-.88*id);
    c.snort=.21+.27*breath+.55*c.alarm+.28*speed*sin(beat);
    c.poll=c.barrel({98.41+3.81*speed*sin(2.*beat+.74)+7.4*easy-4.2*c.alarm,
                    -199.73+4.03*speed*cos(2.*beat-.31)+1.4*breath+29.9*easy-7.46*c.alarm});
    c.seat=c.barrel({-2.74,-156.11+.39*breath});
    c.ear=.13*breath-.48*bell(fract((t+id*.175)/4.93),.21,.24,.33)+.37*toss;
    if(id==31)c.ear+=.42*bell(t,8.23,8.41,8.87)-.33*bell(t,9.,9.11,9.43);
    c.blink=id==31&&t<10?1.-.93*bell(t,8.714,8.81,8.954):blinker(t*.78,id+241);
    // Released tension reaches the bit. A handful of horses test the
    // dust with a forefoot, each at a different instant. The titled bay
    // is the last near witness of the failure of the horn.
    double reach=0;
    int spare=0;
    if(t>176.&&remaining<.0001&&speed<.005&&(id==31||rnd(id,901)<.239)){
        spare=id==31?0:int(rnd(id,642)>.51);
        double begin=id==31?178.446:176.83+4.26*rnd(id,379)+.84*(a.side==BLUE);
        double u=(t-begin)/(.84+.21*rnd(id,785));
        c.paw=bell(u,0.,.427,.97);
        reach=bell(u,.29,.688,.961);
        c.poll+=P{2.76*reach-2.34*c.paw,3.52*c.paw-2.64*reach};
        c.ear+=.29*reach-.184*c.paw;
        c.nod+=.061*c.paw-.039*reach;
        c.seat+=P{-.76*c.paw,.23*reach};
    }
    // Near fore, off fore, near hind and off hind. The hips turn opposite
    // the shoulders, with a fourth of a stride between successive landings.
    for(int i=0;i<4;i++){
        bool fore=i<2,near=!(i%2);
        double end=fract(phaseAtEnd+.5*(i%2)+(fore?0.:.253));
        const double place=fore?57.8:-64.36;
        Address f=placement(remaining,width,end,(near?-8.:9.)*(fore?1.:-1.),fore,
                            a.leader?.96:.36+.39*d);
        if(i==spare&&c.paw>0.){
            f.contact=false;
            f.h=(12.46+5.71*d)*c.paw;
            f.x+=(-9.81*c.paw+19.24*reach)*(spare?.704:1.);
            f.roll+=.529*c.paw-.172*reach;
        }
        Hoof& j=c.hoof[i];
        j.reach=f.x;j.planted=f.contact;j.air=f.h;j.step=cycles<=end?min(.607,end-cycles):fract(end-cycles);
        double k=f.roll,pivot=k>0?9.41:-6.13;
        double x=place+f.x;
        j.ground=P{x,x*slope}+drift*f.x;
        j.sole=j.ground+P{pivot,-f.h}-spin({pivot,0},k);
        j.tilt=atan(slope)+k;
        j.ankle=j.sole+spin({-3.83,-15.34},j.tilt*.64);
        double fold=f.h/(fore?36.:24.);
        if(fore){
            j.root=c.barrel({65.57+.21*f.x,-117.86+.086*f.x-1.81*fold});
            const double low=mix(80.31,59.94,fold);
            j.joint=limbJoint(j.root,j.ankle,35.81,low,1.);
            j.knee=limbJoint(j.joint,j.ankle,42.56,38.39,-1.);
        }else{
            j.root=c.barrel({-64.1+.093*f.x,-132.41-.071*f.x+1.94*fold});
            j.joint=limbJoint(j.root,j.ankle,47.37,mix(85.3,68.34,fold),-1.);
            j.knee=limbJoint(j.joint,j.ankle,49.12,41.41,1.);
        }
    }
    return c;
}
} // namespace muster
