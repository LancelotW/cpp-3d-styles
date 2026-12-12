#pragma once
#include "polisher_case.h"

namespace officina {
// Short runs of missing lacquer, with a dark primer edge and bright nicks.
// The coordinates live on each part, so none of the marks swim as it moves.
// Widths below are physical, typically between .15 and .9 millimetres.
constexpr Mat scrape(0x655B4C,.49,.29,0,BRASS),
    oxide(0x734429,.51,.31,0,BRASS), primer(0x5B3C31,.45,.23,0,ENAMEL),
    wipe(0xF0DDAF,.33,.39,0,BRASS), burnish(0x8B8067,.36,.65,0,BRASS);
template<class Surface>
inline void nick(const Jig& j,Surface skin,float length,float width,unsigned seed,Mat under,Mat exposed,int scraps=5) {
    auto strip=[&](V a,V b,V c,V d,Mat mat,int i,int n) {
        // Sub-millimetre tapers finish in a single point. Do not submit
        // the vanishing half of the last quad as a zero-area triangle.
        auto emit=[&](V A,V B,V C){
            V q=cross(B-A,C-A);
            if(dot(q,q)>1.1e-22f)j.s.tri(A,B,C,mat);
        };
        a=j.at(a);b=j.at(b);c=j.at(c);d=j.at(d);
        if(i!=1)emit(a,b,c);
        if(i!=n)emit(a,c,d);
    };
    for(int k=0;k<scraps;k++){
        const unsigned id=seed+k*2049;
        float total=k==0?length:length*(.026f+.31f*rand64(id));
        float u=k==0?0:length*(rand64(id+3)-.5f)*1.29f;
        float v=k==0?0:width*(rand64(id+188)-.5f)*5.57f;
        float w=width*(k?.19f+.68f*rand64(id+41):1.f);
        float slope=(rand64(id+377)-.5f)*.15f;
        int n=k?3:11;
        V a,b,c,d;
        for(int i=0;i<=n;i++){
            float q=i/(float)n,x=u+(q-.5f)*total;
            float y=v+(x-u)*slope+(rand64(id+5*i+12)-.5f)*w*.37f;
            float reach=.84f*std::sin(q*pi);
            float edge=w*(.17f+rand64(id+5*i+72)*.68f)*reach;
            V aa=skin(x,y-edge),bb=skin(x,y-edge*.32f),cc=skin(x,y+.37f*edge),dd=skin(x,y+edge);
            if(i) {
                strip(a,b,bb,aa,under,i,n);
                strip(b,c,cc,bb,rand64(id+5*i+3)<.65f?exposed:under,i,n);
                strip(c,d,dd,cc,under,i,n);
            }
            a=aa;b=bb;c=cc;d=dd;
        }
    }
}
inline void brushWear(const Jig& j,int side) {
    if(!j.quality)return;
    V centre={side*.154f,0,.198f};
    auto rim=[&](float angle,float high,float r,float dr,float length,float w,
                 unsigned key,Mat edge,Mat inner,int n){
        auto map=[&](float u,float v){return centre+U*(high+v)+
                 wave(R*side,F,angle+u/r)*(r+v*dr);};
        nick(j,map,length,w,key,edge,inner,n);
    };
    // White paint sloughed from the brass threshold, a pair of nicks down
    // to the drawing steel and black rubber burnished on the outside edge.
    if(side==1) {
        rim(.42f,.1002f,.1501f,-.60f,.045f,.00132f,4103,scrape,burnish,11);
        rim(.52f,.103f,.1480f,-1.12f,.017f,.0007f,5144,primer,satin,5);
        rim(.81f,.0878f,.15615f,.0f,.055f,.00072f,5124,burnish,satin,7);
        rim(-.48f,.0819f,.15356f,.18f,.039f,.00085f,4219,graphite,scrape,5);
    } else {
        rim(1.01f,.0995f,.1507f,-.65f,.0165f,.0008f,9302,primer,zinc,5);
        rim(.12f,.096f,.1536f,-1.05f,.032f,.00053f,3492,zinc,iron,6);
        rim(.59f,.0808f,.15322f,.16f,.024f,.00109f,8431,scrape,burnish,7);
    }
    if(j.quality<2)return;
    for(int i=0;i<11;i++){
        unsigned seed=833*i+153*(side+3);
        float a=-.92f+2.38f*rand64(seed);
        rim(a,.0703f,.15316f,0,.007f+.017f*rand64(seed+2),
            .00013f+.00017f*rand64(seed+3),seed+7844,satin,iron,1);
    }
    // Dirt inside the outer fixing cups. Each blemish wraps the domed die.
    for(int i=0;i<9;i++){
        float q=.04f+i*.19f;
        rim(q,.085f,.15476f,.39f,.001f+rand64(i+143)*.0038f,.00043f,
            3734+397*i,oxide,bronze,2);
    }
}
inline float roofHeight(float x,float z) {
    float lo=.291f,hi=.3569f;
    for(int k=0;k<12;k++){
        float y=(lo+hi)*.5f;auto s=shellAt(y);
        float q=std::pow(abs(x/s.rx),upperDegree)+
                std::pow(abs((2*z-s.nose-s.tail)/(s.nose-s.tail)),upperDegree);
        if(q>1)hi=y;else lo=y;
    }
    return lo;
}
inline void caseWear(const Jig& j){
    if(!j.quality)return;
    // Doorposts and the brass lift have taken their toll on two corners.
    nick(j,[&](float s,float v){return sideAt(1,.098f+s,.225f+v+s*.22f,.00048f);},
        .023f,.00151f,4412,primer,zinc,9);
    nick(j,[&](float s,float v){return sideAt(-1,-.196f+s,.228f+v+s*.26f,.00047f);},
        .0186f,.00092f,25153,primer,burnish,7);
    nick(j,[&](float s,float v){return frontAt(-.164f+s,.216f+v+s*.083f,.0004f);},
        .023f,.00135f,33560,primer,zinc,8);
    nick(j,[&](float s,float v){return backAt(.167f+s,.249f+v-.34f*s,.00042f);},
        .0068f,.00074f,72531,oxide,satin,4);
    // Fine scuffs in the thick rubber band, much quieter at a distance.
    for(int i=0;i<7;i++){
        float q=tau*rand64(2191+i),y=.1266f+.003f*(rand64(i+249)-.5f);
        nick(j,[&](float s,float v){
            return Jig::profile({y+v,.30222f,-.33522f,.28122f,black},q+s/.302f,3.83f);},
            .017f+.025f*rand64(31+i),.00063f,718*i+71,graphite,scrape,2);
    }
    if(j.quality<2)return;
    // The polish cloth repeatedly catches the flange of the brass spindle.
    for(int i=0;i<8;i++){
        float a=.49f+3.38f*rand64(i+735),rad=.101f+.010f*rand64(i+296);
        nick(j,[&](float u,float v){
            float x=-.045f+(rad+v)*cos(a+u/rad),z=.035f+(rad+v)*sin(a+u/rad);
            return V(x,roofHeight(x,z)+.000176f,z);},
            .009f+.027f*rand64(i+31),.00029f+.00032f*rand64(i+4),7162+i*101,
            i==2?primer:wine,i==2?burnish:garnet,3);
    }
    nick(j,[&](float u,float v){return V(.081f+u,.35709f,-.0205f+v+.34f*u);},
        .0072f,.00091f,17042,primer,oxide,5);
}
inline void signalWear(const Jig& head) {
    if(head.quality<2)return;
    // Clamps and a ring spanner have marked the fixed screws and the port.
    for(int i=0;i<7;i++){
        float a=.43f+rand64(67+i)*1.2f;
        nick(head,[&](float u,float v){
            float z=.037f+u;
            return wave(U,R,a+v/.059f)*(.0582f+(z-.020f)*.055f+.00013f)+F*z;},
            .0028f+rand64(421+i)*.006f,.00032f,1127*i+713,aluminium,burnish,3);
    }
    nick(head,[&](float u,float v){
            return wave(U,R,1.656f+u/.059f)*(.05876f+.054f*v+.00021f)+F*(.030f+v);},
            .0065f,.00072f,4173,scrape,zinc,5);
    nick(head,[&](float u,float v){
            return wave(U,R,1.18f+u/.061f)*(.06190f-.063f*v)+F*(.058f+v);},
            .0145f,.00053f,64102,iron,satin,6);
}
} // namespace officina
