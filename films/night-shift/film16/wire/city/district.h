#pragma once
#include "capital.h"
namespace wire::town {
inline void glance(Brush&,P,P,U,int,double,double);
inline void tank(Brush&,const Rect&,const Rect&,double,U,double);

namespace lofts {
inline bool neighbourhood(P c){
    return c.x>-118.&&c.x<312.&&c.y>-686.&&c.y<517.;
}
inline int kind(const Mass& m){
    if(m.family||!neighbourhood(m.lot.p)||min(m.lot.w,m.lot.h)<12.)return 0;
    if(m.type!=Type::Brick&&m.type!=Type::Stone&&m.type!=Type::Flats)return 0;
    if(m.key==468285556U||m.key==633515734U)return 4;
    if(m.key==1750908371U||m.key==3585244993U)return 3;
    if(m.key==1311941651U||m.key==1027449327U||m.key==1553432315U)return 2;
    if(m.key==2199826494U||m.key==1189995606U||m.key==1303263810U)return 1;
    return int(hash(m.key,86)%9+1);
}
inline void fireEscape(Brush& s,const Mass& m,int mask){
    if(mask==0||m.high<11.)return;
    Rect r=m.lot;
    P c=r.p;
    // A single iron flight belongs to the whole house, not each bay.
    // The map reserves a clear run outside the wall before it is used.
    Dice d(m.key,265);
    bool right=d.chance(.57);
    int faceMask[]={2,1,3,0};
    if(c.y>0.)std::swap(faceMask[0],faceMask[3]);
    if(c.x>15.)std::swap(faceMask[1],faceMask[2]);
    if(right)std::swap(faceMask[0],faceMask[1]);
    int face=-1;
    for(int j:faceMask)if(mask&(1<<j)){face=j;break;}
    if(face<0)return;
    P p[]={r.l(),r.d(),r.q(),r.j()};
    P a=p[face],b=p[(face+1)&3];
    P u=unit(b-a),out=-u.turn();
    P q=(a+b)*.5;
    double width=min(5.63,.502*size(b-a));
    if(width<3.11)return;
    Patch w{q,u,out,0};
    int floors=max(2,int(std::round(m.high/3.48)));
    double gap=m.high/floors;
    auto& g=s.p;
    C steel=s.wash(d.chance(.3)?C(0x7d3932):C(0x382c37),q,m.high*.43,.57);
    C rust=s.wash(0xbf805b,q,m.high*.67,.51);
    double e=width*.5;
    auto v=[&](double x,double y,double z){return w.a(x,y,z);};
    for(int j=1;j<floors;j++){
        double z=j*gap+.113;
        auto l=v(-e,.037,z),r=v(e,.037,z),a=v(e,1.325,z),b=v(-e,1.325,z);
        g.quad(l,r,a,b,C(0x544445,.836));
        g.line(a,b,.211,steel);g.line(l,b,.112,ink);g.line(r,a,.149,ink);
        g.pen(a+Y,b+Y,.622,rust,.397);g.line(a+Y*.477,b+Y*.477,.071,steel);
        for(int i=-4;i<=4;i++){
            V o=v(e*i/4.,1.342,z);
            g.line(o,o+Y,.081,ink);
            g.line(v(e*i/4.,.01,z+.028),o,.069,steel);
        }
        for(int side:{-1,1}){
            g.line(v(e*side,1.238,z),v(e*side,.02,z-1.032),.123,steel);
            g.line(v(side*e,1.318,z+.99),v(side*e,.021,z+.99),.087,rust);
        }
        if(j>1){
            double start=(j%2?1.:-1.)*(e-.648);
            auto bottom=v(start,.397,z-gap),top=v(-start,.397,z);
            g.line(bottom,top,.693,steel);
            g.pen(bottom+Y*.893,top+Y*.893,.647,steel);
            g.pen(bottom+axis(out)*.39,top+axis(out)*.39,.514,rust);
        }else{
            auto c=v(.66*e,1.17,z);
            g.line(c,c-Y*1.73,.121,steel);
            g.line(c-axis(u)*.623,c-axis(u)*.623-Y*1.73,.119,steel);
        }
    }
    for(int j=0;j<3;j++){
        double v0=j*1.13-e;
        auto c=v(v0,.0,0.);
        g.line(c+Y*(m.high-.61),c+Y*(m.high+.644),.117,steel);
        g.line(c+Y*(m.high+.64),c-axis(out)*.861+Y*(m.high+.64),.094,steel);
    }
}

struct Terrace {
    Brush& s;
    const Mass& m;
    const Rect& r;
    Patch pad;
    C wall,rail,roof;
    double x,y,h,k;
    Terrace(Brush& s,const Mass& m,double k):s(s),m(m),r(m.lot),pad{r.p,r.u,r.v(),m.high},x(r.w*.5),y(r.h*.5),h(m.high),k(k){
        wall=s.wash(m.colour,r.p,h+1.);
        rail=s.wash(0x463640,r.p,h+1.,.53);
        roof=s.wash(0x8c776a,r.p,h+1.);
    }
    void parapets(){
        auto& p=s.p;
        for(int side:{-1,1}){
            for(int j:{0,1}){
                P u=j?pad.v:pad.u,n=j?pad.u:pad.v;
                P origin=pad.p+n*(side*((j?x:y)-.107));
                double half=j?y:x;
                Rect beam{origin,2.*half,.37,u};
                C sill=s.wash(0xc9976e,origin,h+.51,.74);
                s.solid(beam,h-.137,h+.733,sill,wall,mix(wall,rail,.52));
                s.pen(beam.l(),beam.d(),h+.732,.562,rail,.392);
                int pieces=std::max(3,int(half/1.161));
                for(int i=0;i<pieces;i++){
                    double a=i*2./pieces-1.;
                    s.pen(beam.r(a,-1.),beam.r(a,1.),h+.764,.424,C(0x5a3938,.621),.483);
                }
                if(j==1&&side==1){
                    for(int i=-1;i<=1;i++){
                        P chimney=beam.a(half*i*.687,-.223);
                        Rect cap{chimney,1.734,.838,u};
                        s.solid(cap,h,h+2.731,wall,wall,mix(wall,rail,.53));
                        s.solid(cap.grow(.19),h+2.438,h+2.841,roof,wall,rail);
                        for(int n:{-1,1}){
                            V c=W(cap.a(n*.321,.0),h+2.691);
                            p.line(c,c+Y*.741,.43,0x834438);
                            p.dot(c+Y*.768,.187,0x362a35,.412);
                        }
                    }
                }
            }
        }
    }
    void aerial(P a,double height,bool tv=true){
        auto& p=s.p;
        V foot=W(a,h+.18),top=foot+Y*height;
        s.solid({a,.713,.83,pad.u},h+.013,h+.461,roof,wall,rail);
        p.taper(foot,top,.179,.048,rail);
        p.pen(foot,top,.64,ink,.433);
        for(int j=0;j<3;j++){
            P b=a+bearing(2.13*j+.86)*(height*.362);
            P q=b-r.p;
            if(std::abs(dot2(q,pad.u))>x-.76||std::abs(dot2(q,pad.v))>y-.71)continue;
            p.pen(foot+Y*(height*.694),W(b,h+.113),.419,C(0x463139,.824));
        }
        if(!tv)return;
        V beam=axis(bearing(.938)),side=axis(bearing(.938+pi*.5));
        for(int i=0;i<2;i++){
            V q=top-Y*(i*.972);
            double l=i?.873:1.19;
            p.pen(q-beam*l,q+beam*l,.611,ink);
            for(int j=-2;j<=3;j++){
                V v=q+beam*((j-.38)*.289*l);
                double f=l*(.639+.073*j);
                p.pen(v-side*f,v+side*f,.494,rail);
            }
        }
    }
    void stairhouse(double x,double y,double height){
        Rect a=pad.rect(x,y,4.27,3.441);
        castToRoof(s,r,a,h+.069,height,C(0x4e3745,.513));
        s.solid(a,h,h+height,roof,wall,mix(rail,wall,.31));
        s.solid(a.grow(.371),h+height-.114,h+height+.194,roof,tint(wall,21.),rail);
        s.pen(a.l(),a.d(),h+height+.197,.633,ink);
        s.pen(a.j(),a.q(),h+height+.197,.611,s.wash(0xffcc83,a.p,h+height,.71));
        P door=a.a(.49,a.h*.5+.01);
        s.p.line(W(door,h+.2),W(door,h+2.14),1.134,rail);
        s.p.dot(W(door+pad.u*.411,h+1.131),.076,foil);
        auto b=a.a(-1.47,.813);
        s.p.line(W(b,h+height+.175),W(b,h+height+1.381),.438,rail);
        s.p.dot(W(b,h+height+1.44),.293,roof);
    }
    void lineOfLinen(double dx,double dy,double length,U key){
        P left=pad.b(dx-.5*length,dy),right=pad.b(dx+.5*length,dy);
        auto pole=[&](P p){
            s.p.line(W(p,h),W(p,h+2.569),.119,rail);
            s.p.line(W(p,h+1.33),W(p+pad.v*.783,h+.042),.097,rail);
            s.p.dot(W(p,h+2.58),.132,0xc78553);
        };
        pole(left);pole(right);
        auto l=[&](double u){return W(mixP(left,right,u),h+2.311-.171*std::sin(pi*u));};
        for(int i=0;i<13;i++)s.p.pen(l(i/13.),l((i+1.)/13.),.528,rail);
        Dice rng(key,349);double x=.311;
        while(x<length-1.319){
            double width=rng(.67,1.848);
            double drop=clamp(width*rng(.65,1.07),.57,1.654);
            if(x+width>length-.231)break;
            C stains[]={0xffdfaf,0x8da7ac,0xad654b,0xf2dcbe,0xc3c4ae};
            C sheet=s.wash(stains[rng.pick(5)],mixP(left,right,(x+.5*width)/length),h+2.,.736);
            double phi=rng(0.,tau),t=s.f.t;
            auto vertex=[&](double u,double v){
                double a=phi+t*2.463+u*1.211-3.49*v;
                double swell=.26+.207*std::sin(.71*t+phi)+.17*std::sin(a)+.07*std::cos(t*3.4+u*7.86);
                double drift=v*drop*swell;
                double fall=v*drop*std::sqrt(max(.12,1.-swell*swell));
                return l((x+width*u)/length)+axis(P{-.917,.399})*drift-Y*fall;
            };
            for(int i=0;i<5;i++)for(int j=0;j<3;j++){
                auto a=vertex(i/5.,j/3.),b=vertex((i+1)/5.,j/3.);
                auto c=vertex((i+1)/5.,(j+1.)/3.),d=vertex(i/5.,(j+1.)/3.);
                double fold=std::abs(dot(norm(cross(b-a,d-a)),s.f.sun));
                s.p.quad(a,b,c,d,tint(sheet,-27.+34.*fold));
                if(j==2)s.p.pen(c,d,.484,rail.alpha(.647));
            }
            for(double u:{.072,.932}){
                auto c=vertex(u,0.);
                s.p.line(c-Y*.076,c+Y*.134,.097,0x815034);
            }
            x+=width+rng(.133,.487);
        }
    }
    void roofLight(double a,double b,double w,double d){
        auto& p=s.p;
        Rect k=pad.rect(a,b,w,d);
        castToRoof(s,r,k,h+.051,1.31,C(0x493d43,.487));
        s.solid(k,h,h+.71,roof,wall,rail);
        for(int side:{-1,1}){
            auto l=W(k.r(-1.,side),h+.704),q=W(k.r(1.,side),h+.704);
            auto u=W(k.r(-1.,0.),h+1.97),v=W(k.r(1.,0.),h+1.97);
            p.quad(l,q,v,u,s.wash(side>0?C(0x68848a):C(0x4c616c),k.p,h+1.7));
            for(int i=0;i<=8;i++){
                auto c=mix(l,q,i/8.);
                auto d=mix(u,v,i/8.);
                p.pen(c,d,.643,C(0xa69371,.929));
            }
            p.pen(l,q,.684,ink);
        }
        s.pen(k.r(-1.,0.),k.r(1.,0.),h+1.974,.714,0xac936c);
    }
    void custom(int kind){
        parapets();
        Dice d(m.key,490);
        bool view=m.key==468285556U||m.key==633515734U;
        if(kind==1){
            stairhouse(-.47*x,-.57*y,2.87);
            roofLight(-.13*x,.06*y,min(x*1.14,14.),min(y*.61,4.833));
            roofLight(.046*x,.54*y,min(x*.851,11.),min(y*.481,4.4));
            aerial(pad.b(.63*x,.44*y),d(3.21,6.13));
        }else if(kind==2){
            stairhouse(.391*x,-.551*y,3.176);
            tank(s,r,pad.rect(-.348*x,.079*y,3.71,3.91),h,m.key,k);
            aerial(pad.b(.487*x,.611*y),d(4.1,8.4),true);
            for(int i=0;i<3;i++){
                P o=pad.b(.374*x+(i-1)*.878,.042*y);
                s.p.line(W(o,h+.016),W(o,h+2.1),.417,rail);
                s.p.dot(W(o,h+2.28),.339,roof);
            }
        }else if(kind==3){
            stairhouse(-.46*x,.48*y,2.93);
            lineOfLinen(.0,-.54*y,x*1.448,m.key);
            aerial(pad.b(.354*x,.592*y),4.81);
            if(m.key==1750908371U)lineOfLinen(.128*x,-.197*y,x*1.11,m.key+717);
        }else{
            stairhouse(.346*x,-.488*y,3.38);
            aerial(pad.b(-.548*x,-.41*y),5.331);
            roofLight(-.206*x,.213*y,x*.656,3.136);
        }
        if(view){
            double stop=m.key==468285556U?21.66:22.09;
            // The two men on a warehouse roof one block up from the
            // copper parapet. One puts down his bundle and points.
            P a=pad.b(.33*x,.718*y),b=pad.b(.33*x+1.127,.648*y);
            glance(s,a,N,m.key,5,stop,h+.071);
            glance(s,b,N,m.key+8,2,stop+.562,h+.071);
            s.solid({a+P{-.637,-.37},.94,.461,r.u},h+.073,h+.613,roof,wall,rail);
        }
    }
};
} // namespace lofts
} // namespace wire::town
