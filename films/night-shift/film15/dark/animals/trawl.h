#pragma once
#include "fish-skin.h"
#include "hagfish.h"
namespace animals::trawl {
using dark::Mark;
// One time coordinate for all visitors of one dive. The angular history
// of a tail can extend back through the first frame of the edit.
struct Cast {
    Scene& s;
    vector<Swimmer> company;
    explicit Cast(Scene&s):s(s){company.reserve(47);}
    template<class Path>void free(Kind k,int id,float L,float tempo,Path path){
        V p=path(s.s);
        if(!s.visible(p,1.43f*L)&&len(p-s.cam.p)>s.cam.focus*1.871f+2.82f*L)return;
        company.emplace_back(k,id,L,s.s,tempo,path);
    }
    template<size_t N>void route(Kind k,int id,float L,float tempo,const Mark(&keys)[N]){
        free(k,id,L,tempo,[&](float t){return trawl::track(keys,t);});
    }
    void show(){for(auto&f:company)paint(s,f);}
};
// Loose groups of individual followers. Following errors accrue over time,
// so on the way out they have a different order and occupy different depths.
template<size_t N>inline void tide(Cast&cast,Kind k,int first,int count,float length,float speed,const Mark(&keys)[N],float stride,V room){
    for(int i=0;i<count;i++){
        int id=first+i;
        if(!i){cast.route(k,id,length,speed,keys);continue;}
        float seed=h(id,67)*TAU;
        float lag=stride*(i-.27f+.59f*h(id,81));
        float fraction=(i+.284f)/count;
        float shift=(.901f+1.027f*h(id,584));
        float radius=length*(.486f+.478f*h(id,892));
        float swing=(i%2?-1.f:1.f);
        cast.free(k,id,radius,speed*(.91f+.255f*h(791,id)),[&](float t){
            float v=(t-keys[0].s)*shift+seed;
            float eta=lag+.143f*sinf(v*.68f);
            V p=trawl::track(keys,t-eta);
            if(id==28){p.z-=.129f;p.y-=.035f;}
            // The rearmost eelpout turns into open water as the aft
            // arch gives way. The rest of its group is already clear.
            if(id==46)p.z-=.328f*arc(t,96.73f,97.51f,97.94f,99.09f);
            if(id==30)p.y-=.135f*arc(t,87.173f,88.39f,89.61f,91.76f);
            return p+room*V(.286f*sinf(v*.836f)+.58f*(h(id,763)-.5f),
                swing*(.28f+.58f*h(id,773))+.163f*sinf(v*1.32f)+.126f*sinf(v*.633f),
                fraction+.246f*cosf(v*.814f)+.206f*(h(377,id)-.5f));
        });
    }
}
// Compressed days. Streams approach from both ends of the flank and from
// above. The longer visits end in an abrupt change of direction, leaving
// space for the low, almost horizontal swimmers of the next succession.
inline void winter(Cast&cast){
    static constexpr Mark pier[]={
        {85.6f,{-3.97f,2.61f,-2.97f}},{86.9f,{-2.15f,1.65f,-1.91f}},
        {88.1f,{-1.47f,1.194f,-1.701f}},{88.52f,{-1.314f,1.086f,-1.638f}},
        {88.86f,{-1.114f,1.119f,-1.603f}},{89.55f,{-.676f,1.441f,-1.675f}},
        {90.506f,{.317f,1.628f,-1.798f}},{91.726f,{1.465f,2.346f,-2.11f}},
        {93.15f,{2.81f,2.713f,-2.77f}}};
    cast.route(GRENADIER,19,.724f,1.323f,pier);
    static constexpr Mark north[]={
        {85.74f,{3.01f,2.12f,-.636f}},{87.f,{1.164f,1.81f,-1.313f}},
        {88.72f,{-.581f,1.893f,-1.169f}},{89.66f,{-1.925f,2.246f,-1.232f}},
        {91.18f,{-3.338f,2.11f,-.869f}},{92.95f,{-5.902f,1.764f,-1.667f}}};
    tide(cast,GRENADIER,22,4,.514f,1.328f,north,.327f,{.41f,.34f,-.528f});
    static constexpr Mark shoal[]={
        {85.43f,{2.43f,.549f,-1.065f}},{87.f,{.842f,.586f,-1.307f}},
        {88.25f,{.241f,.611f,-1.51f}},{89.29f,{-.138f,.701f,-1.465f}},
        {90.16f,{-.25f,.944f,-1.394f}},{91.31f,{-1.241f,.861f,-1.467f}},
        {92.51f,{-1.963f,.857f,-1.663f}},{93.11f,{-2.271f,.913f,-1.964f}},
        {94.741f,{-3.744f,1.171f,-2.356f}},{96.268f,{-5.31f,1.482f,-2.73f}}};
    tide(cast,GRENADIER,27,5,.488f,1.424f,shoal,.448f,{.256f,.249f,-.68f});
    static constexpr Mark bank[]={
        {86.88f,{3.76f,.95f,-1.917f}},{88.916f,{1.82f,1.341f,-2.08f}},
        {90.135f,{.383f,1.135f,-2.288f}},{91.064f,{-.742f,1.565f,-2.155f}},
        {92.144f,{-1.381f,1.327f,-1.341f}},{92.882f,{-1.649f,1.217f,-1.292f}},
        {93.348f,{-1.9f,1.375f,-1.472f}},{94.308f,{-2.364f,1.971f,-1.581f}},
        {95.712f,{-3.49f,2.642f,-2.452f}},{97.42f,{-5.17f,3.13f,-2.862f}}};
    cast.route(GRENADIER,32,.879f,1.26f,bank);
    static constexpr Mark crosses[]={
        {88.54f,{-4.47f,2.56f,-.91f}},{90.62f,{-2.87f,1.767f,-1.025f}},
        {92.64f,{-.865f,1.762f,-1.33f}},{93.71f,{.112f,1.566f,-1.103f}},
        {94.818f,{1.292f,1.46f,-.864f}},{96.157f,{2.489f,1.14f,-.652f}},
        {97.5f,{4.28f,1.031f,-.631f}}};
    tide(cast,GRENADIER,35,5,.451f,1.513f,crosses,.252f,{.26f,.294f,-.576f});
    static constexpr Mark closer[]={
        {90.82f,{-4.557f,2.238f,-3.138f}},{92.62f,{-2.472f,1.92f,-2.518f}},
        {93.72f,{-1.11f,1.324f,-2.613f}},{94.581f,{-.285f,1.064f,-2.735f}},
        {95.141f,{.211f,1.017f,-2.604f}},{95.782f,{.856f,.821f,-2.159f}},
        {96.42f,{1.483f,.886f,-1.633f}},{97.42f,{2.683f,1.094f,-1.674f}},
        {99.04f,{4.261f,1.552f,-2.633f}}};
    cast.route(GRENADIER,40,.766f,1.274f,closer);
    static constexpr Mark west[]={
        {90.2f,{4.1f,1.962f,-1.587f}},{93.7f,{1.559f,1.071f,-1.764f}},
        {96.01f,{.827f,.746f,-1.421f}},{96.759f,{.048f,.673f,-1.414f}},
        {97.91f,{-.65f,.722f,-1.432f}},{98.46f,{-1.293f,.951f,-1.549f}},
        {99.84f,{-2.606f,.84f,-1.771f}},{101.51f,{-4.113f,1.213f,-1.762f}}};
    tide(cast,EELPOUT,43,4,.39f,1.28f,west,.592f,{.192f,.259f,-.311f});
    static constexpr Mark crown[]={
        {92.45f,{4.61f,1.964f,-2.766f}},{95.43f,{1.11f,2.086f,-1.451f}},
        {96.762f,{.223f,1.616f,-.978f}},{97.592f,{-.322f,1.604f,-.917f}},
        {98.476f,{-.868f,1.78f,-.74f}},{99.336f,{-1.552f,1.967f,-.255f}},
        {101.275f,{-2.842f,2.527f,1.538f}}};
    cast.route(GRENADIER,48,.607f,1.159f,crown);
    static constexpr Mark scour[]={
        {92.07f,{-5.04f,.621f,-2.193f}},{94.21f,{-3.48f,.764f,-2.351f}},
        {96.96f,{-1.853f,.642f,-1.645f}},{97.58f,{-1.556f,.432f,-1.371f}},
        {98.874f,{-.959f,.324f,-1.159f}},{100.271f,{-.252f,.351f,-1.067f}}};
    tide(cast,EELPOUT,49,3,.317f,1.18f,scour,.381f,{.112f,.163f,-.191f});
}
// A feeding fish pulls up out of the light. A much smaller fellow slips
// into the aperture left by the fallen ninth rib, just ahead of the port.
inline void vault(Cast&cast){
    static constexpr Mark high[]={
        {98.812f,{-1.728f,1.867f,-1.124f}},{100.18f,{-1.226f,1.334f,-1.46f}},
        {101.526f,{-1.045f,1.115f,-1.257f}},{102.245f,{-.852f,1.043f,-1.203f}},
        {102.712f,{-.631f,1.136f,-1.267f}},{103.41f,{-.189f,1.438f,-1.31f}},
        {104.836f,{.662f,1.793f,-1.811f}},{106.9f,{1.732f,2.147f,-2.519f}}};
    cast.route(GRENADIER,53,.504f,.842f,high);
    static constexpr Mark light[]={
        {99.25f,{.521f,.268f,-1.118f}},{100.628f,{-.045f,.393f,-1.303f}},
        {101.842f,{-.512f,.514f,-1.39f}},{102.93f,{-.81f,.631f,-1.371f}},
        {103.816f,{-.991f,.755f,-1.163f}},{104.914f,{-1.344f,.695f,-1.136f}},
        {106.423f,{-1.821f,.627f,-1.36f}}};
    cast.route(EELPOUT,58,.316f,.858f,light);
    static constexpr Mark notch[]={
        {100.481f,{.915f,.222f,-1.228f}},{102.145f,{.44f,.461f,-1.013f}},
        {103.487f,{.076f,.636f,-1.126f}},{104.396f,{-.326f,.831f,-1.123f}},
        {105.167f,{-.605f,.937f,-.731f}},{105.676f,{-.655f,1.004f,-.551f}},
        {106.214f,{-.781f,1.076f,-.371f}},{106.84f,{-1.056f,1.044f,-.305f}},
        {107.381f,{-1.352f,.968f,-.379f}},{108.307f,{-1.762f,.859f,-.484f}},
        {109.728f,{-2.195f,.729f,-.59f}}};
    cast.route(EELPOUT,60,.236f,.96f,notch);
    static constexpr Mark floor[]={
        {98.12f,{.864f,.282f,-1.227f}},{100.05f,{.112f,.207f,-1.547f}},
        {101.26f,{-.552f,.174f,-1.273f}},{102.36f,{-.851f,.187f,-1.07f}},
        {103.27f,{-1.191f,.171f,-.938f}},{104.62f,{-1.667f,.153f,-.821f}},
        {105.682f,{-2.04f,.231f,-1.176f}},{107.515f,{-2.277f,.513f,-1.88f}},{110.6f,{-2.657f,.794f,-3.017f}}};
    tide(cast,EELPOUT,62,2,.208f,.945f,floor,.545f,{.07f,.101f,-.119f});
    static constexpr Mark rim[]={
        {99.45f,{-2.914f,.885f,-1.63f}},{100.672f,{-2.198f,.754f,-1.356f}},
        {101.911f,{-1.943f,.576f,-1.13f}},{102.807f,{-1.611f,.541f,-1.123f}},
        {103.80f,{-1.451f,.493f,-1.267f}},{104.51f,{-1.477f,.319f,-1.517f}},
        {105.74f,{-1.905f,.348f,-1.946f}}};
    cast.route(EELPOUT,66,.274f,.702f,rim);
    static constexpr Mark over[]={
        {103.47f,{.933f,2.216f,.217f}},{105.76f,{-.095f,1.926f,.49f}},
        {106.938f,{-.662f,1.857f,.39f}},{107.703f,{-1.026f,1.987f,.225f}},
        {109.446f,{-1.749f,2.111f,-.281f}},{110.83f,{-2.383f,2.116f,-.87f}}};
    cast.route(GRENADIER,67,.433f,.768f,over);
}
}
