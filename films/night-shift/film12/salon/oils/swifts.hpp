#pragma once
#include "paintbox.hpp"
namespace oils::swifts {
// The two little birds on the ledge do not disturb the sleeping picture.
// Their heads turn toward the noise first. The smaller one lags behind.
inline void wing(const Pen& p,double phase,double opening,bool near,double roll) {
    double co=sin(phase+(near?.18:-.26));
    double t=opening;
    double lift=(near?1.06:.86)*t*(-37.*co-4.*roll);
    double turn=(near?-1.:1.)*t*14.*roll;
    V elbow{-11+turn+5*t,-4.+lift*.62};
    V tip{-24-8*t+turn+7*t*cos(phase),1.+lift};
    V root{2.,-5.};
    V feather=tip+V(-3.,5.);
    double k=near?1.:.77;
    Path cut;cut.M(root).Q({-8.+turn*.72,-5.+lift*.68},elbow)
        .Q({elbow.x-12,elbow.y*.71+lift*.24},tip)
        .B({feather.x+11.,tip.y+4.},{-18+turn,lift*.36+8.},{-6.,1.})
        .Q({-2.,1.},root).close();
    V glow={(tip.x+root.x)*.5,(tip.y+root.y)*.5};
    p.wash(cut,elbow+V(3.,-5.),glow+V(-11.,9.),{{0,C(0x6b7569)*k},
        {.25,C(0x354347)*k},{.64,C(0x1f292f)*k},{1,C(0x514330)*k}});
    for(int i=0;i<5;i++){
        V end=tip+V(1.+2.42*i,(2.51-.75*i)*cos(phase)-.21*lift*i/5.);
        V begin=mix(elbow,V(-5.,-.1),.21+.068*i);
        p.slash({begin,mix(begin,end,.44)+V(-2.4,2.7),mix(begin,end,.76)+V(-1.2,.5),end},
            .61+.14*i,C(i%2?0x536268:0x171c20,.68)*k);
    }
    p.slash({root,elbow+V(1.7,-3.8),mix(tip,elbow,.7),tip},1.26,C(0xced0a9,.56)*k);
}
inline void bird(const Pen& p,double t,double x,double liftTime,int key){
    double u=t-liftTime;
    double duration=key==0?1.84:1.98;
    double s=sat(u/duration),kick=step(0,.21,u);
    double launch=step(-.06,.1,u);
    double high=step(.0,1.,s);
    double angle=key?-.43:-.51;
    double wingBeat=(5.61+.57*key)*tau*u+1.18;
    double bank=.46*sin(8.6*s+.72*key)+.47*step(.17,.51,s);
    double flight=s*.84+.16*high;
    double scale=(key?.85:1.04)*(1.-.47*step(.43,1.,s));
    // A steep bank under the spring of the next arch takes both of
    // them past the top edge of the lens.
    double y0=843.-scale*10.8;
    V perch{x,y0};
    Arc course{perch,{x+137.,671.+53*key},{x+281.+82*key,509.+20*key},
        {2698.+128*key,69.}};
    V at=course.at(flight)+V(0,2.81*pulse(u,-.068,.060)-kick*(13.1+3.91*sin(wingBeat-.38)));
    if(1.-kick>.01)p.glow({x-2.,844.1},28,4.7,C(0x372414,.67*(1.-kick)));
    p.push();p.move(at);p.scale(scale,scale);
    p.turn(angle*kick+.1*bank+.071*launch*cos(wingBeat)-.041*pulse(u,-.24,.071));
    if(launch<.99){
        for(double offset:{-6.,1.}){
            p.line({offset,1.},{offset+2.,10.7-5.*launch},C(0x623b1b),1.52);
            p.line({offset-2.,10.7-5*launch},{offset+6.,10.7-5*launch},C(0x613d20),1.21);
        }
    }
    if(launch>.06)wing(p,wingBeat,launch,false,bank);
    // A forked blue tail, and a pale rear catching the window.
    for(double a:{-.71,.92}){
        V tip{-39.-6.*launch,7.-6*launch+a*(3.1+6*launch)};
        p.lick({{-7,1},{-18,-1.2},{-28,tip.y*.61},tip},3.42,4.61,1.18,.16,0x20292b);
        p.dash({-16.,1.86},tip,.81,C(0xb5bc9a,.58));
    }
    p.glaze(oval({-1,.31},15.,8.8,-.09),{-4.,-6.},17.,16.,{{0,0x77857c},{.41,0x303d40},{1,0x211d1c}});
    p.fill(Path("M -12 -1 Q -7 5 5 2 Q 10 1 13 -3 C 14 5 -1 12 -12 2 Z"),C(0xdac99a));
    p.slash({{-11,1},{-6,4},{2,5},{9,1}},2.8,0xf5e4b7);
    p.dab({8.5,-4.},7.7,7.7,-.045,0x2b3032);
    p.dab({11.,-.63},4.5,2.6,-.43,0x92401a);
    p.fill(Path{{13.7,-5.8},{23.6,-4.8},{14.4,-2.74}},0x251f17);
    p.dash({14,-6.},{23.,-4.8},.94,0xd29f55);
    p.slash({{4.,-8.},{5.,-12.},{10.,-12.},{13.,-9.}},2.1,0x818e87);
    p.dot({11.62,-6.81},1.67,0x110f0e);
    p.dot({11.69,-7.35},.66,0xffde9e);
    wing(p,wingBeat,launch,true,bank);p.pop();
}
inline void departing(CGContextRef cg,double t,double offset) {
    if(t<12.51||t>15.21)return;
    CGRect clip=CGContextGetClipBoundingBox(cg);
    if(CGRectGetMaxX(clip)<2210.+offset||CGRectGetMinX(clip)>2910.+offset)return;
    Pen p(cg,{clip.origin.x,clip.origin.y,clip.size.width,clip.size.height});
    p.push();p.move({offset,0});
    bird(p,t,2325.,13.169,0);
    bird(p,t,2437.,13.31,1);
    p.pop();
}
} // namespace oils::swifts
