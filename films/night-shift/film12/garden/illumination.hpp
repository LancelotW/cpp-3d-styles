#pragma once
#include "chase.hpp"
namespace album {
// The motifs are drawn as separate dabs, slips and fillets. The same few
// gestures belong to a mason's tile, the front of a robe and a garden bed.
inline C pick(const C* t,int n,int i){return t[(i%n+n)%n];}
inline P bez(P a,P b,P c,P d,double u){
   double v=1-u;return a*(v*v*v)+b*(3*v*v*u)+c*(3*v*u*u)+d*(u*u*u);
}
inline Stroke box(double x,double y,double w,double h){
    return {{x,y},{x+w,y},{x+w,y+h},{x,y+h}};
}
inline void diamond(P p,double rx,double ry,C f,C e=0,double k=.68){
    paint({{p.x-rx,p.y},{p.x,p.y-ry},{p.x+rx,p.y},{p.x,p.y+ry}},f,e,k);
}
inline void star(P p,double r,int n,double waist,C f,C e=0,double w=.5,double a=-pi*.5){
    Stroke h;
    for(int j=0;j<2*n;j++)h.L(p+vec(a+j*pi/n)*(r*(j%2?waist:1.)));
    paint(h,f,e,w);
}
inline void floret(P p,double r,C petal,C heart,int n=6,C e=0,double angle=0){
    if(!visible(p,r+1))return;
    if(screen(r)<1.65){disk(p,r*.84,petal);return;}
    double u=r*(n<6?.38:.327);
    if(e)for(int j=0;j<n;j++)disk(p+vec(angle+tau*j/n)*(r-u),u+min(.4,.069*r),e);
    for(int j=0;j<n;j++)disk(p+vec(angle+tau*j/n)*(r-u),u,petal);
    disk(p,.28*r,heart);
}
inline void scroll(P p,double r,double phi,double h,C m,double w=.58,int n=20){
    if(!visible(p,r+w))return;
    Stroke s;
    for(int j=0;j<=n;j++){
       double u=j/double(n);s.L(p+vec(phi+h*u)*(r*(1.-.90*u)));
    }
    pen(s,m,w);
}
inline void almond(P p,double l,double w,double a,C f,C e=0,double weight=.5){
    P n=vec(a)*l;
    blade(p-n,p,p+n,2*w,f,e,weight);
}
inline void lancet(P a,P u,P v,C f,C e,double weight=.49){
    Stroke h(a);h.B(a+u*.25+v*.36,a+u*.57+v*.97,a+u,6)
    .B(a+u*.56-v*.38,a+u*.17-v*.53,a,6);
    paint(h,f,e,weight);
}
inline void lotus(P o,double r,double angle,C petal,C accent,C edge=ink,bool rich=true){
    if(!visible(o,1.3*r))return;
    Place b(o,r,angle);
    for(int side:{-1,1}){
        Place l({0,0},1,0,side<0);
        Stroke h({0,.52});h.B({.13,.36},{.02,.04},{.55,-.24}).B({.52,.01},{.85,.08},{.96,-.24}).B({1.1,.04},{.92,.49},{.56,.51}).Q({.73,.68},{.83,.68}).Q({.32,.78},{0,.52});
        paint(h,accent,edge,.04);
        if(rich){pen(Stroke({.04,.54}).Q({.3,.37},{.37,.31}).Q({.67,.15},{.85,.16}),leaf,.04);
           disk({.72,.30},.045,white);}
        Stroke u({.04,.29});u.B({.22,-.11},{.39,-.20},{.56,-.49}).Q({.6,-.23},{.82,-.24}).B({.65,.05},{.43,.2},{.09,.36});
        paint(u,petal,edge,.035);
    }
    Stroke h({0,.44});h.B({-.18,.35},{-.44,.19},{-.4,-.18}).Q({-.35,-.45},{0,-.93}).Q({.35,-.45},{.4,-.18}).B({.44,.19},{.18,.35},{0,.44});
    paint(h,petal,edge,.05);
    if(rich){
       Stroke h2({0,.29});h2.B({-.26,.10},{-.3,-.09},{0,-.58}).B({.32,-.12},{.24,.1},{0,.29});
       paint(h2,accent,edge,.029);disk({0,-.10},.095,leaf);
       disk({0,-1.02},.045,leaf);
       for(int i:{-1,1})for(int k=0;k<3;k++)disk({i*(.69+.09*k),-.48-.12*k},.043,gold);
    } else diamond({0,-.08},.15,.38,accent);
    disk({0,.45},.11,gold,edge,.03);
}
inline void roseWindow(P p,double r,C tiles,C trim=gold,C center=ivory,int n=8,double phase=0){
    if(!visible(p,1.1*r))return;
    Place local(p,r,phase);
    bool fine=screen(1)>11;
    if(fine){
        star({0,0},1.,n,.53,shade(tiles,.81),trim,.047);
        for(int i=0;i<n;i++){
            auto u=vec(i*tau/n-pi*.5);
            P v=u.perp();
            Stroke h(u*.08);h.Q(u*.42+v*.30,u*.79,5).Q(u*.42-v*.30,u*.08,5);paint(h,i%2?tiles:shade(tiles,1.27),trim,.032);
            if(screen(1)>19)line(u*.32,u*.63,trim,.033);
            if(i%2==0)disk(u*.85,.037,glint);
        }
    }else star({0,0},.94,n,.6,tiles,trim,.093);
    disk({0,0},.23,trim,ink,.026);
    disk({0,0},.125,center);
}
// Undulating rumi stems, paired young leaves and opposed flowers
inline void arabesque(P a,P b,double h,C veil,C linecol,C blossom,C shadecol,int seed=0){
    P d=b-a;double L=length(d);if(L<1||h<.5)return;
    Place space(a,1,atan2(d.y,d.x));if(!bounds(0,-h*.62,L,h*.62))return;
    if(veil)rect(0,-h*.5,L,h,veil,ink,.62);
    int n=max(1,int(.5+L/(h*1.19)));
    double w=L/n;
    for(int i=0;i<n;i++){
        if(!bounds(i*w-w*.4,-h*.63,(i+1.5)*w,h*.63))continue;
        Place k({i*w,0},{w,0},{0,(i%2?1:-1)*h});
        ribbon({0,0},{.34,-.53},{.65,-.53},{1,0},linecol,.029);
        ribbon({0,0},{.34,.53},{.65,.53},{1,0},linecol,.021);
        for(int j:{-1,1}){
            Place jn({.5,0},1,0,j<0);
            blade({-.085,-.316},{-.217,-.139},{-.336,-.17},.103,shadecol,linecol,.011);
            blade({-.02,.36},{-.24,.17},{-.31,.22},.083,shadecol);
            if(screen(1)>13)scroll({-.31,.056},.135,-1.44,5.15,linecol,.023,11);
        }
        if((i+seed)%2){
           lotus({.5,.0},.315,pi,blossom,shadecol,linecol,screen(1)>25);
        }else{
            floret({.5,0},.241,blossom,linecol,6,0,.24);
            disk({.5,0},.12,shadecol,linecol,.018);
        }
        diamond({0,0},.083,.146,linecol);
    }
    if(veil){line({0,-.453*h},{L,-.453*h},linecol,.024*h);line({0,.453*h},{L,.453*h},linecol,.024*h);}
}
inline void band(P a,P b,double h,C field,C detail,C inset,int kind=0){
    double L=length(b-a);if(L<.15||h<.02)return;
    Place k(a,1,atan2(b.y-a.y,b.x-a.x));if(!bounds(-.5,-h*.57,L+.5,h*.57))return;
    rect(0,-h*.5,L,h,field,ink,min(.68,.09*h));
    for(int side:{-1,1})line({0,side*h*.413},{L,side*h*.413},detail,min(1.55,h*.048));
    double mul[]={1.,.52,1.62,.64,1.27};int n=max(1,int(.5+L/(h*mul[kind%5])));double w=L/n;
    for(int j=0;j<n;j++){
        double x=(j+.5)*w;
        if(!visible({x,0},h*1.2))continue;
        Place unit({x,0},{w,0},{0,h});
        if(kind==0){
            paint({{-.56,0},{0,-.36},{.56,0},{0,.36}},j%2?inset:shade(field,1.1),detail,.045);
            diamond({0,0},.214,.20,detail);disk({0,0},.078,inset);
        }else if(kind==1){
            double sign=(j&1)?1:-1;
            paint({{-.55,.35*sign},{0,-.34*sign},{.55,.35*sign}},j%2?inset:detail);
        }else if(kind==2){
            star({0,0},.36,8,.718,j%2?inset:field,detail,.032);
            star({0,0},.22,8,.523,j%2?detail:inset);
            disk({0,0},.066,detail);
            diamond({.5,0},.113,.236,inset,detail,.035);
        }else if(kind==3){
            ellipse({0,0},.32,.219,detail);
            ellipse({-.01,-.06},.14,.081,inset);
        }else{
            pen(Stroke({-.5,.12}).L({-.15,.12}).L({-.15,-.27}).L({.25,-.27}).L({.25,.30}).L({-.34,.30}).L({-.34,-.09}).L({-.5,-.09}),detail,.094);
            line({-.13,.12},{.08,.12},inset,.09);line({.43,-.29},{.43,.115},inset,.088);
        }
    }
}
inline void girih(P p,double k,int style=0,double phase=0){
    if(!visible(p,k*1.1))return;
    Place h(p,k,phase);
    constexpr C field[]={lapis,turquoise,0x246988,indigo,0x207a79,0x385ba0};
    C a=field[style%6],b=field[(style+3)%6];
    bool big=screen(1)>.0;
    star({0,0},.98,8,.763,a,ivory,.041);
    star({0,0},.84,8,.757,b,night,.027);
    for(int j=0;j<8;j++){
       P u=vec(j*pi*.25),v=u.perp();
       paint({u*.87,u*.635+v*.145,u*.37,u*.635-v*.145},j%2?turquoise:lapis,j&1?glint:ivory,.027);
       if(screen(1)>12)disk(u*.67,.052,gold);
    }
    star({0,0},.53,8,.757,indigo,leaf,.045);
    if(big)floret({0,0},.344,(style%2?ivory:jade),gold,8);
}
inline void lattice(double x,double y,double w,double h,double d,C bg,C tintA,C tintB,C cord,int kind=0,int seed=0){
    if(w<1||h<1||!bounds(x,y,x+w,y+h))return;
    Clip clip(box(x,y,w,h));
    if(bg)rect(x,y,w,h,bg);
    double tw=w/max(1.,round(w/d)),th=tw*(kind==2?.84:1.);
    int n=ceil(w/tw),m=ceil(h/th);
    P lo=br.inv({0.,double(page.top)}),hi=br.inv({double(page.w),double(page.bot)});
    int x0=0,x1=n,y0=0,y1=m;
    if(abs(br.r.y)+abs(br.d.x)<.0000001){
       x0=max(x0,int(floor((min(lo.x,hi.x)-x)/tw-2)));x1=min(x1,int(ceil((max(lo.x,hi.x)-x)/tw+2)));
       y0=max(y0,int(floor((min(lo.y,hi.y)-y)/th-2)));y1=min(y1,int(ceil((max(lo.y,hi.y)-y)/th+2)));
    }
    for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
        P p={x+i*tw,y+j*th};if(!visible(p,d*1.4))continue;
        Place q(p,{tw,0},{0,th});int r=(i+j+seed)&1;
        C fa=shade(tintA,.94+.11*rnd(i,j,seed)),fb=shade(tintB,.96+.08*rnd(i,j,seed+1));
        if(kind==0){
           constexpr double f=.20710678;
           paint({{f,0},{.5,0},{.5,f},{1.-f,.5},{.5,1.-f},{.5,1},{f,1},{0,.5}},fa,cord,.018);
           paint({{0,.294},{.294,0},{.706,0},{1,.294},{1,.706},{.706,1},{.294,1},{0,.706}},r?fa:fb,cord,.023);
           girih({.50,.5},.458,((i*137+j*43+seed)%6+6)%6,(i+j%2)*pi*.125);
           diamond({0,0},.185,.185,fb,cord,.023);
        }else if(kind==1){
           for(double phi:{0.,pi*.5,pi,1.5*pi}){
             Place h({.5,.5},1,phi);
             paint({{-.5,-.50},{-.206,-.50},{0,-.292},{.206,-.50},{.50,-.50},{.29,-.292},{0,-.292},{-.29,-.292}},r?fa:fb,cord,.022);
           }
           star({.5,.5},.507,8,.592,r?fa:fb,cord,.027);
           star({.5,.5},.315,8,.60,r?fb:fa,cord,.028);
           diamond({.5,.5},.107,.107,cord);
           diamond({0,0},.182,.182,r?fb:fa,cord,.028);
        }else if(kind==2){
           double w=.047;
           auto c1=Stroke({0,0}).L({.5,.50}).L({1,0});
           auto c2=Stroke({0,1}).L({.5,.50}).L({1,1});
           for(auto&e:{c1,c2}){pen(e,tintA,w*2);pen(e,cord,w*.74);}
           star({.5,.5},.319,8,.58,tintB,tintA,.068);
           star({.5,.5},.292,8,.64,0,cord,.032);
           diamond({.5,.5},.091,.116,tintA);disk({0,0},.083,tintA,cord,.034);
        }else if(kind==3){
           diamond({.5,.5},.5,.5,r?fa:fb,cord,.019);
           if(!r)floret({.5,.5},.19,cord,fb,4,0,pi*.25);
        }else{
           paint({{0,0},{1,0},{1,1},{0,1}},r?fa:fb,cord,.015);
           if(r)star({.5,.5},.337,8,.63,fb,cord,.022);
           if(!r)diamond({.5,.5},.187,.187,fa);
        }
    }
}
}
