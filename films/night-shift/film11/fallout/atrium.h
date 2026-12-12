#pragma once
#include "meal.h"
#include "insect.h"
namespace pompeii {
inline void ewer(const Pen&s,float k,M m,int variant){
    vector<V>wall={{0,0},{2.38f,.012f},{2.521f,.19f},{2.381f,.64f},{2.81f,1.074f},{3.837f,2.77f},{4.58f,4.823f},{4.81f,7.691f},
        {4.613f,9.64f},{4.087f,10.94f},{3.3f,11.67f},{2.24f,12.281f},{1.921f,13.054f},{1.693f,13.483f},{1.65f,15.885f},
        {1.892f,16.39f},{2.253f,16.617f},{2.316f,16.996f},{2.173f,17.207f},{1.934f,17.221f},{1.776f,16.968f},{1.46f,16.289f},{1.33f,13.597f}};
    for(auto&v:wall)v*=k;
    auto p=s.local();p.profile(wall,m,82,.013f);
    auto q=p.shift(rx(-pi*.5f));
    for(float x:{8.731f,8.923f,9.39f})q.torus((4.78f-.289f*(x-8.6f))*k,x*k,.048f*k,clay.dim(.633f),58,7);
    q.ring(0,1.581f*k,13.61f*k,.057f,shadow,48);
    q.torus(1.691f*k,15.581f*k,.175f*k,m.dim(.76f),64,10);
    for(int sign:{-1,1}){
        if(sign<0&&variant==0)continue;
        float a=sign*k;
        s.rope({4.01f*a,10.5f*k,0},{6.692f*a,13.28f*k,.142f*k},{4.548f*a,16.644f*k,0},{1.512f*a,15.913f*k,0},.448f*k,m,31,12);
        s.bulb({4.013f*a,10.617f*k,0},{.628f*k,1.019f*k,.672f*k},m.dim(.872f),21,11);
    }
}
inline void houseWall(const Pen&p,const Beat&a){
    M redWall=M({.437,.063,.032},.001,.88,FRESCO),whiteWall=M({.705,.619,.436},.003,.931,STUCCO);
    M blueBlack({.026,.033,.029},.01,.88,WALL),ochre({.645,.412,.112},.023,.73,STUCCO);
    M stripe({.541,.231,.064},.017,.791,STUCCO);
    p.box({27.43f,2.7f,-61.4f},{110,197,4.174f},whiteWall);
    p.box({29.14f,26.13f,-58.81f},{102.33f,57.09f,.91f},redWall);
    p.box({28.723f,-16.073f,-58.7f},{107.44f,28.81f,.77f},blueBlack);
    p.box({28.624f,-.381f,-58.2f},{102.17f,1.49f,.27f},stripe);
    p.box({28.624f,.37f,-58.13f},{102.17f,.39f,.23f},whiteWall);
    for(int i=0;i<3;i++){
        auto q=p.shift({-21.47f+i*38.444f,.3f,-58.171f});
        q.box({.236f,27.81f,.04f},{3.143f,55.63f,.23f},blueBlack);
        for(float x:{-1.597f,1.811f,3.17f,34.183f})q.box({x,27.813f,.229f},{.215f,55.6f,.105f},x==1.811f?ochre:whiteWall);
        for(float x:{3.297f,4.173f})q.box({18.327f,x,.253f},{31.43f,.231f,.133f},ochre);
        q.rod({.161f,.06f,.322f},{.161f,51.711f,.322f},.177f,ochre,7);
        for(int j=0;j<9;j++){
            float y=2.972f+5.231f*j;
            q.bulb({.161f,y,.348f},{.683f,.239f,.082f},ochre,11,6);
            q.bulb({.161f,y+1.127f,.348f},{.14f,.331f,.065f},whiteWall,9,5);
            for(int k:{-1,1})q.rope({.161f,y,.35f},{k*.838f,y+.221f,.36f},{k*1.65f,y+1.191f,.35f},{k*.68f,y+1.728f,.352f},.076f,ochre,10,4);
        }
    }
    p.box({-84.1f,3.8f,-60.013f},{48,154,9.49f},whiteWall);
    p.box({-45.36f,-24.81f,-58.91f},{52,33,4.11f},whiteWall);
    p.box({-26.34f,12.37f,-56.75f},{4.317f,62,9.754f},whiteWall.dim(.87f));
    p.box({-27.72f,11.3f,-57.98f},{.917f,59,10.67f},oak.finish(WALL));
    p.box({-46.18f,-7.47f,-54.71f},{42,2.928f,12.446f},plaster.dim(.813f));
    p.box({-48.08f,16.6f,-62.34f},{1.053f,46.71f,4.77f},oak.finish(WALL));
    p.box({-46.21f,17.1f,-62.43f},{37.4f,1.081f,3.13f},oak.finish(WALL));
    // A second court, seen through the open door to the left. Light inside
    // the workroom is bounced from the white wall and an olive in the court.
    p.box({-43.78f,21,-156},{260.3f,190.4f,8},M({.711,.699,.537},0,.88,SHADE,evening(a.shot)?.056f:1.031f));
    p.box({-64.13f,12.8f,-131.7f},{11.351f,116.417f,12.414f},plaster.dim(.874f));
    auto branch=p.shift({-57.482f,17.38f,-81.6f});
    V bole{-17.252f,-19.611f,-4.183f},crown{-9.834f,12.794f,.513f};
    branch.rope(bole,{-15.714f,-3.413f,-2.117f},{-14.318f,8.362f,-1.174f},
                 crown,2.478f,oak.dim(.19f).finish(WALL),14,12);
    Rand g{369988};
    for(int i=0;i<25;i++){
        V start{g(-21,28),g(-8,24),g(-7,6)},end=start+V(g(-18,19)+3.7f*sinf(a.t*1.846f+i),g(-16,-8),g(-5,6));
        V bend=mix(crown,start,.477f)+V(2.716f,3.637f,1.47f);
        V elbow=mix(crown,bend,.739f)+V(-1.071f,-1.461f,-.927f);
        branch.rod(crown,elbow,.753f,oak.finish(WALL),8);
        branch.rope(elbow,bend,bend+X*.932f,start,.413f,oak.finish(WALL),11,7);
        branch.rod(start,end,.297f,oak.finish(WALL),6);
        for(int j=0;j<12;j++){
            V mid=mix(start,end,g());V tip=mid+V(g(-6.16f,6.72f),g(-8.26f,.471f),g(-2.27f,2.62f));
            V tangent=norm(cross(Z,mid-tip)),centre=(mid+tip)*.5f,d=tangent*g(.456f,1.026f);
            M pigment=M({.123,.172,.041},0,.871,SHADE,evening(a.shot)?.045f:g(.38f,1.421f));
            branch.quad(mid,centre+d,tip,centre-d,pigment.dim(g(.721f,1.034f)));
            branch.rod(mid,tip,.055f,pigment.dim(.57f),4);
        }
    }
    auto screen=p.shift({-36.67f,12.42f,-52.116f});
    for(int j=0;j<32;j++)for(int i=0;i<32;i++){
        float time=a.t;
        auto linenAt=[&](int ix,int iy){
            float u=ix/32.f,v=iy/32.f,wind=.87f+.131f*sinf(1.732f*time);
            float swing=(evening(a.shot)?(7.84f+12.557f*smooth(81.223f,81.994f,a.t)):2.071f)*sinf(2.153f*time+1.11f*u+1.23f*v)*u;
            float surge=smooth(80.697f,81.446f,time);
            float puff=pulse(time,80.793f,.175f)+.72f*pulse(time,81.121f,.09f);
            float heave=surge*15.41f+puff*5.701f;
            float wave=sin(19.727f*time+u*9.38f+v*2.517f);
            float x=-20.15f+17.691f*v+1.072f*sinf(2.1f*u+.49f*time)+swing
                -u*heave*(.844f+.319f*wave);
            float y=48.756f-73.346f*u+.959f*sinf(11.91f*v+.367f*time)*u+heave*sq(u)*(1.873f+.481f*wave);
            float z=1.214f*sinf(25.17f*v+u*2.38f+time*.23f)+.451f*sinf(53.17f*v-u)+2.3f*wind*sq(u)+u*heave*(.768f+.211f*wave);
            return V{x,y,z};
        };
        screen.quad(linenAt(i,j),linenAt(i,j+1),linenAt(i+1,j+1),linenAt(i+1,j),j==30||j==27?clay.finish(WALL):linen.dim(1.761f).finish(WALL));
    }
    // A shallow cupboard with different pots kept in reach.
    auto shelf=p.shift({29.273f,-4.947f,-41.673f});
    shelf.box({0,-1.047f,-.318f},{54.211f,2.091f,19.27f},oak.finish(WALL));
    shelf.box({0,-3.341f,8.181f},{51.71f,3.315f,1.542f},oak.dim(.437f).finish(WALL));
    shelf.box({0,-2.431f,8.892f},{51.74f,.298f,.586f},oak.dim(.772f).finish(WALL));
    for(int k:{-1,1})shelf.box({k*23.45f,-22.431f,6.87f},{2.778f,44.873f,2.828f},burnt.finish(WALL));
    ewer(shelf.shift(at({6.187f,0,-.161f})*ry(.653f)),1.347f,clay.dim(.571f),0);
    ewer(shelf.shift(at({18.16f,0,2.357f})*ry(-.219f)),.783f,bronze.dim(.41f),1);
    ewer(shelf.shift(at({-14.112f,0,1.731f})*ry(-1.183f)),.673f,M({.146,.061,.019},.07,.362,GLAZED),0);
    for(int i=0;i<4;i++)shelf.shift({-4.78f,.861f*i,1.17f}).profile({{0,0},{2.17f,0},{2.533f,.486f},{4.731f,2.011f},{4.872f,2.383f},{4.613f,2.498f},{2.844f,.943f},{0,.463f}},i%2?red:clay,38,.013f);
}
inline void fly(const Pen&p,const Beat&a){
    if(a.shot!=TABLE||a.t<44.286||a.t>46.938)return;
    float t=a.t;
    auto f=p.local(visitor(a));
    M body({.019,.021,.012},.37,.251,RAW);
    f.bulb({0,.012f,0},{.129f,.124f,.19f},body,16,10);
    f.bulb({0,.013f,.178f},{.11f,.106f,.091f},body.dim(.6f),12,7);
    f.bulb({0,-.019f,-.171f},{.123f,.128f,.177f},body.dim(1.473f),13,8);
    for(int k:{-1,1}){
        auto wing=f.shift(at({.083f*k,.071f,.028f})*ry(-k*.683f)*rz(k*.58f*sinf(t*212)));
        wing.bulb({0,.024f,-.212f},{.121f,.012f,.219f},M({.113,.146,.136},.038,.429,RAW),12,6);
        for(int j=0;j<3;j++)f.rod({k*.079f,-.062f,.102f*(j-1)},{k*.171f,-.193f,.174f*(j-1)},.01f,body,4);
    }
}
}
