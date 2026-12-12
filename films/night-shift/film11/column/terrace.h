#pragma once
#include "tableware.h"
#include "monuments.h"
#include "washing.h"
#include "cuttings.h"
#include "espalier.h"

namespace capua {
inline void shutterLeaves(Stage&g,const Plane&L){
    float s=g.s;
    float knock1=gaussian((s-24.581f)*29.f),knock2=gaussian((s-24.827f)*33.f);
    float a=.481f+.027f*sinf(s*3.8f)+.083f*sinf(s*2.16f)+.094f*knock1+.071f*knock2;
    V anchor=L.at(-.823f,-1.53f,1.868f);
    V edge=L.r*sinf(a)+L.d*cosf(a),face=L.r*cosf(a)-L.d*sinf(a);
    M board(rgb(111,69,39),PLANK,87),batten(rgb(74,46,30),WOOD,8),hardware(rgb(65,53,42),IRON,7);
    L.block(g,-1.184f,-.301f,1.932f,.503f,2.736f,.295f,M(rgb(186,121,82),PLASTER,312));
    g.block(anchor-.058f*L.r+Y*1.118f,L.r*.106f,L.d*.216f,Y*2.718f,batten);
    for(int i=0;i<5;i++){
        V at=anchor+edge*(.0613f+.1336f*i)+Y*(1.091f+.004f*h(i,839));
        g.block(at,edge*.129f,Y*2.286f,face*.038f,M(board.c*(.77f+.319f*h(i,871)),PLANK,871+i));
        for(float y:{.39f,1.468f,1.943f}){
            V p=at+Y*(y-1.091f)+face*.057f;
            g.cyl(p,p+face*.011f,.006f,hardware,8);
        }
    }
    for(float y:{.39f,1.468f,1.943f}){
        V p=anchor+Y*y;
        g.block(p+edge*.344f+face*.034f,edge*.663f,face*.042f,Y*.101f,batten);
        g.cyl(p-Y*.085f,p+Y*.081f,.019f,hardware,11);
        g.block(p+edge*.14f+face*.041f,edge*.308f,face*.019f,Y*.063f,hardware);
    }
    V handle=anchor+Y*1.432f+edge*.571f;
    g.cyl(handle,handle+face*.079f,.019f,hardware,10);
    g.rim(handle+face*.084f-Y*.037f,edge,Y,.04f,.01f,hardware,19);
}
inline void runner(Stage&g,const Plane&L,float y){
    V flax=rgb(91,121,124);
    float width=.413f;
    auto at=[&](float u,float v){
        float a=-(v-.318f);
        float fall=ss(.512f,.644f,v);
        float x=(u-.5f)*width+.264f+.017f*sinf(v*4.17f)+.086f*(v-.22f);
        float height=-max(0.f,v-.579f)-.013f*fall;
        float weave=.0064f*sinf(x*58.3f+v*4.3f+.6f*sinf(x*33.71f))+ .009f*sinf(u*11.37f-2.76f*v);
        float sway=.053f*sinf(6.17f*v+1.7f*g.s+u*2.11f);
        float lift=ss(.582f,.776f,v)*(.137f+.028f*sin(u*8.41f));
        float d=max(a,-.281f)-fall*(weave+sway+lift);
        return L.at(x,y+.014f+height+weave*(1-fall)+fall*(.037f*u-.011f),1.593f+d);
    };
    auto vert=[&](float u,float v){
        V p=at(u,v),n=un(cross(at(u+.003f,v)-at(u-.003f,v),at(u,v+.003f)-at(u,v-.003f)));
        return PN{p,n,u*width,v};
    };
    for(int i=0;i<25;i++)for(int j=0;j<36;j++){
        float u=i/25.f,U=(i+1.f)/25.f,v=.027f*j,T=.027f*(j+1);
        PN A=vert(u,v),B=vert(U,v),C=vert(U,T),D=vert(u,T);
        V c=j==31||j==33?rgb(209,192,154):flax;
        M cloth(c,LINEN,1701,0,.972f,rettedLinen);
        g.facet(A,B,C,cloth);g.facet(A,C,D,cloth);
    }
    RNG r(3922);
    for(int n=0;n<170;n++){
        V p=at(n/170.f,.971f);
        V q=p-Y*r(.017f,.056f)-L.d*r(.001f,.021f);
        g.wire(p,q,r(.0009f,.0024f),M(flax,LINEN,n));
    }
}
inline void marbleDust(Stage&g,const Plane&L,float y){
    RNG r(143322);
    M dark(rgb(77,45,28),PITCH,17),limeDust(rgb(216,193,147),PLASTER,77);
    for(int j=0;j<613;j++){
        float x=r(-.86f,1.156f),z=r(1.277f,1.909f);
        if(x>.11f&&x<.56f)continue;
        V p=L.at(x,y+.0014f,z);
        float a=r(.00048f,.006f);
        g.tri(p+L.r*a,p+L.d*a*1.63f,p-L.d*a*.457f-Y*.0012f,r.test(.49f)?dark:limeDust);
    }
    for(int j=0;j<27;j++){
        float x=r(-.72f,1.12f),z=r(1.281f,1.791f);
        if(x>.092f&&x<.53f)continue;
        V p=L.at(x,y+.0018f,z);
        V dir=horizon(r(-PI,PI));
        g.wire(p,p+dir*r(.011f,.083f),r(.00037f,.00211f),M(rgb(102,81,64)*r(.481f,1.02f),TRUNK,j));
    }
}
inline void shelf(Stage&g,const Plane&L){
    float y=-.571f;
    M wood(timber(11),WOOD,190),stuccoM(rgb(192,124,79),PLASTER,42);
    L.block(g,.066f,y-.431f,1.58f,2.16f,.821f,.456f,stuccoM);
    L.block(g,.072f,y-.113f,1.58f,2.227f,.137f,.526f,wood);
    for(int i=0;i<4;i++){
        V p=L.at(.063f,y-.029f,1.35f+.158f*i);
        g.block(p,L.r*2.231f,Y*.063f,L.d*.155f,M(rgb(139,98,56)*(.85f+.181f*h(i,91)),PLANK,33+i));
    }
    L.block(g,1.047f,y-.381f,1.41f,.117f,.678f,.149f,wood);
    L.block(g,-.926f,y-.421f,1.41f,.095f,.747f,.127f,wood);
    marbleDust(g,L,y+.00281f);
    runner(g,L,y+.008f);
    ewer(g,L.at(-.227f,y+.002f,1.481f),.522f,.174f,un(-L.r*.957f-L.d*.236f),366,0);
    ewer(g,L.at(-.489f,y+.002f,1.764f),.312f,.107f,un(L.r*.68f+L.d*.687f),98,1);
    tableFruit(g,L.at(.283f,y+.024f,1.716f));
    ewer(g,L.at(.759f,y+.002f,1.793f),.274f,.121f,un(L.r*.932f-L.d*.431f),77,2);
    oilBowl(g,L.at(.928f,y+.002f,1.469f),.091f,.119f,91,1);
    g.foot(L.at(-.227f,y+.003f,1.481f),.081f,.811f,.079f);
    g.foot(L.at(-.489f,y+.003f,1.764f),.052f,.89f,.029f);
    g.foot(L.at(.283f,y+.021f,1.716f),.113f,.822f,.066f);
    g.foot(L.at(.759f,y+.003f,1.793f),.055f,.891f,.042f);
    g.foot(L.at(.928f,y+.004f,1.469f),.054f,.834f,.026f);
    g.foot(L.at(-.018f,y+.006f,1.409f),.027f,.939f,.018f);
    // A cut sprig and one fallen fruit on the sill.
    V fruit=L.at(-.018f,y+.026f,1.409f);
    g.oval(fruit,L.r*.024f,Y*.025f,L.d*.038f,M(rgb(84,59,41),POTTERY,829,0,0,figskin),23,13);
    shelfCuttings(g,L,y+.002f);
}
inline void corniceShade(Stage&g,const Plane&L){
    M wood(timber(17),WOOD,977),cord(rgb(144,103,60),ROPE,971);
    V a=L.at(-1.19f,.923f,-.47f),b=L.at(2.19f,.893f,-.47f);
    V reach=L.d*3.24f-Y*.429f;
    Sailcloth sail(g,a,b,reach,240);
    sail.spread(rgb(226,203,161),.471f,2,false,true);
    g.cyl(a+reach-L.r*.097f,b+reach+L.r*.097f,.024f,wood,9);
    for(V p:{a,b}){
        g.cyl(p,p+reach,.032f,wood,9);
        V pt=p+reach;
        g.cyl(pt-L.d*.078f-Y*.055f,pt-Y*.021f,.038f,wood,8);
        V n=pt+L.d*.044f;
        for(int i=0;i<5;i++){
            V p0=n+L.r*(.005f*(i-2));
            g.rim(p0,Y,L.d,.046f,.0061f,cord,11);
        }
    }
    V hang=b+reach+L.r*.06f;
    V tip=hang-Y*(.333f+.014f*sin(g.s*2.01f))+L.r*(.064f*sin(g.s*3.11f))*.71f+L.d*(.042f*cosf(g.s*3.5f));
    g.cable(hang,tip,.013f,.0061f,cord,9);
    g.rim(tip-Y*.016f,L.r,Y,.027f,.0063f,cord,11);
}
inline void behind(Stage&g){
    M limeStone(rgb(189,153,111),PLASTER,91);
    M wood(timber(4),WOOD,17);
    // Wall, shutters and the projecting trellis share the hall's true
    // rear-plane transform so their shadows stay joined through the move.
    Plane court(V(8.79f,8.354f,23.1f),-.028f);
    Plane gallery(court.at(-8.311f,-8.354f,9.7095f),-court.r,-court.d);
    for(int i=-1;i<=5;i++){
        V p=gallery.at(-(-3.311f+i*3.471f),13.584f,-.002f);
        Plane wing(p,gallery.r,gallery.d);
        opening(g,wing,1.07f,1.714f,9361+i,2,true,false);
    }
    M sunbleach(rgb(190,142,93),PLASTER,689),rust(rgb(138,69,42),PAINT,667);
    for(int i=0;i<9;i++){
        float x=7.61f-i*4.061f;
        gallery.block(g,x,16.583f,-.087f,4.054f,.223f,.201f,sunbleach);
        gallery.block(g,x,16.384f,-.052f,4.059f,.064f,.131f,rust);
    }
    espalier(g,gallery);
    V lamp=V(-18.79f,16.41f,36.76f);
    for(int i=0;i<4;i++){
        V p=lamp+X*(4.446f*i);
        g.cyl(p-Y*2.856f,p+Y*.411f,.053f,wood,7);
    }
    washline(g,lamp,lamp+X*9.33f,13,7,2);
    home(g,Plane(V(-30.96f,grade(-31,36),36.23f),-.093f),6.11f,5.94f,2,3573,3);
    Plane hut(V(-13.83f,grade(-14,38),39.77f),-.045f);
    home(g,hut,6.1f,6.86f,2,881,3);
    V p=V(-11.734f,16.86f,38.117f);
    g.cyl(p-Y*3.66f,p+Y*.197f,.052f,wood,8);
    V q=V(-29.27f,17.162f,37.296f);
    g.cyl(q-Y*3.66f,q+Y*.197f,.047f,wood,8);
    washline(g,p,q,4965,9,2);
    dryYard(g,V(-9.623f,18.427f,34.538f),V(-24.861f,19.629f,35.47f),1934);
    olive(g,{-28.1f,10.821f,34.7f},7.11f,477,2);
    // Arcade and an inland return of the garden wall.
    Plane returnWall(V(-14.63f,8.38f,35.21f),-.029f);
    returnWall.block(g,0,1.15f,-.51f,12.3f,2.1f,.334f,limeStone);
    for(int i=0;i<3;i++)column(g,returnWall.at(2.3f*i,2.17f,-.41f),3.74f,.184f,441+i,true,1);
}
inline void viewToSea(Stage&g){
    Plane L(V(-22.78f,24.06f,49.62f),2.755f);
    shutterLeaves(g,L);shelf(g,L);corniceShade(g,L);
    behind(g);
    // The open section of parapet sits below lens level, with the roof
    // garden receding into the lane at right.
    M limePanel(rgb(198,158,123),PLASTER,64),capstone(rgb(211,182,135),MARBLE,711);
    L.block(g,2.91f,-1.315f,1.61f,3.669f,.882f,.288f,limePanel);
    L.block(g,2.91f,-.877f,1.61f,3.691f,.078f,.413f,capstone);
    L.block(g,2.2f,-1.851f,.88f,6.571f,.186f,3.77f,limePanel);
}
}
