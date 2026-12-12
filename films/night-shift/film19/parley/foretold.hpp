#pragma once
#include "wash.hpp"

// At this height nothing is visible of the advancing columns except that
// which has come all the way over the water. These foreshortened standards
// have the same two devices as those carried above the men, an iris and
// the golden loops of pearls. The scarlet damselfly has her own colour.
namespace herald {
using namespace court;
constexpr C bronze=0x9fa4672e,edge=0x161b1a;
inline void ferrule(P p,double size,C tone=gold){
    Place unit(p,size);
    ellipse({0,-.11},.246,.121,ink);
    rect(-.274,-.105,.542,.228,bronze,ink,.047);
    ellipse({.0,.101},.274,.091,tone,ink,.024);
    line({-.139,-.094},{-.122,.071},glint,.057);
    line({.111,-.093},{.122,.046},umber,.035);
}
inline void spike(P tip,double scale,double angle,int index,C silk,C dull,double amplitude=1.){
    double t=timeL;
    Place stalk(tip+P{.201*sin(.863*t+index*.167),.11*cos(2.6*t+index*.063)},scale,angle+.009*amplitude*sin(t*1.477+index*2.47));
    C grip=tint(0x311923,dull,.17);
    line({0,-4.3},{0,-53},grip,.359);
    line({-.017,-4.35},{-.022,-51},tint(0x85573a,dull,.36),.162);
    line({-.081,-5.163},{-.092,-53},tint(leaf,dull,.55),.026);
    Stroke blade({0,0});blade.Q({.268,-1.46},{.66,-2.86}).Q({.78,-3.51},{.259,-3.82}).L({.139,-4.38})
          .L({-.17,-4.32}).Q({-.14,-3.91},{-.438,-3.74}).Q({-.951,-3.35},{-.598,-2.607}).Q({-.224,-1.39},{0,0});
    paint(blade,tint(0x3f6666,dull,.61),edge,.044);
    Stroke silver({.01,-.064});silver.Q({-.163,-1.40},{-.588,-2.969}).Q({-.753,-3.63},{-.066,-3.897});
    paint(silver,tint(0x5ad5dfe0,dull,.43));
    taper(Stroke({-.021,-3.905}).Q({-.09,-2.72},{0,-.17}),sugar,.053,.011);
    taper(Stroke({.144,-1.13}).Q({.602,-2.77},{.599,-3.17}),0xb7e5ce,.013,.056);
    ferrule({0,-4.256},1.18);ferrule({0,-4.66},.936,pearl);
    line({-.04,-4.857},{-.038,-5.974},silk,.41);
    for(int j=0;j<5;j++)line({-.213,-4.89-j*.217},{.168,-4.926-j*.217},j%2?gold:0x512421,j%2?.066:.03);
    ferrule({0,-6.03},.967);
    if(index%2==0){
        Place pennon({-.02,-4.391},1.,.11*sin(2.11*t+index));
        auto e=[&](double u){return P{1.96*u+.427*sin(6.*u-3.26*t+index)*u,-1.03*u+u*u*(1.72+.42*sin(t*2.+3.*index))};};
        Stroke silkband({-.018,.013});
        for(int k=0;k<=24;k++)silkband.L(e(k/24.)+P{0,.271-.093*k/24.});
        for(int k=23;k>=0;k--)silkband.L(e(k/24.)-P{0,.157});
        paint(silkband,silk,grip,.026);
        Stroke stitch(e(0));
        for(int k=1;k<=24;k++)stitch.L(e(k/24.)+P{0,.09});
        pen(stitch,leaf,.032);
    }
}
inline void flower(C seed,double radius,double time){
    Place medallion({0,0},radius,.021*sin(time));
    disk({0,0},1.021,0x59172a,leaf,.043);
    disk({0,0},.953,0x146155,gold,.036);
    for(int i=0;i<12;i++){
        Place at(P{},1.,tau*i/12.);
        blade({0,-.236},{.16,-.653},{.048,-.837},.196,0x689351,leaf,.016);
        Stroke petal({-.035,-.239});
        petal.Q({-.322,-.671},{-.013,-.923}).Q({.259,-.641},{.026,-.25});
        paint(petal,i%3==0?leaf:gold,0x8c532d,.01);
        blade({-.016,-.38},{-.06,-.611},{-.023,-.784},.061,i%3==0?pearl:0xa12c27);
        disk({.226,-.774},.035,pearl);
    }
    disk({0,0},.319,cardinal,gold,.044);disk({0,0},.188,leaf,umber,.019);disk({-.009,0},.112,lac,ivory,.023);
}
inline void pendant(bool red,P tip,double size,double inclination,int key){
    double t=timeL;
    Place start(tip+P{.308*sin(.821*t+key),.162*sin(t*1.96+.66*key)},size,inclination+.009*sin(t*1.4+key),red);
    C field=red?0xb01c28:0x16346d,light=red?0xed5025:0x2e65ab,deep=red?0x5d1120:0x0a2342;
    line({0,-2.1},{0,-59.},0x291413,.544);
    line({0,-2.1},{0,-59.},red?0xab4931:0x19657a,.414);
    line({.14,-2.1},{.14,-59.},gold,.089);
    for(int i=0;i<11;i++)ferrule({0,-23.57-3.41*i},1.12);
    for(int i=0;i<4;i++)ferrule({0,-3.91-4.62*i},1.43);
    P pin={.04,-4.21};
    double flutter=t*(red?2.79:2.52)+key*1.884;
    auto fold=[&](double u,double h){
        double scale=.14+.86*u;
        double a=sin(8.54*u-.22*h-flutter);
        double b=sin(14.04*u-.79*h-.62*flutter);
        double d=sin(5.59*u-2.71*h-flutter*.79);
        double L=16.46-(red?.43+.26*h:5.69*(1.-abs(2*h-1.)));
        return pin+P{u*L+.383*a*scale+.281*d*u,
           -11.61*h-.73*u+scale*(.919*a+.633*d+.24*b)+.51*sin(pi*u)};
    };
    auto band=[&](double lo,double hi,double a,double b,C color,C outline=0,double w=.046){
        Stroke s;
        int n=std::clamp(int(ceil((b-a)*110.)),2, 90);
        for(int i=0;i<=n;i++)s.L(fold(mix(a,b,i/double(n)),lo));
        for(int j=1;j<=12;j++)s.L(fold(b,mix(lo,hi,j/12.)));
        for(int i=n-1;i>=0;i--)s.L(fold(mix(a,b,i/double(n)),hi));
        for(int j=11;j>=0;j--)s.L(fold(a,mix(lo,hi,j/12.)));
        paint(s,color,outline,w);
    };
    band(0,1,0,1,field,edge,.069);
    for(int i=0;i<96;i++){
        double u=(i+.5)/96.;
        double tone=.53*sin(8.54*u-.715-flutter)+.23*sin(15.37*u+.03-.67*flutter)+.083*sin(26.52*u-.18-flutter);
        band(.003,.997,i/96.,(i+1.1)/96.,tint(field,tone<0?deep:light,abs(tone)));
    }
    for(int i=0;i<7;i++){
        double h=.111+i*.113;
        Stroke silk(fold(.017,h));
        for(int k=1;k<44;k++)silk.L(fold(.017+k*.021,h+.048*sin(k*.114+h*4.1)));
        Opacity veil(.39);taper(silk,i%2?light:deep,.048,.009);
    }
    for(double x:{.0,.884}){
        band(x+.002,x+.106,.003,.998,red?0x6e1b28:0x102348);
        band(x+.007,x+.026,.004,.997,leaf);
        band(x+.081,x+.091,.004,.997,leaf);
        for(int j=0;j<36;j++){
            P q=fold(.031+.0265*j,x+.056);
            disk(q,j%3?.083:.112,j%3?gold:pearl);
        }
    }
    band(.015,.985,.011,.039,leaf);band(.008,.991,.929,.947,gold);
    band(.002,.99,.966,.999,red?0xe6772f:0x178b8b);
    if(red){
        Place at(fold(.367,.474),P{.911,-.21*cos(flutter)},P{.155,.926});
        flower(0xbb3027,3.681,t);
        disk({-4.561,.054},.202,gold,lac,.038);
    }else{
        Place at(fold(.395,.504),1.,-.171*sin(flutter));
        for(int k=0;k<3;k++){
            Place axis({},1.,k*tau/3+.25);
            Stroke drop({-.465,-.519});
            drop.B({-2.92,-2.49},{.04,-4.23},{.825,-2.623}).Q({1.449,-1.562},{-.465,-.519});
            paint(drop,0x0f5b70,gold,.211);
            for(int i=0;i<23;i++){
                double a=tau*i/23.;
                P q={1.391*cos(a)-.204,-1.99+1.436*sin(a)};
                disk(q,.113,pearl,umber,.024);
            }
            blade({-.232,-.751},{.21,-1.27},{.011,-2.758},.431,leaf);
        }
        disk({0,0},.599,0x781f2a,gold,.172);disk({-.129,-.114},.153,pearl);
    }
    for(int i=0;i<20;i++){
        P e=fold(1.,(i+.261)/20.);
        P z=e+P{.749+.36*sin(2.86*t+i*.99),.211+.24*sin(2.33*t+i*.59)};
        taper(Stroke(e).Q(mix(e,z,.57)-P{0,.136},z),i%2?gold:sugar,.092,.022);
    }
    Stroke petal({0,0});
    petal.B({.13,-.976},{1.263,-1.71},{.482,-2.426}).Q({0,-2.921},{-.491,-2.426})
         .B({-1.171,-1.55},{-.11,-.88},{0,0});
    paint(petal,gilt,edge,.065);
    blade({0,-.352},{.091,-1.518},{.16,-2.447},.272,leaf);
    line({0,-2.545},{0,-3.74},old,.371);
    ferrule({0,-2.371},1.96);
    disk({0,-3.23},.434,field,gold,.16);disk({-.111,-3.08},.147,pearl);
    ferrule({0,-3.795},2.03);
}
inline void vision(const View& v){
    double t=v.t;
    for(int rank=0;rank<3;++rank)for(int i=-18;i<=18;i++){
        double x=2.944*i+(rank&1?1.4:.0)+.285*sin(i+rank*17.);
        int key=443+rank*153+i;
        double h=66.1+rank*2.18+abs(x)*.196+.83*sin(i*.577+rank*.376)+.29*sin(t*2.93+x*.21);
        if(x>-7.2&&x<3.)h-=3.67;
        double a=(x<0.?-.164:.135)+.06*sin(rank*.46+i*.96);
        C dull=rank<1?0x60978d:0x467477;
        spike({x,h},.54+.093*rank,a,key,x>0.?sapphire:madder,dull);
    }
    for(int i=-12;i<12;i++){
        double x=i*4.64+.224*sin(1.1*i);
        if(x>-8.&&x<2.2)continue;
        spike({x,76.2+sin(2.156*i)*1.36+.1*abs(x)},.974+.093*sin(5.*i),x<0.?-.104:.114,i+81,x>0.?sapphire:cardinal,0x315a61);
    }
    pendant(true,{-10.62,85.76},1.08,-.074,6);
    pendant(false,{9.62,86.88},1.103,.112,4);
    spike({5.62,83.12},1.32,.119,11,0x244b8a,0x305254);
    spike({-9.58,81.29},1.18,-.168,19,0xa32522,0x305254);
    spike({17.78,92.58},1.26,.102,7,0x254583,0x917865);
}
}
