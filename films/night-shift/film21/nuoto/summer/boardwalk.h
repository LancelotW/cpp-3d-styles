#pragma once
#include "limonata.h"

namespace summer {
namespace terrazza {
inline void pierWall(const Workshop& a,Front f,float width,int bays){
    float w=width/bays;
    // Structural joints every bay keep the narrow rails well conditioned
    // when a nearly edge-on segment crosses the camera clipping plane.
    for(int j=0;j<bays;j++){
        Front b=f.shift(-width*.5f+(j+.5f)*w,0,0);
        if(a.c.shot!=DEEP)b.block(0,-2.615f,0,w,5.45f,.262f,warm);
        b.block(0,.159f,0,w,.31f,.274f,lime);
        b.block(0,.203f,.139f,w,.029f,.016f,aprica);
        b.block(0,.307f,0,w,.071f,.351f,china);
        b.block(0,.906f,0,w,.044f,.043f,verde);
        b.block(0,.558f,0,w,.031f,.031f,salt);
        b.block(0,.732f,0,w,.023f,.023f,salt);
    }
    for(int j=0;j<=bays;j++){
        float x=-width*.5f+j*w;Front p=f.shift(x,0,0);
        if(!a.casting(p.at(0,.6f),1.4f))continue;
        p.block(0,.52f,0,.182f,1.04f,.301f,lime);
        p.block(0,.893f,0,.217f,.092f,.329f,crema);
        p.block(0,1.039f,0,.247f,.08f,.378f,china);
        p.pane(0,.624f,.153f,.064f,.368f,riviera);
        if(j<bays){
            p.block(w*.5f,.605f,0,.039f,.551f,.042f,verde);
            if(a.c.shot==LIDO||a.px(p.o)>50){
                for(float s:{-1.f,1.f}){
                    V d=p.at(w*.5f+s*.117f,.442f);
                    line(d,p.at(w*.5f,.548f),.011f,verde);
                    line(d,p.at(w*.5f,.348f),.011f,verde);
                }
            }
        }
    }
}
inline void lifeBelt(Front f,float r){
    V P=f.at(0,0,.19f);
    f.block(0,0,0,.158f,.905f,.065f,verde);
    f.block(0,.14f,.09f,.371f,.136f,.081f,brass);
    float inner=.189f*r;
    for(int k=0;k<32;k++){
        float a=k*turnS/32,b=(k+1)*turnS/32;
        V u=f.r*cosf(a)+Y*sinf(a),v=f.r*cosf(b)+Y*sinf(b);
        for(int j=0;j<8;j++){
            float c=j*turnS/8,d=(j+1)*turnS/8;
            V m=u*cosf(c)+f.f*sinf(c),n=v*cosf(c)+f.f*sinf(c);
            V G=v*cosf(d)+f.f*sinf(d),H=u*cosf(d)+f.f*sinf(d);
            M col=(k+1)%8<3?fr:fragola;
            smooth(P+u*r+m*inner,P+v*r+n*inner,P+v*r+G*inner,m,n,G,col);
            smooth(P+u*r+m*inner,P+v*r+G*inner,P+u*r+H*inner,m,G,H,col);
        }
    }
    stringer(40,.008f,[&](float u){
        float a=u*turnS;return P+(f.r*cosf(a)+Y*sinf(a))*(r*1.225f+.019f*(1-cosf(4*a)))-Y*(.013f*(1-sinf(4*a)));
    },fr);
}
inline void tavolino(Front f,bool detail,int seed){
    lathe(f.o,Y,X,verde,{{.181f,0},{.181f,.024f},{.112f,.051f},{.052f,.062f},{.029f,.12f},{.024f,.522f},
         {.051f,.554f},{.138f,.593f}},9);
    rod(f.at(0,.591f),f.at(0,.621f),.273f,salt,14);
    rod(f.at(0,.609f),f.at(0,.614f),.275f,brass,14,false);
    V p=f.at(.076f,.628f,.023f);rod(p,p+Y*.119f,.028f,.034f,M(223,146,63,GLASS),7);
    rod(p+Y*.111f,p+Y*.118f,.036f,ice,7);
    if(detail)rod(p+Y*.063f,p+Y*.213f+f.r*.049f,.004f,cinnabar,5);
    V angle=horizontal(seed*.17f);
    box(f.at(-.093f,.636f,.016f),angle*.062f,Y*.012f,cross(Y,angle)*.092f,fr);
    rect(f.at(-.093f,.649f,.016f),angle*.066f,cross(Y,angle)*.094f,seed%2?cinnabar:blue);
}
inline void chaisePair(const Workshop& a,V p,float angle,M m,int seed,float h,float radius,bool second=true){
    Front f(p,horizontal(angle));
    bool detail=a.c.shot!=LIDO&&a.px(p)>78;
    bool inshot=a.sees(f.at(0,1.37f,.219f),1.99f);
    int quality=detail&&inshot?1:0;
    tele::sunshade(a,p,h,radius,m,angle+.093f*seed,(seed%2?-.121f:.084f),quality,seed);
    if(!inshot)return;
    tele::deckchair(f.at(-.673f,0,.648f),angle-.129f,m,quality,seed);
    if(second)tele::deckchair(f.at(.695f,0,.571f),angle+.149f,seed%3?m:skyCloth,quality,seed+1);
    tavolino(f.shift(.008f,0,.852f),detail,seed);
}
} // namespace terrazza
inline void Workshop::boardwalk()const{
    terrazza::pierWall(*this,Front({-22.847f,.16f,2.25f},Z),35.81f,13);
    terrazza::pierWall(*this,Front({0,.16f,-15.589f},-X),45.69f,16);
    terrazza::pierWall(*this,Front({22.85f,.16f,2.25f},-Z),35.81f,13);
    for(int s:{-1,1}){
        Front b({-22.686f,.919f,s*6.754f},Z);
        if(casting(b.o,.84f))terrazza::lifeBelt(b,.362f);
        V stem={-22.654f,.16f,13.758f*s};
        if(casting(stem+Y*2.56f,3.872f)){
            lathe(stem,Y,X,lime,{{.236f,0},{.233f,.073f},{.159f,.144f},{.139f,.631f},{.104f,.711f},
                           {.112f,.792f},{.043f,.841f}},12);
            rod(stem+Y*.712f,stem+Y*.761f,.132f,verde,10);
            tele::pennon(*this,stem+Y*.783f,4.43f,Z+X*.45f,1.84f,.913f,s<0?1:0,2.185f*s);
        }
    }
    struct Cluster{float x,z,angle,h,r;M paint;int seed;};
    static constexpr Cluster pairs[]={
        {-18.03f,-11.63f,3.24f,2.383f,1.312f,limone,5},
        {-13.55f,-10.413f,2.98f,2.349f,1.287f,fragola,8},
        {-10.388f,-11.185f,3.133f,2.285f,1.155f,limone,9},
        {-3.017f,-10.016f,3.211f,2.374f,1.266f,fragola,10},
        {2.59f,-10.88f,3.063f,2.177f,1.18f,limone,11},
        {8.031f,-10.583f,2.88f,2.395f,1.22f,skyCloth,13},
        {14.4f,-10.952f,3.67f,2.26f,1.27f,fragola,14},
        {-19.338f,11.702f,-.143f,2.368f,1.25f,fragola,16},
        {-9.616f,12.161f,.197f,2.434f,1.155f,limone,21},
        {-6.807f,12.541f,-.056f,2.409f,1.161f,limone,22},
        {14.618f,12.089f,.11f,2.362f,1.315f,limone,25},
        {16.817f,10.311f,.26f,2.220f,1.128f,skyCloth,26},
        {18.39f,6.14f,1.743f,2.328f,1.239f,fragola,28},
        {18.35f,-5.42f,1.296f,2.217f,1.189f,limone,29}
    };
    for(auto& b:pairs){
        V p{b.x,.16f,b.z};
        if(!casting(p+Y*1.28f,2.237f))continue;
        terrazza::chaisePair(*this,p,b.angle,b.paint,b.seed,b.h,b.r);
    }
    // The outer edge of the shallow end is open for the axial camera.
    // Low slatted benches run parallel with the wall on either side.
    for(float s:{-1.f,1.f}){
        Front p({20.41f,.16f,s*2.8f},-Z);
        if(!casting(p.at(0,.49f),1.584f))continue;
        for(float x:{-1.f,1.f}){
            p.block(x,.229f,0,.091f,.458f,.49f,china);
            p.block(x,.598f,-.204f,.071f,.511f,.057f,verde);
        }
        for(int i=0;i<5;i++)p.block(0,.467f,-.22f+i*.11f,2.48f,.054f,.098f,i%2?fr:salt);
        for(int i=0;i<3;i++)p.block(0,.61f+i*.113f,-.218f,2.48f,.095f,.037f,salt);
    }
}
} // namespace summer
