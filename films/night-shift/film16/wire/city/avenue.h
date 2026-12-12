#pragma once
#include "light.h"
#include "river.h"
#include "lanes.h"
namespace wire::town {
struct Tar {
    const Brush& s;
    P centre,axis,flank;
    double width;
    U key;
    bool arterial;
    const Current& n;
    static C asphalt(V world,double footprint,const void* ptr){
        auto &a=*static_cast<const Tar*>(ptr);
        P p=G(world);
        double x=dot2(p-a.centre,a.axis),y=dot2(p-a.centre,a.flank);
        double shore=a.width*.5-std::abs(y);
        double wash=a.n.at(x*.719+y*.11,y*2.84);
        double rub=a.n.at(x*.26,y*18.24+3.1);
        double grain=a.n.at(x*21.,y*14.5);
        double tar=(.49+.344*wash+.18*rub+.07*grain);
        C c=mix(C(0x615957),C(0xa19283),tar);
        if(shore<.49)c=mix(c,C(0x4c4943),smooth(.493,.16,shore));
        if(shore<.06)c=tint(c,21.);
        return darken(c,a.s.light.query(p,.08));
    }
};
inline void paving(Brush& s){
    for(auto& a:s.map.blocks){
        Rect q=a.lot.grow(5.34);
        if(!s.see(q.p,q.w*.64+q.h*.53)||s.detail(q.p)<.469)continue;
        P e=q.r(-1,-1),g=q.r(1,-1),h=q.r(1,1),k=q.r(-1,1);
        C shade=mix(C(0x98847a),C(0xd5bfa0),nrand(a.key,4));
        auto key=[&](P a){return s.wash(shade,a,0.);};
        s.p.quad(W(e,-.11),W(g,-.11),W(h,-.11),W(k,-.11),key(e),key(g),key(h),key(k));
        s.pen(e,g,-.079,.872,C(0x433644,.61));s.pen(g,h,-.079,.787,C(0x412f36,.43));
    }
    for(auto& route:s.map.ways){
        P d=route.b-route.a;
        double l=size(d);P a=d/l,n=a.turn();
        if(!s.see(route.a+d*.5,l*.517+route.width))continue;
        bool west=route.style==1;
        double width=route.width-(west?5.7:4.8);
        int count=int(l/43.)+1;
        auto c=[&](double x,double y){return route.a+a*x+n*y;};
        auto w=[&](double x,double y,double h){return W(c(x,y),h);};
        Tar tar{s,route.a,a,n,width,route.key,west,current()};
        for(int j=0;j<count;j++){
            double u=j*l/count,v=(j+1.)*l/count;
            P p=c((u+v)*.5,0.);
            if(!s.see(p,47.4))continue;
            double k=s.detail(p);
            for(int i:{-1,1}){
                double edge=width*.5*i,kerb=edge+i*(west?2.76:2.39);
                C curb=s.wash(0xd0bc9d,c(u,edge),.0),other=s.wash(0xd9c5a4,c(v,edge),.0);
                s.p.quad(w(u,kerb,-.078),w(v,kerb,-.078),w(v,edge,-.078),w(u,edge,-.078),curb,other,other,curb);
                if(k>.874)for(int t=0;t<10;t++){
                    double x=mix(u,v,(t+.5)/10.);
                    s.pen(c(x,edge),c(x,kerb),-.065,.446,C(0x514347,.59),.032);
                }
                s.pen(c(u,edge),c(v,edge),-.023,.78,C(0x3f3742,.77),.03);
                s.pen(c(u,edge+i*.096),c(v,edge+i*.096),-.016,.65,curb,.18);
            }
            auto l0=w(u,-width*.5,-.049),l1=w(u,width*.5,-.049),r0=w(v,-width*.5,-.049),r1=w(v,width*.5,-.049);
            if(k>.485)s.p.surface(l0,r0,r1,l1,Tar::asphalt,&tar);
            else s.p.quad(l0,r0,r1,l1,0x68636a);
            if(k<.329)continue;
            for(int t=1;t<route.lanes;t++){
                double y=width*(double(t)/route.lanes-.5);
                if(west&&t==3){
                    s.line(c(u,y),c(v,y),.014,.222,s.wash(0xf2b85b,c(u,y)),.049);
                    s.line(c(u,y+.347),c(v,y+.348),.017,.136,s.wash(0xe8ac50,c(u,y)),.051);continue;
                }
                for(int q=0;q<5;q++){
                    double x=mix(u,v,q/5.);
                    s.line(c(x,y),c(x+2.58,y),.004,.149,s.wash(C(0xeee4c8,.85),c(x,y)),.018);
                }
            }
        }
    }
}
inline void crossings(Brush& s){
    for(auto& a:s.map.ways){
        if(std::abs(a.a.x-a.b.x)>.01)continue;
        for(auto& b:s.map.ways){
            if(std::abs(b.a.y-b.b.y)>.01)continue;
            P o{a.a.x,b.a.y};
            if(o.y<a.a.y||o.y>a.b.y||o.x<b.a.x||o.x>b.b.x||!s.see(o,27.7))continue;
            double k=s.detail(o);if(k<.692)continue;
            double h=a.width*.5-2.21,v=b.width*.5-2.19;
            C tar=s.wash(0x847771,o);
            s.rect({o,2*h+.26,2*v+.26},.019,tar,.05);
            for(int j:{-1,1})for(int i:{0,1}){
                P d=i?E:N,n=i?N:E;
                double w=i?v:h,dep=(i?h:v);
                P u=o+d*(j*(dep+2.2));
                C paint=s.wash(C(0xffefcc,.86),u);
                s.line(u-n*w-d*1.417,u+n*w-d*1.417,.046,.22,paint,.17);
                s.line(u-n*w+d*1.412,u+n*w+d*1.412,.046,.21,paint,.17);
                if((a.key^b.key)%3==2){
                    for(double l=-w+.44;l<w-.09;l+=1.08){
                        s.line(u+n*l-d*1.34,u+n*l+d*1.34,.061,.362,paint,.185);
                    }
                }
                if(i){
                    P c=u+n*(w+1.31);
                    s.p.line(W(c,.1),W(c,4.07),.141,ink);
                    s.p.line(W(c,4.07),W(c-n*2.3,4.07),.13,ink);
                    s.p.line(W(c-n*2.3,3.13),W(c-n*2.3,4.11),.462,0xb57d31);
                    bool green=Signals::green(true,s.f.t,Signals::offset(o));
                    s.p.dot(W(c-n*2.3,green?3.381:3.831),.184,green?C(0x72be8b):C(0xf05331),.34);
                    s.pen(c,c-s.light.reach*4.,.098,.72,C(0x292133,.38));
                }
            }
        }
    }
}
// Each car follows a continuous lane coordinate. The paired ochre cabs
// are the two little interruptions below the wire in the plaza passage.
inline void carriage(Brush& s,P c,P d,U key,int mode,double grade=.073){
    double k=s.ppm(c,grade);if(k<.281)return;
    Dice r(key,82);P a=d.turn();
    bool checker=mode==1,lorry=mode==2,transit=mode==3;
    double l=transit?11.9:lorry?8.9:checker?5.27:r(4.47,5.78);
    double w=transit?2.51:lorry?2.28:checker?1.96:r(1.723,2.13);
    auto local=[&](double x,double y,double z=0.){return W(c+d*x+a*y,grade+z);};
    auto rect=[&](double x,double y,double g,double h){return Rect{c+d*x+a*y,g,h,d};};
    double sh=s.light.query(c,1.72);
    auto dye=[&](C q){return darken(q,sh*.8);};
    constexpr U colours[]={0xeee2bf,0x97a8aa,0xbe795b,0x8e8883,0x997a68,0x554e58,0x424655,0xf8dd9d,0xaac2bd,0xce6247,0x708c86,0x7e524c,0x7f8f91};
    C cel=dye(checker?C(0xf6b423):colours[r.pick(13)]),roof=checker?cel:mix(cel,dye(chalk),r(.0,.48));
    auto& p=s.p;
    s.rect({c+P{-.27,-.11},l+.32,w+.362,d},grade+.006,C(0x292737,.674),.021);
    P q=c-s.light.reach*(lorry?1.27:.738);
    s.line(c,q,grade+.007,w,C(0x3d303b,.38*(1.-sh)),.019);
    s.line(c-d*(l*.387),q-d*(l*.387),grade+.006,w,C(0x38323d,.236*(1.-sh)),.011);
    s.line(c+d*(l*.346),q+d*(l*.346),grade+.006,w,C(0x372d38,.29*(1.-sh)),.011);
    if(k<.88){
        s.rect({c,l,w,d},grade+1.09,cel);
        s.line(c+d*.57-a*.74,c+d*.57+a*.74,grade+1.4,.483,0x313f4b);
        return;
    }
    if(lorry||transit){
        double ht=transit?3.15:3.44;
        C van=dye(r.chance(.67)?C(0xe9debc):cel);
        s.solid(rect(-1.198,0,l-2.42,w),grade+.63,grade+ht,van,tint(van,-31.),tint(van,-47.));
        s.solid(rect(l*.5-1.23,0,2.12,w*.937),grade+.54,grade+ht*.79,cel,cel*.86,cel*.68);
        p.line(local(l*.5-.195,-w*.446,ht*.538),local(l*.5-.195,w*.44,ht*.54),.86,0x334651,.071);
        p.pen(local(l*.5-2.369,-w*.43,ht),local(l*.5-2.369,w*.416,ht),.59,ink);
        if(transit)for(int j=0;j<6;j++)for(int side:{1,-1}){
            double x=-4.99+j*1.41;
            p.line(local(x,side*w*.52,2.012),local(x+1.048,side*w*.52,2.012),.708,0x3b536a);
        }
    }else{
        s.solid(rect(0,0,l,w),grade+.344,grade+.998,cel,cel*.9,cel*.65);
        V a0=local(-l*.289,-w*.46,1.),a1=local(-l*.289,w*.46,1.),b0=local(-l*.177,-w*.399,1.498),b1=local(-l*.177,w*.399,1.498);
        V d0=local(l*.257,-w*.45,1.016),d1=local(l*.257,w*.45,1.016),c0=local(l*.119,-w*.39,1.5),c1=local(l*.119,w*.39,1.5);
        C reflect=dye(C(0x304756));
        p.quad(a0,a1,b1,b0,reflect);p.quad(d0,d1,c1,c0,dye(C(0x4c6772)));
        p.quad(a0,b0,c0,d0,reflect);p.quad(a1,b1,c1,d1,reflect);
        p.quad(b0,b1,c1,c0,roof);
        p.pen(c0,c1,.54,dye(foil));p.pen(a0,a1,.48,C(0x39353b,.9));
        if(checker){
            p.line(local(.08,-.339,1.69),local(.08,.334,1.69),.235,dye(0xfff7e2));
            p.pen(local(-1.41,-w*.5,1.051),local(1.3,-w*.5,1.051),.46,ink);
        }
    }
    for(int i:{-1,1}){
        p.dot(local(l*.497,w*.33*i,.81),.176,0xffefcc);
        p.dot(local(-l*.504,w*.326*i,.74),.143,0xb63d2d);
    }
    p.pen(local(l*.51,-w*.465,.39),local(l*.51,w*.464,.39),.57,dye(0xd1c2a4));
}
inline void traffic(Brush& s){
    auto& fleet=movements(s.map);
    for(auto& lane:fleet.lanes){
        P mid=lane.start+lane.axis*(.5*lane.length);
        if(!s.see(mid,lane.length*.512+8.,2.42))continue;
        int n=int(lane.stock.size());
        for(int i=lane.head(s.f.t);i<n;i++){
            double d=lane.pos(i,s.f.t);if(d>lane.length)break;
            P c=lane.start+lane.axis*d;
            if(!s.see(c,8.,1.81)||s.ppm(c,1.)<.291)continue;
            if(c.x>-97.&&c.x<115.&&c.y>-97.&&c.y<115.)continue;
            if(c.y<0.&&c.x>banks(island,c.y).e-25.)continue;
            auto& car=lane.stock[i];carriage(s,c,lane.axis,car.key,car.mode);
            double before=lane.pos(i,s.f.t-.15),after=lane.pos(i,s.f.t+.15);
            if((d-before)>(after-d)+.009||(after-before)<.196){
                auto tail=c-lane.axis*(car.half-.14);
                for(int sign:{-1,1})s.p.dot(W(tail+lane.axis.turn()*(sign*.71),.872),.183,0xef5333,.379);
            }
        }
    }
}
}
