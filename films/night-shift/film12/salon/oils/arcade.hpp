#pragma once
#include "prospect.hpp"
#include "citron.hpp"
namespace oils {
inline void stoneRail(const Pen& p,double length,double depth,double y0,C base) {
    // A section of panelling seen just over the standing dog's back.
    p.push();p.move({0,y0});
    p.wash(rect(-16,0,length+32,depth),{0,0},{0,depth},
           {{0,mix(base,0xf3c487,.76)},{.086,base*.51},{.13,base*1.04},{.26,base*.72},
            {.35,base*.91},{.81,base*.67},{.93,base*.91},{1,base*.55}});
    for(double x=18;x<length;x+=174){
        double width=151;
        p.fillBox({x,depth*.27,width,depth*.55},base*.77);
        p.line({x,depth*.79},{x+width-1,depth*.79},C(0xf8d99b,.59),3.);
        p.line({x,depth*.34},{x+1,depth*.76},C(0x2b170d,.52),4.2);
    }
    p.pop();
}
inline void column(const Pen& p,double x,int id,double light){
    Rand r(74+id*271);
    p.push();p.move({x,0});
    auto c=[&](unsigned h){return C(h)*light;};
    // The base steps back in perspective. Where the parapet meets the
    // pilaster the narrow return plane picks up the last light from the bay.
    p.fill(Path("M -172 916 L -154 894 151 895 167 910 182 943 182 980 -183 980 Z"),c(0x503821));
    Path reveal("M -154 795 L -166 805 -169 922 -151 925 Z");
    p.wash(reveal,{-169,807},{-152,809},{{0,c(0x5b452b)},{.44,c(0x90734b)},
        {.78,c(0x67472c)},{1.,c(0x4e3822)}});
    p.slash({{-164.,806.},{-163.,852.},{-167.,896.},{-165.,919.}},2.42,c(0xc29761));
    p.slash({{-163.,816.},{-165.,851.},{-163.,903.},{-165.,922.}},1.41,c(0x513923));
    Path shaft("M -99 -80 C -92 122 -104 571 -116 762 L 113 768 C 101 597 91 274 96 -80 Z");
    p.wash(shaft,{-114,245},{115,238},{{0,c(0x322615)},{.038,c(0x9c7952)},{.105,c(0xd4b37a)},
          {.28,c(0xefcb8a)},{.425,c(0xd0ae70)},{.57,c(0xad8652)},{.77,c(0x715233)},{.94,c(0x413119)},{1,c(0x765738)}});
    p.push();p.cut(shaft);
    for(int j=0;j<=12;j++){
        double k=(j-6.)*.252,co=cos(k),s=sin(k);
        Arc q{{s*96,-50},{s*91,118},{s*101,472},{s*118,782}};
        double w=co*12;
        p.lick(q,w,w,w*1.12,w*1.13,C(0x392311,.36));
        p.lick(q+V(-w*.45,0),w*.67,w*.71,w*.71,w*.71,C(0xe7c88d,.38));
        p.lick(q+V(w*.92,0),w*.16,w*.17,w*.19,w*.22,C(0xffd684,.20+.46*(k<0)));
        p.lick(q+V(w*.57,0),w*.12,w*.08,w*.09,w*.15,C(0x2a1409,.31));
    }
    p.glow({-43,437},86,340,C(0xffdf99,.16));
    for(int j=0;j<127;j++){
        V a=r.scatter(119,430)+V(0,335);
        p.dash(a,a+r.scatter(4,124),r(.3,1.56),j%2?C(0x190e06,r(.11,.34)):C(0xffeeb3,r(.16,.49)));
    }
    p.sweep({0,135},{0,752},{{0,C(0x1c150f,.65)},{.26,C(0x251a0e,.12)},{.7,C(0x573325,0)},{1,C(0x260f09,.38)}});
    p.pop();
    for(int j=0;j<4;j++){
        double yy=746+j*14.4,w=117+9*j;
        p.dab({5,yy+8},w+7,18,0,C(0x291807,.92));
        p.glaze(oval({0,yy},w,17),{-29,yy-11},161,36,{{0,c(0xffdb97)},{.41,c(0xc39b64)},
              {.72,c(0x846039)},{.87,c(0x51351f)},{1,c(0x362816)}});
        p.slash({{-w,yy},{-w*.74,yy-10},{w*.33,yy-17},{w*.82,yy-7}},3.2,C(0xffe0a1,.72)*light);
    }
    p.wash(rect(-154,794,306,135),{-155,794},{152,794},{{0,c(0xa68253)},{.2,c(0xc29e61)},{.56,c(0xa37942)},{1,c(0x49331f)}});
    Path plinth("M -184 922 L 124 921 175 950 175 982 -184 982 Z");
    p.wash(plinth,{0,921},{0,980},{{0,c(0x53341f)},{.12,c(0xad8959)},{.17,c(0xe4ba78)},{.25,c(0x8d6941)},
              {.63,c(0x755131)},{.72,c(0x402b19)},{.89,c(0x765433)},{1,c(0x271b11)}});
    p.fill(Path{{88,791},{153,795},{153,918},{88,921}},C(0x302212,.43));
    p.stroke(rect(-132,813,204,88),C(0x3b2617,.64),7);
    p.stroke(rect(-128,818,193,79),C(0xf6cf91,.56),3.1);
    for(int j=0;j<5;j++)palmette(p,{-112.+39*j,880},1.17,.08,light*.81);
    p.fillBox({-154,802,305,7},C(0x4e2e19,.58));
    p.dash({-169,935},{52,936},3,c(0xfed88c));
    if(id!=1){
        // Fragments of the high Ionic capital appear between the ribs of
        // the painted vault, with the bright rim worn thin at each turn.
        for(int j=0;j<4;j++)bandLine(p,-148+j*10,68+j*17,296-j*20,21,.75*light);
        for(int j=-3;j<=3;j++)palmette(p,{j*29.,92.},1.52,.1*j,.92*light);
        for(int side:{-1,1}){
            V center{132.*side,64.};
            p.dab(center,38,31,0,c(0x4b301b));
            Path spiral;
            for(int i=0;i<=74;i++){
                double u=i/74.;
                V v=center+polar(side*(u*11.4+1.71))*((1-u)*35+4);
                if(i)spiral.L(v);else spiral.M(v);
            }
            p.stroke(spiral,c(0xab7342),8.7);p.stroke(spiral,c(0xecca88),2.1);
        }
    }
    p.pop();
}
inline void bay(const Pen& p,double x0,double x1,int id){
    p.push();p.move({x0,0});p.scale((x1-x0)/1400.,1);
    p.limit({-6,-15,1412,1080});
    vista(p,id);
    // A stone bench passes in front of the sunlit terrace. Its top line
    // is kept low enough for the view of the river to remain unbroken.
    stoneRail(p,1408,97,846,0xad8a56);
    p.fillBox({-6,940,1412,110},0x79502c);
    Path vault("M -7 -20 L 1410 -20 1410 536 1270 513 C 1253 268 997 69 702 71 C 399 73 150 243 133 513 L -8 512 Z");
    p.wash(vault,{699,0},{691,385},{{0,0x352517},{.32,0x473320},{.79,0x725432},{1,0x382719}});
    Arc left{{133,513},{150,243},{399,73},{702,71}},right{{702,71},{997,69},{1253,268},{1270,513}};
    for(Arc a:{left,right}){
        p.stroke(a,C(0x3d210e,.84),48);
        p.stroke(a+V(0,-7),C(0x987046,.79),28);
        p.stroke(a+V(-.3,11),C(0xdbab66,.87),4.6);
        p.stroke(a+V(0,-11),C(0x41210d,.74),8);
        p.stroke(a+V(0,-17),C(0xe0b279,.54),2.4);
        for(int j=1;j<11;j++){
            double t=j/11.;
            V v=a.at(t),n=perp(a.dir(t));
            p.line(v-n*54,v+n*6,C(0x382311,.81),2.);
            p.line(v-n*51+V(3,0),v+n*3+V(3,0),C(0xe5ae70,.47),1.7);
        }
    }
    p.fill(Path{{659,0},{748,0},{728,108},{679,108}},C(0x4d321b,.9));
    palmette(p,{702,101},2.33,.03,.84);
    for(int side:{0,1}){
        double w=side?1189:80;
        Path pier{{w-2,410},{w+131,410},{w+135,836},{w-5,836}};
        p.wash(pier,{w,0},{w+130,0},{{0,0x7c5939},{.08,0x9e7d56},{.26,0x887056},
               {.63,0x554022},{.88,0x4b351e},{1,0x382417}});
        p.push();p.cut(pier);
        for(int j=0;j<5;j++){
            double x=w+11.+j*26.5;
            Arc flute{{x,495},{x+.58,548},{x+.4,728},{x+(j-2.)*1.65,822}};
            p.lick(flute,2.1,5.9,6.21,2.4,C(0x30190a,.46));
            p.slash(flute+V(2.55,.2),4.1,C(0xd7a968,.32));
            p.slash(flute+V(-4.,.2),1.47,C(0xf3cc85,.30));
        }
        p.glow({w+54.,488.},176.,66.,C(0x2a1308,.69));
        p.glow({w+46.,780.},121.,174.,C(0x2a170c,.39));
        p.pop();
        for(int j=0;j<3;j++)bandLine(p,w-14-j*4,444+j*14,158+8*j,19,.69);
        // The recessed pier meets the parapet on a shallow stepped foot.
        p.fill(Path{{w-16,842},{w+145,842},{w+166,863},{w+160,874},{w+7,869}},C(0x251508,.55));
        for(int j=0;j<3;++j){
            double left=w-6.-j*6.4,y=821.+12.2*j;
            p.wash(rect(left,y,143.+j*12.8,14.8),{left,y-.5},{left,y+14.8},
                   {{0,0x533b22},{.18,0x9b794f},{.33,0xab8957},{.53,0x704b2a},{1,0x342210}});
            p.dash({left+2,y+3.7},{left+36.,y+3.2},1.88,C(0xf8d08e,.62));
        }
    }
    p.sweep({0,565},{1400,480},{{0,C(0x170e08,.65)},{.15,C(0x21180d,.34)},{.48,C(0x3a2815,0)},
        {.76,C(0x4b2c11,.055)},{.92,C(0x271407,.29)},{1,C(0x130d07,.61)}});
    p.pop();
}
inline constexpr double spans[]={-1040,541,1852,3254,4750,6298,7570,8721,10142,11309,12727,14211,15762,17310};
inline void arcade(const Pen& p){
    const int n=int(sizeof(spans)/sizeof(double));
    p.fillBox(p.clip,0x442d1d);
    for(int i=0;i<n-1;i++)if(p.clip.touches(spans[i]-20,spans[i+1]+20))
        bay(p,spans[i],spans[i+1],i);
    for(int i=1;i<n-1;i++)if(p.clip.touches(spans[i]-240,spans[i]+240))
        column(p,spans[i],i,.82+.12*cos(i*2.21));
    if(p.clip.touches(1540,2190))citron::mask(p,{1862.,732.});
    // A thin veil of yellow lake softens the distant scenery in the
    // original rectangle and deepens the shadow behind her shoulders.
    if(p.clip.touches(0,2460)){
        p.glow({741,641},486,802,C(0x3e2410,.50),.24);
        p.glow({1194,826},543,286,C(0xfde3a9,.17),-.12);
        p.glow({589,94},631,748,C(0x180d07,.55));
    }
}
} // namespace oils
