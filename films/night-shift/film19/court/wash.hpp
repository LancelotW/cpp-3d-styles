#pragma once
#include "actors.hpp"
namespace current {
using namespace court;
constexpr C ferry=0x428b85,deepPool=0x2a7176,gravel=0x96b99e,headwater=0xa3c2a7,sand=0xc8d5ac;
constexpr C shelf=0x236665,darkSea=0x16494a,glaze=0x96c5ac,frost=0x8cffffe1,foam=0xdde5c0,waterPearl=0x5cf6f8d4;
inline double wavelet(double x){return 1./(1.+x*x);}
inline double between(double t,double a,double b,double c,double d){return step(a,b,t)*step(d,c,t);}
inline double surface(const View&v,double y){return between(y,v.waterY(6400),v.waterY(5850),v.waterY(-4160),v.waterY(-4500));}
struct Range {
    double west,east,flow,far,depth,k;
    Range(const View& v,double y){
        depth=v.depth(y);k=v.scale(depth);
        west=v.bank(RED,depth).x;east=v.bank(BLUE,depth).x;
        flow=surface(v,y);
        far=step(1030.,6740.,depth);
    }
    double off(double x)const{return min(x-west,east-x)/k;}
    double wet(double x)const{return flow*step(5.,47.,off(x));}
};
inline double shaft(double y,double t){
    return -151.+(y-140.)*.455+29.7*step(204.89,209.32,t)+1.2*sin(.283*y-.76*t)+.78*cos(y*.437+.424*t);
}
inline double sunband(double x,double y,double t){
    double u=step(205.,209.29,t),a=shaft(y,t);
    double width=6.64+26.8*u,noise=press.n(.068*x+.01*t,.92*y+.25*t);
    double w=wavelet((x-a)/(width*(1.+.231*noise)));
    return sat((.392+.582*u)*w+u*.162*noise);
}
inline void wash(const View& v){
    bool first=v.shot==Shot::tremor,last=v.shot==Shot::regalia;
    const double t=v.t,air=step(179.,202.,t);
    auto white=[&](double x,double y){return wavelet((x+.41*y+41.+34.*sin(.008*y-.1*t))/178.);};
    const double d=v.span/page.w;
    int xunit=page.ss*3;
    for(int j=0;j<page.h;j+=page.ss){
        double y=v.top()+(j+.5*page.ss)*d;
        if(y<v.waterY(6400.)||y>v.waterY(-4500.))continue;
        Range r(v,y);if(r.flow<=0)continue;
        int a=max(0,int((r.west-v.left())/d)),b=min(page.w,int((r.east-v.left())/d)+1);
        if(a>=b)continue;
        double z=r.depth,baseline=.44-.085*sin(y*.047-.85*t)+.09*sin(.014*y+.22*t);
        double shimmer=sin(1.964*y-.88*t),finger=sin(.084*y+.78*t);
        for(int i=a;i<b;i+=xunit){
            int len=min(b-i,xunit);
            double x=v.left()+(i+.5*len)*d;
            double off=r.off(x),mask=r.wet(x);
            if(mask<.00001)continue;
            double pebbles=1.-step(39.,460.,off+55.*sin(.014*z)+11.*sin(.075*z));
            double swale=press.n(.0024*x+.0013*z-.052*t,.007*y+.128*t);
            double dip=press.n(.00061*x-.00078*z,.00063*z-.0035*t);
            double cloud=press.n(.011*x+.00073*z,.044*y-.19*t);
            double vein=press.n(.046*x-.037*y+.048*t,.192*y-.419*t);
            double valley=white(x,y);
            double water=sat(baseline+.222*dip+.219*swale+.082*cloud+.035*vein+.052*finger);
            C color=tint(0x225e68,0x5faaa0,water);
            color=tint(color,0x76ac87,sat(.17+.182*dip+.213*swale-.14*cloud));
            if(v.calf)color=tint(color,0x198c87,.22);
            color=tint(color,0xaccaae,.217*valley+.128*step(-125.,-647.,y));
            color=tint(color,headwater,r.far*.943);
            if(pebbles>0.)color=tint(color,gravel,.35*pebbles+.28*pebbles*water);
            if(off<100)color=tint(color,sand,.59*step(100.,8.,off));
            if(air>.0)color=tint(color,0xdec478,sat(air*(.049+.123*valley+.058*dip+.069*swale)));
            // In the two extreme details the cloud and branch in the water
            // cover more than the frame. Keep the light under the damselfly.
            if(first||last){
                double f=first?x:x+117.,u=first?y-74.:y-170.;
                double branch=press.n(.068*f+.041*u+.012*t,.173*u-.045*t);
                double drift=press.n(.126*f-.018*t,u*.491+.031*f-.149*t);
                double aa=press.n(.31*f+.164*u,u*1.79-.276*t);
                double s=wavelet((f+.56*u+(first?1.:19.)+2.91*branch)/8.);
                double valley=sat(.034+.478*s+.163*branch+.11*drift+.04*aa+.019*shimmer);
                color=first?tint(0x206365,0x9bc6a4,valley):tint(0x35736d,0xd1c682,valley+.046);
                if(first)color=tint(color,0xd4d59e,.228*wavelet((u+6+.34*f-2.*branch)/4.));
                if(last){
                    double sun=sunband(x,y,t);
                    double shoot=step(206.32,208.9,t);
                    C glow=tint(0xbb7c34,0xe8c169,sat(.46+.481*branch+.25*drift+.361*aa));
                    color=tint(color,glow,sun*(.811+.142*shoot));
                    color=tint(color,0xffdda1,sat((sun-.361)*(.55+.48*shoot+.14*aa)));
                }
            }
            int k=int(.5+mask*256.);
            for(int row=0;row<page.ss;row++){
                C* ptr=page.raster.data()+(j+row)*page.w+i;
                if(k==256)std::fill(ptr,ptr+len,color);
                else for(int l=0;l<len;l++)ptr[l]=over(ptr[l],color,k);
            }
        }
    }
}
// Clusters of short glancing touches, held in the water's coordinates. A
// drawing at several physical scales lets a full river and a palmful of it
// belong to the same hand. Each stroke breathes rather than translating.
inline void slip(P o,double span,double t,double key,double power,double light,int id){
    Dice d(id);Place station(o,span,.024*sin(key+.32*t)+.016*sin(.771*t+4.*key));
    double up=d.f(.016,.053), tilt=d.f(-.027,.024), round=d.f(.24,.49);
    auto p=[&](double u,double h){
       return P{u-.5,h+tilt*u+up*(sin((u-.25)*5.4+key+.64*t)+.28*sin(12.*u+.9*t+key))};
    };
    double q=d.f(.004,.016)*power;
    bool curled=d.p(.235);
    double bite=d.f(.23,.73);
    if(curled){
        Stroke h(p(0,0));h.B(p(.18,-.0075),p(round,-.062),p(.68,-.055),6)
          .B(p(.81,-.058),p(.86,.028),p(.973,.009),5)
          .Q(p(.77,.054),p(.53,.015),6).Q(p(.29,-.018),p(0,0),7);
        Opacity a(.31*power);paint(h,0x256764);
    }
    {
        Opacity shade((.3+.34*d.f())*power);
        blade(p(.005,0),p(.34,-up),p(1,-.011),q*1.63,0x185659);
        if(d.p(.41))blade(p(.601,.04),p(.807,.041),p(1.16,.05),q*.77,0x286463);
    }
    if(light>.0){
        Opacity white(min(1.,light*power));
        C c=d.p(.52)?waterPearl:0xa2d9bf;
        blade(p(.027,-.018),p(.27,-.016-up),p(.71,-.021),q*1.03,c);
        if(bite>.4)blade(p(.62,.022),p(.757,.03),p(1.054,.025),q*.715,c);
        if(curled){
            Stroke v(p(.21,-.038));v.Q(p(round,-.095),p(.71,-.061),7).Q(p(.85,-.004),p(1.,-.014),6);
            taper(v,c,q*.703,q*.24);
        }
        if(d.p(.256)){
            double s=d.f(.2,.79);
            ellipse(p(s,-.035),q*2.61,max(.002,q*.878),d.p(.4)?glint:frost);
            if(d.p(.49))ellipse(p(s-.141,-.028),q*.91,q*.54,frost);
        }
    }
}
inline void whispers(const View& v){
    if(v.top()>=v.waterY(-4500.)||v.bottom()<=v.waterY(6400.))return;
    const double t=v.t;
    for(double cell:{1.22,3.63,11.15,33.,100.,295.,883.}){
        double size=v.zoom()*cell;
        if(size<30||size>1180)continue;
        double body=between(size,30.,98.,334.,1180.);
        double frequency=v.shot==Shot::tremor?.187:v.shot==Shot::regalia?.22:.33;
        int i0=int(floor(v.left()/cell))-1,i1=int(ceil(v.right()/cell))+1;
        double dh=cell*.40;
        int j0=int(floor(max(v.top(),v.waterY(6400.))/dh))-1;
        int j1=int(ceil(min(v.bottom(),v.waterY(-4500.))/dh))+1;
        int salt=int(cell*333.);
        for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
            auto r=hash(unsigned(i)*67276459u+unsigned(j)*4257209u+unsigned(salt)*100187u);
            Dice g(r);
            if(!g.p(frequency))continue;
            double phase=g.f(0,tau),rot=g.f(.38,1.24);
            P p={(i+g.f(.04,.96)+.098*sin(phase+.39*t))*cell,(j+g.f(.071,.932)+.092*sin(phase+rot*t))*dh};
            if(!v.sees(p,cell*.74))continue;
            Range w(v,p.y);
            double wet=w.flow*step(.21*cell,.69*cell,w.off(p.x));
            if(wet<=.005)continue;
            double reach=g.f(.21,1.01)*(1.+.063*sin(t+phase));
            double live=sin(phase+t*rot+.4*sin(.416*t+phase*3.));
            double strong=body*wet*(.34+g.f(.11,.49)+.107*live);
            double light=sat(.6+.55*sin(phase+rot*t*.66)+g.f(-.17,.22));
            if(cell<3.3&&g.p(.71)){
                Opacity o(wet*body*sat(.33+.3*live));
                ellipse(p,reach*cell*.187,.0058*cell,g.p(.5)?waterPearl:darkSea);
            }else slip(p,reach*cell,t,phase,strong,light,r+40117);
        }
    }
}
}
