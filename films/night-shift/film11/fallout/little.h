#pragma once
#include "loaf.h"
namespace pompeii {
namespace plaything {
// An invented domestic detail. Only the major shapes were made in a mould.
// The ear on the far side has broken off. One wheel wobbles on its peg.
constexpr int sign=-53;
constexpr float tyre=.654f;
inline float shift(float t) {
    return .218f*smooth(67.631f,67.803f,t)-.156f*smooth(67.813f,68.152f,t)
           +1.748f*smooth(69.279f,69.676f,t)-.071f*smooth(69.643f,69.771f,t)
           +.127f*smooth(80.661f,80.94f,t)+.627f*smooth(81.781f,82.447f,t);
}
inline float pitch(float t){
    float rest=1.713f;
    float x=sat((t-69.306f)/.342f);
    float angle=rest*sq(x)*(.722f+.278f*x);
    if(t>=69.648f){
        float u=t-69.648f;
        angle-=.206f*abs(sinf(27.51f*u))*expf(-12.747f*u);
    }
    angle+=.076f*pulse(t,67.736f,.061f)+.119f*pulse(t,69.341f,.053f);
    angle-=.075f*pulse(t,80.734f,.062f)+.157f*pulse(t,81.873f,.137f);
    return max(0.f,angle);
}
inline T fixture(const Beat&a){
    float t=a.t,run=shift(t),k=pitch(t),s=sinf(k),c=cosf(k);
    float floor=max({0.f,1.203f*s+tyre*(abs(c)-c),1.347f*s+.187f*abs(c)-tyre*c,
                    .603f*s+.371f*abs(c)-5.617f*c,.428f*s-.137f*c-6.41f*c});
    floor+=.061f*smooth(1.648f,1.712f,k);
    float kick=.11f*pulse(t,69.387f,.042f)+.18f*pulse(t,67.68f,.037f);
    V spot{-25.481f+run,floor+kick,-1.068f+1.194f*(1-c)-tyre*s+.148f*run};
    float yaw=.167f+.082f*run-.133f*smooth(69.341f,69.679f,t);
    return a.desk*at(spot)*ry(yaw)*rx(k);
}
#include "tether.h"
struct Station { float x,y,r,w,z=0; };
inline void pinched(const Pen&p,const vector<Station>&guide,M pigment,int sections=3,int side=16){
    vector<V> ring,normals;
    int n=(guide.size()-1)*sections;
    auto curve=[](float a,float b,float c,float d,float t){
        return b+.5f*t*(c-a+t*(2*a-5*b+4*c-d+t*(3*(b-c)+d-a)));
    };
    for(int j=0;j<=n;j++){
        int k=min(int(guide.size())-2,j/sections);
        auto&a=guide[max(0,k-1)],&b=guide[k],&c=guide[k+1],&d=guide[min(int(guide.size())-1,k+2)];
        float s=j/float(sections)-k;
        auto component=[&](float Station::*v,float u){
            return curve(a.*v,b.*v,c.*v,d.*v,u);
        };
        auto point=[&](float t){return V(component(&Station::x,t),component(&Station::y,t),component(&Station::z,t));};
        V centre=point(s),local=norm(cross(Z,point(s+.008f)-point(s-.008f)));
        float r=max(.009f,component(&Station::r,s)),width=max(.009f,component(&Station::w,s));
        for(int i=0;i<side;i++){
            float a=tau*i/side;float v=1+.018f*sinf(3.036f*a+j*.137f)+.028f*cosf(5*a+j*.283f);
            ring.push_back(centre+(local*(r*cosf(a))+Z*(width*sinf(a)))*v);
        }
    }
    auto idx=[&](int j,int i){return std::clamp(j,0,n)*side+(i+side)%side;};
    for(int j=0;j<=n;j++)for(int i=0;i<side;i++){
        V normal=norm(cross(ring[idx(j,i+1)]-ring[idx(j,i-1)],ring[idx(j+1,i)]-ring[idx(j-1,i)]));
        normals.push_back(normal);
    }
    for(int j=0;j<n;j++)for(int i=0;i<side;i++){
        int u=idx(j,i),v=idx(j,i+1),w=idx(j+1,i+1),x=idx(j+1,i);
        p.smooth(ring[u],ring[v],ring[w],ring[x],normals[u],normals[v],normals[w],normals[x],pigment);
    }
    for(int i=1;i<side-1;i++){
        p.tri(ring[idx(0,0)],ring[idx(0,i)],ring[idx(0,i+1)],pigment);
        p.tri(ring[idx(n,0)],ring[idx(n,i+1)],ring[idx(n,i)],pigment);
    }
}
inline void littleHorse(const Pen&set,const Beat&a){
    float t=a.t;
    T base=fixture(a);
    Pen p=set.local(base);
    set.s.groups[p.g].object=sign;
    M slip({.725,.389,.134},.011,.654,CLAY);
    M white({.786,.633,.389},.001,.833,CLAY);
    M umber({.112,.031,.014},.008,.773,CLAY);
    M pitch({.048,.019,.007},.014,.636,CLAY);
    M band({.446,.056,.016},.014,.663,CLAY);
    M boxwood({.272,.097,.031},.041,.594,CLAY);
    M cord({.42,.068,.018},.011,.701,CORD);
    // A round horse with a plump chest and a disproportionately large head.
    // The dark mane follows a series of little pulls made by a thumbnail.
    pinched(p,{{-2.249f,3.2f,.017f,.016f},{-2.04f,3.237f,.704f,.547f},
        {-1.439f,3.196f,1.122f,.81f},{-.531f,3.188f,1.001f,.848f},
        {.559f,3.36f,.976f,.81f},{1.583f,3.283f,1.091f,.836f},
        {2.071f,3.269f,.827f,.672f},{2.307f,3.328f,.362f,.491f},{2.357f,3.356f,.021f,.021f}},slip,4,24);
    pinched(p,{{-1.319f,2.949f,.542f,.657f},{-1.287f,3.616f,.937f,.794f},
        {-1.429f,4.474f,.764f,.618f},{-1.682f,5.119f,.588f,.58f},
        {-1.994f,5.501f,.544f,.421f},{-2.165f,5.676f,.124f,.142f}},slip,4,24);
    pinched(p,{{-1.657f,5.671f,.126f,.162f},{-1.839f,5.601f,.537f,.467f},
        {-2.287f,5.602f,.629f,.563f},{-2.671f,5.421f,.497f,.477f},
        {-3.169f,5.109f,.436f,.412f},{-3.44f,5.01f,.371f,.407f},{-3.612f,4.951f,.067f,.076f}},white,4,24);
    pinched(p,{{-1.811f,5.954f,.013f,.081f},{-1.462f,5.764f,.253f,.359f},
        {-1.09f,5.227f,.17f,.332f},{-.8f,4.414f,.27f,.433f},
        {-.059f,4.118f,.12f,.459f},{.28f,4.061f,.011f,.227f}},umber,4,18);
    for(int k=0;k<7;k++){
        float d=k/6.f;
        V m=bezier({-1.807f,5.864f,0},{-1.345f,5.757f,0},{-.874f,4.217f,0},{-.301f,4.146f,0},d);
        auto lock=p.shift(at(m)*rz(-.667f));
        lock.bulb({.081f,.139f,.011f},{.166f,.264f,lerp(.264f,.43f,d)},umber.dim(.764f+.519f*sinf(8*d)),11,7);
    }
    for(int z:{-1,1}){
        float side=z,d=.331f*side;
        auto ear=p.shift(at({-2.242f,5.951f,d*.9f})*rz(-.27f-.141f*side));
        float h=z<0?.45f:.811f;
        pinched(ear,{{0,0,.217f,.193f},{-.04f,h*.56f,.147f,.131f},{-.06f,h,z<0?.101f:.021f,z<0?.111f:.023f}},slip,5,16);
        if(z>0)ear.bulb({-.057f,.369f,.12f},{.069f,.284f,.042f},umber,9,8);
        p.bulb({-2.467f,5.647f,.531f*side},{.131f,.122f,.071f},pitch,15,8);
        p.bulb({-2.504f,5.684f,.59f*side},{.029f,.031f,.016f},white,8,5);
        p.bulb({-3.371f,5.116f,.394f*side},{.072f,.046f,.024f},umber,9,7);
        p.rope({-3.539f,4.906f,.303f*side},{-3.366f,4.897f,.431f*side},
               {-3.098f,4.887f,.424f*side},{-2.967f,4.967f,.339f*side},.026f,umber,14,6);
        p.rope({-2.897f,5.722f,.246f*side},{-2.892f,5.527f,.609f*side},
               {-2.674f,5.132f,.539f*side},{-2.491f,4.913f,.31f*side},.078f,band,14,8);
        // A worn red saddlecloth with three painted points.
        auto saddle=p.shift(at({.269f,3.329f,.757f*side})*rz(.103f));
        saddle.bulb({0,.201f,0},{.977f,.712f,.193f},band,19,9);
        saddle.bulb({.061f,.346f,.157f*side},{.671f,.412f,.064f},umber,21,9);
        for(int i=-2;i<=2;i++){
            float y=.1f-.401f*sqrtf(1-sq(.351f*i));
            saddle.bulb({i*.236f,y,.149f*side},{.062f,.095f,.038f},white,7,5);
        }
        pinched(p,{{-1.551f,3.328f,.573f,.427f,d},{-1.534f,2.57f,.518f,.382f,d},
             {-1.776f,1.941f,.328f,.251f,d},{-1.806f,.961f,.251f,.231f,d},
             {-1.857f,.674f,.368f,.311f,d}},slip,4,16);
        pinched(p,{{1.522f,3.59f,.602f,.556f,d},{1.523f,2.713f,.618f,.409f,d},
             {1.28f,2.369f,.367f,.361f,d},{1.877f,1.676f,.317f,.239f,d},
             {1.673f,.928f,.288f,.278f,d},{1.656f,.711f,.341f,.32f,d}},slip,4,16);
    }
    p.bulb({.084f,4.294f,0},{.991f,.264f,.746f},band,24,10);
    pinched(p,{{1.827f,3.863f,.278f,.372f},{2.597f,3.765f,.323f,.311f},
        {2.761f,3.104f,.242f,.236f},{2.713f,2.31f,.216f,.201f},
        {3.097f,1.909f,.172f,.192f},{3.134f,1.581f,.037f,.03f}},umber,4,15);
    for(float x:{-1.788f,1.711f}){
        auto axle=p.shift(V(x,tyre,0));
        axle.rod({0,0,-1.273f},{0,0,1.288f},.131f,boxwood,15);
        for(int side:{-1,1}){
            float kicked=t<69.648f?0:1-expf(-4.f*(t-69.648f));
            float phi=-shift(t)/tyre+side*(x<0?4.628f:.526f)*kicked;
            auto q=axle.shift(ry(side<0?pi:0)*rz(phi*side)*rx(-.0194f*sinf(phi)));
            q.ring(.152f,tyre,1.067f,.262f,boxwood,38,.061f);
            q.torus(.478f,1.198f,.032f,slip,32,6);
            q.ring(.098f,.246f,1.212f,.085f,umber,21,.024f);
            q.bulb({.011f,0,1.276f},{.172f,.174f,.073f},white.dim(.761f),12,6);
            for(int j=0;j<5;j++){
                auto star=q.shift(rz(j*tau/5));
                star.rod({.221f,.002f,1.203f},{.422f,.034f,1.203f},.029f,white.dim(.561f),6);
            }
        }
    }
    // The pull cord drops from the muzzle, then wanders across the board.
    V link{-3.141f,4.736f,.039f};
    p.shift(at(link)).torus(.176f,.026f,.063f,boxwood,18,6);
    string(set,a,cord);
}
}
}
