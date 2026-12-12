#pragma once
#include "skin.h"
#include "relief.h"
namespace wire::twins {
// Folded aluminium, with the cap crimped under a return. Each corner is a
// narrow plane, separate from the long field of the curtain wall.
struct Tin{
    Basis a;
    C flat,rim,low;
    int seed;
    double half;
    double sun;
    bool horizontal;
    const Relief* relief=nullptr;
    static C brushed(V w,double foot,const void* ctx){
        const auto& b=*static_cast<const Tin*>(ctx);
        double x=dot(b.a.u,w-b.a.o);
        double z=b.horizontal?dot(b.a.w,w-b.a.o):w.y-b.a.o.y;
        double s=b.horizontal?z+.178:x;
        double t=b.horizontal?x:z;
        double pitch=b.horizontal?.372:b.half*2;
        double fade=smooth(.21,.021,foot);
        double warm=b.sun*.33+.23;
        double wave=noise(t*.74,2.19*s,b.seed)*.74+noise(s*10.,21.47*t,b.seed+358)*.26;
        double q=centred(t/(b.horizontal?1.512:storey));
        double width=foot*1.14+.00016;
        double seam=stroke(q*(b.horizontal?1.512:storey),.0058,width);
        double strip=stroke(centred(s*3.25)*.30769,.0026,width);
        double edge=.5-abs(s)/pitch;
        C k= mix(b.flat,b.rim,sat(warm+wave*.226+.174*s/pitch));
        if(!b.horizontal){
            if(z<-.041&&machinery(110-int(floor(-z/storey))))k=mix(k,b.low,.169);
            k=mix(k,b.low,.19*bump((s/pitch-.326)*13.7)+.14*bump((s/pitch+.343)*12.3));
            k=add(k,8.*noise(x*2.28,b.seed)+5.2*noise(15.7*x,b.seed+6)*fade);
        }
        k=mix(k,b.low,.743*seam+.319*strip+.173*(1.-smooth(.0,.136,edge)));
        if(fade>0.001){
            double table=noise(3.51*t,29.73*s,b.seed+81);
            double tip=noise(s*81.7,b.seed+54);
            k=add(k,fade*(9.8*table+14.4*wave+8.2*tip));
            double tilt=centred(s*31.+t*.165+table*.173);
            double run=bump(tilt*6.1)*smooth(-.24,.337,wave);
            k=mix(k,b.rim,run*fade*.314);
        }
        if(b.relief&&b.horizontal)k=b.relief->wash(k,w,foot,.92);
        return k;
    }
};

inline void shim(Studio& s,const Tower&,Basis a,double lo,double hi,int seed,bool corner){
    V view=a.inverted(s.eye);
    double len=hi-lo,mid=.5*(lo+hi);
    if(!window(s.f,a.p(mid,.543,-.17),a.u*(len*.5),Y*.58,a.w*.249))return;
    double warmth=smooth(-.351,.96,dot(a.w,s.sun));
    double sc=px(s.f,a.p(clamp(view.x,lo,hi),.987,-.141));
    C steel=mix(C(0x687687),C(0xdbb480),warmth),inside=mix(C(0xd6bb92),C(0x716f7b),warmth);
    C belt=mix(C(0x4d5461),C(0x9b7954),warmth);
    double lid=1.05;
    // The corners have been sat on, stood on, uncapped and screwed back down.
    Tin tin{a,0x948d83,0xffdf9e,0x514e54,seed,.19,.247,true,s.relief};
    constexpr double outer=.014,back=-.369;
    s.c.surface(a.p(lo,lid,back),a.p(hi,lid,back),a.p(hi,lid,outer),a.p(lo,lid,outer),Tin::brushed,&tin);
    s.rect(a,lo,.977,hi,lid,outer,steel);
    s.rect(a,lo,.966,hi,.986,outer-.004,belt);
    s.rect(a,lo,.0,hi,lid,back,inside);
    s.rect(a,lo,.885,hi,.996,back-.004,dark(inside,.29));
    s.rect(a,lo,.014,hi,.137,back-.011,0x4b4750);
    for(double x:{lo,hi}){
        s.c.quad(a.p(x,.0,back),a.p(x,0,outer),a.p(x,lid,outer),a.p(x,lid,back),dark(inside,.22));
        s.c.line(a.p(x,lid,back),a.p(x,lid,outer),.006,0x6a605a,.14);
    }
    if(s.eye.y>a.o.y+.94||abs(view.z)<6.4){
        s.c.line(a.p(lo,lid,outer),a.p(hi,lid,outer),.008,bleach(steel,.75),.033);
        s.c.pen(a.p(lo,lid,back),a.p(hi,lid,back),.829,ink.alpha(.65),.061);
        s.c.line(a.p(lo,lid,back+.021),a.p(hi,lid,back+.021),.004,0xd6b283,.112);
    }
    s.c.pen(a.p(lo,.977,outer),a.p(hi,.977,outer),.77,ink.alpha(.684),.081);
    s.c.line(a.p(lo,.979,outer+.001),a.p(hi,.979,outer+.001),.009,belt,.106);
    if(sc<5.6)return;
    int panels=max(1,int(std::round(len/1.543)));
    for(int i=0;i<panels;i++){
        double x0=mix(lo,hi,i/double(panels)),x1=mix(lo,hi,(i+1)/double(panels));
        double cx=(x0+x1)*.5,span=x1-x0;
        if(!s.seen(a.p(cx,.683,-.171),span*.5+.72))continue;
        R r(seed,i*173+66);
        double k=s.scale(a.p(cx,1.041,-.148));
        if(i>0){
            s.c.line(a.p(x0,lid,back),a.p(x0,lid,outer),.011,C(0x51494b,.92),.074);
            s.c.line(a.p(x0+.01,lid,back+.02),a.p(x0+.012,lid,outer),.007,cream.alpha(.83),.088);
            s.c.line(a.p(x0,0.,back),a.p(x0,.98,back),.009,dark(inside,.47),.137);
        }
        if(k<9.8)continue;
        double heads=smooth(9.8,18.7,k);
        for(double x:{x0+.073,x1-.089}){
            for(double d:{-.044,-.298}){
                double cx=x+r(-.012,.012);
                V hit=a.p(cx,lid,d);
                if(!s.seen(hit,.144))continue;
                if(k>54){
                    s.plate(hit+Y*.0009,a.u*.015,a.w*.015,0x66504a,9,.021);
                    s.plate(hit+Y*.002,a.u*.011,a.w*.011,0xbe965e,8,.034);
                    s.plate(hit+Y*.003,a.u*.008,a.w*.008,0x775954,6,.061);
                    s.c.line(hit+a.u*.005+Y*.0034,hit-a.u*.005+Y*.0031,.00193,0x42373b,.13);
                    s.c.taper(hit+Y*.0032+a.w*.0045,hit+Y*.0037+a.w*.005-a.u*.005,.0029,.0008,white,.123);
                }else s.c.speck(hit,.675,ink.alpha(.71*heads),.14);
            }
        }
        double age=r();
        s.c.taper(a.p(x0+.047,lid,outer-.01),a.p(cx,lid,outer-.009),.005,.0002,{0xffedb8,.83},.089);
        s.c.taper(a.p(cx,.949,back-.005),a.p(x1-.07,.946,back-.005),.007,.012,{0x343343,.6},.152);
        // All marks on one sheet stay registered as it crosses the frame.
        double cuts=smooth(26.,46.,k);
        for(int j=0;j<(corner?49:17);j++){
            double u=r(x0+.041,x1-.061),d=r(-.353,.011),g=r(.009,.119);
            auto m=a.p(u,lid+.0007,d);
            double b=r(.0004,.0042),v=r(-.009,.009);
            if(cuts<.001||!s.seen(m,g+.013))continue;
            C col=j%4?ink.alpha(cuts*(.137+.169*age)):white.alpha(.463*cuts);
            s.c.taper(m,a.p(min(x1,u+g),lid+.00071,d+v),b,.00013,col,.066);
        }
        for(int z=0;z<4;z++){
            double x=r(x0,x1-.02);
            s.c.taper(a.p(x,.861,back-.004),a.p(x-.012,r(.349,.772),back-.003),r(.006,.019),.0009,ink.alpha(.277*heads),.155);
        }
    }
}

inline void corner(Studio& s,const Tower& t,Basis a,int seed){
    V eye=a.inverted(s.eye);
    bool launch=t.isLaunch(a.w);
    double key=smooth(-.442,.862,dot(s.sun,a.w));
    C light=mix(C(0xa7b8be),C(0xffddaa),key),dark=mix(C(0x59697f),C(0x8f7767),key);
    C plate=mix(C(0x78889a),C(0xe4c498),key);
    if(eye.z>=-.01){
        Tin tin{a,plate,light,dark,seed,cut,key,false};
        auto panel=[&](double x0,double x1,double y0,double y1){
            s.c.surface(a.p(x0,y0),a.p(x1,y0),a.p(x1,y1),a.p(x0,y1),Tin::brushed,&tin);
        };
        panel(-cut,cut,plaza-t.o.y,launch?0.:skirt);
        if(launch){panel(-cut,-.31,0.,skirt);panel(.31,cut,0.,skirt);}
        double scale=s.scale(a.p(0,0));
        for(int j:{-1,1}){
            double u=(cut-.067)*j;
            s.rect(a,min(u,j*cut),plaza-t.o.y,max(u,j*cut),skirt,.002,dark);
            s.c.pen(a.p(u,skirt,.003),a.p(u,plaza-t.o.y,.003),.743,ink.alpha(.771),.128);
            s.c.pen(a.p(u+.014*j,skirt,.004),a.p(u+.014*j,plaza-t.o.y,.004),.413,light.alpha(.91),.183);
            if(scale>23.7){
                for(int r=0;r<18;r++){
                    double y=.78-r*storey;
                    if(!s.seen(a.p(j*.83,y,0),2.))continue;
                    s.c.taper(a.p(u-.041*j,y,.003),a.p(u-.041*j,y-.453,.003),.007,.001,ink.alpha(.59),.25);
                    s.c.line(a.p(j*.899,y-.061,.002),a.p(j*.887,y-.216,.002),.008,light.alpha(.88),.175);
                    s.c.dot(a.p(u+.026*j,y,.009),.012,0x4c4850,.258);
                }
            }
        }
        if(launch){
            s.rect(a,-.315,-.119,.315,.002,.004,0x494551);
            s.c.line(a.p(-.311,-.014,.007),a.p(.311,-.014,.007),.011,0xb39874);
        }
    }
    if(!launch)shim(s,t,a,-cut,cut,seed,true);
    else{
        shim(s,t,a,-cut,-.31,seed,true);
        shim(s,t,a,.31,cut,seed+1,true);
    }
}
} // namespace wire::twins
