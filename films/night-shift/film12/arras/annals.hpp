#pragma once
#include "stitches.hpp"

namespace arras {
// A short titulus. Every capital has its own cut, weight and split serifs.
// The little lozenges between words have room for four laid threads.
struct Capital {
    Brush b;C c;int index;
    void mark(const P& p,float width=11.7f,int seed=0)const{
        b.stem(p,c,width,21.7f,index+seed);
        if(width*b.scale>=2.93f){
            P a=p;for(V& x:a)x+=V{-1.6f,-.84f};
            b.stem(a,tint(c,.266f),2.74f,13,index*39+seed);
        }
    }
    void serif(V at,float angle=0,float w=19)const{
        auto g=b.sub(at,1,angle,1,176);
        g.stem({{-w,-1},{-1,1},{w,0}},c,7.29f,14.12f);
    }
    void pole(float x,bool foot=true)const{
        P p=P{{x,1}}.q({x+.9f,53},{x-1.1f,104});
        mark(p);serif({x,0});if(foot)serif({x,104});
    }
    void form(char k)const{
        switch(k){
        case 'H':pole(13);pole(77);mark({{13,51},{77,49}},9.1f);break;
        case 'I':pole(19);break;
        case 'C':
            mark(P{{73,17}}.c({53,-11},{10,-2},{8,50}).c({5,101},{51,126},{79,86}));
            mark({{73,0},{73,27}},8.1f);break;
        case 'A':
            mark({{5,104},{43,1}},8.78f);mark({{45,3},{78,104}},12.07f);
            mark({{18,72},{64,71}},8.72f);serif({8,103},0,14);serif({76,104});
            mark({{34,1},{55,1}},7.76f);break;
        case 'N':pole(13);pole(78);mark({{14,3},{78,103}},9.7f);break;
        case 'S':mark(P{{62,19}}.c({51,-5},{9,-7},{9,26}).c({10,51},{64,47},{65,78})
              .c({67,112},{20,114},{4,89}));mark({{63,2},{64,23}},6.75f);
            mark({{3,83},{5,106}},6.65f);break;
        case 'V':mark({{5,1},{42,104}},12.08f);mark({{42,104},{77,1}},8.62f);
            serif({5,0});serif({76,0},0,16);break;
        case 'R':pole(12);
            mark(P{{12,1}}.c({46,-2},{71,3},{71,26}).q({71,58},{15,54}),11.7f);
            mark(P{{40,54}}.q({56,68},{72,101}).l({85,104}),10.46f);break;
        case 'T':pole(42);mark({{0,0},{84,1}},10.92f);mark({{1,0},{-2,19}},7.65f);
            mark({{82,1},{85,18}},7.34f);break;
        case '.':
            b.lay({{16,27},{26,42},{16,54},{5,42}},c,-.71f,4.7f,none,0,21);
            b.eye({16,71},6.9f,6.1f,c);break;
        }
    }
};
inline void titulus(const Brush& world){
    // HIC CANIS CVRRIT — here the dog runs.
    constexpr char inscription[]="HIC.CANIS.CVRRIT";
    auto b=world.sub({3494,-1592},1.017f,-.011f,1,8032);
    float x=0;
    for(int i=0;inscription[i];i++){
        char k=inscription[i];int n=k=='I'?40:k=='.'?53:k=='S'?72:90;
        C inkset[]={peat,woad,clay,woad,peat,green};
        C c=k=='.'?rust:inkset[(i+i/4)%6];
        auto g=b.sub({x,3.11f*sin(i*.55f)+2.4f*wig(i+23)},1+.019f*wig(i+57),.023f*wig(i+31),1,i+91);
        if(g.on({40,51},131))Capital{g,c,i}.form(k);
        x+=n+33+4*wig(i+117);
    }
}
// A crenellated hunting lodge watched from one small arched window.
inline void lodge(const Brush& world,V o,float size,float t){
    auto b=world.sub(o,size,.012f,1,2773);
    if(!b.on({0,-331},521))return;
    C lime=rgb(0xcfbe91),brown=rgb(0x675137),shade=rgb(0x897449);
    P hill=P{{-268,4}}.q({-174,-15},{-104,-9}).q({-20,-30},{96,-16}).q({147,-10},{264,1});
    b.stem(hill,green,13.6f);b.stem(P{{-253,22}}.q({-84,5},{249,17}),straw,8.2f);
    auto shutter=[&](const Brush& h,V pos,float scale,int i){
        auto g=h.sub(pos,scale,0,1,i*13+631);
        P p=P{{-31,0}}.l({-31,-51}).c({-29,-121},{27,-121},{29,-52}).l({30,0});
        g.lay(p,woad,1.51f,5.7f,brown,5.5f,417);
        g.stem({{-38,2},{39,2}},brown,8.37f);
        if(i==1){
            float watch=ease(1.525f,1.827f,t)-ease(2.37f,2.762f,t);
            auto q=g.sub({-7,-32+5*sin(5*t)},1,-.34f*watch,1,931);
            q.lay(P{{-5,-26}}.l({24,-40}).l({26,24}).l({-1,23}),madder,.31f,4.7f,ink,3.92f);
            q.eye({-2,-20},19,21,straw,brown,3.87f);
            q.one({-18,-28},{-26,-15},brown,5.97f);q.eye({-10,-22},4,4,peat);
            q.stem(P{{-21,-27}}.q({-3,-56},{19,-35}),peat,10.5f);
            q.stem({{-8,1},{-23,16},{-35,-4-12*watch}},clay,10);
        }else g.stem({{0,-90},{-2,0}},straw,5.32f);
    };
    auto tiledRoof=[&](const Brush& b,float width,float h,int seed){
        V top={-6,-h};
        P p={{-width,4},top,{width,-2}};
        b.lay(p,clay,1.16f,5.86f,brown,5.71f,seed);
        int n=6;
        for(int i=1;i<n;i++){
            V a=lerp(top,V{-width,0},i/float(n)),z=lerp(top,V{width,0},i/float(n));
            b.stem({a,z},brown,4.1f);
            zig(b,{a,z},straw,fawn,8,13,3.7f);
        }
        b.stem({{-width-10,5},{width+10,0}},brown,12.1f);
        b.stem({{-width-4,1},{width+4,-4}},gold,5.72f);
    };
    b.lay({{-137,0},{-144,-429},{132,-437},{153,-11}},lime,.23f,6.32f,brown,7.42f,783);
    auto mural=[&](const Brush& b,float width,float bottom,float top){
        for(int n=1;top<bottom-25;n++){
            b.stem({{-width,top},{width,top+1.4f}},shade,3.7f,16,n);
            for(float x=-width+(n%2?17.f:42.f);x<width;x+=50)b.one({x,top},{x,top+25},shade,4.1f,n*31);
            top+=26;
        }
    };
    mural(b,136,0,-417);
    P door=P{{-68,-9},{-66,-131}}.c({-69,-235},{65,-234},{63,-129}).l({65,-10});
    b.lay(door,moss,1.57f,5.6f,peat,7.7f);
    P outward;for(auto p:door)outward.push_back(p*1.2f);
    braid(b,outward,12.4f,gold,green,peat);
    for(int i=-2;i<=2;i++)b.stem({{i*19.f,-163},{i*19.f,-14}},peat,4.83f);
    b.stem({{-62,-79},{62,-79}},gold,11.32f);
    for(int j:{-1,1})buckle(b,{j*20.f,-75},11);
    for(int i=0;i<3;i++)shutter(b,{(i-1)*72.f,-269},.86f,i);
    b.stem({{-134,-388},{131,-392}},brown,11);
    braid(b,{{-138,-374},{130,-379}},12.11f,gold,sage);
    tiledRoof(b.sub({0,-428}),169,138,19);
    for(int j:{-1,1}){
        auto g=b.sub({j*161.f,-2},1,.014f*j,1,39*j);
        float h=455+30*j;
        g.lay({{-54,0},{-47,-h},{49,-h},{57,0}},edam,.26f,6.12f,brown,6.49f,81);
        mural(g,48,-4,-h+57);shutter(g,{0,-h+169},.87f,4);shutter(g,{0,-h+316},.83f,3);
        P crown={{-48,-h+46},{-74,-h+8},{-75,-h-34},{-45,-h-34},{-45,-h-8},{-16,-h-8},{-16,-h-32},{15,-h-32},{15,-h-7},{43,-h-7},{43,-h-35},{76,-h-35},{76,-h+9},{45,-h+42}};
        g.lay(crown,lime,1.29f,6.82f,brown,6.61f,17);
        g.stem({{-62,-h+9},{62,-h+9}},clay,9.74f);
        braid(g,{{-45,-h+29},{47,-h+29}},10,straw,sage);
        b.stem({{j*161.f,-h-36},{j*161.f,-h-207}},brown,8.3f);
        auto flag=b.sub({j*161.f,-h-193},1,.043f*sin(t*3+j),1,j*513);
        float u=sin(t*6.12f+2.13f*j);
        P banner=P{{0,0}}.c({44,-13},{63,7+13*u},{119,-12+13*u}).l({89,16+11*u}).l({139,34+17*u}).q({69,61+12*u},{0,49});
        flag.lay(banner,j==1?woad:madder,.1f,5.83f,peat,4.66f,575);
        flag.stem({{4,11},{49,8}},gold,5.86f);
        flag.eye({24,27},11,10,straw,peat,3.92f);
    }
}
}
