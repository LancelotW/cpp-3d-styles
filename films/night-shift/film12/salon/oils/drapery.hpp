#pragma once
#include "gold.hpp"
namespace oils {
struct Cloth {
    C dark,body,shine,spark,reflected;
};
constexpr Cloth curtainInk{0x170e0c,0x5b1817,0x943523,0xd66a3a,0x7c3829};
constexpr Cloth peacock{0x031516,0x0b3e40,0x43847e,0xcbe2bc,0x185253};
constexpr Cloth lakeSilk{0x04191e,0x145960,0x5caaa0,0xe4ecc8,0x1f6e6f};
constexpr Cloth undergown{0x18151a,0x3b4240,0x7d826d,0xf0db98,0x626856};
constexpr Cloth pearlSilk{0x382416,0x987455,0xe4c39b,0xfff4cf,0xb0a287};
constexpr Cloth oxblood{0x170b08,0x5b1411,0x9d2c17,0xe18840,0x8a4421};
inline void fold(const Pen& p,const Rib& ridge,Cloth dye,int id,double energy=1.,double opacity=1.,bool velvet=false){
    Rand r(7412+id*659);
    C dark=dye.dark,body=dye.body,light=dye.shine*energy,point=dye.spark*energy,echo=dye.reflected*energy;
    double edge=r(.34,.60),spread=velvet?.133:.068;
    ridge.model(p,{{0,dark.alpha(0)},{.08,dark.alpha(.35)},{.177,body.alpha(.54)},
        {edge-spread,light.alpha(.61)},{edge-.013,mix(light,point,velvet?.24:.49).alpha(.83)},
        {edge+.039,light.alpha(.95)},{edge+spread,body.alpha(.86)},{.82,dark.alpha(.71)},
        {.92,echo.alpha(.28)},{1,dark.alpha(0)}},opacity,velvet?51:65);
    double q=2*edge-1;
    for(int i=0;i<(velvet?15:26);i++){
        double start=r(.025,.81),end=min(.992,start+r(.061,.322));
        double y=q+r(-.22,.18);
        V a=ridge.at(start,y),d=ridge.at(end,y+r(-.054,.044));
        V b=ridge.at(lerp(start,end,.31),y+r(-.033,.021)),c=ridge.at(lerp(start,end,.67),y+r(-.02,.02));
        p.slash({a,b,c,d},r(.38,3.3)*(velvet?.72:1.),
           (i%6==3?dark:point).alpha(opacity*r(.11,.43)*(velvet?.55:1.)));
    }
    if(!velvet){
        for(int j=0;j<5;j++){
            double t=r(.08,.76),u=min(.99,t+r(.09,.26)),s=r(-.061,.061)+q;
            V a=ridge.at(t,s),b=ridge.at(lerp(t,u,.30),s-.035),c=ridge.at(lerp(t,u,.63),s+.04),d=ridge.at(u,s+.15);
            p.lick({a,b,c,d},.23,r(1.9,4.6),r(.7,3.2),.14,point.alpha(r(.33,.72)*opacity));
        }
    }
}
inline void velvetGround(const Pen& p){
    Path sweep("M -35 -41 L 1147 -39 C 1116 42 1045 84 1007 103 C 953 133 958 184 884 232 C 800 292 806 349 744 394 C 700 514 855 642 862 769 L 765 898 408 907 -54 854 Z");
    p.wash(sweep,{36,380},{942,99},{{0,0x130b0a},{.13,0x40120e},{.38,0x270e0b},
            {.59,0x632018},{.71,0x370d0d},{.85,0x772616},{1,0x301611}});
    p.push();p.cut(sweep);
    for(int i=0;i<9;i++){
        double x=i*105.-68.;
        fold(p,{{{x,-140,17},{x-26,44,92.+i*5},{x-51,298,82},{x+8,613,131},{x+131,795,68},{x+209,881,15}}},curtainInk,47+i,.59+.25*cos(1.7*i),.91,true);
    }
    fold(p,{{{1146,-69,4},{1053,30,71},{966,111,92},{832,203,75},{726,323,53},{679,398,6}}},curtainInk,39,1.01,1,true);
    fold(p,{{{974,-82,8},{879,36,81},{819,108,59},{771,263,96},{690,388,6}}},curtainInk,55,.77,.98,true);
    fold(p,{{{879,-59,11},{673,150,95},{696,263,47},{682,377,9}}},curtainInk,56,.57,.97,true);
    fold(p,{{{702,315,14},{718,459,58},{820,711,82},{835,815,15}}},curtainInk,59,.93,.89,true);
    p.glow({524,448},457,455,C(0x0c0707,.73));
    p.glow({63,237},274,377,C(0x140807,.58));
    p.glow({653,6},527,155,C(0x160b09,.63),-.08);
    p.load({{1042,-16},{1041,84},{843,218},{785,287}},12,C(0xbc6531,.63),14,816);
    p.load({{764,398},{742,498},{830,575},{842,751}},13,C(0xb1502c,.56),21,821);
    p.pop();
    Arc swag{{999,-57},{944,92},{904,147},{833,237}};
    goldCord(p,swag,5.8,.79,67);
    Arc drape{{853,202},{795,265},{742,274},{700,345}};
    goldCord(p,drape,7.2,.72,49);
    Arc cord{{569,284},{604,347},{708,369},{748,353}};
    for(int j=-1;j<=1;j++)goldCord(p,cord+V(j*2.31,j*9.6),9.,.83-.13*j,41);
    // Heavy knot and unruly fringe of the tieback.
    Arc a{{744,348},{787,377},{762,424},{798,460}};
    goldCord(p,a,9.4,.88,24);
    goldCord(p,{{721,338},{734,414},{766,467},{746,525}},6.5,.75,51);
    for(int k=0;k<2;k++){
        p.push();p.move(k?V(798,457):V(746,523));p.turn(k?-.16:.14);
        double lum=k?.89:.71;
        p.wash(oval({0,6},18,23),{-17,0},{20,0},{{0,C(0x643415)*lum},{.19,C(0xeab661)*lum},
                {.48,C(0xaa6a34)*lum},{.74,C(0x5e2e13)*lum},{1,C(0xe1a64c)*lum}});
        for(int j=0;j<5;j++)bandLine(p,-16,19+4*j,33,4.8,lum*(1-.051*j));
        Rand fringe(515+k);
        p.fill(Path("M -13 36 L 15 33 Q 20 83 41 119 Q -3 144 -32 117 Z"),C(0x6c3d17)*lum);
        for(int j=0;j<114;j++){
            double u=fringe(-1.,1.),x=u*13.;
            V end{x+u*18+fringe(-8,16),fringe(112,139)};
            C color=mix(C(0x412210),C(0xebad53),fringe(.12,.95))*lum;
            p.stroke(Arc{{x,37.},{x*1.24,66.},{x*1.44+12,94.},end},color.alpha(.93),fringe(.47,2.3));
        }
        p.pop();
    }
}
} // namespace oils
