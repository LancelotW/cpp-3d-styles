#pragma once
#include "promontory.h"
#include "landing.h"
#include "shingle.h"

namespace capua {
inline void coastland(Stage&g){
    // The central headland is cut into a number of terraces. Leave open sand
    // beneath the substructures. Above them the ancient town rises inland.
    M beachRock(rgb(101,83,69),SOIL,18,0,0,g.shot==RUN?vico::pebbles:nullptr);
    float nearL=g.shot==RUN?-84:-175,nearR=g.shot==RUN?170:190;
    if(g.shot!=TREE){
        for(int block=0;block<3;block++){
            float x0=block==0?-510:block==1?nearL:nearR;
            float x1=block==0?nearL:block==1?nearR:(g.shot==SURGE?1162:510);
            int nx=block==1?(g.shot==RUN?610:397):42;
            int nz=block==1?(g.shot==RUN?43:23):7;
            auto spot=[&](int i,int j){
                float x=mix(x0,x1,i/float(nx)),z=mix(-9.f,18.f,j/float(nz));
                float y=beach(x,z);
                if(abs(x)<37.f&&z>9.89f)y-=2.239f*ss(9.89f,18.17f,z);
                return V(x,y,z);
            };
            for(int i=0;i<nx;i++)for(int j=0;j<nz;j++){
                V a=spot(i,j),b=spot(i+1,j),c=spot(i+1,j+1),d=spot(i,j+1);
                g.tri(a,b,c,beachRock);g.tri(c,d,a,beachRock);
            }
        }
    }
    auto venture=[&](float xmin,float xmax,float start){
        int rows=91,steps=87;
        auto pt=[&](int i,int j){
            float x=mix(xmin,xmax,i/float(steps)),z=mix(start,464.f,j/float(rows));
            return V(x,grade(x,z)-.074f,z);
        };
        for(int i=0;i<steps;i++)for(int j=0;j<rows;j++){
            V a=pt(i,j),b=pt(i+1,j),c=pt(i+1,j+1),d=pt(i,j+1);
            if(!g.visible((a+c)*.5f,12))continue;
            V gravel=mix(rgb(167,137,97),rgb(101,104,58),ss(91.f,293.f,abs(a.x))+ss(324.f,410.f,a.z)*.21f);
            M dusty(gravel,SOIL,391);
            g.tri(a,b,c,dusty);g.tri(c,d,a,dusty);
        }
    };
    venture(-510,-2.74f,12.02f);venture(2.74f,510,12.02f);venture(-2.74f,2.74f,21.04f);
    if(g.shot==SURGE)venture(510.f,1162.f,12.02f);
    if(g.shot==TREE)return;
    for(int i=0;i<2894;i++){
        RNG stones(key(i,9361));
        float x=stones(-173.f,188.f),z=stones(.47f,14.f);
        if(abs(x)<2.42f&&z>7.7f)continue;
        float wet=ss(5.1f,.1f,z),berm=ss(7.31f,12.3f,z);
        float big=.6f*ss(32,49,abs(x));
        float w=(.018f+.337f*q4(stones()))*(.62f+.71f*wet+1.37f*berm+big);
        if(g.shot==RUN&&x<37&&x>-64)w*=.761f;
        if(g.shot!=RUN&&w<.047f)continue;
        float y=beach(x,z),size=stones(.57f,1.07f);
        V p(x,y,z);if(!g.visible(p,1.42f))continue;
        M stone(rgb(107,94,81)*stones(.429f,1.18f),ROCK,i);
        float a=stones(-1.57f,1.57f);
        g.oval(p,horizon(a)*w,Y*(w*size*.826f),horizon(a+PI*.5f)*(w*.78f),stone,5,3);
    }
    if(g.shot==RUN){
        for(int j=0;j<1783;j++){
            RNG r(key(j,1277));
            float x=r(-62.f,23.f),z=r(1.42f,6.13f)+.72f*sinf(x*.17f)+.671f*sinf(x*.037f+2.901f);
            V q(x,beach(x,z)-.013f,z);
            if(!g.visible(q,.34f))continue;
            float height=.017f+.076f*q4(r());
            if(r.test(.56f)){
                V dir=horizon(r(-.72f,.58f));
                V tip=q+dir*r(.037f,.236f)+Y*height;
                g.wire(q,tip,r(.011f,.034f),M(rgb(72,59,39)*r(.62f,1.31f),TRUNK,j));
                if(j%3==0)g.wire(tip,tip+X*.071f-Y*height,.014f,M(rgb(113,92,62),STRAW,j));
            }else{
                g.oval(q,X*height*1.341f,Y*height,Z*height*.93f,M(rgb(114,106,87)*r(.581f,1.571f),ROCK,j),5,3);
            }
        }
    }
    cliffs(g);
}
inline void wickerEdge(Stage&g,V p,float r,float height,int seed){
    M reed(rgb(138,108,66),REED,seed),band(timber(seed),WOOD,seed);
    g.cyl(p,p+Y*height,r*.73f,reed,11,r);
    g.rim(p+Y*height,X,Z,r,.033f,band,13);
    g.rim(p+Y*.041f,X,Z,r*.76f,.026f,band,13);
    for(int j=0;j<9;j++){
        V a=horizon(j*TAU/9);
        g.wire(p+a*r*.74f,p+Y*height+a*r,.019f,band);
    }
}
inline void vault(Stage&g,float x,int count){
    float z=12.01f,y=1.695f,H=8.39f,spring=4.079f,r=2.236f,width=5.63f,D=8.17f;
    Plane L(V(x,0,z));
    M pier(rgb(162,136,103)*(.853f+.182f*h(count,29)),ASHLAR,194,1);
    M lintel(rgb(206,175,132)*(.946f+.105f*h(count,145)),ASHLAR,486,2);
    M brick(rgb(158,82,54),BRICK,64);
    M dark(rgb(123,96,78),INTERIOR,count,.811f);
    arch(g,L,r,spring,H,y,D,pier,dark,M(rgb(189,127,85),BRICK,count),23,.349f);
    for(float sign:{-1.f,1.f}){
        float k=width*.5f-r;
        L.block(g,sign*(r+k*.5f),(H+1.f)*.5f,.993f,k+.003f,H-1,1.986f,pier);
        g.face(L.at(sign*(r-.003f),.5f*(spring+1.f)+.019f,1.297f),Y*(spring-1.f+.073f),Z*2.59f,dark);
        L.block(g,sign*(r+.252f),spring-.074f,-.047f,.684f,.214f,.33f,lintel);
        L.block(g,sign*(r+.265f),2.049f,-.064f,.61f,.447f,.32f,pier);
        for(int j=0;j<4;j++){
            float h=2.76f+j*.763f;
            L.wall(g,sign*(r+.29f),h,-.116f,.54f,.197f,brick);
        }
    }
    for(int i=0;i<3;i++)L.block(g,0,6.871f+.131f*i,-.028f,width+.002f,.138f,.148f,brick);
    L.block(g,0,7.229f,-.029f,width+.024f,.139f,.214f,lintel);
    L.block(g,0,H-.297f,-.012f,width+.013f,.191f,.243f,lintel);
    L.block(g,0,H-.069f,-.017f,width+.016f,.14f,.381f,lintel);
    L.block(g,0,1.523f,D*.5f-.374f,width, .519f,D+.794f,pier);
    L.wall(g,0,4.64f,D,5.41f,6.74f,dark);
    L.block(g,0,H+.277f,.099f,width+.007f,.55f,.363f,M(rgb(203,175,131),PLASTER,64));
    L.block(g,0,H+.584f,.073f,width+.004f,.113f,.484f,lintel);
    if((count+9)%3!=0)L.block(g,-width*.48f,H+.447f,.173f,.443f,.947f,.479f,lintel);
    if(g.shot!=TERRACE)shedContents(g,L,count);
    RNG r0(key(count,27));
    int n=r0.i(3);
    for(int i=0;i<n;i++){
        V p=L.at(r0(-1.86f,1.83f),1.796f,r0(.26f,3.67f));
        wickerEdge(g,p,r0(.19f,.48f),r0(.37f,.951f),count*7+i);
    }
    if(count==-4||count==1||count==4)wick(g,L.at(count<0?1.79f:-1.85f,3.14f,1.01f),count+812,1.87f);
    if(count==5||count==-1||count==2){
        M wood(timber(count),WOOD,count);
        for(int i=0;i<5;i++){
            float off=.51f+.25f*i;
            beam(g,L.at(off,1.78f,-.42f),L.at(off+.42f,4.215f,.67f),.17f,.11f,wood);
        }
    }
}
inline void stairs(Stage&g,V start,V rise,V span,int n,M m){
    for(int i=0;i<n;i++){
        V a=start+rise*i;
        V step=rise-Y*rise.y;
        g.face(a+Y*rise.y*.5f,span,Y*(rise.y+.001f),m);
        g.face(a+Y*rise.y+step*.5f,span,step,m);
    }
}
inline void shoreWorks(Stage&g){
    if(g.shot==TREE)return;
    for(float sign:{-1.f,1.f})for(int i=0;i<6;i++)vault(g,sign*(2.74f+5.63f*(i+.5f)),int(sign)*(i+1));
    M blocks(rgb(169,142,113),ASHLAR,42),marble(rgb(213,193,158),MARBLE,947);
    auto a=V(0,1.201f,7.5f);
    V rise(0,(8.39f-a.y)/37,(21.1f-a.z)/37);
    stairs(g,a,rise,X*5.58f,37,blocks);
    for(int s:{-1,1}){
        V p=a+X*(s*2.58f);
        V top=p+rise*37.f;
        g.quad(p-Y*.52f,top-Y*7.61f,top+Y*.48f,p+Y*.48f,blocks);
        beam(g,p+Y*.43f,top+Y*.43f,.417f,.192f,marble);
        for(int i=0;i<6;i++){
            V P=p+rise*(i*7.28f)+Y*.083f;
            g.box(P+Y*.31f,V(.49f,1.11f,.488f),blocks);
            g.box(P+Y*.886f,V(.57f,.124f,.572f),marble);
        }
        g.box(V(2.64f*s,7.8f,12.18f),V(.415f,2.47f,.454f),blocks);
        if(s<0)wick(g,p+rise*9+Y*1.27f,92,2.4f);
    }
    fishingBeach(g);
    for(int i:{-4,-3,1,4}){
        V p=strandPoint(i*6.43f,8.74f);
        for(int j=0;j<=abs(i)-2;j++){
            V q=p+X*j*.739f-Z*.221f*cosf(1.69f*j);
            q.y=beach(q.x,q.z);
            wickerEdge(g,q-Y*.043f,.262f+.127f*h(i,j),.384f+.347f*h(i,j,5),48*i+j);
            g.foot(q,.361f,.791f);
        }
    }
}
}
