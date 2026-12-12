#pragma once
#include "stitches.hpp"

namespace arras {
// Arms for the men in the hunt. The sun in splendor is kept for the
// large shield so that there is only one conspicuous target for the ball.
inline void badge(const Brush& g,unsigned id,C field,C rim){
    C metal=id%2?straw:gold;
    if(id%3==2){
        // A pale wyvern coiled round the boss. A double return of the
        // tail fills the foot of the kite.
        C body=id==35?cream:edam;
        P spine=reed({{{-34,-43},8},{{-11,-54},10},{{10,-53},11},
           {{35,-37},15},{{46,-8},16},{{37,25},16},{{0,44},13},
           {{-26,64},11},{{-21,84},8},{{8,98},7},{{17,116},5},
           {{-3,133},3.7f},{{-2,152},.9f}});
        g.lay(spine,body,1.17f,3.72f,ink,2.73f,111,false);
        g.stem(P{{-32,-39}}.q({-6,-58},{22,-42}).c({54,-25},{48,18},{6,36})
                .c({-30,52},{-44,78},{2,98}),tint(rim,.17f),3.43f,11);
        P claw=P{{33,14}}.l({27,57}).l({5,69}).l({20,68}).l({13,79})
                 .l({27,71}).l({34,77}).l({32,64}).l({43,33});
        g.lay(claw,body,-.8f,4.24f,ink,2.56f,342,false);
        P vane=P{{32,-39}}.q({49,-24},{61,3}).l({44,-10}).l({53,7})
                 .l({36,-1}).l({27,-26});
        g.lay(vane,rim,-.87f,4,ink,2.27f,131,false);
        g.stem({{32,-32},{40,-20},{46,-13}},metal,3.39f,9);
        P head={{4,-47},{-4,-65},{-13,-54},{-31,-68},{-29,-58},{-46,-56},
                {-63,-32},{-58,-28},{-38,-34},{-49,-21},{-30,-25},{-14,-40}};
        g.lay(head,body,.37f,3.3f,ink,2.86f,317,false);
        g.eye({-33,-47},5.93f,5.57f,ink);
        g.eye({-31.65f,-47.7f},2.1f,2.19f,pale);
        g.stem(P{{-48,-29}}.q({-62,-20},{-53,-10}).q({-46,-7},{-53,2}),gold,3.76f);
        for(int i=0;i<4;i++){
            V d=polar(2.36f+.26f*i);
            g.eye(d*53,4.36f,4.47f,metal,ink,1.84f);
        }
    }else if(id%3==0){
        // Four flared arms with an ivory inlay and a chased brass stud.
        for(int i=0;i<4;i++){
            C col=i%2?pale:honey;
            auto a=g.sub({},1,pi*.5f*(i+1),1,431*i);
            float n=i==0?151:66;
            P limb={{1,-7},{n-26,-8},{n-4,-20},{n-5,-6},{n+3,0},{n-5,6},{n-4,20},{n-26,8},{2,7}};
            a.lay(limb,col,1.31f,3.65f,ink,3.12f,31,false);
            a.stem({{19,0},{n-10,0}},id==6?rust:rim,3.42f);
            a.eye({n-15,0},5.73f,5.68f,metal,peat,2.5f);
            auto side=g.sub({},1,pi*(.25f+.5f*i));
            side.lay({{26,0},{45,-11},{63,0},{47,12}},rim,.73f,3.58f,straw,2.36f,i,false);
            side.one({42,0},{50,0},cream,4);
        }
    }else{
        // Two golden pine boughs, pinned to the side of the boss.
        for(int side:{-1,1}){
            auto a=g.sub({},1,0,side,257*side);
            P bough=P{{-53,-41}}.c({-72,16},{-23,59},{0,155});
            a.stem(bough,peat,7.37f);a.stem(bough,honey,3.58f);
            for(int j=0;j<6;j++){
                V from=bough[1+j*2];
                V end=from+V{18-j*1.4f,-19+3.81f*wig(j+171)};
                a.lay(leaf(from,end,8.5f,5.3f),j%2?cream:metal,-.97f,3.7f,ink,2.14f,j*29,false);
            }
        }
        blossom(g,{0,-47},23,7,cream,metal,ink,1822);
    }
    g.eye({0,0},23,22,metal,ink,3.57f);
    g.eye({0,0},15,16,field,peat,2.88f);
    g.eye({-1,-1},10.1f,11,tint(metal,.29f),ink,2.17f,-.4f);
    g.one({-6,-6},{-.4f,-8},pale,4.17f,688);
}
}
