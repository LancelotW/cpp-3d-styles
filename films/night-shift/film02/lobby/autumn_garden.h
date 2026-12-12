#pragma once
#include "autumn_leaf.h"

namespace october {
namespace garden {
const Mat iron(0x263331,.54f,.57f,0,BRASS),oldGreen(0x35554c,.54f,.26f,0,BRASS),edge(0x788475,.52f,.45f,0,BRASS);
const Mat marble(0xb9a98b,.71f,0,0,STONE), slate(0x5b5a51,.82f,0,0,STONE);

inline void slab(Scene&s,float x0,float x1,float z0,float z1,float y,Mat mat){
    s.quad({x0,y,z0},{x1,y,z0},{x1,y,z1},{x0,y,z1},mat);
}
inline void rail(Scene&s,float x,float xx,float z){
    float height=.773f;
    int m=int((xx-x)/1.86f+.5f);
    float width=(xx-x)/m;
    for(int k=0;k<=m;k++){
        float u=x+k*width;V base(u,.064,z);
        s.box(base+Y*(height*.50f),{.054,height,.054},iron);
        s.box(base+Y*.06,{.09,.125,.092},iron);
        s.box(base+Y*(height-.053f),{.084,.043,.084},oldGreen);
        s.ball(base+Y*(height+.021f),{.046,.051,.046},oldGreen,7,4);
        if(k==m)break;
        V v(u+width*.5f,.072,z);
        s.box(v+Y*.105f,{width,.025,.041},iron);
        s.box(v+Y*(height-.087f),{width,.038,.048},iron);
        s.box(v+Y*(height-.065f),{width,.006,.043},edge);
        for(int j=1;j<=10;j++){
            V p(u+width/11*j,.132,z);
            s.box(p+Y*.28,{.016,.60,.016},iron);
            s.cone(p+Y*.616,p+Y*.709,.023f,.002f,iron,4);
        }
    }
    s.box({(x+xx)*.5,.015,z},{xx-x,.13,.21},marble);
}
inline void seat(Scene&s,V p,float yaw){
    // Enamelled iron straps, sun-bleached chestnut and a thin exposed arris.
    V r=side(yaw),f=-horiz(yaw);
    auto at=[&](float x,float y,float z){return p+r*x+Y*y+f*z;};
    for(float x:{-.684f,.684f}){
        s.box(at(x,.011,.119),{.089,.038,.144},iron);
        for(float j:{-1.f,1.f}){
            s.cone(at(x,.036,j*.224),at(x,.414,j*.132),.025,.044,oldGreen,7);
            s.tube(at(x,.047,j*.222),at(x,.229,-j*.06),.014,iron,5);
        }
        s.tube(at(x,.396,-.224),at(x,.397,.224),.035,oldGreen,7);
        s.tube(at(x,.392,-.195),at(x,.884,-.362),.028,oldGreen,7);
        V prev=at(x,.408,.168);
        for(int i=1;i<=9;++i){
            float a=i/9.f;
            V z=at(x,.413+.205*std::sin(1.61f*a),.169-.424*a);
            s.tube(prev,z,.022,oldGreen,6);prev=z;
        }
        s.ball(prev,{.047,.032,.047},oldGreen,8,5);
    }
    for(int i=0;i<6;i++){
        float a=(i-2.5f)*.074f;
        s.oriented(at(0,.433+.41*a*a,a),r*.911,Y*.0145,f*.0335,
            Mat(tint(0x8b6038,1+.038f*std::sin(i*17.f)),.64,0,0,WALNUT));
    }
    for(int i=0;i<5;i++){
        V q=at(0,.514+i*.08,-.214-i*.027);
        s.oriented(q,r*.922,(Y-f*.305f)*.035f,(f+Y*.305f)*.014,
            Mat(tint(0x956940,.96f+.049f*std::sin(i*9.23f)),.55,0,0,WALNUT));
        for(float d:{-.684f,.684f})s.ball(q+r*d+f*.016,{.008,.008,.005},iron,5,3);
    }
}
inline void lamp(Scene&s,V p,float h){
    auto shaft=[&](float a,float b,float r,float rr,Mat m){
        s.cone(p+Y*(a*h),p+Y*(b*h),r*h,rr*h,m,10);
    };
    shaft(0,.081,.212,.185,iron);shaft(.081,.134,.166,.14,oldGreen);
    shaft(.134,.512,.129,.089,iron);shaft(.512,.622,.101,.056,oldGreen);
    shaft(.622,2.73,.051,.032,oldGreen);
    for(float y:{.081f,.14f,.46f,.512f,.58f,.647f,2.464f,2.545f,2.685f}){
        float r=y<.20f?.158f:y<.53f?.112f:y<.61f?.086f:.059f;
        shaft(y,y+.023f,r,r*.968f,y>.62f?edge:oldGreen);
    }
    shaft(2.69,2.74,.063,.169,iron);shaft(2.74,2.772,.169,.142,oldGreen);
    shaft(2.773,3.064,.122,.173,Mat(0xe3daba,.39,.07,.155));
    shaft(3.062,3.092,.197,.209,iron);shaft(3.092,3.214,.214,.042,oldGreen);
    for(int j=0;j<6;j++){
        V d=horiz(j*tau/6.f);
        s.tube(p+(Y*2.752f+d*.14)*h,p+(Y*3.069f+d*.19)*h,.011*h,iron,5);
    }
    shaft(3.209,3.323,.044,.009,oldGreen);
    s.ball(p+Y*(3.265f*h),V(.037,.047,.037)*h,iron,7,4);
}
inline float walk(float z){return -.614f+.104f*(-z-6.f)+.29f*std::sin(z*.417f+.39f);}
inline void avenue(Scene&s){
    Rng rng(7481);
    // Cream portico slabs with worn bevels against a dark strip of setts.
    slab(s,-30,30,-.105,-1.637,-.008,Mat(0x6d6558,.82,0,0,STONE));
    for(int row=0;row<3;row++){
        float z=-.121f-row*.439f;
        for(int i=-16;i<16;i++){
            float x=(i+.5f*(row%2))*.905f;
            slab(s,x+.002f,x+.902f,z,z-.434f,-.002,
                Mat(tint(0xb8ad95,rng.f(.897f,1.071f)),.66,0,0,STONE));
        }
    }
    for(int i=-14;i<14;i++){
        s.box({i*1.232+.616,-.068,-1.538},{1.226,.129,.196},Mat(tint(0x908b78,rng.f(.91,1.09)),.72,0,0,STONE));
        s.box({i*1.232+.616,-.075,-4.518},{1.227,.146,.222},Mat(tint(0xa59d83,rng.f(.9,1.05)),.71,0,0,STONE));
    }
    slab(s,-38,38,-1.5,-4.625,-.128,Mat(0x3f4646,.76,0,0,STONE));
    for(int j=0;j<19;j++){
        float z=-1.637f-j*.146f;
        float x=-13.123f+rng.f(-.1f,.1f);
        while(x<13){
            float x1=x+rng.f(.202f,.292f);
            int c=tint(j<2||j>16?0x4a5150:0x555c5c,rng.f(.864f,1.098f));
            slab(s,x,x1-.005f,z,z-.142f,-.123f,Mat(c,.72f,0,0,STONE));
            x=x1;
        }
    }
    for(float x:{-3.91f,2.538f,8.628f}){
        slab(s,x-.254,x+.254,-1.68,-1.95,-.121,iron);
        for(int i=-7;i<=7;i++)slab(s,x+i*.031-.009,x+i*.031+.009,-1.7,-1.93,-.120,Mat(0x152523,.77,.41));
    }
    slab(s,-40,40,-4.624,-6.921,-.008,Mat(0xaea17d,.87f,0,0,STONE));
    slab(s,-40,40,-6.9,-35,-.032,Mat(0x6b783a,.92f,0,0,STONE));
    // A shallow crossfall on either side of the winding garden walk.
    for(int i=0;i<65;i++){
        float z=-6.91f-.331f*i,zz=z-.331f,m=walk(z),mm=walk(zz),w=1.12f+.036f*std::sin(.74f*i);
        s.quad({m-w,-.012,z},{m+w,-.012,z},{mm+w,-.012,zz},{mm-w,-.012,zz},Mat(0xbca371,.84,0,0,STONE));
    }
    rail(s,-25.9f,-1.97f,-6.63f);rail(s,.935f,14.6f,-6.63f);
    seat(s,{2.247,-.003,-5.888},-.083f);
    seat(s,{-6.975,-.003,-5.98},.17f);
    lamp(s,{-2.681,-.004,-5.827},1.01f);lamp(s,{7.16,-.003,-5.864},1.025f);
    lamp(s,{-7.369,-.001,-9.25},.962f);
    lamp(s,{2.86,-.003,-12.561},.947f);
    lamp(s,{3.278,-.006,-20.058},.974f);
}
inline void distant(Scene&s){
    Rng r(15712);
    // The end of the avenue, deliberately softer and bluer than the street.
    for(int layer=0;layer<3;layer++){
        float z=-39.f-layer*10,phase=1.35f*layer;
        auto ridge=[&](float x){return 2.18f+3.37f*layer+2.37f*std::sin(.076f*x+phase)
             +std::sin(.267f*x+phase*2)+.52f*std::cos(.576f*x+phase)+.171f*std::sin(1.92f*x);};
        for(int j=-65;j<65;j++){
            float a=j*1.12f,b=a+1.12f;
            s.quad({a,-2,z},{b,-2,z},{b,ridge(b),z},{a,ridge(a),z},
                  Mat(layer==2?0x899da0:layer==1?0x678987:0x576d64,.92f));
        }
    }
    for(int i=0;i<9;i++){
        float z=-6.1f-3.1f*i;
        s.box({-24.3,1.77,z},{4.2,5.4,3.31},Mat(i%3?0xa4986e:0x896c4c,.83,0,0,PLASTER));
        s.box({-24.3,4.58,z},{4.55,.351,3.36},Mat(0x875247,.73,0,0,STONE));
    }
    for(int i=-5;i<6;i++){
        float x=i*6.04f,z=r.f(-33,-27),w=r.f(5.4,7.8),h=r.f(3.61f,7.25f);
        int stucco[]={0xc39b6e,0xd6c8a5,0xc5a67b,0xc88658,0xc4a87f};
        s.box({x,h*.5-1,z},{w,h+2,4},Mat(stucco[r.i(5)],.8,0,0,PLASTER));
        s.box({x,h-.249,z},{w+.32,.166,4.31},marble);
        s.box({x,h-.054,z},{w+.456,.216,4.474},Mat(0x8f5540,.7,0,0,STONE));
        int floors=h<5?2:3;
        for(int j=0;j<floors;j++)for(int k=0;k<4;k++){
            V q(x+(k-1.5)*w/4,h-.849-1.58*j,z+2.03);
            s.box(q,{.664,1.012,.074},Mat(0x344749,.8));
            s.box(q+Y*.556,{.852,.084,.13},marble);
            if(r.f()>.21f)for(float d:{-.48f,.48f})s.box(q+X*d,{.246,1.071,.088},Mat(0x4d5c4f,.72));
        }
    }
}
} // garden
} // october
