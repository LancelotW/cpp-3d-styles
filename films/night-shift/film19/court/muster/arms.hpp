#pragma once
#include "figures.hpp"
namespace muster {
using namespace ford;
inline void buckler(P centre,double r,double aspect,double tilt,int side,int seed,int d){
    if(!visible(centre,r+2))return;
    P up=vec(tilt);
    Place at(centre,up*(r*aspect/25.),up.perp()*(r/25.));
    C hide=seed%4==1?0x3c2925:seed%5==3?0x24463c:0x262630;
    C pin=side==RED?warmGold:0xb5d2cba9,edge=side==RED?0xba8943:0x8c9286;
    disk({0,0},25.1,hide,soot,.89);
    disk({0,0},23.6,0,edge,1.36);
    disk({0,0},20.91,0,0x875d3b,.76);
    disk({0,0},15.42,shade(hide,1.073),0xa589693e,.43);
    blade({-21.,-2.11},{-19.79,-17.31},{-4.51,-20.91},5.11,shade(hide,1.16));
    if(d>=1){
        arc({0,0},{24.74,0},{0,24.8},2.2,4.61,electrum,.683,16);
        arc({0,0},{21.59,0},{0,21.59},-.57,2.36,old,.57,18);
        int count=d>=2?46:22;
        for(int k=0;k<count;k++){
            double a=k*tau/count+seed*.07;
            P q=vec(a)*22.37;
            disk(q,k%2?.48:.72,k%2?gilt:cream);
            if(d>=2)disk(q+P{-.27,-.29},.14,tea);
        }
        if(d>=2){
            for(int i=0;i<8;i++){
                double a=i*pi*.25;
                P q=vec(a);
                blade(q*16.79,q*17.7+q.perp()*2.6,q*17.03+q.perp()*5.91,1.99,shade(edge,.81));
                rosette(q*18.01,1.86,pin,side==RED?lac:peacock,0,5,a);
            }
            for(int i=0;i<15;i++){
                P u={-16.74+32.*rnd(seed,i),-13.+27.*rnd(seed,8,i)};
                jet(u,u+P{3.,-1.17},u+P{3.84,-1.8},shade(hide,1.21),.109,.029,5);
            }
        }
    }
    for(int i=0;i<4;i++){
        P p=vec(i*pi*.5+pi*.25)*10.27;
        disk(p,4.51,0x5a3829,old,.57);
        boss(p,3.46,pin,walnut,d>=1);
        if(d>=2){
            for(int j=0;j<10;j++)disk(p+vec(j*tau/10.)*4.11,.397,leaf,tea,.11);
            disk(p+P{0,.3},.98,side==RED?0x7e2830:0x19456a,tea,.19);
        }
    }
    if(d>=1){
        rosette({0,0},4.87,old,pearl,0,8,.34);
        disk({0,0},2.14,0x692c26,leaf,.47);
        disk({-.41,-.77},.67,pin);
    }
}
inline void bladeAndHilt(P hand,double angle,double size,int side,int d,bool inCase=false) {
    Place at(hand,size,angle);
    C steel=inCase?(side==RED?0x813429:0x194462):0x8abdbeba;
    C edge=inCase?0x421f23:0x343033,rim=inCase?0xab8b482b:0x77888b;
    Stroke steelShape({7.83,-2.07});steelShape.B({40.9,-3.67},{64.31,-8.09},{82.17,-20.34})
         .Q({75.11,-11.47},{63.79,-8.16})
         .B({51.86,-3.21},{27.9,1.79},{7.83,2.13});
    paint(steelShape,steel,edge,d>=1?.55:.81);
    quill({8.01,-1.17},{40.05,-2.93},{62.11,-6.31},{79.47,-18.37},rim,1.03,.27);
    if(d>=1){
        quill({9.33,1.41},{42.81,-1.61},{64.11,-6.41},{78.41,-16.62},inCase?old:0x93fff9df,.81,.29);
        if(inCase)for(double t:{.25,.71,.84}){
            P p=bez({8.01,-1.17},{40.05,-2.93},{62.11,-6.31},{79.47,-18.37},t);
            P v=norm(quad({32.04,-1.76},{22.06,-3.38},{17.36,-12.06},t)).perp();
            line(p-v*.97,p+v*2.34,walnut,2.31);line(p-v*.99,p+v*2.28,gilt,1.66);
        }
    }
    line({-9.41,.16},{9.,0},edge,3.74);line({-9.41,0},{9.,0},old,2.93);
    ellipse({-9.17,0},1.14,5.81,warmGold,edge,.48);
    boss({-10.61,0},1.47,gilt,tea,d>=2);
    Stroke hilt({6.16,-6.39});hilt.Q({7.41,-7.41},{8.63,-6.07},4)
        .L({8.86,-2.68}).L({16.21,.01}).L({8.71,2.69}).L({8.04,6.21})
        .Q({6.16,7.3},{6.22,5.61},4).Q({7.16,.31},{6.16,-6.39},5);
    paint(hilt,gilt,edge,.47);
    if(d>=1) {
        boss({7.47,-6.04},1.16,leaf,tea,true);boss({7.47,6.09},1.09,leaf,tea);
        disk({8.93,.06},1.23,side==RED?malachite:madder,tea,.29);
    }
}
inline void arrows(P back,const Dress& a,int d,double rot){
    Place at(back,1.,rot);
    C rim=0x512823;
    for(int i=0;i<(d>=1?7:4);i++){
        P u={-5.16+i*1.63,-16.-7.34*rnd(a.id,i)};
        P v={.13*i,12.16};
        line(v,u,0x5d352a,1.26);line(v,u,0xc68746,.76);
        P f={1.1,5.31};
        blade(u,u+P{1.14,2.91},u+f,1.38,ivory,rim,.26);
        blade(u,u-P{.74,-2.16},u+f,1.13,a.sash,rim,.23);
    }
    Stroke box({-6.96,-2.11});
    box.Q({-1.98,-3.87},{7.61,-1.87},6).L({5.69,42.28}).Q({-.09,44.71},{-5.06,42.67},6);
    paint(box,a.side==RED?0x743028:0x294264,rim,.51);
    line({-6.59,-1.21},{6.81,-1.53},gilt,1.37);
    line({-6.46,3.77},{6.78,3.16},old,1.16);
    if(d>=1){
        for(int j=0;j<3;j++)rosette({0,7.76+j*10.86},3.14,a.trim,cream,rim,5,.23*j);
        line({-4.31,4.73},{-3.19,39.89},gilt,.68);
    }
}
inline void bow(P hand,double tilt,double draw,const Dress& a,int d) {
    Place at(hand,1.,tilt);
    P A={-21.83+draw*13.15,-48.64+draw*3.44},B={-18.14+draw*11.91,54.94-draw*2.88};
    Stroke cane(A);
    cane.B(A+P{14.13,-3.39},A+P{1.63,4.24},A+P{8.66,11.34},7)
        .B(A+P{17.91,18.17},{-3.13,-13.26},{0,-.1},9)
        .B({-3.34,15.12},B+P{17.47,-18.21},B+P{8.14,-9.11},9)
        .B(B+P{2.48,-4.46},B+P{14.34,3.91},B,7);
    pen(cane,walnut,3.14);pen(cane,0xab662f,2.11);
    if(d>=1)pen(cane,gilt,.63);
    line({0,-5.71},{0,5.77},shade(a.sash,.67),3.41);
    line({0,-5.7},{0,5.77},a.sash,2.46);
    P n={mix(-21.,-51.4,draw),-.86};
    line(A,n,0x58392b,.41);line(n,B,0x58392b,.41);
    if(d>=1){boss(A,1.07,gilt,tea);boss(B,1.07,gilt,tea);}
}
} // namespace muster
