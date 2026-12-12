#pragma once
#include "charger.hpp"
namespace muster {
using namespace ford;
inline void girth(const Mount& a,const Canter& c,int d){
    Place at(c.offset,1.,c.body);
    C web=a.side==RED?0x6c2c26:0x1d3543;
    double sway=c.wind*2.1;
    leather({-40.,-142.38},{-65.,-121.63},{-81.22,-116.62},{-97.8,-119.64},
         5.08,web,a.ink,d,11);
    leather({-42.66,-145.17},{-68.49,-140.14},{-81.42,-138.46},{-95.48,-142.6},
         4.15,a.thong,a.ink,d,9);
    leather({-74.81,-137.6},{-74.7,-130.83},{-75.31,-122.69},{-75.41,-118.51},
         4.84,a.thong,a.ink,d,3);
    horseRosette({-75.16,-118.16},.96,a,d);
    horseRosette({-75.17,-138.18},.89,a,d);
    if(d>=1){
        beadString({-96.31,-119.11},{-87.14,-110.6+sway},{-82.18,-111.4+sway},{-75.31,-115.3},.756,16,
            pearl,tea,d>=2);
        beadString({-74.71,-116.21},{-63.68,-108.54+sway},{-50.71,-124.33+sway},{-43.21,-135.38},.81,20,
            pearl,tea,d>=2);
        tassel({-75.29,-114.69},15.73,a.thong,.41+c.wind*.33,d>=2,a.id*2+76);
    }
    P A={14.47,-131.4},B={17.63,-116.36},C={16.73,-94.23},D={9.44,-80.87+c.flank};
    leather(A,B,C,D,10.06,0x763a20,a.ink,d,6);
    if(d>=1) {
        leather(A+P{7.67,.14},B+P{7.62,-.29},C+P{7.74,.46},D+P{7.13,-.41},3.72,a.thong,a.ink,d);
        for(int i=0;i<5;i++){
            P y=bez(A,B,C,D,(i+.41)/5);
            line(y-P{3.46,-1.1},y+P{3.31,.43},warmGold,.67);
        }
    }
}
inline void chest(const Mount& a,const Canter& c,int d){
    if(!visible(c.barrel({63.51,-118.47}),79))return;
    C color=a.side==RED?0xb02722:0x1b508a;

    P root=c.barrel({25.8,-149.02}),shoulder=c.barrel({45.43,-129.72});
    P bossP=c.barrel({76.76+.71*c.flank,-110.38+2.7*c.wind});
    P far=c.barrel({87.11+.41*c.flank,-111.17+2.33*c.wind});
    P back=c.barrel({19.41,-107.86+c.flank});
    P b1=mix(root,bossP,.34)+P{1.04,7.98},b2=mix(root,bossP,.79)+P{-.31,5.21};
    double w=c.wind;
    leather(back,back+P{14.,-1.21},bossP+P{-16.,14.31},bossP,7.14,shade(a.thong,.78),a.ink,d,11);
    leather(root,b1,b2,bossP,8.17,color,a.ink,d,11,true);
    leather(bossP,bossP+P{4.14,0},far+P{-2.11,-.37},far,5.92,color,a.ink,d,2);
    if(d>=1){
        beadString(shoulder,shoulder+P{-.97,16.01+w},bossP+P{-19.14,11.14+w},bossP,1.17,19,
               pearl,tea,d>=2);
        beadString(shoulder,shoulder+P{-1.97,21.46+w},bossP+P{-17.14,19.14+w},bossP,1.12,23,
               pearl,tea,d>=2);
        beadString(back,back+P{21.17,-2.39},bossP+P{-18.39,24.12+w},bossP+P{3.41,2.1},1.11,29,
               gilt,tea,d>=2);
    }
    horseRosette(shoulder,1.66,a,d);
    horseRosette(bossP,1.93,a,d);
    for(int i=0;i<6;i++){
        P attach=bez(back,back+P{14.,-1.21},bossP+P{-16.,14.31},bossP,(i+.39)/6.);
        rattle(attach+P{-.44,2.61},1.37,.26*w-.21+.07*i,i%2?leaf:gilt,d>=2);
    }
    double phi=c.phase*tau;
    {
        double angle=.21*c.speed+.18*w+.13*cos(2*phi-.76)*c.speed;
        P top=far+P{.41,1.93};
        Place brace(top,1.,angle);
        beadString({-.71,-2.37},{-.12,.38},{.4,2.04},{.41,6.63},1.32,4,pearl,tea,d>=2);
        tassel({3.18,6.35},23.87,a.thong,-.21+.12*cos(2.2*phi),d>=2,317);
        tassel({-3.97,5.06},17.62,shade(a.thong,.82),.31+.19*c.wind,d>=2,279);
        rattle({-.81,6.18},3.49,.13*c.wind,gilt,d>=2);
    }
    // The square of gilt in the saddle boss has a changing sliver of sky.
    if(d>=1){
        for(int i=0;i<9;i++) {
            P p=bez(root,b1,b2,bossP,(i+.42)/9.);
            disk(p+P{-.33,-.41},.43+(.06*sin(timeL+i)),i%3?leaf:pearl);
        }
        quill(far+P{.78,-.51},far+P{-.51,-1.06},far+P{-4.73,-3.68},bossP+P{-1.64,-5.91},electrum,
              .96,.34);
    }
}
inline void lotusTile(P at,double size,C outline,C flower,C heart,int d,double twist=0){
    Place here(at,size,twist);
    Stroke cup({-3.41,-2.68});cup.Q({-1.2,-2.84},{-.09,.11},4).Q({.21,-2.34},{3.16,-2.84},4)
        .Q({3.77,1.96},{0,2.71},6).Q({-3.11,2.16},{-3.41,-2.68},6);
    paint(cup,outline);
    blade({-.11,-4.47},{-.11,-1.81},{.09,.93},3.16,flower);
    blade({-2.79,-2.04},{-2.16,-.06},{-.43,1.73},1.73,heart);
    blade({2.79,-2.04},{2.16,-.06},{.43,1.73},1.73,heart);
    if(d>=2) {
       disk({-.09,.84},.61,heart);
       jet({-.19,2.16},{-.49,3.34},{-1.13,3.93},outline,.42,.18);
       jet({.27,2.4},{.99,3.48},{2.5,3.22},outline,.47,.18);
    }
}
inline void cloth(const Mount& a,const Canter& c,int d){
    Place at(c.offset,1.,c.body);
    C cloth=a.cloth,dark=shade(cloth,.51),lit=shade(cloth,1.21),border=a.side==RED?0x0f5545:0x14355c;
    double flick=3.7*c.wind-4.18*c.speed;
    P l={-65.4+flick,-112.51+.81*c.wind},below={-13.1,-97.43+c.flank},r={31.36,-110.2+1.02*c.wind};
    Stroke cover({-40.32,-153.71});
    cover.Q({-60.94,-148.61},l).B(l+P{11.73,6.63},below+P{-17.41,.44},below,9)
         .B(below+P{20.27,.44},r+P{-8.14,5.8},r,8).Q({31.41,-140.67},{31.91,-150.83})
         .Q({.31,-144.16},{-40.32,-153.71});
    {Place shadow(P{-2.63,3.19});
        paint(cover,shade(a.hide,.59),a.ink,.53);}
    paint(cover,cloth,a.ink,.51);
    {
        Clip crop(cover);
        Stroke field({-43.58,-160.04});
        field.Q({-43.71,-135.21},l+P{6.33,-5.79}).B({-19.11,-101.33},{7.41,-97.96},{26.71,-115.67})
             .L({26.67,-164.56});
        paint(field,shade(cloth,.83),gilt,1.13);
        Stroke hinge({-12.16,-146.14});
        hinge.Q({-27.87,-124.57},{-13.18,-97.31},7).L({11.71,-91.57})
             .Q({4.38,-125.71},{17.17,-149.11},8);
        paint(hinge,dark);
        if(d>=1){
            for(int k=0;k<6;k++)for(int j=0;j<11;j++){
                P q={-58.11+j*8.34+(k%2)*4.17,-147.74+k*8.26+1.08*sin(j*.61)};
                if((j+2*k)%3==0)lotusTile(q,.83,old,0xf0bc61,0xffded8b4,d,.04*(3-j));
                else {
                    rosette(q,1.71,tint(cloth,gilt,.49),old,0,4,.24);
                    disk(q+P{3.14,1.94},.27,cream);
                }
            }
            for(int j=0;j<8;j++){
                double k=j/7.;
                P first=mix(P{-37.67,-149.75},P{17.81,-153.21},k),end=mix(l,r,k);
                quill(first,first+P{8.,17.8},end+P{-2.88,-17.13},end,j%2?lit:dark,.44,.93);
            }
        }
        pen(cover,border,15.36);pen(cover,gilt,11.97);pen(cover,border,10.48);
        pen(cover,old,5.51);pen(cover,leaf,3.84);pen(cover,dark,1.78);
        if(d>=1) {
            for(int i=0;i<19;i++){
                P p=i<10?bez(l,l+P{11.73,6.63},below+P{-17.41,.44},below,(i+.44)/10.):
                           bez(below,below+P{20.27,.44},r+P{-8.14,5.8},r,(i-10+.44)/9.);
                rosette(p+P{0,-4.14},1.44,electrum,madder,0,5,i*.31);
            }
        }
    }
    if(d>=1){
        double w=5.31*c.wind;
        for(int i=0;i<15;i++){
            P p=i<8?bez(l,l+P{11.73,6.63},below+P{-17.41,.44},below,(i+.36)/8.):
                       bez(below,below+P{20.27,.44},r+P{-8.14,5.8},r,(i-8+.35)/7.);
            if(i%4==0)tassel(p,11.71,cloth,.29+.063*w,d>=2,34+i*2);
            else rattle(p,.97,.19+.09*w,i%3?gilt:pearl,d>=2);
        }
        horseRosette(l+P{11.46,-15.69},2.13,a,d);
        horseRosette({21.16,-121.16},1.29,a,d);
        for(int j=0;j<3;j++){
            P at=l+P{.44+j*3.71,-.03+.88*j};
            tassel(at,14.83-1.46*j,j==1?gilt:cloth,.46+.081*w,d>=2,651+j);
        }
    }
    // The projecting wooden cantle and the rounded pommel of the saddle.
    Stroke saddle({-39.84,-144.23});
    saddle.B({-45.14,-148.74},{-43.76,-158.94},{-47.54,-164.82})
        .Q({-45.81,-170.93},{-40.31,-169.14},6)
        .B({-32.41,-162.36},{-26.73,-156.21},{-12.27,-155.14})
        .Q({9.6,-152.4},{15.27,-160.46})
        .Q({19.74,-170.79},{24.16,-165.72})
        .L({24.11,-149.98}).Q({16.21,-139.81},{2.37,-142.63})
        .L({-21.13,-141.78}).Q({-35.17,-139.72},{-39.84,-144.23});
    paint(saddle,0x572622,a.ink,.69);
    ribbon({-43.11,-164.73},{-40.09,-157.31},{-36.1,-148.77},{-27.16,-146.48},warmGold,1.14);
    ribbon({-39.21,-147.82},{-26.39,-139.22},{9.,-148.12},{20.72,-149.86},0xc37831,2.41);
    boss({-43.42,-166.48},3.09,gilt,walnut,d>=2);boss({21.6,-164.98},3.08,gilt,walnut,d>=2);
}
inline void reins(const Mount& a,const Canter& c,P wrist,int d){
    P at=c.bit();
    double m=c.speed*sin(2*c.phase*tau+.36), h=c.respite;
    P one=mix(at,wrist,.41)+P{-2.76,26.13+5.78*m+19.7*h},two=mix(at,wrist,.76)+P{15.81,24.6+14.11*h};
    leather(at,one,two,wrist,2.03,a.side==RED?0x955023:0x28536a,walnut,d,0);
    P sec=at+P{-.31,.83},b=one+P{.64,12.74},f=two+P{-3.83,11.23},end=wrist+P{-3.51,1.97};
    leather(sec,b,f,end,1.46,shade(a.thong,.73),walnut,d);
    if(d>=1){
        for(int i=0;i<20;i++){
            P p=bez(at,one,two,wrist,(i+.531)/20.);
            disk(p,.51,i%2?gilt:leaf,tea,.173);
        }
        beadString(at+P{-.61,-.11},at+P{-5.47,12.01},at+P{-11.43,13.74},bez(sec,b,f,end,.204),.63,21,
                 pearl,tea,d>=2);
    }
}
} // namespace muster
