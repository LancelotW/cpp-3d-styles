#pragma once
#include "gold.hpp"
namespace oils::river {
inline void lateen(const Pen& p,V pt,double size,bool left,int key,double tint){
    p.push();p.move(pt);p.scale(left?-size:size,size);
    auto ink=[&](int rgb,double k=1.){return C(rgb,tint*k);};
    Rand r(312+key);
    for(int j=0;j<18;j++){
        V q=r.scatter(48,6)+V(0,5);
        p.dash(q,q+V(r(9,52),r(-1,1.3)),r(.27,2.8),ink(j%4?0x554930:0xffde8a,r(.24,.71)));
    }
    Path boat("M -55 -16 C -21 -11 18 -9 48 -22 L 58 -26 Q 51 -10 33 -3 Q 6 3 -41 -3 Z");
    p.wash(boat,{-12,-18},{-12,2},{{0,ink(0xd5914a)},{.21,ink(0x7e4d2e)},{.61,ink(0x3d3525)},{1,ink(0x50331e)}});
    p.slash({{-55,-15},{-27,-9},{37,-11},{57,-23}},2.28,ink(0xf4d897));
    p.slash({{-51,-8},{-7,-1},{41,-7},{49,-12}},2.23,ink(0xd2ac6f));
    p.dash({-59,-2},{59,-3},2.83,ink(0x423525,.85));
    p.dash({-49,1},{78,.13},2.3,ink(0xffedb5,.76));
    p.line({-1,-14},{-7,-110},ink(0x4b3723),2.3);
    p.line({-62,-125},{38,-44},ink(0x534029),2.36);
    p.line({-66,-127},{34,-48},ink(0xeabe76),1.1);
    p.line({-7,-104},{49,-18},ink(0x504234,.83),.87);
    p.line({-43,-15},{-7,-106},ink(0x55402c,.94),.82);
    Path sail("M -59 -122 Q -11 -84 35 -45 Q 16 -35 -29 -32 Q -37 -73 -59 -122 Z");
    p.glaze(sail,{-12,-61},66,53,{{0,ink(0xffe9ad)},{.41,ink(0xebc483)},{.78,ink(0xd39960)},{1,ink(0xa16b45)}},.30);
    p.slash({{-57,-117},{-37,-95},{-34,-52},{-30,-33}},5.3,ink(0xffedbb));
    p.slash({{-27,-34},{-5,-34},{21,-40},{34,-46}},3.2,ink(0x91634a));
    p.push();p.cut(sail);
    for(int i=0;i<8;i++){
        double x=-48.+9*i;
        p.lick({{x-4,-117},{x+11,-84},{x+8,-66},{x+18,-25}},1,2,.78,.8,ink(0x9f7243,.38));
    }
    p.pop();
    p.fill(Path("M 7 -85 Q 32 -59 54 -33 Q 44 -28 32 -29 Z"),ink(0xebc288));
    p.slash({{9,-85},{25,-63},{30,-51},{53,-33}},3.1,ink(0xffeabb));
    p.line({-7,-110},{-12,-119},ink(0x4d3522),1.2);
    p.fill(Path("M -12 -119 Q -22 -123 -38 -115 Q -28 -114 -11 -113 Z"),ink(0x9d472a,.92));
    // Two flecks suffice for the pilot's sunlit shoulder and cap.
    for(V a:std::array<V,2>{V(-27,-16),V(15,-18)}){
        p.dab(a+V(1,-3),3.91,5.21,.22,ink(0x483526));
        p.dot(a+V(1,-10),2.26,ink(0x352b21));
        p.dash(a+V(-4,-10),a+V(3,-11),2.24,ink(0xffcf85));
    }
    for(int i=0;i<28;i++){
        V a{r(-27,24),r(2,39)};
        p.dash(a,a+V(r(3,26),r(-1,1)),r(.3,2),ink(i%3?0xffdd88:0x6d5735,r(.31,.76)));
    }
    p.pop();
}
inline void wharf(const Pen& p,double x,double y,double size,int key){
    p.push();p.move({x,y});p.scale(size,size);
    p.wash(Path("M -178 9 Q -70 -28 -50 -54 L 69 -48 Q 139 -19 217 -9 Q 95 24 -178 9 Z"),
        {0,-51},{0,13},{{0,0x524a39},{.45,0x71664b},{1,0x877b57}});
    Rand r(key);
    for(int j=0;j<47;j++){
        V q{r(-111,124),r(-24,11)};
        p.dash(q,q+V(r(9,52),r(-13,5)),r(.7,4.7),j%4?C(0x352d21,.51):C(0xffde8a,.66));
    }
    Path tower("M -41 -28 L -20 -226 24 -226 49 -28 Z");
    p.wash(tower,{-21,-177},{32,-176},{{0,0xd3b581},{.29,0xffdd9a},{.54,0xca9f65},{.71,0x886f58},{1,0x554d3e}});
    p.wash(rect(-29,-259,62,38),{-25,-251},{21,-252},{{0,0x715637},{.27,0xf9d88d},{.38,0xffedb6},{.89,0xe3b974},{1,0x806745}});
    for(int j=0;j<4;j++)p.line({-28.+j*20,-261},{-28.+j*20,-218},C(0x59472f,.84),4.3);
    p.fill(Path{{-39,-257},{-9,-284},{7,-286},{35,-257}},C(0x665643));
    p.dash({0,-281},{0,-315},3.74,C(0x4d3e2d));
    p.fill(Path("M -1 -310 Q -21 -316 -51 -306 Q -22 -311 -1 -299 Z"),C(0xa94e2d,.81));
    for(int j=0;j<3;j++){
        double y=-218.+65*j;
        bandLine(p,-37.-j*6,y,74.+j*12,9.,.75);
        p.dab({8.,y+33},4.46,8.9,-.02,C(0x4c493c));
    }
    p.line({-27,-235},{-27,-261},0xffebb1,3.11);
    p.pop();
}
inline void bridge(const Pen& p,V base,double k,int key){
    p.push();p.move(base);p.scale(k,k);
    Rand r(129+key);
    for(int j=-3;j<4;j++){
        double y=7*j*j;
        p.push();p.move({137.*j,0});
        Path block;
        block.M({-72,4}).L({-73,-151+y-7*j}).L({70,-151+y+7*j}).L({71,4})
            .L({56,3}).B({64,-151+y},{-59,-149+y},{-55,4}).close();
        p.wash(block,{-53,-128},{25,1},{{0,0xb59a69},{.3,0x9a7f58},{.77,0x735c41},{1,0x5f513e}});
        Arc arch{{56,3},{64,-149+y},{-59,-149+y},{-55,4}};
        p.stroke(arch+V(0,-2),C(0x553c2b,.71),7.);
        p.stroke(arch+V(1,-6),C(0xdac189,.71),3.);
        p.line({-72,-145+y-7*j},{73,-145+y+7*j},C(0xeacf89,.86),4.51);
        p.line({-72,-135+y-7*j},{73,-135+y+7*j},C(0x5f452f,.91),3.1);
        for(int i=0;i<19;i++){
            V q{r(-68,67),r(-45,1)+y-105};
            p.dash(q,q+V(r(3,25),r(-2,1.4)),r(.36,3.4),i%4?C(0x493520,.24):C(0xffedae,.51));
        }
        p.pop();
    }
    p.pop();
}
inline void toweredPark(const Pen& p,int key){
    if(key!=3&&key!=6&&key!=8)return;
    double x=key==3?758.:key==6?914.:426.;
    p.push();p.move({x,755});p.scale(key==3?1.13:.92,key==3?1.13:.92);
    p.fillBox({-219,-172,418,171},0x95805c);
    p.fill(Path{{-247,-163},{-41,-232},{23,-231},{215,-163}},C(0x725434));
    p.fillBox({-215,-160,418,8},0xd2b780);
    for(int j=0;j<9;j++){
        double u=-187.+44*j;
        p.fillBox({u,-134,23,52},C(0x43352b,.69));
        p.dab({u+11.5,-135},11.4,13,0,C(0x43352b,.69));
        p.fillBox({u-4,-78,31,6},C(0xeed598,.61));
        p.fillBox({u+31,-158,5,121},C(0xefcd83,.64));
    }
    p.wash(rect(-74,-237,154,209),{-74,-193},{78,-193},{{0,0xceb787},{.3,0xe1be86},{.51,0xb89461},{.72,0x8e7351},{1,0x6d573e}});
    p.glaze(Path("M -74 -238 Q -65 -316 -10 -334 Q 9 -344 27 -330 Q 76 -296 79 -238 Z"),
          {-27,-306},99.,93.,{{0,0xb4b493},{.24,0x8f9177},{.76,0x646e60},{1,0x474b42}});
    p.stroke(Arc{{-48,-238},{-45,-278},{-20,-318},{1,-336}},C(0xe5c683,.71),3.1);
    p.stroke(Arc{{11,-338},{44,-285},{49,-270},{50,-238}},C(0xe5c683,.74),2.51);
    p.fillBox({-9,-361,26,29},0x958862);
    p.dab({4,-365},14,8,0,C(0x535849));
    p.line({4,-361},{4,-385},0x524839,2.1);
    p.line({-2,-378},{10,-378},0x524839,2.1);
    for(int j=-2;j<3;j++)p.dab({27.*j,-202.},5.1,15,0,C(0x443824,.75));
    for(int j=0;j<3;j++)bandLine(p,-82,-239.+12.*j,171.,11,.74);
    for(int j:{-1,1}){
        double a=j;
        for(int k=0;k<4;k++){
            double yy=-152+k*48;
            p.fillBox({-79,yy,161,2.8},0x9b7349);
            p.fillBox({-79,yy-2.,161,2.8},0xdcbb8c);
            p.dab({a*39,yy-19.},9,17,0.,0x5e4c39);
        }
        p.fillBox({a*78-6,-166,12,149},C(0xeeddab,.48));
    }
    p.pop();
}
inline void glowOfDay(const Pen& p,int key){
    if(key==1||key==7||key==9){
        double x=key==1?814.:key==7?586.:518.;
        double y=key==1?593.:key==9?511.:472.;
        p.glow({x,y},373,263,C(0xffdd97,.36),.22);
        p.glow({x,y},205,152,C(0xffebb4,.42),.19);
        p.glow({x,y},102,78,C(0xffdfa4,.41),-.17);
        if(key!=1)p.dab({x,y},34.,32.,.1,C(0xffedbc,.62));
        Rand r(329+key);
        for(int j=0;j<19;j++){
            double y0=y+r(-53,98),d=r(52,159),v=x+r(-113,167);
            p.load({{v-d,y0},{v-d*.52,y0-7},{v+d*.46,y0+6},{v+d,y0}},r(3,9),
                j%4?C(0xffe4ab,.27):C(0xbf8653,.19),8,6281+j);
        }
    }
}
inline void harbour(const Pen& p,int key){
    if(key==1){
        p.glow({767,781},287,61,C(0xffeba9,.33));
        lateen(p,{787,794},.66,false,681,.87);
        lateen(p,{951,771},.31,true,231,.61);
    }else if(key==3){
        bridge(p,{737,766},.73,563);
        lateen(p,{838,801},.45,true,91,.78);
    }else if(key==4){
        lateen(p,{786,805},1.86,true,378,.97);
        lateen(p,{587,780},.74,false,613,.79);
        lateen(p,{999,784},.81,false,974,.85);
    }else if(key==7){
        wharf(p,889,772,1.02,739);
        lateen(p,{637,814},1.77,false,817,.96);
        lateen(p,{429,796},.71,true,942,.83);
    }else if(key==9){
        bridge(p,{589,761},.71,921);
        lateen(p,{948,782},.78,true,349,.71);
    }else if(key==10){
        wharf(p,532,765,.61,777);
        lateen(p,{875,799},.94,true,94,.88);
    }
}
} // namespace oils::river
