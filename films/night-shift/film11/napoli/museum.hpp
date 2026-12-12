#pragma once
#include "vitrine.hpp"
#include "placement.hpp"
namespace salone::museum {
inline Mat ceiling(){return paint(0xc6b899,K_WALL);}
inline Mat lime(){return paint(0xb5a481,K_WALL);}
inline Mat stone(){return paint(0x988d7b,K_STONE);}
inline Mat porphyry(){return paint(0x6c2e24,K_WALL);}
inline Mat flint(){return paint(0x5c554e,K_STONE);}
inline Mat metal(){return paint(0x42372d,K_IRON,.36f,.55f);}
inline Mat frame(){return paint(0x182423,K_TRIM,.38f,.39f);}
inline Mat window(float gain=1){return Mat(V(1.17f,1.38f,1.49f)*gain,.7f,0,K_LAMP);}
inline Mat lamp(float gain=1){return Mat(V(4.59f,2.89f,1.38f)*gain,.8f,0,K_LAMP);}
inline void arch(Brush b,float ri,float ro,float depth,Mat m,int steps=64,float a=0,float z=PI){
    float front=-depth*.5f,back=depth*.5f;
    for(int i=0;i<steps;i++){
        float lo=mix(a,z,float(i)/steps),hi=mix(a,z,float(i+1)/steps);
        V p(cosf(lo),sinf(lo),0),q(cosf(hi),sinf(hi),0);
        for(float v:{front,back})b.quad(p*ri+Z*v,q*ri+Z*v,q*ro+Z*v,p*ro+Z*v,m);
        for(float v:{ri,ro})b.s.quad(b(p*v+Z*front),b(q*v+Z*front),b(q*v+Z*back),b(p*v+Z*back),
            b.b.dir(p),b.b.dir(q),b.b.dir(q),b.b.dir(p),m);
    }
}
inline void column(Brush w,float x,float low,float top,float breadth){
    float h=top-low;
    w.solid({x,low+h*.5f,0},{breadth,h,442},stone());
    w.solid({x,low+h*.49f,-239},{breadth*.807f,h*.91f,47},flint().dim(1.49f));
    w.solid({x,low+h*.49f,-274},{breadth*.536f,h*.806f,31},stone());
    for(int s:{-1,1}){
        auto k=w.at(x,s<0?low:top,0);float q=-s;
        k.solid({0,q*34,0},{breadth+175,74,685},flint());
        k.solid({0,q*88,0},{breadth+138,34,651},stone());
        k.solid({0,q*135,0},{breadth+92,68,620},stone().dim(.681f));
        k.solid({0,q*179,0},{breadth+71,23,570},stone());
        k.solid({0,q*237,0},{breadth+33,91,506},stone().dim(.83f));
    }
}
// A deep stone reveal. Every voussoir turns with the curve, so the joints
// continue into the soffit when the lens travels sideways.
inline void arcade(Brush in,float radius,float spring,float fullWidth,float top,bool far=false){
    int n=29;
    auto b=in.at(0,spring,0);
    Mat wall=far?lime():porphyry();
    float thick=far?380:545;
    for(int i=0;i<n;i++){
        float a=PI*i/n,z=PI*(i+1)/n;
        float r=radius;
        V p=V(cosf(a),sinf(a),0)*r,q=V(cosf(z),sinf(z),0)*r;
        for(float d:{-thick*.5f,thick*.5f})b.quad(p+Z*d,q+Z*d,{q.x,top-spring,d},{p.x,top-spring,d},wall);
        auto u=b.at(0,0,-26);
        arch(u,r-26,r+247,thick+74,stone().dim(.78f+.49f*rnd(237+i)),3,a+.0016f,z-.0016f);
    }
    for(int j:{-1,1}){
        float width=fullWidth*.5f-radius;
        in.solid({j*(radius+.5f*width),(floorY+top)*.5f,0},{width,top-floorY,thick},wall);
        in.solid({j*(radius+.5f*width),floorY+460,-thick*.5f-13},{width,920,28},flint());
        in.solid({j*(radius+.5f*width),floorY+985,-thick*.5f-25},{width,61,64},stone());
        column(in.at(0,0,-thick*.5f+106),j*(radius+147),floorY,spring,336);
    }
    for(int layer=0;layer<3;layer++)arch(b.at(0,0,-thick*.5f-81-layer*14),radius-33+123*layer,radius-9+123*layer,93-layer*12,stone().dim((layer==1)?.7f:1.17f));
    auto lock=b.at(0,0,-thick*.5f-92);
    arch(lock,radius-106,radius+322,172,stone().dim(1.12f),6,1.498f,1.643f);
    lock.ball({0,radius+67,-91},{54,85,22},flint(),10);
}
inline void windowBay(Brush b,float w,float h,float intensity=1,int rows=7){
    Mat black=metal().dim(.62f),stonework=stone().dim(.91f);
    b.solid({0,0,8},{w,h,14},window(intensity));
    for(int s:{-1,1}){
        b.solid({s*(w*.5f+48),0,-70},{127,h+256,215},stonework);
        b.solid({s*(w*.5f-9),0,-95},{34,h,152},black);
        b.solid({0,s*(h*.5f+42),-129},{w+281,116,306},stonework);
    }
    for(int j=-2;j<=2;j++)b.solid({w*j/6.f,0,-66},{j==0?54.f:17.f,h,36},black);
    for(int j=0;j<=rows;j++)b.solid({0,h*(float(j)/rows-.5f),-68},{w,j==rows-2?54.f:17.f,49},black);
    b.solid({0,-h*.5f+137,-121},{w+155,162,90},flint());
    for(int d:{-1,1})b.solid({d*(w*.5f-21),0,-132},{25,h,33},brass().dim(.29f));
}
inline void bayWall(Brush b,int n){
    Mat warm=n%2?lime():porphyry();
    b.solid({0,385,85},{4026,3100,160},warm);
    b.solid({0,2540,120},{4025,1776,230},lime());
    b.solid({0,floorY+432,-15},{4025,862,123},flint());
    b.solid({0,-213,-77},{4025,112,72},stone());
    b.solid({0,1905,-91},{4025,243,229},stone());
    b.solid({0,-985,-92},{4025,194,98},stone());
    column(b,-1852,floorY,1850,408);
    if(n%2==0)windowBay(b.at(27,970,-197),1860,3320,1.5f,9);
    else{
        auto p=b.at(0,736,-120);
        p.solid({0,0,0},{1887,1615,69},flint().dim(.495f));
        p.solid({0,0,-41},{1751,1487,26},paint(0x863321,K_FRESCO));
        for(int s:{-1,1}){
            p.solid({s*920.f,0,-88},{27,1654,93},brass().dim(.422f));
            p.solid({0,s*805.f,-88},{1856,28,93},brass().dim(.422f));
        }
    }
}
}
#include "cortile.hpp"
namespace salone::museum {
inline void hall(Brush w){
    w.s.object=61;
    w.solid({0,floorY-38,5100},{7900,76,20940},paint(0xa0927e,K_FLOOR,.48f));
    for(int s:{-1,1})for(int i=-1;i<=3;i++){
        auto b=w.at(3780*s,0,2040+i*3990).over(yaw(-s*PI*.5f));
        bayWall(b,i+(s<0));
    }
    arch(w.at(0,1850,5510),3755,3844,21188,ceiling(),70);
    for(int i=0;i<=4;i++){
        auto b=w.at(0,1848,300+i*3983);
        arch(b,3610,3798,214,stone().dim(1.26f));
        arch(b.at(0,0,-68),3570,3653,35,stone());
    }
    arcade(w.at(440,0,6980),1503,777,8670,5800);
    arcade(w.at(-41,0,10440),1748,993,8200,5800,true);
    archivolt(w.at(440,777,6980),1503);
    arcadeInterior(w);
    floorwork(w);
    for(int j:{-1,1})for(int i=0;i<3;i++){
        auto h=w.at(j*2320.f,0,1400+i*2265);
        h.solid({0,1770,0},{47,74,2390},metal());
        for(int x:{-1,1}){
            auto q=h.at(0,1641,446*x).over(roll(-.415f*j));
            q.disc(63,0,168,inkMetal(),16);
            q.disc(52,-86,7,lamp(),16);w.s.glow(q(0,-89,0),{.93f,.63f,.35f},48);
        }
    }
    // Behind our backs another bank of windows is seen in the glass.
    w.solid({0,1440,-4520},{8280,5400,141},paint(0x595144,K_WALL));
    for(int d:{-1,1})windowBay(w.at(d*1887.f,720,-4320).over(yaw(PI)),1070,2910,.663f,8);
    // Behind the lens, the bottom of a painted wall section from
    // the adjoining collection. Its rail catches a narrow line of
    // warm exhibition light in the front face of the case.
    auto panel=w.at(-46,0,-4362).over(yaw(PI));
    auto silicate=paint(0x564438,K_WOOD,.602f);
    panel.solid({0,-662,-59},{2368,865,158},stone().dim(.664f));
    panel.solid({0,-255,-155},{2412,61,91},stone());
    panel.solid({0,-206,-127},{2234,53,56},frame());
    panel.solid({0,686,-51},{2196,1704,128},silicate);
    panel.solid({0,683,-140},{2084,1586,55},paint(0x7b3426,K_FRESCO));
    for(int i:{-1,1}){
        panel.solid({944.f*i,684,-173},{56,1552,28},stone().dim(.734f));
        panel.solid({451.f*i,684,-173},{18,1552,29},brass().dim(.629f));
        panel.solid({0,684+762.f*i,-177},{1886,38,36},stone());
    }
    panel.solid({0,1376,-380},{2077,32,19},lamp(.17f));
    panel.solid({0,1359,-376},{2121,25,113},frame());
    panel.solid({0,-169,-172},{2215,15,15},brass().dim(.46f));
    auto bench=panel.at(-175,-669,-681);
    bench.bevel({},{1650,83,412},33,paint(0x6a4a31,K_WOOD),2);
    for(int d:{-1,1})bench.solid({d*667.f,-229,0},{116,384,327},stone());
}
inline void amphora(Brush b,float size,int variation){
    float r=size*.268f;
    Mat body=paint(variation?0xac6431:0x915122,K_CLAY,.737f,0,variation);
    Mat bands=paint(0x30211a,K_CLAY,.666f);
    auto v=b.at(0,size*.41f,0);
    v.lathe({{0,-r*1.27f},{.23f*r,-1.24f*r},{.27f*r,-1.18f*r},{.51f*r,-.75f*r},{.86f*r,-.012f*r},
        {r,.44f*r},{.986f*r,.68f*r},{.884f*r,.836f*r},{.591f*r,.973f*r},{.44f*r,1.07f*r},
        {.39f*r,1.26f*r},{.41f*r,1.75f*r},{.495f*r,1.793f*r},{.516f*r,1.885f*r},
        {.497f*r,1.953f*r},{.373f*r,1.941f*r},{.365f*r,1.62f*r},{.302f*r,1.19f*r},{0,.955f*r}},body,48);
    for(int j:{-1,1}){
        v.bend({j*.395f*r,1.603f*r,0},{j*1.201f*r,1.893f*r,0},{j*1.116f*r,1.236f*r,0},{j*.785f*r,.877f*r,0},r*.086f,body,20,7);
    }
    for(float y:{.44f,1.808f,1.881f})v.ring((y>.56f?.495f:1.f)*r,r*y,r*.017f,bands);
    v.disc(r*.851f,-r*1.48f,r*.129f,inkMetal(),30);
    for(float f:{-.46f,.49f})v.line({f*r,-r*1.46f,0},{f*r,-.61f*r,0},r*.041f,inkMetal());
}
inline void dish(Brush b,float r,int variant){
    Mat bronze=variant%2?paint(0x497362,K_CLAY,.438f,.478f):paint(0x9b4e28,K_CLAY,.61f);
    b.lathe({{0,0},{r*.36f,.01f*r},{r*.41f,.065f*r},{r*.32f,.122f*r},{r*.47f,.217f*r},
        {r*.83f,.411f*r},{r,.72f*r},{r,.805f*r},{r*.94f,.788f*r},{r*.88f,.682f*r},{r*.74f,.51f*r},{r*.35f,.319f*r},{0,.236f*r}},bronze);
    b.ring(.99f*r,.779f*r,.032f*r,bronze.dim(1.2f));
    for(int side:{-1,1})
        b.bend({side*.89f*r,.592f*r,.294f*r},{side*1.4f*r,1.24f*r,.61f*r},{side*1.38f*r,1.11f*r,-.75f*r},{side*.896f*r,.59f*r,-.341f*r},.041f*r,bronze);
}
inline void neighbour(Brush b,float width,int key){
    Mat dark=frame(),top=paint(0x9d927b,K_STONE),bright=aluminium().dim(.56f);
    b.solid({0,464,0},{width-81,928,921},dark);
    b.solid({0,940,0},{width,59,1010},bright);
    b.solid({0,994,0},{width,68,1024},dark);
    b.solid({0,1033,0},{width-119,16,899},top);
    b.solid({0,2090,0},{width+13,86,1007},dark);
    b.solid({0,2041,0},{width-135,46,865},top);
    for(int side:{-1,1}){
        b.solid({0,2014,395.f*side},{width-195,8,33},lamp(.7f));
        for(int q:{-1,1}){
            b.solid({q*(width*.5f-18),1520,side*483.f},{27,1084,27},dark);
            b.solid({q*(width*.5f-21),1541,side*479.f},{18,1038,23},bright);
        }
    }
    for(int i=-1;i<=1;i++){
        Brush h=b.at(i*width*.287f,1041,-.5f*i*136);
        float riser=i==0?179:18;
        h.solid({0,riser*.5f,65},{width*.25f,riser,508},top.dim(.82f));
        if(i==0||key%3==0)amphora(h.at(0,riser,77).over(yaw(i*.56f+.173f)),i?404:574,key%2);
        else dish(h.at(0,riser,60),i<0?150:194,key+i);
        auto notice=h.at(16,45,-303).over(pitch(.62f));
        notice.solid({0,0,0},{143,74,6},paint(0xbfbba6));
        for(int j=0;j<5;j++){
            float span=j==0?89:j==4?76:116;notice.solid({-61+span*.5f,20-j*8.f,-3.3f},{span,j==0?4.f:2,1},dark);
        }
    }
}
inline void objects(Brush w){
    w.s.object=63;
    for(auto& d:displays)neighbour(w.over(d.pose()),d.breadth,d.collection);
}
inline void set(Scene& s){Brush w{s,{}};hall(w);objects(w);s.roomLast=int(s.tris.size());}
}
