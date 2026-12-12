#pragma once
#include "wet.hpp"
namespace liquid {
using namespace current;
constexpr C filmBlue=0x347e80,gem=0x8fc7bb,currentBlack=0x12494d,cream=0xa3fff6cf,ice=0xe7f5db;
inline P vertical(double d){return {0,d};}
inline void drop(P p,P v,double r,double pull=1.,double sheen=1.,double density=1.){
    if(r<.001||!visible(p,r*5.))return;
    double px=screen(r);if(px<.13)return;
    if(px<.82||pull<.15){
        Opacity oil(sat(px*1.24)*density);
        ellipse(p,r*1.255,r*.917,px<.75?ice:waterPearl);return;
    }
    P axis=norm(v);if(axis.len()<.5)axis={0,1};
    double L=1.+min(2.65,.00215*v.len())*pull;
    Place local(p,axis*r,axis.perp()*r);
    double light=-axis.perp().x*.37-axis.perp().y*.77;
    Stroke a({1.014,0});
    a.B({1.027,-.53},{.427,-.87},{-.043,-.827},5)
     .B({-.638,-.81},{-.91,-.369},{-L,0},6)
     .B({-.84,.367},{-.621,.912},{.006,.90},6)
     .Q({.974,.877},{1.014,0},6);
    {Opacity o(.83*density);paint(a,tint(0x43949a,0xaadfd1,sat(sheen)),currentBlack,.146);}
    if(px>1.15){
        double s=light>0?1.:-1.;
        Opacity o(density*.891);
        blade({-.71*L,.061*s},{-.02,.824*s},{.796,.336*s},.342,cream);
        if(px>2.64){
            disk({.404,.391*s},.203,0x78fffdf2);
            Stroke q({-.735*L,-.14*s});q.Q({-.039,-1.03*s},{.782,-.35*s},8);taper(q,0x44767a,.23,.029);
            if(px>5.1)disk({-.222,-.464*s},.131,0x60fff1bf);
        }
    }
}
// A strand has a lit bank and a dark one. Leave transparent islands in
// the main film of a splash, and draw its bright edge on the upper bank.
template<class F,class G>inline void filament(F point,G radius,int n,double light,double power=1.,bool grain=true){
    if(power<=.009)return;
    vector<P> mid(n+1),normals(n+1);
    for(int i=0;i<=n;i++){
        double q=i/double(n);
        mid[i]=point(q);
    }
    for(int i=0;i<=n;i++){
        P v=mid[min(n,i+1)]-mid[max(0,i-1)];
        normals[i]=norm(v).perp()*radius(i/double(n));
    }
    auto patch=[&](double a,double b,double wobble){
        Stroke poly;poly.p.reserve(2*n+2);
        for(int j=0;j<=n;j++)poly.L(mid[j]+normals[j]*(a+wobble*sin(11.*j/n)));
        for(int j=n;j>=0;j--)poly.L(mid[j]+normals[j]*(b+wobble*sin(7.*j/n+.3)));
        return poly;
    };
    {
        Opacity o(power*.876);
        paint(patch(-1.,1.,0),tint(0x337f82,0x87c8b6,sat(light)));
    }
    if(grain){
        Opacity y(power*.687);paint(patch(-.85,.08,.093),gem);
        paint(patch(.21,.82,.109),filmBlue);
    }
    {Opacity o(sat(power*.839));
       paint(patch(-.925,-.605,.069),ice);
       paint(patch(.592,.864,.074),darkLip);
    }
    if(grain){Opacity y(power*.835);paint(patch(-.212,-.111,.16),foam);}
}
inline void splashFilm(P point,double width,double height,double reach,double age,int seed,int side,double wet,bool reflection=false){
    if(height<.04||width<.1||wet<.01)return;
    Dice d(seed);Place root(point,1.,0.,side<0);
    double a=d.f(0,tau),b=d.f(0,tau),turn=a+age*1.37;
    double drift=d.f(.078,.17);
    const int lobes=7;
    double where[lobes],half[lobes],amplitude[lobes],slope[lobes];
    for(int i=0;i<lobes;i++){
        where[i]=(i+d.f(.23,.73))/lobes+.012*sin(turn*.97+i*3.43);
        half[i]=d.f(.024,.067);
        amplitude[i]=d.f(.095,.432)*(.708+.292*sin(age*3.14+4.213*i+turn));
        slope[i]=d.f(.04,.127);
    }
    auto floor=[&](double u){
        double level=2.246*sin(7.*u+turn)+1.138*sin(12.*u+b)+.724*sin(22.*u+a)-u*2.96;
        return P{(u-.398)*width+reach*(.105+.61*u),reflection?-level:level};
    };
    auto crest=[&](double u){
        double k=std::pow(sat(4*u*(1.-u)),.817);
        double lobe=.442+.151*sin(7.93*u+a)+.121*sin(16.66*u-turn)+.079*sin(21.377*u+b+.6*age)
                    +.045*cos(38.4*u+a+age)+.023*cos(62.*u+2.31*age+b);
        double bend=0.;
        for(int j=0;j<lobes;j++){
           double l=amplitude[j]*wavelet((u-where[j])/(half[j]+.006));
           lobe+=l;bend+=slope[j]*l;
        }
        double h=height*k*(.096+.5*(lobe-.096+sqrt(sq(lobe-.096)+.0113)));
        return floor(u)+P{k*reach*(.121+.181*u+.052*sin(5.637*u+.551*turn)+bend)+.234*h, -h};
    };
    auto slab=[&](double u,double v){
        P p=mix(floor(u),crest(u),v);
        return p+P{-height*drift*.628*sin(v*pi)*sin(u*pi),.071*height*sin(v*pi)*sin(u*5.+a)};
    };
    auto strip=[&](double lo,double hi,C c,double alpha,double phase){
        Stroke body;constexpr int n=126;
        for(int i=0;i<=n;i++){double u=i/double(n);body.L(slab(u,hi+.071*phase*sin(12.*u+a)));}
        for(int i=n;i>=0;i--){double u=i/double(n);body.L(slab(u,lo+.093*phase*sin(18.*u-a)));}
        Opacity veil(alpha*wet);paint(body,c);
    };
    strip(.0,1.,0x2b7c80,.452,0.);
    strip(.127,.92,0x67b3a7,.368,1.);
    strip(.483,.967,0xaae3c9,.468,.731);
    strip(.886,.996,0xdef1d7,.633,.634);
    double ww=min(1.115,min(height*.057,width*.031));
    {Opacity dye(wet*.874);pen(path(.001,.999,112,crest),0xdeefdb,ww);}
    for(int i=0;i<23;i++){
        double u=(i+d.f(.115,.869))/23.,h=d.f(.31,.845);
        auto strake=[&](double q){return slab(u-.027*sin(q*pi),q);};
        Opacity vein(wet*d.f(.251,.81));
        swipe(.032,h,d.f(.173,1.069)*ww,i%3?waterPearl:darkLip,8,strake);
        if(i%2==0)swipe(h+.06,.941,ww*.736,0xecf6d1,7,strake);
    }
    for(int i=0;i<17;i++){
        double u=(i+d.f(.03,.47))/17.;
        Opacity edge(wet*.967);
        swipe(u,u+.051,ww*d.f(.76,1.711),i%3?bubble:cream,10,crest);
        P p=crest(u);disk(p+P{.25,-.3}*ww,d.f(.327,1.1)*ww,ice,darkLip,.161*ww);
    }
    // At the points of greatest tension, the meniscus lifts, necks down
    // and throws off individual pearls. Its edge is always moving.
    for(int i=0;i<lobes;i++){
        double u=where[i],m=amplitude[i];
        P p=crest(u);
        double speed=.46+.513*sin(.91*i+turn);
        double l=height*(.176+.194*d.f())*(.263+.796*m);
        double swing=.453*age+.23*sin(i*7.224+turn);
        P delta={l*d.f(.66,1.664),l*(swing-d.f(.57,1.632))};
        P q=p+delta;
        double weight=std::min(ww*d.f(1.11,2.22),l*.354);
        auto r=[&](double v){return weight*(1.-.816*sm(v))*(1.+.215*sin(v*9.+turn));};
        auto jet=[&](double v){
           return bez(slab(u,.58),p+P{-l*.17,-l*.412},q-P{.46*l,.441*l*speed},q,v);
        };
        filament(jet,r,24,.83,wet*.947);
        double g=step(.0,.614,m)*.63;
        drop(q,delta*7.,ww*(.461+g),.512,1.,wet);
        for(int j=0;j<4;j++){
           double f=.17+j*d.f(.08,.43);
           P a=q+P{delta.x*f,delta.y*f+1.39*f*f};
           drop(a,delta*9.,ww*d.f(.137,.581),.67,d.f(.43,.92),wet);
        }
    }
    for(int i=0;i<118;i++){
        double u=d.f(),f=d.f(.06,1.13);P p=slab(u,f);
        double r=ww*(.123+1.049*sq(d.f()));
        if(screen(r)<.44)continue;
        double lift=.21+.79*f;
        Opacity o(sat(.31*wet+.46*lift)*wet);
        if(i%5){ellipse(p,1.14*r,.71*r,lift<.54?0x9bdbbb:bubble);}
        else ellipse(p,1.62*r,.91*r,filmBlue,ice,.277*ww);
    }
    for(int j=0;j<4;j++){
        double start=d.f(-.171,.267),len=d.f(.33,.913);
        auto edge=[&](double u){return floor(u)+P{0.,.816*j+.81*sin(8.*u+turn+2.*j)};};
        Opacity shadow(wet*(.73-.092*j));swipe(start,start+len,ww*(1.47-.181*j),j%2?foam:darkLip,39,edge);
    }
}
inline void entry(const Wake& w,double t,bool back,bool reflection=false){
    double age=w.age(t),power=w.strength,sc=w.scale;
    const double depth=reflection?-1.:1.;
    if(w.kind!=0||age<0.||age>1.64)return;
    if(w.birth>93.49&&w.birth<93.51)return;
    double S=sqrt(sc),u=age/S;
    if(!visible(w.p,295.*sc)||u>1.37)return;
    double p=std::clamp(power,.145,1.25);
    double march=1.+.148*w.drive;
    // The shallows are a narrow wash over sand. A low fan travels out
    // from the planted heel while the larger wave clears the front toe.
    double bank=between(w.birth,47.9,48.18,51.08,51.46);
    march+=.178*bank;
    double stop=between(t,58.12,58.74,60.86,61.34);
    double wind=.54+.459*p+stop*.19;
    for(int side:{w.side,-w.side}){
        int seed=w.seed+side*50+(back?3:17);
        double front=side==w.side?1.:.67;
        if(bed(w.p.x)<3.2&&side!=w.side)front*=.43;
        double strength=p*front*(back?.719:1.);
        if(side!=w.side)front=mix(front,.58,bank);
        P origin=w.p+P{side*(22.+2.*w.drive),back?-5.6:3.4}*sc;
        origin.y*=depth;
        if(!visible(origin,211.*sc))continue;
        double basis=sc*front*power*march;
        Dice g(seed);
        double duration=g.f(.42,.57)*wind*front;
        double q=u/duration;
        double height=4.*q*(1.-q)*g.f(28.,39.)*basis*wind;
        double extent=(12.+77.*q)*basis;
        double length=(4.+56.*q)*basis;
        if(q>=0&&q<1){
            splashFilm(origin,extent,height,length,q,seed,side,
               life(q,1.)*mix(.32,.983,strength),reflection);
        }
        // Each finger of the sheet follows a short arc beyond its breaking edge.
        for(int j=0;j<6;j++){
            double rise=g.f(166.,297.)*front*wind;
            double speed=g.f(68.,209.)*front*wind;
            double at=g.f(-.026,.079);
            double lean=g.f(-.13,.142)*depth;
            double span=g.f(.15,.334);
            double a=u-at;
            P root=origin+P{g.f(-2.,11.)*side,g.f(-3.,5.)*depth}*sc;
            double r=g.f(1.06,3.45)*sc*front*power;
            if(a<0.||a>span||r<.137)continue;
            // The lip is a range of emission times. The back of a torn
            // little sheet leaves the pool too and follows its own arc.
            double spent=a/span;
            double tail=.642*step(.187,.98,spent);
            double bend=(.091+.066*sin(3.77*j+seed))*rise*a;
            auto pos=[&](double k){
                double du=a*mix(tail,1.,k);
                double dx=speed*du*(.857+.143*k)-bend*sin(pi*k)*(1.-tail);
                double dy=(du*455.-rise)*du*(.843+.157*k)+speed*du*lean;
                dy-=bend*.32*sin(k*pi*1.87);
                return root+P{side*dx,dy}*sc;
            };
            double live=life(a,span);
            auto radius=[&](double k){return r*(.134+.693*sq(1.-k)+.064*sin(13.*k+seed)+.057*wavelet((k-.951)/.063))*live*(1.-.56*tail);};
            filament(pos,radius,18,.85,.874*live,true);
            drop(pos(1.),{side*speed,910.*a-rise+speed*lean},r*.417*live,.769,.97);
            if(tail>.061)drop(pos(.029),{side*speed*.67,910.*a*tail-rise},r*.443*live*step(.025,.218,tail),.929,.79);
        }
        int grains=back?47:89;
        for(int j=0;j<grains;j++){
            Dice d(uint32_t(seed)*7349u+uint32_t(j)*317u);
            double lag=d.f(-.033,.167)*(.417+.583*front);
            double a=u-lag;if(a<0.)continue;
            double v=d.f(62.,374.)*front*wind;
            double speed=d.f(37.,252.)*front*wind;
            double edge=d.f(-.313,.381)*sc*depth;
            double r=(.278+1.39*std::pow(d.f(),3.46))*sc*(.39+.61*p);
            double span=2.*v/919.;
            double fall=a/span;
            double h=v*a-459.5*a*a;
            P root=origin+P{d.f(-4.,16.)*side,d.f(-3.11,3.41)*depth}*sc;
            P position=root+P{side*speed*a*sc,-h*sc+edge*speed*a*.34};
            if(fall<=1.){
                double life=step(.0,.086,fall)*step(1.04,.88,fall);
                P heading{side*speed,-v+a*919.};
                if(j%11==0&&fall<.41){
                    Opacity tail(life*.883);
                    P p=position-heading*(.029*sc);
                    blade(p,mix(p,position,.53)-P{0,.533},position,.58*r,ice);
                }
                drop(position,heading,r*life,1.,d.f(.33,.973));
            }else if(!reflection&&!back&&j%7==6&&a<span+.21){
                double l=sat((a-span)/.21);
                P end=root+P{side*speed*span*sc,edge*speed*span*.34};
                double w=sc*(2.+11.*l);
                ring(end,w,w*.294,l*4.,1.-l,seed+j);
            }
        }
    }
}
inline double wakeDistance(double u){return 234.*u+33.*(1.-exp(-4.61*u))-17.08*u*u;}
inline void breaker(const Wake& w,double t,bool back,bool reflection=false){
    if(w.kind!=2)return;
    double a=w.age(t);if(a<0.||a>=3.81)return;
    int sign=w.side;
    double dir=sign*1.;
    double u=a-.071*(back?1.:0.);
    if(u<0.)return;
    double r=wakeDistance(u),k=step(0.,.27,u)*step(3.51,.341,u);
    double size=(back?.738:1.)*(sign==RED?1.:1.11);
    double crest=(9.+72.*size*exp(-u*.55))*(.89+.11*sin(8.*u))*k;
    P edge=w.p+P{dir*r,back?-17.-11.*u:4.+5.*u};
    const double depth=reflection?-1.:1.;
    edge.y*=depth;
    double breadth=54.+144.*step(.0,1.39,u);
    if(!visible(edge,423.)||k<.002)return;
    int seed=w.seed+(back?194:1);
    Dice d(seed);
    double hue=sign==1?.11:.73;
    double foam=step(2.84,.6,u);
    splashFilm(edge-P{dir*(.341*breadth+11.),0.},breadth,crest,42.*size,u*1.44,seed,sign,k*.794,reflection);
    // The rolling shoulder. It swells at the halt, leans past the feet,
    // then leaves a long, exhausted white seam in the other court.
    Place direction(edge,1.,0.,sign<0);
    double L=143.+217.*step(.32,2.42,u);
    auto lineAt=[&](double x,double y){
        return P{-L*x,depth*((back?-.71:1.)*19.*x+1.01*sin(22.*x+u*5.8+hue)+2.13*sin(9.*x+u*4.77)+y)};
    };
    for(int j=0;j<13;j++){
        double h=(j-6)*4.;
        double a=d.f(.004,.392),b=d.f(.492,.91);
        auto seam=[&](double q){return lineAt(q,h*(.36+q));};
        Opacity l(k*sat(.235+foam*.52+.153*sin(11.*u+j)));
        swipe(a,b,d.f(.61,2.771),j%4==0?darkLip:j%3?waterPearl:film,29,seam);
    }
    for(int i=0;i<5;i++){
        double phase=u*(.67+.047*i)+hue+i*1.57;
        double reach=(.39+.153*sin(phase*2.538+i)+d.f(.047,.391))*crest;
        P root={-53.+23.*i,8.*sin(1.67*i+phase)*depth};
        double length=23.+19.*sin(3.84*phase)+.56*reach;
        auto tongue=[&](double a){
            return root+P{length*(.37*a+.63*sm(a)),-reach*(1.62*a-.71*a*a)-(.37*sin(8.*a+phase)+.611*cos(13.*a+phase))*a};
        };
        auto width=[&](double a){return (1.-a*.941)*(.144*reach)*(.921+.087*sin(a*18.+phase));};
        filament(tongue,width,23,.681,k*.77);
        if(reach>6.)drop(tongue(1.),{136.,-41.},.044*reach,.5,1.,k);
    }
    for(int i=0;i<147;i++){
        Dice d(uint32_t(seed)*7233u+uint32_t(i)*72473u);
        double a=fract(u*d.f(1.49,2.75)+d.f());
        double h=4.*a*(1.-a)*d.f(21.,1.661*max(15.,crest))*k;
        double x=d.f(-129.,33.)+a*d.f(29.,133.);
        double y=d.f(-3.,12.)*depth;
        double r=(.33+1.51*pow(d.f(),3.))*k*step(0.,.127,a)*step(1.,.84,a);
        P v={72.,391.*(a-.5)};
        drop({x,y-h},v,r,.831,.81,k);
    }
}
inline void sprayUnderfoot(const View&v,const vector<Wake>&q,bool behind,bool reflection=false){
    for(const auto& w:q){
        if(w.kind==0)entry(w,v.t,behind,reflection);
        else if(w.kind==2)breaker(w,v.t,behind,reflection);
    }
}
}
