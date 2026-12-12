#pragma once
#include "running.h"
namespace pompeii {
// An upper register of the small wall that was just out of the day shot.
// Its painted cords never quite meet at the corners, and the stucco is
// weathered away in places. Widths and distances are centimetres.
inline void plasterAbove(const Pen&p,const Beat&a){
    if(a.shot!=TREMOR)return;
    M redWall({.43,.061,.033},.001,.88,FRESCO),whiteWall({.657,.534,.352},.001,.861,STUCCO);
    M blue({.038,.052,.049},.01,.94,WALL),gilt({.712,.358,.082},.04,.72,STUCCO);
    M strip({.294,.063,.024},.002,.81,FRESCO),leaf({.121,.147,.067},.002,.87,STUCCO);
    p.box({105.1f,62.064f,-62.266f},{254.61f,254.443f,5.166f},whiteWall);
    p.box({118.45f,26.13f,-58.83f},{77.31f,57.03f,.91f},redWall);
    p.box({31,120.818f,-60.573f},{322,86.55f,1.962f},whiteWall);
    p.box({-128.263f,33.61f,-60.873f},{109.02f,226,8.179f},whiteWall);
    p.box({-43.03f,96.86f,-60.173f},{43.481f,57.87f,6.653f},whiteWall);
    p.box({-26.37f,56.162f,-56.751f},{4.16f,42.436f,9.54f},whiteWall.dim(.737f));
    p.box({-44.05f,65.741f,-55.91f},{43.641f,9.47f,10.33f},oak.finish(WALL));
    p.box({-45.62f,60.181f,-55.87f},{42.235f,2.364f,11.431f},burnt.finish(WALL));
    p.box({-48.08f,50.17f,-62.34f},{1.053f,22.14f,4.77f},oak.finish(WALL));
    p.box({-86.4f,82.59f,-58.513f},{54.216f,41.127f,8.373f},whiteWall);
    p.box({-28.79f,47.15f,-56.538f},{.848f,35.128f,8.764f},oak.finish(WALL));
    p.box({135.43f,-18.34f,-58.714f},{123.041f,34.12f,.838f},blue);
    p.box({173.461f,26.27f,-58.711f},{33.421f,56.924f,.731f},redWall);
    p.box({-21.69f,120.32f,-57.669f},{460.4f,26.42f,1.267f},blue);
    p.rod({-63.05f,50.16f,-52.382f},{-24.907f,50.16f,-52.382f},.631f,oak.finish(WALL),14);
    for(int k=0;k<7;k++){
        auto hoop=p.shift({-56.1f+2.877f*k,49.717f,-52.351f}).shift(ry(pi/2));
        hoop.torus(1.171f,.0f,.163f,bronze.dim(.316f),23,6);
    }
    // A coarse frame with an early split along the grain.
    auto frame=p.shift({-43.43f,61.8f,-50.537f});
    for(int i=0;i<4;i++)frame.box({8.5f-i*4.81f,.14f+1.679f*i,-.061f},{21.115f,.181f,.47f},oak.dim(.551f).finish(WALL));
    for(int i=0;i<6;i++)frame.bulb({16.6f-i*6.41f,3.47f,.13f},{.426f,.434f,.21f},bronze.dim(.713f),9,5);
    auto top=p.shift({-21.23f,53.913f,-58.186f});
    top.box({89.35f,.084f,.121f},{182.84f,2.097f,.192f},strip);
    top.box({89.35f,1.589f,.182f},{182.84f,.731f,.192f},blue);
    top.box({89.35f,2.254f,.231f},{182.84f,.277f,.168f},gilt);
    top.box({89.35f,4.369f,.018f},{182.84f,4.124f,.16f},blue);
    top.box({89.35f,6.341f,.1f},{182.84f,.412f,.16f},gilt);
    top.box({89.35f,6.724f,.106f},{182.84f,.229f,.16f},strip);
    for(int k=0;k<64;k++){
        float x=k*2.793f;
        auto w=top.shift({x,4.274f,.138f});
        w.rod({-1.39f,-.031f,0},{.07f,.996f,.046f},.087f,gilt,5);
        w.rod({-1.39f,-.031f,0},{-.07f,-1.052f,.052f},.091f,gilt,5);
        w.bulb({0,.015f,0},{.473f,.47f,.043f},whiteWall,9,4);
    }
    Rand r{391066};
    for(int i=0;i<5;i++){
        auto pane=top.shift({-.072f+i*38.444f,6.989f,0});
        if(i>=3){
            pane.box({0,-33.12f,.097f},{3.093f,53.871f,.119f},blue);
            pane.box({0,-30.613f,.184f},{.361f,47.171f,.123f},gilt);
        }
        for(int j=0;j<3;j++){
            pane.box({1.268f+.371f*j,19.21f,.113f},{j==0?.394f:.101f,38.139f,.131f},j==0?strip:gilt);
            pane.box({36.429f-.39f*j,19.176f,.088f},{j==0?.439f:.094f,38.337f,.117f},j==0?strip:gilt);
        }
        pane.box({18.92f,2.73f,.103f},{34.791f,.243f,.11f},strip);
        pane.box({18.92f,3.47f,.115f},{34.731f,.133f,.13f},gilt);
        // Remnant of a laurel garland and the bow at its middle.
        V against{};
        for(int j=0;j<=55;j++){
            float u=j/55.f;
            V v{1.07f+36.48f*u,35.783f-5.24f*sinf(pi*u),.247f};
            if(j)pane.rod(v,against,.061f,leaf,5);
            for(int side:{-1,1}){
                float ang=r(.24f,.693f)*side;
                auto petal=pane.shift(at(v)*rz(ang+.243f*(u-.5f)));
                petal.bulb({.435f,0,.041f},{.813f,.184f,.029f},leaf.dim(r(.621f,1.249f)),7,4);
            }
            against=v;
        }
    }
    top.box({89.48f,45.31f,-.23f},{192,2.47f,.56f},strip);
    top.box({89.51f,51.69f,-.293f},{194,9.661f,.46f},blue);
    top.box({89.42f,60.19f,.374f},{194,7.34f,3.63f},oak.finish(WALL));
    for(int j=0;j<8;j++){
        float x=-10.2f+26.63f*j;
        top.box({x,67.44f,15},{14.168f,14.141f,34.381f},burnt.finish(WALL));
    }
    // Loose paths of a few old cracks. Tiny raised chips pick up the edge.
    for(int i=0;i<25;i++){
        float x=r(-20.71f,104.6f),y=r(4,104);
        V q{x,y,-57.803f};
        float dx=r(-.72f,.753f);
        float len=r(3.1f,15.862f);
        for(int j=0;j<int(2*len);j++){
            V n=q+V(dx*.437f+r(-.346f,.346f),r(-.894f,-.0282f),0);
            p.rod(q,n,r(.014f,.045f),blue.dim(.719f),4);
            q=n;
        }
    }
}
struct Portico {
    const Beat&a;
    threshold::Passage runner;
    float t;
    explicit Portico(const Beat& b):a(b),runner(b.t),t(b.t){}
    V bounce(V p,V n,Texture kind,V al)const{
        if(p.z>-31.f&&p.y<10.5f)return V();
        if(kind==SHADE)return V();
        float x=p.x-.123f*(p.z+58.0f),y=p.y+.054f*(p.z+58.0f);
        float move=.637f*sinf(2.471f*t+.48f)+.43f*sinf(4.83f*t);
        float skew=x-.128f*y-1.43f*move;
        float lintel=y-.202f*x;
        // A shape of much brighter light from the street falls diagonally
        // across the fresco, interrupted once by the broken shutter.
        float opening=1-smooth(66.286f,67.008f,t);
        float bar=opening*(smooth(-32.7f,-28.56f,skew)*smooth(113.147f,109.294f,skew));
        bar*=smooth(-1.77f,2.26f,lintel+move)*smooth(108.f,103.4f,lintel+move);
        float frame=1-.911f*smooth(3.117f,.153f,abs(lintel-24.27f-1.178f*move));
        float slot=smooth(2.41f,.131f,abs(skew-129.34f));
        bar=max(bar*frame,.87f*slot*opening);
        if(t>66.4f){
            float elevation=29.01f*smooth(69.223f,70.102f,t);
            float line=y+.516f*x-elevation-5.36f;
            bar+=.485f*smooth(66.638f,67.614f,t)*smooth(7.52f,3.11f,abs(line-.53f*move));
        }
        // Light wraps around the rim of a borrowed cup, the cupboard,
        // and the frame. The ordinary lamp is still there in the umbra.
        float shadow=runner.blocked(x,y);
        float falloff=.318f+.683f*fall(x-24.91f,93.683f);
        float flakes=.637f*noise(.044f*x,.049f*y)+.363f*noise(.117f*x,.13f*y);
        float rough=.679f+.464f*flakes;
        float energy=(.983f+.037f*sinf(t*12.41f)+.044f*sinf(t*6.791f))*
          (1+.324f*pulse(t,65.783f,.119f)+.22f*pulse(t,66.113f,.141f));
        float towards=sat(.097f+.927f*dot(n,norm(V(-.123f,.054f,1))));
        float rag=fbm(.051f*x+.78f,.043f*y-.68f);
        float tree=smooth(.483f,.773f,rag)*smooth(30,81,abs(x-41)+.317f*abs(y-59));
        bar*=1-.83f*tree;
        float k=bar*(1-.995f*shadow)*falloff*energy*rough*towards;
        V glow=V(.853f,.422f,.158f)*k;
        glow+=V(.027f,.027f,.037f)*(.541f+opening)*(1-.647f*shadow);
        if(kind==FRESCO)glow*=.994f;
        if(p.x< -29.f)glow*=.224f;
        return al*glow;
    }
};
}
