#pragma once
#include "banners.hpp"
namespace muster {
using namespace ford;
inline void spearPoint(P top,int side,int d,bool small=false) {
    bool blue=side==BLUE;
    Place at(top,small?.713:1.);
    C iron=blue?0xbdd2cd:0xc1c4af,edge=blue?0x284564:0x463537;
    if(d<0){
        paint({{0,6},{-5,-7},{0,-28},{4,-8}},iron,edge,1.26);
        line({0,2},{0,-21},edge,.91);return;
    }
    Stroke head({.21,1.47});
    head.Q({-2.8,-4.71},{-4.16,-7.4},4)
     .Q({-1.93,-15.17},{.29,-27.14},6)
     .Q({2.96,-12.84},{4.58,-7.74},5)
     .Q({1.84,-3.74},{1.19,1.47},4);
    paint(head,iron,edge,.76);
    paint({{.21,.36},{-.22,-21.56},{-3.62,-7.35}},blue?0x607e86:0x737677);
    line({.21,.73},{.13,-23.6},0xf8dfdec9,.81);
    if(d>0) {
        jet({2.66,-6.17},{1.26,-9.38},{2.13,-11.61},edge,.43,.15);
        line({-2.97,-9.43},{-1.77,-15.33},pearl,.48);
        jet({.16,.82},{-3.13,-3.21},{-2.89,-6.56},edge,.48,.12);
    }
    line({-2.21,-1.01},{2.23,-1.01},edge,2.88);
    line({-1.93,-1.17},{2.23,-1.17},old,1.83);
}
inline void bulb(P top,int side,int d,bool spade=false) {
    bool redside=side==RED;
    Place at(top,1.);
    if(d<0){
        disk({0,-7},6.31,gilt);
        line({0,-7},{0,-21.4},gold,2.01);
    }else{
        C dark=redside?0x782d25:night;
        line({0,-14.4},{0,.4},dark,4.95);
        line({0,-14.2},{0,.3},leaf,3.45);
        if(spade){
            Stroke tip({-1.41,-4.67});
            tip.B({-14.46,-13.73},{-1.61,-15.74},{.24,-29.43},7)
                .B({2.27,-16.81},{13.21,-11.17},{1.44,-4.3},8);
            paint(tip,gold,goldink,.75);
            jet({.11,-6.44},{.9,-15.07},{.11,-23.57},glint,1.33,.19);
            blade({-4.73,-13.11},{-4.62,-8.04},{-1.61,-6.1},2.47,old);
            boss({.41,-10.76},2.18,dark,tea,d>=1);
        } else{
            boss({.06,-11.16},6.41,old,dark,d>=0);
            ellipse({.06,-10.93},3.92,5.41,gilt,tea,.61);
            ellipse({.39,-10.03},1.87,3.38,electrum);
            line({-2.4,-16.8},{2.43,-16.8},tea,2.61);
            line({-2.41,-16.87},{2.41,-16.87},leaf,1.61);
            paint({{-.23,-26.48},{-2.42,-18.17},{2.61,-18.34}},gilt,goldink,.61);
        }
        for(int i=0;i<2;i++){
            double y=-3.38+i*3.91;
            line({-3.04,y},{3.11,y},walnut,2.81);
            line({-2.89,y-.17},{3.18,y-.17},gold,1.67);
        }
        if(d>=1) {
            for(int i=-2;i<=2;i++)
                disk({i*1.06,-2.11},.39,glint);
            disk({-.81,-23.27},.44,pearl);
        }
    }
}
// A carrying frame has room at the bottom for the ferrule to bump the
// ground. Setting the point here also keeps all its bands above the fist.
inline void shaft(P top,double len,int side,int d,bool heavy) {
    bool redside=side==RED;
    C edge=redside?0x492525:0x252335;
    if(d<0){
        line(top,top+P{0,len},edge,heavy?4.31:2.27);
        line(top,top+P{0,18},gilt,3.41);
        return;
    }
    double w=heavy?4.14:3.16;
    Place post(top);
    line({.1,0},{0,len},edge,w+1.1);
    line({0,.11},{0,len},redside?0x8b4025:0x633532,w-.22);
    line({-.57,2.32},{-.54,len-2.59},redside?0xe39840:0xddad69,.79);
    for(double k:{0.,7.85,len*.39,len*.65,len-7.73}){
        double r=(heavy?.61:.31)+w*.5;
        if(!visible({0,k},11.))continue;
        line({0,k+.68},{0,k+4.46},edge,r*1.88);
        line({0,k+1.36},{0,k+3.91},heavy?old:lead,r*1.73);
        line({-r,k+.19},{r,k+.19},heavy?leaf:lead,1.);
        line({-r,k+5.19},{r,k+5.19},gilt,1.41);
        if(d>=1){
            for(int i=0;i<2;i++){
                line({-.72+i*.81,k+.16},{-1.21+i*.81,k+4.91},i?glint:tea,.39);
            }
            line({-r,k-.6},{r,k-.6},walnut,.38);
            line({-r,k+5.98},{r,k+5.98},walnut,.39);
        }
    }
    if(d&&heavy){
        for(double y=15.;y<len-12.;y+=4.75) {
            if(!visible({0,y},4.12))continue;
            line({-1.63,y},{1.52,y+1.19},0x8c5528,.52);
            line({-1.62,y+.92},{1.47,y+2.16},gilt,.39);
            disk({.71,y+3.36},.37,gold);
        }
    }
}
// The white shade, its iron spreaders, an imperfect repair with red thread
// and several loose ends. Its crooked pitch is separate from the grip.
inline void shadeTop(int seed,double t,double turn,int d,bool oldOne=false) {
    bool coarse=d<=0;
    double rad=oldOne?79.7:73.24;
    double swell=sin(t*4.1+seed*.84);
    double rise=oldOne?.155:.033;
    Place lean(P{0,-7},1.,turn+rise+.025*swell);
    auto rim=[&](double u){
        double x=(u*2.-1.)*rad;
        return P{x,7.1+sqrt(max(0.,1.-sq(x/rad)))*(9.4+swell*1.26)
                 +1.3*sin(u*tau+seed)+.96*cos(t*4+u*5.)};
    };
    auto crown=[&](double u){
        return P{(u*2.-1.)*6.16,-23.61+1.41*sin(pi*u)};
    };
    constexpr int n=8;
    P hinge={0,7};
    ellipse({0,8.61},rad,10.41,0xaa7646,walnut,.71);
    if(d>0){
        for(int j=0;j<=n;j++){
            P a=rim(double(j)/n);
            line(hinge,a,walnut,1.51);
            line(hinge+P{0,-.41},a+P{0,-.08},gold,.68);
        }
    }
    for(int j=0;j<n;j++){
        double u=j/double(n),v=(j+1.)/n;
        P p=crown(u),q=crown(v),r=rim(v),s=rim(u);
        P a=mix(p,s,.64)+P{(u-.5)*8.64,-12.32+.63*swell};
        P b=mix(q,r,.64)+P{(v-.5)*8.74,-12.32+.63*swell};
        P sag=(s+r)*.5+P{-.91,4.86+.6*sin(t*4.19+j)};
        Stroke panel(p);
        panel.Q(a,s,coarse?3:8).Q(sag,r,coarse?3:8).Q(b,q,coarse?3:8);
        C base=tint(oldOne?ivory:0xfadc87,j%2?0xd6c183:0xfff7d8,.17+.13*sin(swell*.81+j));
        paint(panel,base,0x8a5531,.58);
        if(d>0){
            auto L=[&](double f,double e){return mix(quad(p,a,s,e),quad(q,b,r,e),f);};
            blade(L(.15,.12),L(.22,.61)+P{.3,-1.1},L(.12,.986),2.5,0xd3b780);
            blade(L(.66,.097),L(.48,.54)+P{0,.81},L(.67,.981),2.87,oldOne?0xfff8df:0xffeb9b);
            for(int k=0;k<3;k++){
                double w=.82+.045*k;
                jet(L(.01,w),L(.46,w)+P{.1,1.86},L(.989,w),k==1?0x984322:leaf,k==1?.69:.98,.53);
            }
            jet(p,a,s,0xfbf3bc,1.13,.31);
            for(int k=0;k<6;k++){
                double x=(k+.47)/6.;
                disk(L(x,.779),k%2?.39:.62,k%2?0xad502a:old);
            }
            if(oldOne&&j==5){
                Stroke patch(L(.16,.58));patch.L(L(.46,.48)).L(L(.73,.64)).L(L(.55,.74));
                paint(patch,0xead7a8,0xa86b40,.4);
                for(int h=0;h<5;h++){
                    double f=h/5.;
                    line(mix(patch.p[0],patch.p[1],f)+P{-.26,-.83},mix(patch.p[0],patch.p[1],f)+P{.64,.75},madder,.44);
                }
            }
        }
        double wing=sin(t*5.27+1.21*j+seed);
        P rise1=s+P{-.94+wing,4.71},rise2=r+P{.48+wing,4.47};
        Stroke fringe(s);fringe.Q(sag,r,6).L(rise2);
        if(oldOne&&(j==2||j==6)) {
            fringe.L(mix(rise2,rise1,.19)+P{2.24*wing,4.44}).L(mix(s,r,.61)+P{.58,4.11})
                .L(mix(s,r,.54)+P{wing,12.32}).L(mix(s,r,.39)+P{2.41*wing,3.33})
                .L(mix(s,r,.35)+P{wing,8.73}).L(rise1);
        }else fringe.Q(mix(rise1,rise2,.44)+P{.92,9.77+1.75*wing},rise1,7);
        paint(fringe,oldOne?0xf7e3af:0xdf8039,tea,.64);
        if(!coarse){
            jet(s+P{.21,2.44},sag+P{0,1.09},r+P{.46,2.16},old,1.36,.81);
            for(int k=1;k<5;k++){
                P b=quad(s,sag,r,k/5.)+P{0,3.5};
                disk(b,.47,oldOne?0xb47237:gold);
            }
        }
    }
    if(d>=0)for(int j=0;j<=n;j++){
        P c=rim(double(j)/n)+P{.07,5.38};
        double wind=.27*sin(t*4.91+j*.67+seed)+.185;
        if(j==2&&oldOne){
            jet(c,c+P{-1.81,7.41},c+P{-5.76,.16*wind+13.84},tea,.77,.16);
        }else{
            boss(c,1.66,gilt,tea,d>1);
            if(!(j%2))tassel(c+P{0,1.07},j==6&&oldOne?5.8:8.23,oldOne?0xbe4425:0xeab03d,wind,d>1,j);
        }
    }
    ellipse({.14,-23.14},7.83,3.16,gold,walnut,.65);
    ellipse({.13,-25.58},5.16,2.47,old,tea,.61);
    {Place finial(P{.18,-26.73},.69);bulb({0.,0.},RED,d);}
    if(oldOne&&d>0){
        P top={1,-33.37};
        quill(top,top+P{-9.,-8.},top+P{-19.,5.38*swell},top+P{-24.15,6.61+3.34*swell},0xb93424,2.91,.37);
    }
}
} // namespace muster
