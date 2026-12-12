#pragma once
#include "couture.hpp"
namespace salone::visitors {
inline void canvas(const Brush& w,const Acting& a,const Suit& s){
    auto bag=w.over(a.bag);auto cloth=s.leather;
    auto at=[&](float u,float y,float off=0.f){
        float a=TAU*u;
        float f=8.5f*cosf(a*5+y*2+1.74f)+5.f*sinf(a*8-y*9);
        float x=cosf(a),z=sinf(a);
        return V(std::copysign(powf(std::abs(x),.521f),x)*(55.4f+off+f+10*sinf(PI*y)),
            -204+368*y+12.7f*y*y*sinf(a*3+.487f)+z*7.6f,
            std::copysign(powf(std::abs(z),.609f),z)*(182+off+16*y+.76f*f));
    };
    bag.fabric(33,21,cloth,[&](float u,float y){return at(u,y);});
    bag.fabric(34,3,cloth.dim(.83f),[&](float u,float y){return at(u,1-.056f*y,1.34f);});
    bag.fabric(34,2,cloth.dim(.495f),[&](float u,float y){return mix(at(u,0),V(0,-207,0),y);});
    bag.fabric(30,3,s.lining.dim(.39f),[&](float u,float y){return mix(at(u,.98f),V(0,116,0),y);});
    bag.solid({2,149,24},{62,44,201},s.shirt.dim(.611f));
    bag.bevel({0,159,27},{25,61,182},3.f,paint(0x373c40,K_LINEN));
    for(int side:{-1,1}){
        float l=side>0?.161f:.839f;
        auto web=cloth.dim(.681f);
        bag.fabric(4,16,web,[&](float u,float y){return at(l+.029f*(u-.5f),mix(.21f,1.012f,y),1.99f);},false);
        V start=at(l,1,2.1f);
        V over=a.body.point(136,558+4.3f*takeUp(a.t),-2);
        V sa=a.bag.point(start);
        if(side==1){
            Basis k=grip(a);
            w.ribbon(sa,sa+Y*114,k.p-k.u*64,k.p,29,a.body.r,web,14);
            w.ribbon(k.p,k.p+k.u*84,a.body.point(154,558,91),over,29,a.body.r,web,13);
        }else w.ribbon(sa,a.body.point(188,316,-167),a.body.point(153,557,-182),over,29,a.body.r,web,17);
        bag.ball(at(l,.847f,5.41f),{4,7,7},brass(),9);
    }
    Mat ink=paint(0x545748,K_TEX);
    bag.fabric(9,5,ink,[&](float u,float y){return at((u-.5f)*.149f,.567f+.12f*y,3.23f);},false);
    for(int i=0;i<6;i++){
        V p=at((i-2.5f)*.016f,.62f,4.8f);
        bag.line(p-Y*(3.6f+i*.3f),p+Y*(7-2*(i%3)),1.84f,cloth,5);
    }
}
inline void pack(const Brush& w,const Acting& a,const Suit& s){
    auto b=w.over(a.body);
    auto k=w.over(a.bag);
    Mat main=s.leather,tape=main.dim(.571f);
    k.bevel({0,0,0},{288,370,152},66,main,4);
    k.bevel({0,-85,-77},{258,164,68},31,main.dim(.697f),4);
    k.bevel({0,-69,-110},{183,3,3},1,brass().dim(.536f));
    k.bend({-47,146,0},{-54,259,-7},{57,254,4},{52,157,0},9.28f,tape,13);
    for(int s:{-1,1}){
        float x=s;
        bool held=s>0;
        V top(134*x,539,64),middle((held?127.f:112.f)*x,354,held?123.f:112.f),low(152.5f*x,123,13.f);
        auto point=[&](float t){
            if(t<.5f)return bezier(top,V(132*x,491,97),V(119*x,415,112),middle,t*2);
            return bezier(middle,V((held?124:107)*x,277,held?109:99),V(147*x,172,62),low,2*t-1);
        };
        b.ribbon({85*x,443,-161},{148*x,575,-149},{141*x,580,14},top,38,X,tape);
        b.fabric(6,39,tape,[&](float u,float t){
            return point(t)+X*((u-.5f)*38)+Z*(1.98f*sin(PI*u));
        },false);
        b.ribbon(low,{164*x,124,-71},{139*x,125,-137},{101*x,146,-172},26,Y,tape);
        b.fabric(4,40,main.dim(1.07f),[&](float u,float t){return point(t)+X*((u-.5f)*29)+Z*3.96f;},false);
        b.bevel(point(.736f)+Z*4.41f,{40,23,6},2.3f,inkMetal());
        b.bevel(point(.736f)+Z*8.16f,{29,15,3},1.24f,tape);
    }
}
inline void map(const Brush& w,const Acting& a,const Suit&){
    auto b=w.over(a.guide);
    Mat front=paint(0xc5bdaa,K_PAPER),cover=paint(0x814d39,K_PAPER);
    for(int j=-1;j<=1;j++){
        auto p=j?w.over(leaf(a,j)):b;
        p.solid({0,0,0},{86,151,1.63f},j==1?cover:front.dim(.89f-.094f*j));
        for(float side:{-1,1}){
            if(j*side<1){
                p.solid({0,34,side*.922f},{67,54,.18f},paint(j?0x746952:0x564739));
                for(int k=0;k<6;k++)p.solid({-3,-7-k*8.f,side*1.18f},{k==5?39.f:63.f,1.95f,.14f},paint(0x605238));
            }else p.solid({0,24,side*1.14f},{61,12,.13f},front);
        }
    }
}
inline void caseStrap(const Brush& w,const Acting& a,const Suit& s){
    auto b=w.over(a.body);
    auto bag=b.at(-157,35,103).over(yaw(-.822f)).over(pitch(.029f*a.amount*sinf(a.phase-.5821f)));
    bag.bevel({0,0,0},{207,150,69},21,s.leather);
    bag.bevel({0,22,31},{196,85,24},10,s.leather.dim(.729f));
    bag.ball({0,-8,44},{10,10,3},brass(),9);
    b.ribbon({135,539,43},{102,420,144},{-48,195,139},{-106,89,124},27,X,s.leather.dim(.72f));
    b.ribbon({135,539,43},{114,544,-189},{-187,224,-159},{-186,86,51},27,X,s.leather.dim(.735f));
}
}
