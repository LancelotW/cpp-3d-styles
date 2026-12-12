#pragma once
#include "riverline.hpp"
#include "vapour.hpp"

namespace shore::air {
struct Vault {
    double horizon,depth,sunlight;
    P sunpos;
    Vault(const View&v){
        horizon=v.waterY(v.calf?16300.:18770.);
        depth=abs(horizon)*.489+126.;
        sunlight=sun(v.t);
        sunpos={v.project(-14300.,0.,43400.).x,horizon-depth*.637};
    }
};
// The high silver sky. The wash fades to shell-yellow behind the ridges.
inline void height(const View&v,const Vault& h){
    double y=h.horizon,dh=h.depth;
    if(v.top()>y+45.)return;
    auto pigment=[&](double x,double y){
       double q=inc(h.horizon,h.horizon-h.depth,y);
       C upper=tint(0x568997,0x7d8592,h.sunlight);
       C milk=tint(0xbdd8bf,0xebbe91,h.sunlight);
       C lemon=tint(0xfbe4a2,0xf5b76c,h.sunlight);
       C c=col3(lemon,milk,upper,q,.53);
       if(q<.54)c=tint(c,0xfff2c8,.3*sq(sin(5.817*q)));
       if(v.calf)c=tint(c,0xc7e7cf,.301);
       double dx=(x-h.sunpos.x)/dh,dy=(y-h.sunpos.y)/dh;
       double dist=sqrt(dx*dx*.54+dy*dy);
       double hot=.42*step(1.2,.19,dist);
       return tint(c,0xffebb6,hot);
    };
    // The sky is one continuous graded sheet beneath small strokes of pigment.
    double left=v.left()-3,right=v.right()+3;
    double top=min(v.top()-3.,y-dh);
    int nx=18,ny=28;
    for(int j=0;j<ny;j++){
       double a=mix(top,y+56.,j/double(ny)),b=mix(top,y+56.,(j+1)/double(ny));
       if(a>v.bottom())break;if(b<v.top())continue;
       for(int i=0;i<nx;i++){
           double x=mix(left,right,i/double(nx)),z=mix(left,right,(i+1)/double(nx));
           swatch({x,a},{z,a},{z,b},{x,b},pigment(x,a),pigment(z,a),pigment(z,b),pigment(x,b));
       }
    }
    for(int k=0;k<282;k++){
        double x=v.center.x*.74+(rnd(k,98)-.5)*26500.;
        double a=rnd(k,77),b=rnd(k,11);
        double w=(.086+1.1*b*b)*dh,th=(.00067+.0021*rnd(k,32))*dh;
        P p={x,y-a*dh};
        if(!v.sees(p,w))continue;
        double r=th*sin(k*1.13+v.t*.31);
        Opacity vapour(.069+.095*rnd(k,71));blade(p-P{w*.5,0},p+P{.077*w,r},p+P{w*.5,th*.3},th,k%3?0xfffae0:0x516d70);
    }
    if(visible(h.sunpos,dh*.278)){
        Place helios(h.sunpos,dh*.107);
        for(int i=9;i>0;i--){Opacity air(.037);disk({},1.+i*.17,0xffe399);}
        disk({},1.039,0xffeeba,0x87f2d288,.029);
        disk({},.985,0xffefbf,0xbfdeac59,.014);
        for(int k=0;k<18;k++){
            double phase=(k*11.221),r=.09+.82*rnd(k,4);
            P p=el(phase,r);
            {Opacity veil(.096);blade(p-P{.084,0},p+P{.037,-.005},p+P{.233,0},.027,0xe2965d);}
        }
    }
}
inline void cloud(P p,double w,double h,int seed,double fraction){
    if(!bounds(p.x-w*1.43,p.y-2.3*h,p.x+1.52*w,p.y+1.5*h))return;
    Place wind(p,P{w,0},P{0,h});
    Dice roll(seed);
    C edge=tint(0xceb787,0x859e91,fraction),milk=tint(0xffedc2,0xe9eee0,fraction);
    C inner=tint(0xefd6a9,0xaccac1,fraction);
    // Crescent curls gather along the rising edge, unravel into two long,
    // fine tongues of wind at the other side.
    Stroke bank({-1.41,.17});
    bank.B({-1.001,.034},{-.975,-.138},{-.77,-.086})
        .B({-.711,-.402},{-.61,-.625},{-.512,-.46})
        .B({-.48,-.721},{-.417,-.81},{-.31,-.693})
        .B({-.254,-1.261},{-.033,-1.592},{.068,-.917})
        .B({.142,-1.17},{.203,-.77},{.218,-.64})
        .B({.34,-.853},{.445,-.763},{.517,-.404})
        .B({.809,-.467},{.943,-.022},{1.251,.024})
        .B({.701,.12},{.652,.306},{.198,.213})
        .Q({.221,.416},{.564,.517})
        .B({.069,.491},{-.533,.137},{-.722,.193})
        .Q({-1.063,.199},{-1.41,.17});
    double phi=seed*.1251;
    for(P& q:bank.p){
        double x=q.x,y=q.y;
        q.y=y*(.89+.19*cos(6.1*x+phi))+.138*sin(4.37*x+phi)+.013*cos(9.8*x+phi);
        q.x=x+.036*y*cos(2.9*x+.18*seed)+.014*sin(8.71*x+.199*seed);
    }
    double scale=1./sqrt(w*h);
    {Opacity veil(.59+.16*fraction);paint(bank,milk,edge,scale*h*.028);}
    {
        Opacity oval(.61);
        Stroke body;
        for(P q:bank.p)body.L({q.x*.97+.005,q.y*.786+.08});
        paint(body,inner);
    }
    for(int k=0;k<7;k++){
        double x=roll.f(-1.14,.89),t=roll.f(.09,.45),l=roll.f(.16,.81);
        double b=.13*sin(x*2.9);
        {Opacity cheek(.36);blade({x,t},{x+l*.47,t+b-.18},{x+l,t+.1},scale*h*roll.f(.02,.073),k%4?milk:edge);}
    }
    // A few bristles draw an open wave inside the cloud.
    if(screen(.07)>2){
       Opacity scroll(.72);
       double lift=bank.p[35].y;
       Stroke v({-.513,-.106});
       v.B({-.241,-.18},{-.257,lift*.76},{.017,lift*.69}).Q({.119,lift*.69},{.113,lift*.39}).Q({.075,lift*.21},{.006,lift*.33}).Q({-.04,lift*.42},{.01,lift*.542});
       taper(v,milk,scale*h*.024,scale*h*.061);
    }
}
inline void clouds(const View&v,const Vault& h){
   if(v.top()>h.horizon+.07*h.depth)return;
   int k=0;
   struct Tuft {double x,y,w,t;};
   static const Tuft bands[]={
      {-9700,.41,1820,155},{-7340,.89,2100,222},{-5630,.618,1190,123},
      {-4130,.346,1040,143},{-2670,.884,785,79},{-1740,.579,1350,166},
      {540,.35,1980,176},{2120,.685,1040,144},{3050,.777,1780,153},
      {5320,.262,1770,163},{6220,.614,1470,111},{7800,.867,1090,136},{9750,.45,1100,103},
      {-9260,.213,2930,127},{-2870,.187,1600,136},{3100,.155,1960,112}
   };
   for(auto fog:bands){
       ++k;
       double s=h.depth/2230.;
       double drift=(v.t-35.)*(2.8+1.85*rnd(k,867));
       double x=(fog.x+drift)*(.77+.23*s)+v.center.x*(.795-.028*sin(k*1.01));
       double y=h.horizon-h.depth*fog.y+.019*h.depth*sin(k*1.41+v.t*.026);
       if(k==9&&!v.calf)fanOfCloud({x,y},h.depth*.0721,v.t);
       else cloud({x,y},fog.w*pow(s,.7),fog.t*s,k*317,.36+.64*rnd(k,4));
   }
}
}
