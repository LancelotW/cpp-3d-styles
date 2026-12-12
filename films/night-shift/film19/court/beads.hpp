#pragma once
#include "splash.hpp"
namespace liquid {
// A drop is a minute inverted window. The dark line at one side is the
// brow of the hill, the pearl across it is a strip of sky, the little
// blocks of colour are the other court on the far side of the river.
inline void cabochon(P p,double r,double length,double angle,double neck,double squash=1.,int court=0,double time=0.){
    if(r<.001||!visible(p,r+length+1.))return;
    double pixels=screen(r);
    Place turn(p,r,angle);
    double a=length/r;
    Stroke form({-neck,-a});
    form.B({-.04-neck*.4,-a*.42-.172},{-1.053,-.613*squash},{-1.,.042*squash},14);
    form.B({-.966,.727*squash},{-.474,1.062*squash},{.013,1.029*squash},12);
    form.B({.64,1.03*squash},{1.076,.482*squash},{.943,-.118*squash},12);
    form.B({.863,-.76*squash},{.076+neck*.43,-a*.38-.21},{neck,-a},14);
    {Opacity o(.756);paint(form,0x347879,0x1e3b3d,.103);}
    {
        Clip outline(form);
        Place round({0,0},P{1.,0},P{0,squash});
        Opacity soft(.754);
        ellipse({-.151,.292},.78,.743,0x82bcae);
        ellipse({-.174,.52},.745,.533,0xbae1c3);
        Stroke river(P{-1.2,-.5});
        river.B({-.391,-.004},{.401,-.361},{1.19,-.877}).L({1.12,.208}).Q({-.01,.845},{-1.18,.314});
        paint(river,0x184a53);
        if(pixels>=12.){
            // A very small dark head and its bright, upside-down saddle.
            Place bank({.058+.049*sin(3.2*time),-.009},.613,.096,court>0);
            C cloth=court>0?cardinal:sapphire;
            ellipse({-.162,.123},.955,.532,0x4a392d);
            ellipse({.613,.145},.381,.342,0x583f35);
            blade({.847,.373},{1.142,.297},{1.317,-.134},.102,sugar);
            ribbon({.824,.262},{1.219,.064},{.713,-.448},{1.61,-.192},0x382b2d,.188);
            rect(-.958,-.317,1.153,.855,cloth);
            line({-.932,-.286},{.167,-.298},leaf,.124);
            rect(-.687,.448,.751,.105,old);
            for(int i=0;i<5;i++)disk({-.826+.221*i,.176},.046,leaf);
            line({-.269,.41},{-.172,.743},gold,.157);
            disk({.64,.107},.043,glint);
        }
        ribbon({-.938,.098},{-.623,.615},{-.136,.885},{.611,.749},0x65cbbb,.179);
        ribbon({-.937,.179},{-.601,.77},{.094,.942},{.611,.719},pearl,.075);
        ribbon({-.971,-.54},{-.524,-.242},{-.19,-.121},{.809,-.448},0x77dbc8,.059);
        if(a>1.){
           Stroke h({-.096,-a});h.B({-.166,-.581*a},{-.464,-.697},{-.771,-.267});
           taper(h,0xe0e6bd,.104,.175);
        }
    }
    blade({-.902,.145},{-.939,-.351},{-.354,-.793},.166,0xeefff7cf);
    ellipse({-.551,-.418},.244,.168,0xa3fffbe2,0,0,-.85);
    disk({-.327,-.764},.077,pearl);
    disk({.431,.633},.096,ivory);
    disk({.67,.412},.047,ivory);
    arc({.021,.042},{.88,0},{0,squash*.84},.85,1.77,0x72fff8ca,.062,16);
}
inline P lowerContour(const Pose& g){
    double u=.73,half=g.width(u)*.479;
    auto d=norm(g.trunk(u+.001)-g.trunk(u-.001));
    P p=g.trunk(u)+d.perp()*half;
    return p;
}
inline void release(const View& v,const Pair& pair){
    if(v.shot!=Shot::old||v.t<100.21||v.t>102.43)return;
    double t=v.t,breakup=101.55;
    auto root=lowerContour(pair.red);
    if(t<breakup){
        double bulge=step(100.21,101.27,t);
        double pinch=step(101.27,breakup,t);
        double r=bulge*(2.68-.36*pinch);
        double neck=1.96*bulge+3.10*pinch;
        cabochon(root+P{-.1,neck},r,neck+.74,.0,.63-.601*pinch,1.+.227*pinch,0,t);
    }else if(t<102.){
        double a=(t-breakup)/(102.-breakup);
        P attach=lowerContour(giants::pose(breakup,RED));
        P origin=attach+P{-.1,5.06};
        auto fall=[&](double u){return P{mix(origin.x,1.7,u),mix(origin.y,0.,u*u)};};
        P p=fall(a);
        double r=2.282-.073*sin(11.*a);
        double shape=1.+.18*sin(12.*a)*exp(-4.*a);
        if(a>.061){
            Opacity silver(step(.05,.711,a)*.83);
            auto h=path(a-.033,a,11,fall);
            taper(h,0x186269,.09,1.784);
            taper(h,0xf9f9de,.03,.811);
        }
        cabochon(p,r,r*(1.+.237*exp(-6.*a)),.0,.021,shape,0,t);
        if(a<.451){
            double r=(.328-.661*a);
            drop(root+P{.1,1.47+17.6*a*a},{0,123.*a},r);
        }
        if(p.y>-55.){
            Opacity reflection(.383);
            cabochon({p.x,-p.y},2.04,1.83,pi,.01,.85);
        }
    }else{
        double u=t-102.;
        double fountain=between(u,-.012,.071,.173,.343);
        if(fountain>0){
            P root{1.7,.116};
            double width=3.87+52.*u;
            P point{1.7-1.4*u,-9.66*fountain};
            ring(root,width,width*.308,u*17.,.997*fountain,628307);
            auto lift=[&](double a){
                return mix(root,point,a)+P{-.62*sin(pi*a),.0};
            };
            auto body=[&](double a){
                return (.171+1.42*sq(1.-a)+.145*sin(a*3.03))*fountain;
            };
            filament(lift,body,17,.94,.89*fountain);
            drop(point,{0,55.},fountain*.886,.11,.94);
        }
        for(int i=0;i<14;i++){
            Dice x(50843+i*87);
            double delta=u-x.f(.0,.079);if(delta<0.)continue;
            double rate=x.f(71.,159.);
            double h=(rate-464.*delta)*delta;
            if(h>=0.){
                double vx=x.f(-75.,75.);
                drop({1.7+vx*delta,-h},{vx,-rate+908.*delta},x.f(.18,.749)*step(0.,.93,h),1.,.83);
            }
        }
    }
}
}
