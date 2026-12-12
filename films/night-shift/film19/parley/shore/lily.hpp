#pragma once
#include "landing.hpp"
#include "pad.hpp"
namespace shore {
inline Stroke seat(double t){
   P h=perch(t),u=vec(perchAngle(t));
   P s=h-u*.93,e=h+u*.87;
   Stroke reed({-9.04,86.45});
   reed.B({-6.7,81.48},s-u*4.56,s,36).L(e).Q(e+u*.94,e+P{1.6,.165},12);
   return reed;
}
inline void cutReed(double t){
    auto stalk=seat(t);
    taper(stalk,0x2f4428,.324,.056);
    taper(offset(stalk,{-.017,-.008}),0x839b3e,.255,.031);
    taper(offset(stalk,{-.042,-.019}),0xcdcf6a,.104,.012);
    taper(offset(stalk,{-.06,-.034}),0xf8e592,.033,.002);
    // A joint just under the oldest leaf. The veins break into short green threads.
    for(int marker:{11,24}){
        P p=stalk.p[marker],u=(stalk.p[marker+1]-stalk.p[marker-1]).unit(),n=u.perp();
        Place joint(p,u,n);
        double r=marker==24?.088:.12;
        for(int i=0;i<3;i++){
            double x=.024*i;
            ribbon({x,-r},{x+.11,-.6*r},{x+.068,.6*r},{x+.006,r},i==0?0x4e4228:(i==1?0xc8c356:0xf9e79f),.025);
        }
        if(marker==24)blade({.03,-.06},{.28,-.053},{.389,-.121},.027,0x9e7829,0x624825,.009);
    }
    for(int k=3;k<=33;k++) {
        P p=mix(stalk.p[k],stalk.p[k+1],rnd(k));
        P u=(stalk.p[k+1]-stalk.p[k]).unit(),n=u.perp();
        P base=p-n*(.13-.0018*k);
        line(base,base+u*.074-n*(.022+.036*rnd(k,18)),k%2?0xffdf85:0xefe787,.0071);
    }
    P end=stalk.p.back();
    line(end,end+P{.044,.026},0x753425,.046);
    line(end+P{-.056,-.044},end+P{.038,.029},0xf4d786,.017);
}
struct Blossom {
    const View& v;P calyx,water;double turn;
    void paintFlower()const{
       Stroke strong(water);
       strong.B(water+P{.348,-.65},calyx+P{-.08,1.36},calyx+P{-.053,.087});
       taper(strong,stalkInk,.45,.737);
       taper(offset(strong,{-.034,-.009}),0x6e873d,.314,.54);
       taper(offset(strong,{-.106,-.017}),0xb3b648,.149,.197);
       taper(offset(strong,{-.139,-.016}),0xefdd87,.046,.069);
       nymphaea::bloom(v,calyx,1.01,-.092+turn);
    }
    void shadow()const{
       Place shade(water);
       double tt=v.t;
       for(int k=0;k<4;k++){
          Stroke border;double z=k*.111;
          for(int j=0;j<=71;j++){
             double a=tau*j/71.,f=.96-.065*k+.072*sin(a*6.+.1)+.049*cos(a*9.+.7);
             double flex=.084*sin(a*9.+2*tt)+.072*sin(a*4.-.8*tt);
             border.L({2.265+f*6.08*cos(a)+z+.16*sin(a*5.-tt),.027+(.98-.132*k)*f*sin(a)+flex});
          }
          {Opacity o(.11+.006*k);paint(border,0x164044);}
       }
       {
          Opacity dim(.54);
          blade({-1.41,.013},{-.12,.391},{2.162,.116},.396,0x183d3d);
          blade({-1.73,-.08},{-.62,.25},{1.14,.023},.114,0x1c4746);
       }
    }
    void reflection()const{
       // Make this frame's little flower on clean paper for its inverted image,
       // including the stem under the head. Refract it through an uneven meniscus.
       if(!bounds(-13.,87.07,10.,96.))return;
       static Ground reflected{};
       constexpr double k=35.;
       constexpr int w=22*int(k),h=16*int(k);
       {
           std::swap(page,reflected);
           if(page.w!=w||page.h!=h)page.create(w,h,1);
           page.px=1.;page.flood(0);
           {Place stage(Brush{{13.*k,-73.*k},{k,0},{0,k},k});paintFlower();}
           std::swap(page,reflected);
       }
       double t=v.t, tremor=step(1.875,5.04,t);
       P a=br({-13.,water.y-.018}),b=br({10.,96.});
       int top=max(page.top,int(a.y)),bot=min(page.bot,int(b.y)+1);
       for(int j=top;j<bot;j++){
          int lo=max(page.left[j],int(a.x)),hi=min(page.right[j],int(ceil(b.x)));
          if(lo>=hi)continue;
          P first=br.inv({lo+.5,j+.5});
          double y=first.y-water.y,x=first.x;
          double ripple=sin(3.42*y-1.94*t)+.54*sin(9.17*y+2.31*t-.63);
          double shift=.13*step(0.,1.,y)*sin(6.91*y+t*4.34);
          double gust=.45*tremor*step(.051,1.12,y);
          double warp=(.065+gust)*sin(15.76*y+13.48*t);
          double u=(.053+.024*y+gust)*(ripple+warp);
          double z=water.y-y*1.24+.072*ripple+warp;
          double alpha=.51-.22*step(.35,6.71,y)+.07*sin(5.93*y+t*3.12);
          double dx=1./br.r.x;
          double slope=.058*sin(7.1*y+1.17*t);
          C* row=page.raster.data()+j*page.w;
          for(int i=lo;i<hi;i++,x+=dx){
             double wiggle=sin(.94*x+7.15*y+1.63*t);
             double ry=z+.05*(x+2.5)*slope+(.08+gust*.63)*wiggle;
             double rx=x+u+.039*wiggle-.18*shift-.027*y;
             int ix=int((rx+13.)*k),iy=int((ry-73.)*k);
             if(unsigned(ix)>=w||unsigned(iy)>=h)continue;
             C c=reflected.raster[iy*w+ix];if(!c)continue;
             C reflect=over(0x0d4548,c&0xffffff,197);
             row[i]=over(row[i],reflect,int(255*alpha));
          }
       }
    }
    void ring()const{
       double t=v.t;
       Place glaze(water);
       double ripple=step(.9,4.78,t);
       for(int i=0;i<6;i++){
           double f=fract(t*.197+.164*i),size=.61+f*3.54;
           Opacity o((.32+.41*ripple)*(.62+.38*cos(tau*(f-.48)))*step(.015,.14,f)*step(.99,.719,f));
           double phase=.18+.12*sin(i*10.+t*1.32);
           arc({.14,.02},{size,0},{-.19,.143*size},phase+.26,rnd(i)*.85+phase+1.32,i%2?0x619a8c:0xdde0ad,.014+.022*(1-f),24);
           if(i%2)arc({-.07,-.09},{size,0},{-.19,.143*size},2.79,3.44,0x9db59d,.028,12);
       }
       {
           Opacity gloss(.77);
           arc({0,.025},{.565,0},{0,.125},.22,pi-.24,0xf3e7bd,.035,14);
           arc({.02,.029},{.526,0},{0,.156},1.5,pi-.68,0x40776e,.028,12);
           paint(Stroke({-.437,.01}).Q({.019,.142},{.779,.02}).Q({-.01,.313},{-.437,.01}),0x8cbb9d);
       }
       for(int j=0;j<34;j++){
           double y=.17+5.64*rnd(j,923);
           double ang=1.8*t+j*59.27;
           double x=(rnd(j,53)-.5)*(12.-y*.65)+cos(ang)*(.15+ripple*.3)+.87;
           double len=.1+1.69*rnd(j,34);
           C c=col3(0x2f6969,0x699e83,0xffefb3,rnd(j,38));
           Opacity o(.21+.42*rnd(j,24));
           blade({x,y},{x+.4*len,y-.071},{x+len,y},.011+.044*rnd(j,7),c);
       }
    }
};
inline void petalAfloat(P p,double w,double roll,int dye){
   if(!visible(p,2*w))return;
   Place drift(p,w,roll);
   Stroke v({-.84,.029});
   v.B({-.67,-.14},{-.33,-.37},{.2,-.283}).Q({.91,-.21},{1.,.017}).Q({.15,.263},{-.67,.174}).Q({-.92,.14},{-.84,.029});
   {Opacity shade(.51);paint(offset(v,{.12,.154}),0x194244);}
   paint(v,dye?0xe39a90:0xffecd5,0x8c493e,.029);
   paint(Stroke({-.84,.029}).Q({-.22,-.046},{.91,.022}).Q({-.71,.297},{-.84,.029}),dye?0xbc5961:0xe1b492);
   ribbon({-.58,-.084},{-.25,-.29},{.58,-.225},{.92,-.011},0xffe2bf,.043);
   ribbon({-.75,.078},{-.24,-.068},{.28,-.203},{.95,.008},0xd77778,.022);
   {Opacity sheen(.75);arc({.13,.033},{1.202,0},{0,.28},1.09,2.7,0xc5dfaf,.024);}
}
inline void lily(const View&v){
   using namespace nymphaea;
   double t=v.t;
   double r=step(2.05,5.28,t);
   double turn=.013*sin(t*1.86)+r*.0027*sin(21.74*t);
   P shift={-.039*cos(t*1.87),.031*sin(2.04*t)+r*.008*sin(23.72*t)};
   P calyx={-2.16,85.07};calyx+=shift;
   Blossom bud{v,calyx,{-2.89,87.24},turn};
   bud.shadow();bud.reflection();
   cutReed(t);
   // The notch of the big foreground leaf holds the last, almost still beads.
   leafPad(P{-25.86,81.91}+shift*.72,9.65,.317,.052+turn*.22,5.98,.47,14,0x24544c,0x5f8a50,0xadbe67);
   leafPad(P{-15.91,86.21}+shift,8.16,.427,-.099+turn*.24,4.38,.29,74,0x204f3f,0x669241,0xc9d573);
   leafPad(P{20.36,90.73}-shift,10.1,.404,-.089+turn*.23,3.89,.44,21,0x1b554c,0x548f55,0xaac155);
   leafPad(P{31.06,86.22}-shift*.73,6.58,.302,.026+turn*.41,6.01,.49,199,0x375937,0xa3b85e,0xd8d967);
   bud.paintFlower();bud.ring();
   leafPad(P{-6.47,92.65}+shift,9.72,.442,-.038+turn*.38,5.27,.47,32,0x275040,0x84a146,0xd1cd62);
   leafPad(P{7.69,95.76}+shift*.56,7.6,.288,-.047+turn*.43,3.1,.39,518,0x234339,0x608944,0x9ba956);
   petalAfloat({8.19+.229*t+.09*sin(3.06*t),88.56-.14*t+.15*sin(1.11*t)},.741,.023+.071*cos(t*1.19),1);
   petalAfloat({10.1+.19*t,88.2-.09*t+.18*cos(t)},.283,-.061+.073*cos(t*.99),0);
}
}
