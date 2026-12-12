#pragma once
#include "lettering.h"
#include "canvas.h"
namespace summer {
namespace idro {
inline void upright(Front f,int index){
    f.block(0,.15f,0,.543f,.30f,.637f,salt);
    f.block(0,.366f,0,.498f,.13f,.536f,verde);
    f.block(0,.497f,0,.46f,.131f,.497f,ice);
    f.block(0,1.344f,0,.343f,1.68f,.438f,lime);
    f.block(0,2.148f,0,.426f,.101f,.488f,salt);
    f.block(0,2.049f,0,.363f,.047f,.457f,brass);
    f.block(0,2.269f,0,.475f,.142f,.58f,salt);
    for(int s:{-1,1})f.block(s*.121f,1.287f,.229f,.038f,1.463f,.027f,salt);
    f.block(0,1.286f,.221f,.113f,1.383f,.016f,crema);
    f.block(0,1.286f,.233f,.062f,1.366f,.010f,edge);
    f.block(0,.55f,0,.452f,.042f,.505f,china);
    if(index%3==0){
        f.block(0,1.693f,.264f,.083f,.29f,.063f,aged);
        rod(f.at(0,1.801f,.276f),f.at(0,1.867f,.511f),.017f,brass,7);
        rod(f.at(0,1.833f,.494f),f.at(0,1.872f,.494f),.061f,brass,8);
        egg(f.at(0,1.732f,.494f),{.109f,.123f,.109f},salt,X,Y,8,5);
    }
}
inline void arch(Front f,int n,bool center){
    constexpr float r=1.265f,spring=2.288f;
    float height=center?1.182f:1.037f,top=center?3.76f:3.654f;
    auto p=[&](float a,float d,float z){
        return f.at((r+d)*cosf(a),spring+(height+d)*sinf(a),z);
    };
    for(int i=0;i<n;++i){
        float a0=piS*i/n,a1=piS*(i+1)/n;
        V A=p(a0,0,.208f),B=p(a1,0,.208f),C=p(a0,0,-.369f),D=p(a1,0,-.369f);
        V U=f.at((r+.18f)*cosf(a0),top,.208f),W=f.at((r+.18f)*cosf(a1),top,.208f);
        quad(A,B,D,C,lime*.929f);
        quad(A,B,W,U,lime);
        quad(C,D,W-f.f*.577f,U-f.f*.577f,warm);
        // Two limestone reveals and a glazed radial band.
        auto ring=[&](float r1,float r2,float z,float zz,M m){
            quad(p(a0,r1,z),p(a1,r1,z),p(a1,r2,zz),p(a0,r2,zz),m);
        };
        ring(0,.021f,.232f,.284f,china);
        ring(.021f,.113f,.284f,.284f,salt*(.964f+.047f*grainS(i,517)));
        ring(.113f,.144f,.284f,.262f,center?miele:crema);
        ring(.144f,.173f,.262f,.209f,edge);
        ring(.001f,.002f,.208f,.233f,salt);
    }
    for(float s:{-1.f,1.f}){
        float x=1.3575f*s;
        f.block(x,(spring+top)*.5f,-.081f,.185f,top-spring,.578f,lime);
        f.pane(x,(spring+top)*.5f,.210f,.184f,top-spring,lime);
    }
    quad(f.at(-.113f,spring+height-.035f,.301f),f.at(.113f,spring+height-.035f,.301f),
        f.at(.157f,spring+height+.211f,.301f),f.at(-.157f,spring+height+.211f,.301f),crema);
    f.block(0,spring+height+.164f,.302f,.329f,.051f,.077f,salt);
    // Lath and stucco ceiling, soffit visible along the length of the arcade.
    for(int k=0;k<4;++k)f.block(0,3.595f,-.61f-k*.733f,2.898f,.084f,.074f,salt);
    rod(f.at(0,3.69f,-1.08f),f.at(0,3.19f,-1.08f),.015f,aged,6);
    rod(f.at(0,3.16f,-1.08f),f.at(0,3.237f,-1.08f),.112f,.051f,brass,8);
    egg(f.at(0,3.032f,-1.08f),{.147f,.18f,.147f},fr,X,Y,8,5);
}
inline void terraceClock(Front f,float q,const Workshop& a){
    V p=f.o;
    rod(p-f.f*.086f,p+f.f*.032f,q*1.071f,ottanio,32);
    rod(p+f.f*.032f,p+f.f*.058f,q,china,32);
    ribbon(p+f.f*.059f,f.r*(q*.954f),Y*(q*.954f),0,turnS,.964f,brass,32);
    for(int k=0;k<12;k++){
        float a=k*piS/6;V u=f.r*sinf(a)+Y*cosf(a);
        V r=cross(u,f.f);
        rect(f.at(0,0,.064f)+u*q*.778f,r*(k%3?.012f:.024f),u*q*(k%3?.068f:.096f),navy);
    }
    float time=15.0f*3600+36*60+a.t;
    auto hand=[&](float v,float length,float thickness,M m,float d){
        V u=f.r*sinf(v)+Y*cosf(v);V back=f.at(0,0,d);
        strip(back-u*(q*.103f),back+u*(length*q),cross(u,f.f)*thickness,m);
    };
    hand(time*turnS/43200,.52f,.029f,navy,.068f);
    hand(time*turnS/3600,.71f,.019f,navy,.071f);
    hand(floorf(time)*turnS/60,.815f,.007f,cinnabar,.074f);
    f.lip(0,0,.077f,.092f,.092f,brass,10);
}
inline void marquee(const Workshop& a){
    Front f({0,.16f,16.67f});
    // Seven steps in the profile of the letter board. Side wings return
    // into the base of the roof terrace behind two electric station clocks.
    f.block(0,4.147f,-.17f,11.84f,.821f,.678f,crema);
    f.block(0,4.358f,-.21f,9.505f,1.088f,.728f,lime);
    f.block(0,4.875f,-.21f,9.691f,.089f,.869f,edge);
    f.block(0,4.928f,-.20f,9.627f,.029f,.844f,ottanio);
    f.block(0,4.248f,.156f,9.261f,.886f,.092f,salt);
    f.block(0,3.869f,.244f,9.330f,.061f,.122f,miele);
    f.block(0,4.796f,.215f,9.360f,.037f,.072f,miele);
    f.block(0,4.762f,.198f,9.380f,.011f,.088f,cinnabar);
    // Baked enamel faces on small metal spacers stand proud of the wall.
    for(int k=0;k<3;k++){
        float d=k*.021f;
        capitals(f.at(.014f-d*.36f,4.318f+d*.29f,.213f+d),X,Y,
          "LIDO AURORA",.679f,k==2?cinnabar:k==1?russet:brass,.202f,.148f,22);
    }
    for(float s:{-1.f,1.f}){
        float x=s*5.364f;
        f.block(x,4.46f,-.064f,1.26f,.219f,.477f,lime);
        f.block(x,4.596f,-.064f,1.331f,.08f,.547f,edge);
        terraceClock(f.shift(x,4.25f,.234f),.407f,a);
        auto pt=f.at(x,4.626f,-.03f);rod(pt,pt+Y*.342f,.149f,.067f,lime,9);
        tele::pennon(a,pt+Y*.341f,2.056f,X+Z*.337f,1.23f,.703f,s<0?0:1,4+s);
    }
    f.block(0,5.039f,-.138f,2.74f,.179f,.581f,lime);
    f.block(0,5.148f,-.118f,2.862f,.063f,.641f,edge);
    f.block(0,5.176f,.063f,2.826f,.029f,.292f,miele);
    for(float s:{-1.f,1.f})for(int k=0;k<3;k++){
        float w=.876f-.145f*k;
        f.block(s*(.581f+w*.5f),5.464f-.101f*k,-.116f,w,.052f,.076f,brass);
    }
    rod(f.at(0,5.357f,-.207f),f.at(0,5.357f,.038f),.646f,lime,38);
    rod(f.at(0,5.357f,.038f),f.at(0,5.357f,.074f),.597f,ottanio,38);
    rod(f.at(0,5.357f,.074f),f.at(0,5.357f,.087f),.554f,china,38);
    aurora(f.shift(0,5.241f,.089f),.484f,corallo,ottanio);
}
inline void fanlight(Front f,M wood,int n){
    // Inside wall of the gallery. Doors, glazing bars and square vents.
    f.block(0,1.763f,-.072f,2.911f,3.526f,.144f,glaze(warm,crema,.75f));
    f.block(0,1.272f,.023f,2.363f,2.544f,.059f,ink);
    f.block(0,.22f,.071f,2.351f,.44f,.055f,wood);
    for(int side:{-1,1}){
        float x=.575f*side;
        f.pane(x,1.46f,.061f,1.110f,2.067f,wood*.77f);
        f.pane(x,1.661f,.068f,.94f,1.417f,glaze(ottanio,navy,.4f+.45f*grainS(n,side,788)));
        for(int i=-1;i<=1;++i)f.pane(x+i*.249f,1.649f,.083f,.026f,1.379f,wood);
        f.pane(x,1.699f,.086f,.909f,.029f,wood);
        f.pane(x,.628f,.082f,.969f,.426f,wood);
        f.block(x-side*.414f,1.083f,.106f,.032f,.19f,.084f,brass);
    }
    f.block(0,2.615f,.012f,2.437f,.127f,.226f,salt);
    f.pane(0,2.927f,.020f,2.13f,.382f,ink);
    for(int s=0;s<5;++s)
        f.block(0,2.778f+s*.074f,.071f,2.14f,.038f,.114f,wood);
}
} // namespace idro

inline void Workshop::gallery()const{
    Front club({0,.16f,16.82f});
    if(!casting(club.at(0,2.2f,-1.5f),21.2f))return;
    // Fourteen bays, with a deeper box over every second pair. Sun passes
    // right through the open arches on the seaward side of the reading room.
    for(int i=-7;i<=7;i++){
        Front v=club.shift(i*2.9f,0,0);
        if(casting(v.at(0,1.48f),1.99f))idro::upright(v,i);
    }
    for(int i=-7;i<7;i++){
        Front v=club.shift((i+.5f)*2.9f,0,0);
        bool middle=i>=-2&&i<2;
        if(!casting(v.at(0,2,-1.6f),3.88f))continue;
        int tier=(c.shot==WITHDRAW||c.shot==LIDO||px(v.o)>84)?1:0;
        idro::arch(v,tier?20:12,middle);
        v.block(0,3.653f,-1.561f,2.901f,.178f,3.874f,salt);
        v.block(0,3.731f,-1.561f,2.901f,.122f,4.133f,crema);
        v.block(0,3.817f,-1.561f,2.901f,.084f,4.247f,china);
        v.block(0,3.853f,-1.528f,2.901f,.037f,4.196f,ottanio);
        v.block(0,3.741f,.524f,2.905f,.029f,.019f,corallo);
        v.block(0,3.61f,.323f,2.905f,.075f,.239f,lime);
        if(!middle){
            // Cast-iron balusters on a low roof garden, sheltered between fins.
            v.block(0,3.928f,.048f,2.90f,.139f,.188f,lime);
            v.block(0,4.283f,.048f,2.90f,.048f,.081f,verde);
            for(int j=0;j<9;j++){
                float x=-1.45f+j*2.9f/9;
                if(j==0){v.block(x,4.096f,.048f,.127f,.439f,.148f,salt);
                     v.block(x,4.301f,.048f,.166f,.049f,.177f,edge);}
                else v.pane(x,4.127f,.049f,.022f,.282f,verde);
            }
        }
        bool open=i==-4||i==-3||i==-5||i==2||i==4||i==5;
        if(open){
            v.block(0,.25f,-3.318f,2.909f,.499f,.226f,lime);
            v.block(0,.49f,-3.322f,2.909f,.062f,.282f,edge);
            rod(v.at(-1.45f,1.007f,-3.32f),v.at(1.45f,1.007f,-3.32f),.025f,verde,7);
            for(int j=0;j<8;j++)v.block((j-4)*.3625f,.737f,-3.318f,.031f,.496f,.031f,salt);
        }else idro::fanlight(v.shift(0,0,-3.285f),i%2?riviera:verde,i);
        if(i%2==0)v.block(-1.441f,1.836f,-1.991f,.163f,3.672f,2.86f,lime);
        if(i<-4||i>=3||i==-2||i==1){
            M m=i==-2||i==1?fragola:i%2?limone:skyCloth;
            tele::canopy(*this,v.shift(0,2.671f,.139f),2.492f,.944f,.305f,11,m,i*1.418f,tier,.211f);
        }
    }
    if(casting({0,4.659f,16.7f},6.24f))idro::marquee(*this);
    for(float s:{-1.f,1.f}){
        Front end=club.shift(s*20.31f,0,0);
        if(!casting(end.at(0,2.32f,-1.65f),3.7f))continue;
        end.block(0,1.782f,-1.817f,.37f,3.564f,3.436f,lime);
        end.block(0,3.721f,-1.58f,.60f,.23f,4.166f,crema);
        end.block(0,3.87f,-1.58f,.637f,.108f,4.267f,edge);
        if(s>0)tele::pennon(*this,end.at(0,3.923f,-.512f),2.35f,X+Z*.227f,1.287f,.687f,s<0?3:0,s*8.4f);
    }
}
} // namespace summer
