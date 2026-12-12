#pragma once
#include "brush.hpp"
#include "water.hpp"

namespace giants {
// The offsets from a sole planted on the ford are evaluated in its own
// moving frame. The heel pad broadens under load, then rolls off the toes.
struct Limb {
    P high,joint,hock,wrist,sole;
    bool back,far;
    double heel,pitch,hold;
    Limb(const Pose&g,int i):back(i>1),far(i%2==1),pitch(g.gait[i].pitch),hold(g.gait[i].weight){
        sole=g.local(g.foot[i]);
        double p=back?-231.:-5.;
        if(g.calf&&back)p+=38.;
        double a=far?-1.:1.;
        double walk=g.gait[i].lift;
        high=g.back({p+(back?5.:-3.)*a,back?65.:61.});
        heel=(back?25.6:28.4)*(.932+.068*hold)*(g.calf?1.074:1.);
        // Impact spreads the lower cushion after the toe has stopped.
        // Squeeze the distance between the bangle and heel as it settles.
        double load=chargeLoad(g)*weightPulse(g.s-g.gait[i].down);
        heel*=1.+.068*load;
        // In the final long stride the pelvis rolls a little with the
        // thigh. The heel can reach without stretching the shank.
        double reachOut=step(77.,135.,abs(sole.x-high.x));
        high+=g.back({copysign((back?19.44:8.02)*reachOut,sole.x-high.x),
                      (back?5.61:2.75)*reachOut});
        double shift=sole.x-high.x;
        double push=step(7.,48.,abs(shift));
        double lever=back?-.491*walk:walk*.171;
        lever-=1.93*load;
        wrist=sole+spin({-2.7-.117*shift-(back?3.41:.0)+lever,
                         -42.4-(back?10.3:0.)+.066*walk+3.96*load},pitch*.49);
        P dir=wrist-high;
        double reach=length(dir);
        double flex=sqrt(max(1.,sq(back?109.:105.)-.25*sq(reach)));
        P across=norm(dir).perp();
        if(back){
            joint=mix(high,wrist,.501)-across*(2.61+.108*flex+.863*walk+.694*push);
            hock=mix(joint,wrist,.694)+across*(1.21+.039*flex+.171*walk);
        }else{
            joint=mix(high,wrist,.434)+across*(2.41+.118*flex+.171*walk);
            hock=mix(joint,wrist,.672)-across*(1.12+.449*walk);
        }
    }
    P toe(double x,double y)const{return sole+spin({x*heel/28.,y},pitch);}
};
inline void nails(const Pose&g,const Limb&l,const Inks&m){
    // Five nails in front and four on the hind foot. Looking from the
    // bank, the last one rounds out of sight behind the cushion.
    int count=l.back?3:4;
    for(int k=0;k<count;k++){
        int id=k+(l.back?31:71)+(m.r?2:41);
        double x=(l.back?-5.76:-9.43)+(l.back?14.16:11.79)*k;
        double y=-1.69-.17*k-.412*sq(max(0.,x-14.)/5.);
        double r=(4.48+.38*sin(1.14*k+.19)+.34*rnd(id,647))*(l.back?1.001:.961);
        if(k==count-1)r*=.753;
        if(k==0)r*=.874;
        r*=1.-.071*l.back+.045*l.hold;
        double h=(k==0?.814:1.)*(l.back?9.16:10.16)*(.903+.173*rnd(815,id));
        P d=l.toe(x,y);
        Place toe(d,l.heel/28.,l.pitch-.091*k+.043*rnd(613,id));
        if(!visible({0,-h*.5},h*1.23))continue;
        Stroke cut({-r,-.42});
        cut.B({-1.111*r,-h*.398},{-.777*r,-h*.938},{.019*r,-h})
            .B({.91*r,-h*1.037},{r*.933,-h*.531},{r,-.97});
        Stroke q=cut;
        q.Q({r*.865,-.45},{r*.612,-.393}).Q({.142*r,-.173},{-.16*r,-.227})
         .Q({-.413*r,-.096},{-r,-.42});
        C hoof=tint(l.far?0x837260:0xbba97e,m.mud,g.wet*.21);
        if(g.calf)hoof=tint(hoof,shell,.281);
        pen(cut,tint(m.mud,m.black,.406),1.72);
        sharp(moved(cut,P{-.13,-.897}),tint(m.haze,m.coal,.462),.602);
        paint(q,hoof);
        {
            Clip inner(q);
            pen(cut,tint(hoof,m.mud,.494),2.26);
            pen(moved(cut,P{.027,.16}),tint(m.mud,hoof,.297),1.03);
            bloom({r*.678,-h*.50},r*.66,h,0x74502d,.46,.061,5);
            sharp(cubic({-.581*r,-h*.311},{-.683*r,-h*.682},{.017*r,-h*.894},{.361*r,-h*.731}),
                  l.far?0xa89062:ivory,.597,.37);
            auto wear=quadratic({-1.04*r,-.92},{.61,-.492},{1.06*r,-1.47});
            pen(wear,tint(hoof,ivory,.612),1.08);
            if(screen(1.)>1.12){
                for(int j=0;j<14;j++){
                    double a=(j-6.37)*r*.128;
                    P start={a-.38,-h*(.771+.151*rnd(j,id))};
                    P end={a+.038,-.25-1.19*rnd(j,637)};
                    P mid=mix(start,end,.462)+P{.661,.26};
                    sharp(quadratic(start,mid,end),
                      j%3?tint(hoof,0x73513b,.391):tint(hoof,ivory,.463),.117+.124*rnd(id,j));
                }
                for(int j=0;j<8;j++){
                    P p={r*(2.*rnd(j,61,id)-1.),-.5-1.2*rnd(167,id,j)};
                    ellipse(p,.107+.166*rnd(j,361),.214*rnd(231,id+j),tint(hoof,m.mud,.684));
                }
                if(k==1&&!g.calf)sharp(quadratic({.37*r,-.1},{.5*r,-1.39},{.33*r,-3.07}),m.mud,.285);
            }
        }
        pen(q,m.black,.444);
        if(screen(1.)>1.25){
            for(int j=0;j<5;j++){
                double s=.92*j;
                auto fold=cubic({-r*1.12,-h*.47-s},{-r*1.05,-h*1.26-s},
                                {.77*r,-h*1.45-s},{r,-h*.707-s});
                sharp(fold,j%2?m.shade:tint(m.haze,m.coal,.327),.216+.149*rnd(id,j,82));
            }
        }
    }
}
inline void cuff(const Limb&l,const Inks&m,const Pose&g,int i){
    if(g.calf)return;
    double a=atan2(l.wrist.y-l.hock.y,l.wrist.x-l.hock.x)-pi*.5;
    a=std::clamp(a,-.486,.486);
    double r=(l.back?20.33:21.03)*(l.far?.965:1.);
    P cen=mix(l.wrist,l.sole,l.back?.154:.034);
    double axis=a*.422+l.pitch*.22;
    P fall=spin(l.sole-cen,-axis);
    Place root(cen,1.,axis);
    if(!visible({0,8},38))return;
    auto path=[&](double u,double offset=0.){
        double t=u*pi;
        double y=.143*r*sin(t)+offset+.079*r*(u-.5);
        double x=y*std::clamp(fall.x/max(15.,fall.y),-.381,.381);
        return P{x-r*cos(t),y};
    };
    auto wire=[&](double y,double w,C col){
        Stroke q=sweep([&](double u){return path(u,y);},29);
        pen(q,col,w);
    };
    C dark=l.far?tint(m.dark,m.black,.46):m.dark;
    C flash=l.far?old:leaf;
    double width=l.back?5.73:7.436;
    wire(1.54,width+3.31,lampblack);
    wire(1.54,width+1.91,l.far?0x6d392d:old);
    wire(1.54,width,dark);
    wire(1.54-.511*width,1.1,flash);
    wire(1.54+.511*width,1.21,l.far?brass:gold);
    for(int k=0;k<19;k++){
        double u=(k+.5)/19.;
        double sc=.47+.53*sin(pi*u);
        P b=path(u,1.66);
        if(l.far)disk(b,sc*1.18,old);
        else{
            if(k%4==1){
                P e=norm(path(u+.014)-path(u-.014)),n=e.perp();
                if(m.r){
                    paint({b-e*1.97*sc,b-n*2.85*sc,b+e*1.97*sc,b+n*2.85*sc},foil,darksepia,.29);
                    jewel(b,1.537*sc,m.bud);
                }else{
                    ellipse(b,1.868*sc,2.97*sc,foil,lampblack,.28);
                    jewel(b,1.417*sc,m.ground);
                }
            }else if(m.r)diskGold(b,1.124*sc);else pearlDot(b,1.234*sc);
        }
    }
    if(l.far)return;
    for(int row=0;row<2;row++){
        for(int j=1;j<41;j++){
            double u=j/41.;
            P p=path(u,1.5+(row?1.:-1.)*(.5*width-.691));
            if(screen(.461)>.336)disk(p,(.262+.179*sin(pi*u)),row?foil:glint);
        }
    }
    // A loose line of linked brass with its own delayed rebound.
    double age=max(.0,g.s-g.gait[i].down);
    double hit=exp(-5.87*age)*sin(19.81*age);
    double wave=sin(pi*g.gait[i].cycle);
    double swing=g.pendulum*.78-.61*l.pitch+.096*sin(4.121*g.s+i)+.481*hit;
    double weight=1.-.227*hit-.337*wave;
    auto chain=[&](double u){
        double y=5.11+(6.13+sin(tau*u)*1.31)*weight*sin(pi*u);
        return path(u,y)+P{-2.11*swing*sin(pi*u),.132*swing};
    };
    auto line=sweep(chain,36,.013,.989);
    pen(line,lampblack,1.71);pen(line,old,.83);
    for(int j=0;j<19;j++){
        double u=.022+.956*(j+.5)/19.;
        P p=chain(u),d=chain(u+.01)-chain(u-.01);
        double angle=atan2(d.y,d.x);
        ellipse(p,1.514,j%2?.488:.882,j%2?old:0,foil,.446,angle);
        if(screen(1.)>.91&&!((j+1)%2))sharp(quadratic(p+P{-1.43,-.11},p+P{-.66,-.875},p+P{.31,-.637}),glint,.241);
    }
    bell(chain(.715),3.74,swing-.112,m);
    bell(chain(.268),3.21,swing+.081,m);
    if(!l.back){
        if(m.r)bell(chain(.486),4.62,swing+.034,m);
        else{
            P gem=chain(.497)+spin({0,3.44},swing);
            line=segment(chain(.497),gem);pen(line,goldink,1.02);pen(line,leaf,.43);
            pearlDot(gem,1.828);
        }
    }
}
// Preserve the wash on the upper arm where it continues into the
// trunk. The mask follows the splay of the limb and travels with it.
struct Union {
    int x0=0,y0=0,x1=0,y1=0;
    vector<C> original;
    double height=0;
    P high;
    bool rear;
    Union(const Limb&l):high(l.high),rear(l.back){
        if(l.far)return;
        high.y+=rear?4.:2.;
        height=rear?64.:53.;
        P a=br(high-P{106.,26.}),b=br(high+P{106.,height+26.});
        x0=max(0,int(floor(min(a.x,b.x))));x1=min(page.w,int(ceil(max(a.x,b.x))));
        y0=max(0,int(floor(min(a.y,b.y))));y1=min(page.h,int(ceil(max(a.y,b.y))));
        if(x1<=x0||y1<=y0)return;
        original.reserve((x1-x0)*(y1-y0));
        for(int y=y0;y<y1;y++){
            auto p=page.raster.data()+y*page.w;
            original.insert(original.end(),p+x0,p+x1);
        }
    }
    void lay()const{
        if(original.empty())return;
        P dx=br.inv({1.,0})-br.inv({0.,0});
        for(int y=y0;y<y1;y++){
            P h=br.inv({x0+.5,y+.5})-high;
            auto p=page.raster.data()+y*page.w+x0;
            auto a=original.data()+(y-y0)*(x1-x0);
            for(int i=0;i<x1-x0;i++,h+=dx){
                double rim=.0039*h.x*h.x+.026*h.x;
                double w=step(3.,height,h.y+rim);
                p[i]=over(a[i],p[i],int(.5+256.*w));
            }
        }
    }
};
inline void leg(const Pose&g,const Inks&m,int i){
    Limb l(g,i);
    if(!bounds(min(l.high.x,l.sole.x)-72,min(l.high.y,l.sole.y)-41,
         max(l.high.x,l.sole.x)+72,max(l.high.y,l.sole.y)+31))return;
    Union merge(l);
    P a=l.high,b=l.joint,c=l.hock,d=l.wrist;
    bool back=l.back;
    double w=back?43.6:36.4;
    C base=l.far?tint(m.hide,m.coal,.64):m.hide;
    C shadow=l.far?tint(m.coal,m.black,.556):m.shade;
    Stroke q(a+P{-w+3.,8.});
    if(back){
        q.B(a+P{-62,39},b+P{-57,-32},b+P{-47.71,3.1})
         .B(b+P{-39.,32.},c+P{-27.,-21.4},c+P{-23.6,4.66})
         .Q(c+P{-22.38,18.64},d+P{-20.,5.});
    }else{
        q.B(a+P{-40.,45.},b+P{-39.,-15.},b+P{-29.,3.66})
         .B(b+P{-23.,31.},c+P{-22.17,-27.},c+P{-21.,.53})
         .Q(d+P{-19.35,-12.},d+P{-18.82,.96});
    }
    q.B(d+P{-18.,16.32},l.toe(-28.71,-16.11),l.toe(-26.9,-6.63))
     .Q(l.toe(-26.1,-1.43),l.toe(-20.37,-.337))
     .B(l.toe(-12.11,.066),l.toe(13.35,.052),l.toe(23.96,-.78))
     .Q(l.toe(31.69,-1.76),l.toe(29.1,-10.74))
     .B(l.toe(26.53,-20.54),d+P{19.13,17.21},d+P{19.03,5.4});
    if(back)q.B(d+P{20.3,-12.21},c+P{20.31,1.14},c+P{21.8,-5.23})
        .B(c+P{23.73,-24.},b+P{36.51,23.},b+P{37.34,-1.38})
        .B(b+P{32.,-27.},a+P{55.,28.},a+P{39.,23.7});
    else q.B(d+P{20.63,-8.31},c+P{22.96,9.38},c+P{23.02,1.13})
        .B(c+P{25.01,-31.},b+P{26.,38.},b+P{31.01,-3.73})
        .B(b+P{44.52,-35.},a+P{48.,37.},a+P{43.13,25.1});
    paint(q,base);
    {
        Clip cut(q);
        bloom(mix(b,d,.54),42.,114.,l.far?m.black:shadow,.467,atan2(b.x-d.x,d.y-b.y),9);
        for(int k=0;k<7;k++){
            double f=(k+.5)/7.,span=1.-f;
            C down=tint(base,shadow,.419+.53*f);
            C light=tint(base,l.far?m.hide:m.haze,.233+.43*f);
            pen(moved(q,P{4.14*span,1.02*span}),down,1.47+10.13*span);
            pen(moved(q,P{-3.81*span,-1.09*span}),light,.84+7.21*span);
        }
        if(!l.far){
            auto axis=[&](double t){return bez(a,b,c,d,t);};
            for(int j=0;j<31;j++){
                double x=-18.97+1.29*j;
                double t=.097+.17*rnd(921,j),end=.727+.251*rnd(197,j);
                P off={x,.0};
                Stroke lines=cubic(axis(t)+off*1.8,axis(.451)+off*1.34,
                             axis(.573)+off*.823+P{2.5*sin(x),0.},axis(end)+off*1.17,22);
                sharp(lines,tint(base,j%3?shadow:m.haze,.217+.132*rnd(j,71)),.249+.241*rnd(714,j));
            }
        }
        bloom(mix(b,d,.481)+P{7.44,3.},18.,84.,l.far?m.hide:m.smoke,.471,
            atan2(b.x-d.x,d.y-b.y));
        bloom(l.sole+P{-9.,-3.},58.,51.,m.mud,.68);
        bloom(b+P{-21.,3.8},29.,27.,shadow,.577);
        if(!l.far)bloom(b+P{6.,-.17},28.,32.,m.haze,.61);
        int kmax=screen(1.)>.615?17:5;
        for(int j=0;j<kmax;j++){
            double u=(j+.8)/kmax;
            double h=11.3+21.5*u+1.48*sin(21*u);
            P a=l.toe(-22.+5.71*sin(19*u),-h),b=l.toe(21.-8.5*rnd(j,6),-h+.3);
            P c=l.toe(3.06*sin(15*u),-h+4.6+3.66*rnd(j,2));
            sharp(quadratic(a,c,b),tint(shadow,base,.159+.429*rnd(1,j)),.31+.381*rnd(j,9));
            if(j%3==1)sharp(quadratic(a+P{1.,.76},c+P{0,.494},b),tint(base,m.haze,.46),.292);
        }
        for(int j=-4;j<5;j++){
            double t=j*1.66+.5*sin(j*2.13+i)+.43*rnd(j,i,71);
            P q=c+P{-.243*t,t};
            P across=norm(c-b).perp();
            double x0=21.87-7.4*rnd(i,j,811),x1=22.-4.9*rnd(530,i,j);
            Stroke fold=cubic(q+across*x0-P{0.,1.31},
               q+across*11.+P{1.13,3.21+.27*j},q-across*13.64+P{.36,3.41+1.27*sin(j*.72)},
               q-across*x1+P{0.,-2.61+.446*j});
            seam(fold,tint(base,shadow,.43+.39*rnd(74,i,j)),j%2?.496:.69,{.14,.813},tint(base,m.haze,l.far?.18:.41));
        }
        for(int j=0;j<8;j++){
            P k=b+P{back?18.:-28.,-8.9+j*3.68};
            sharp(quadratic(k,k+P{21.,6.},k+P{31.1,-4.6}),shadow,.318+.114*(j%3));
        }
        if(!l.far){
            speckle(mix(b,c,.55),29.,65.,shadow,m.haze,449,41+i,.382);
            speckle(mix(c,d,.47),21.,64.,m.mud,m.haze,321,509+i,.367);
            speckle(l.toe(1.64,-16.),32.,23.,m.black,m.haze,236,984+i,.326);
        }
        nails(g,l,m);
        dew::dampFoot(g,i);
    }
    pen(q,m.black,1.084);
    sharp(moved(q,P{.287,-.685}),tint(m.black,m.coal,.543),.341);
    if(back){
        taper(quadratic(q.p.front(),a+P{-39.,-13.},a+P{-18.,-28.}),m.black,.925,.115);
        taper(quadratic(q.p.back(),a+P{41.,-6.},a+P{29.,-16.}),m.coal,.891,.073);
    }else{
        taper(quadratic(q.p.front(),a+P{-29.,-12.},a+P{-9.,-29.}),m.coal,.941,.096);
        taper(quadratic(q.p.back(),a+P{47.,11.},a+P{36.,-3.3}),m.black,1.014,.073);
    }
    merge.lay();
    cuff(l,m,g,i);
}
}
