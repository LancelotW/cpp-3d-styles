#pragma once
#include "brush.hpp"
namespace giants {
// A narrow image on the front of the cornea. A ray from the opposite
// giant meets a ray from our position on the bank. Their half vector
// gives the bright point on the convex eye, in the pupil's coordinates.
// At full size only a few strokes of the distant load can be resolved.
inline void riverEye(const Pose&g,double openness,double glance){
    double exposure=step(.27,.72,openness)*step(6.,16.,screen(1.));
    if(g.calf||exposure<=.001||g.s<74.||g.s>97.)return;
    auto other=pose(g.s,-g.side);
    bool blue=other.side<0;
    double water=.021-.072*sin(.27*g.s)-.031*g.breath;
    auto at=[&](P p,double z){
        double x=g.side*(p.x-g.eye.x),y=p.y-g.eye.y;
        double r=sqrt(x*x+y*y+z*z);
        double k=1./sqrt(max(.01,2*r*(r-z)));
        P spot={2.21*k*x-.872-.429*glance,2.087*k*y+water-.101};
        return spin(spot,.094-g.headAngle);
    };
    Stroke edge;edge.A({.137,.017},{1.434,-.07},{.052,1.116},0,tau,55);
    Clip sharpEdge(edge);
    C sky=0x5e5841,reed=0x232724,ripple=0x88b0a0,night=0x151319;
    C court=blue?0x255579:0x862425,light=blue?0x60a291:0xdf9359;
    auto lineAt=[&](double t){
        double x=mix(-1.51,1.71,t),y=water+.069*x*x-.061*x;
        return spin({x,y},.094-g.headAngle);
    };
    {
        Opacity tinting(.191*exposure);
        auto skyLine=sweep(lineAt,29);
        skyLine.L({1.74,-1.68}).L({-1.534,-1.68});
        paint(skyLine,sky);
        auto dark=sweep(lineAt,29);
        dark.L({1.71,1.2}).L({-1.63,1.2});
        paint(dark,0x234344);
    }
    {
        Opacity haze(.386*exposure);
        Stroke landscape;
        for(int i=0;i<=31;i++)
            landscape.L(lineAt(i/31.)-P{.0,.014+.093*sq(rnd(43,i))});
        join(landscape,sweep(lineAt,23),true);
        paint(landscape,reed);
        for(int j=0;j<9;j++){
            double u=.09+.119*j,y=.024+.029*rnd(j,11);
            P p=lineAt(u)+P{.0,y};
            sharp(quadratic(p-P{.129,.013},p,p+P{.125,.011}),j%3?0x767456:0x947252,.024);
        }
        for(int i=0;i<27;i++){
            double u=.011+.97*rnd(i,719),h=.056+.552*sq(rnd(i,189));
            P p=lineAt(u)+P{.033*sin(4.31*g.s+.53*i),h};
            double k=.044+.121*sq(rnd(i,12));
            double bend=.009*sin(i*6.121+2.51*g.s);
            sharp(quadratic(p-P{k,.013},p-P{0.,bend},p+P{.71*k,.024}),i%3?0x427672:ripple,.011+.021*rnd(i,9089));
        }
    }
    Opacity ghost(.703*exposure);
    auto top=[&](double z,double y){return at(other.royal({0,y}),z);};
    auto low=[&](double z,double y){return at(other.world({0,y}),z);};
    // Against the warmer band of sky the royal seat is a few dark
    // scallops. The feather belongs to the red king alone.
    Stroke crestline(top(-69,78));
    crestline.L(top(-68,-28)).Q(top(-61,-71),top(-47,-40))
          .L(top(-24,-27)).Q(top(-41,-71),top(-11,-79))
          .Q(top(-27,-141),top(14,-111)).L(top(17,-81))
          .Q(top(39,-59),top(31,-21)).Q(top(63,-66),top(72,-32))
          .L(top(71,74));
    paint(crestline,night);
    if(!blue){
        P a=top(5,-109);
        sharp(quadratic(a,top(11,-182),top(63,-128)),0xb7ab7b,.04);
    }
    line(top(-56,21),top(56,21),court,.134);
    line(top(-65,8),top(64,8),0xa16c3f,.025);
    disk(top(2,-65),.043,0xd4ad6a);
    Stroke mass(low(-108,151));
    mass.Q(low(-131,16),low(-79,-4)).Q(low(0,-47),low(74,3))
        .Q(low(134,16),low(111,156)).L(low(91,263))
        .L(low(46,264)).L(low(18,178)).L(low(-39,180))
        .L(low(-54,258)).L(low(-83,265));
    paint(mass,night);
    auto nape=[&](double z,double y){return at(other.world(other.face({111,y})),z);};
    for(int s:{-1,1}){
        P a=nape(s*38,51),b=nape(s*94,34);
        Stroke lobe(a);lobe.Q(nape(s*69,-19),b).Q(nape(s*102,113),nape(s*45,115));
        paint(lobe,night);
        sharp(quadratic(at(other.mouth,s*33),at(other.world(other.face({185,123})),s*43),
                       at(other.tusk,s*57)),0xcdb782,.039);
    }
    Stroke head(nape(-63,56));
    head.Q(nape(-61,-51),nape(1,-23)).Q(nape(48,-44),nape(62,53))
        .Q(nape(53,126),nape(0,119)).Q(nape(-58,121),nape(-63,56));
    paint(head,0x21191a);
    auto brow=quadratic(nape(-53,8),nape(4,-17),nape(49,8));
    pen(brow,court,.107);
    sharp(moved(brow,P{0,.028}),0xbf9659,.027);
    disk(nape(-21,2),.023,light);
    disk(nape(42,13),.019,0xe1b776);
    auto trunk=sweep([&](double t){return at(other.trunk(t),12.-18.*t);},15,.08,1.);
    taper(trunk,0x201a19,.097,.041);
    sharp(moved(trunk,P{.041,.0}),0x574631,.012);
    sharp(quadratic(low(-66,267),low(.0,261),low(98,265)),0x607d77,.017);
}
}
