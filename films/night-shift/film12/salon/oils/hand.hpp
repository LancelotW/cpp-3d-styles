#pragma once
#include "ribbon.hpp"
namespace oils {
inline double progress(double open){return std::pow(sat(open),2.4);}
inline CGPoint ball(double open){double u=progress(open);return {930+60*u,847+14*u};}
struct Hand {
    double open,t,spring,weight,offer,guard;
    V centre;
    Hand(double o,double time):open(sat(o)),t(time){
        auto c=ball(open);centre={c.x,c.y};
        // The last joint dips a little beyond the end of the roll. The
        // return reverses the handoff, then settles under the weight.
        spring=step(11.497,11.678,t)*step(12.34,11.85,t);
        spring+=.28*step(93.62,94.08,t)*step(94.46,94.12,t);
        spring-=.062*step(94.23,94.48,t)*step(94.62,94.49,t);
        spring+=.158*step(94.50,94.61,t)*step(94.79,94.62,t);
        spring*=step(.69,1.,open);
        // As he turns to run, her four bare fingers draw back just
        // ahead of the wag. The empty palm waits there for his return.
        guard=step(12.768,13.518,t)*step(92.912,91.785,t);
        offer=step(91.91,93.063,t)*step(94.51,93.30,t);
        weight=step(11.724,11.47,t)+step(93.79,94.462,t);
    }
    // The forearm turns inside the full lace sleeve. Moving the whole
    // chain lets the ball fall past the pads without a last upward flick.
    static constexpr V pivot{744,817};
    double reach()const{return 1.-.086*spring-.065*offer-.080*guard;}
    double angle()const{return .044*spring+.219*offer-.079*guard;}
    void turn(const Pen& p)const{
        p.move(pivot);p.turn(angle());p.scale(reach(),1.);p.move(-pivot);
    }
    struct Finger{V a,b,c,d,e;double r,light,show;};
    Finger digit(int n)const{
        // From the master joint through two knuckles to the pad. The
        // four fingers leave the ball in succession, smallest first.
        static constexpr V shut[4][5]={
           {{897,861},{929,878},{955,865},{968,841},{965,832}},
           {{891,871},{923,887},{952,879},{964,863},{964,851}},
           {{877,875},{910,894},{936,891},{952,880},{956,871}},
           {{862,878},{892,895},{912,901},{929,897},{937,891}}
        };
        static constexpr V laid[4][5]={
           {{908,876},{949,894},{975,906},{995,915},{1006,918}},
           {{901,886},{939,904},{968,917},{985,924},{995,925}},
           {{887,891},{923,912},{947,925},{963,937},{973,938}},
           {{869,888},{900,915},{919,929},{932,935},{941,934}}
        };
        static constexpr double start[]={.184,.102,.036,.004},end[]={1.,.943,.791,.61};
        static constexpr double radii[]={10.84,11.30,10.31,8.36},lights[]={.89,1.01,.955,.895},nail[]={.27,.54,.63,.78};
        V p[5];
        double u=step(start[n],end[n],open);
        if(n==3)u=sat(u+.165*step(.002,.081,open)*step(.24,.089,open));
        for(int i=0;i<5;i++){
            double k=i*.25;
            p[i]=mix(shut[n][i],laid[n][i],u);
            p[i]+=V(27.-4.5*n,7.3+4.1*n)*(sin(pi*u)*k*k);
            p[i]+=V(-20.+2.4*n,11.-n)*(spring*k*(.53+.47*k));
            p[i]+=V(-1.7,.8)*(spring*(1-k));
            p[i]+=V(-5.-.36*n,1.-1.87*n)*(guard*k*k);
        }
        // The far finger is the small shelf on which the ball rolls.
        // Its pad follows the actual circumference until the hand opens.
        if(!n){
            double theta=lerp(1.79,.22,u);
            V contact=centre+V(sin(theta),cos(theta))*lerp(44.,53.,u);
            p[3]=mix(p[3],contact,.64);
            p[3]+=V(-12,8.4)*spring;
            double cushion=step(.65,1.,u);
            p[1].y+=1.8*cushion;p[2].y+=4.8*cushion;p[3].y+=4.2*cushion;
            V tangent=rotate(unit(p[3]-p[2]),lerp(-.453,-.102,u)+.102*spring);
            p[4]=p[3]+tangent*(10.34+.59*u);
        }
        return {p[0],p[1],p[2],p[3],p[4],radii[n],lights[n],nail[n]};
    }
    // The film and the contact audit sample this same cross-section.
    static Rib form(Finger a){
        V last=unit(a.e-a.d);
        double r=a.r;
        V s=unit(a.b-a.a);
        V d0=a.a-s*r*1.46,d1=mix(a.a,a.b,.72),d2=mix(a.b,a.c,.47);
        return Rib{{d0,r*.09},{a.a-s*r*.77,r*.95},{a.a,r*1.23},
                 {mix(a.a,a.b,.35),r*1.06},{d1,r*.954},{a.b,r*1.013},{d2,r*.944},
                 {a.c,r*.918},{mix(a.c,a.d,.47),r*.817},{a.d,r*.829},
                 {mix(a.d,a.e,.67),r*.689},{a.e,r*.31},{a.e+last*(.08*r),.07}};
    }
    void finger(const Pen& p,Finger a,int id)const {
        Rib tool=form(a);
        double r=a.r,hue=a.light;
        V normal=perp(unit(a.e-a.d));
        auto outline=tool.band(-1,1);
        p.push();p.move({.35,1.55});
        p.fill(outline,C(0x4c1b0d,.21));p.pop();
        auto col=[&](int hex){return C(hex)*hue;};
        tool.model(p,{{0,col(0xb46c43)},{.09,col(0xe3a372)},{.17,col(0xefae81)},{.29,col(0xf5c295)},
                  {.42,col(0xe9ab81)},{.58,col(0xdf946c)},{.76,col(0xc87351)},{.91,col(0x9e4631)},{1,col(0x773926)}},.93,24);
        p.push();p.cut(outline);
        p.glow(a.a,r*2.6,r*1.54,C(0xae5737,.46));
        p.glow(a.b,r*1.29,r*1.2,C(0xa43323,.24));
        p.glow(a.b+V(-1,-3),r*.832,r*.63,C(0xffddbd,.31),.14);
        p.glow(a.c,r,r*.89,C(0xb1412a,.23));
        p.glow(a.c+V(-2,-4),r*.67,r*.49,C(0xffdbb3,.27));
        p.glow(a.d,r*1.07,r*.79,C(0xc26045,.29));
        if(weight>0){
            // Warm vermilion reflected off the sphere into the concave
            // surfaces of the hand ends exactly at the skin contour.
            if(id==0){
                p.glow(centre+V(-5,32),53,28,C(0x701e0c,.49*weight),-.14);
                p.glow(centre+V(-15,38),42,13,C(0xc73b1c,.38*weight),.14);
            }else if(id==5){
                p.glow(centre+V(-19,-23),39,26,C(0xac401e,.51*weight),.29);
            }else{
                p.glow(centre+V(-2,19),54,24,C(0xa6311e,.28*weight),-.17);
                p.glow(centre+V(-12,30),54,12,C(0xfe7c4c,.19*weight),.21);
                p.glow(centre+V(29,18),21,29,C(0xbf422a,.24*weight),.03);
            }
        }
        for(double knot:{.423,.592}){
            V w=tool.at(knot,.32),z=tool.dir(knot),n=perp(z);
            p.slash({w-n*r*.59,w+z*r*.013,w-z*r*.14+n*r*.22,w+n*r*.65},1.40,C(0x8c4836,.45));
            p.slash({w+z*2-n*r*.12,w+z*2+n*r*.032,w+z*1.28+n*r*.35,w+z*2.76+n*r*.57},.97,C(0xf1b083,.55));
        }
        Rand dry(3926+id);
        for(int i=0;i<19;i++){
            double x=dry(.10,.83),y=dry(-.84,.60);
            V z=tool.at(x,y),end=tool.at(x+dry(.047,.14),y+dry(-.076,.059));
            p.dash(z,end,dry(.34,1.),i%3?C(0xffd2a2,dry(.06,.22)):C(0x7e391e,dry(.047,.18)));
        }
        // A small soft crescent and a trace of pink at the cuticle.
        if(a.show>.14){
            V nail=mix(a.c,a.e,.661)+normal*(.18*r);
            V dir=unit(a.e-a.c);
            p.push();p.move(nail);p.turn(atan2(dir.y,dir.x));
            p.scale(r*.110,r*.104*a.show);
            Path plate("M -7 -2 C -6 -5 3 -5 6 -3 Q 8 -1 6 3 C 2 5 -6 4 -7 2 Z");
            p.stroke(plate,C(0x763727,.32),.60);
            p.wash(plate,{-2,-5},{1,5},{{0,C(0xffcca7,.63)},{.30,C(0xe8a28a,.84)},{.76,C(0xd88472,.76)},{1,C(0xc47264,.77)}});
            p.slash({{4,-3},{6,-2},{6,1},{4,3}},1.5,C(0xffdeb3,.45));
            p.dash({-3,-2.2},{3,-2.0},.76,C(0xffebcd,.64));
            p.pop();
        }
        p.pop();
    }
    void palm(const Pen& p)const{
        double v=step(0,1,open);
        // The forearm narrows a little on each side of a blue wrist vein.
        Path flesh;
        flesh.M({618,731}).B({662,705},{695,755},{732,780})
             .B({770,801},{808,821},{836,824+3.16*v})
             .B({848,826+2.4*v},{858,823-3.8*v},{867+5*v,821-7*v})
             .B({874+4*v,820-4*v},{882,825+6*v},{888,834+10*v})
             .B({894,841+11*v},{898,842+16*v},{902,844+18*v})
             .B({911,854+12*v},{930,862+13*v},{933+5*v,878+13*v})
             .B({934+5*v,891+14*v},{910,902+19*v},{891,900+13*v})
             .B({867,896+9*v},{853,874+4*v},{831,870+4*v})
             .B({795,863},{773,854},{741,845})
             .B({708,835},{667,823},{644,801})
             .B({625,782},{612,753},{618,731}).close();
        p.push();p.move({1,2.4});p.fill(flesh,C(0x4c1e0a,.23));p.pop();
        p.wash(flesh,{792,811},{762,862},{{0,0xc47a51},{.088,0xf6ba86},{.205,0xf9d3a4},{.39,0xebbb90},
              {.58,0xe7aa80},{.72,0xc28262},{.87,0x965140},{1,0x5e261a}});
        p.push();p.cut(flesh);
        p.glow({808,839},83,25,C(0xffdfba,.71),.34);
        p.glow({824,856},67,18,C(0x8a5b50,.44),.31);
        p.glow({729,810},82,38,C(0xffcc93,.66),.52);
        p.glow({693,792},70,68,C(0x803119,.73));
        p.glow({787,818},66,14,C(0xffe9b1,.61),.44);
        p.glow({875,855+7*v},65,56,C(0xdd9665,.95));
        p.glow({880,840+10*v},31,22,C(0xfdcb96,.78),-.21);
        p.glow({884,871+9*v},43,18,C(0xc36c53,.84),.55);
        p.glow({911,879+13*v},37,20,C(0xf1bb8d,.7),-.04);
        p.glow({872,855+3*v},46,32,C(0xd46c49,.32),.29);
        p.glow({857,859+2*v},21,23,C(0xfee6b9,.56),-.43);
        p.glow({874,875+6*v},33,18,C(0xf1af7c,.48),.56);
        p.glow({882,895+10*v},28,9,C(0x9d432a,.33),.32);
        p.slash({{841,835},{838,843},{829,859},{832,871}},1.76,C(0x864530,.24));
        p.slash({{845,843},{839,851},{835,862},{836,868}},1.92,C(0xffdda4,.33));
        p.slash({{746,826},{773,826},{810,853},{839,848}},3.9,C(0x696858,.186));
        p.slash({{731,788},{760,810},{797,815},{821,829}},4.1,C(0xffdd9c,.72));
        p.slash({{734,808},{770,824},{809,839},{819,840}},4.5,C(0xf5d1a2,.49));
        p.slash({{771,843},{791,848},{805,856},{821,858}},2.3,C(0xb25835,.52));
        Arc arc{{840,848+6*v},{859,848+10*v},{880,858+9*v},{897,874+13*v}};
        p.slash(arc,2.24,C(0x994732,.23));p.slash(arc+V(-2,.5),3.07,C(0xfed9a2,.46));
        p.slash({{851,862+4*v},{870,867+8*v},{877,877+9*v},{896,885+11*v}},1.78,C(0xaa5f42,.33));
        p.load({{840,863+2*v},{858,869+4*v},{873,875+7*v},{882,887+12*v}},2.3,C(0xffdfad,.36),11,721);
        p.glow({852,835+2*v},29,16,C(0xe6a377,.54),-.35);
        p.glow({876,848+9*v},21,12,C(0xad5739,.37),.25);
        p.glow({868,860+7*v},31,9,C(0xffc692,.53),.52);
        Rand tuft(7618);
        for(int i=0;i<44;i++){
            V a=V(742,799)+tuft.scatter(40,19);
            a+=V(1,.391)*tuft(0,70);
            p.dash(a,a+V(1,.41)*tuft(6,36),tuft(.31,1.8),i%5?C(0xffe1be,tuft(.03,.23)):C(0x933d25,tuft(.06,.21)));
        }
        p.glow(centre+V(-14,18),62,47,C(0x6f1c12,.58*weight*(1-.41*v)));
        p.glow(centre+V(-6,31),56,24,C(0xda3b1f,.31*weight*(1-.51*v)));
        p.pop();
        finger(p,digit(0),0);
        V base=digit(0).a;
        p.push();p.cut(flesh);
        p.glow(base+V(-9,-2),20,17,C(0xd79467,.30),.61);
        p.slash({base+V(-21,-9),base+V(-10,-6),base+V(-5,-7),base+V(4,-2)},2.6,C(0xf6b17b,.34));
        p.pop();
    }
    Finger thumb()const {
        double u=step(.064,.973,open);
        Finger a{{843,845},{862,834},{882,825},{898,827},{908,834},13.48,.98,.92};
        a.b+=V(7,-5.4)*u;a.c+=V(11,-11.4)*u;
        a.d+=V(13,-21.7)*u;a.e+=V(22,-31.8)*u;
        a.d+=V(-.5,2.1)*guard;a.e+=V(-2.4,3.8)*guard;
        a.d+=V(1.8,-3.6)*sin(pi*u);a.e+=V(2.6,-6.3)*sin(pi*u);
        return a;
    }
    void nearThumb(const Pen& p)const {
        Finger a=thumb();
        double u=step(0,1,open);
        double touch=step(.74,.37,open);
        if(touch>.0){
            p.push();p.cut(oval(centre,43.17,43.17));
            p.glow(a.e+V(-3.,6.2),26,14,C(0x620c08,.61*touch),.29);
            p.glow(a.e+V(-4.,3.1),16,8,C(0x490b09,.37*touch),.17);
            p.pop();
        }
        p.push();CGContextBeginTransparencyLayer(p.c,nullptr);
        finger(p,a,5);
        p.push();CGContextSetBlendMode(p.c,kCGBlendModeSourceAtop);
        p.glow(a.a+V(9.,-.5),25,12,C(0xf5b980,.62),-.35);
        p.load({a.a,a.b-V(2.,3.),a.c-V(1.,8.),a.d-V(0.,4.)},3.67,C(0xffdaad,.42),11,663);
        p.glow(a.e+V(-12.,2.),12,6,C(0xf7775b,.32),-.16);
        p.pop();
        CGContextSetBlendMode(p.c,kCGBlendModeDestinationIn);
        p.sweep({832,851},{860.+u,839.-11*u},{{0,C(0xffffff,0)},
            {.22,C(0xffffff,.04)},{.54,C(0xffffff,.57)},{.92,C(0xffffff,1.)},{1,C(0xffffff,1.)}});
        CGContextEndTransparencyLayer(p.c);p.pop();
    }
    void front(const Pen& p)const {
        // The index belongs to the far side of the ball. These other
        // three fingers roll across the near side, one joint at a time.
        for(int i:{1,2,3})finger(p,digit(i),i);
        p.push();CGContextSetBlendMode(p.c,kCGBlendModeDestinationIn);
        p.sweep({858.+7*open,862.+12*open},{887.+11*open,868.+20*open},{{0,C(0xffffff,0)},
               {.29,C(0xffffff,.17)},{.68,C(0xffffff,.73)},{1,C(0xffffff,1)}});
        p.pop();
        nearThumb(p);
    }
};
} // namespace oils
