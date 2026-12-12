#pragma once
#include "walk.hpp"
#include "vitrine.hpp"
namespace salone::visitors {
// Colours are local reflectances. A different weave is assigned to the
// wool coats, cotton shirts, linen, leather, hair and the cotton print.
struct Swatch {int coat,pants,shirt,lining,boots,leather,hair,skin;};
constexpr Swatch stock[]={
    {0x364756,0x544f45,0xd7d0bf,0x192b3a,0x382820,0x6a3520,0x837263,0xcf8966},
    {0xa04731,0x273747,0xd4c8ac,0x6d271c,0x322524,0xc0a578,0x39271b,0xc67c57},
    {0xb27932,0x41404a,0xa88965,0xa5571e,0x6b4233,0x6d3634,0x392820,0xc78564},
    {0x617268,0x403f37,0x293a41,0x31423d,0x442822,0x653b27,0x4f4336,0xa3644c},
    {0x3f5f73,0x232b36,0xdbc3a9,0x173341,0x201e1b,0x543728,0x725037,0xd29576},
    {0x4a433c,0x171916,0xe2ccac,0x815240,0x38291f,0x242f32,0x251f1d,0xa06143},
    {0x736257,0x2a3545,0xc0a990,0x352718,0x301f19,0x332723,0x3f281b,0x935439},
    {0x34444c,0x44392e,0x867f70,0x18202a,0x29211a,0x452723,0x776c5f,0xbc8560},
    {0x3f5750,0x1d2a31,0x9a9286,0x32281f,0x382023,0x573429,0x3a2b20,0xb27655},
    {0x938372,0x403831,0xe5d7b5,0x412519,0x2a2622,0x312723,0x271712,0x8b4e38},
    {0x362e2e,0x15252f,0xab8e53,0x331c11,0x271c18,0x323c3a,0x5b432c,0xbd8a6c},
    {0x784654,0x253341,0x7d758a,0x3d3033,0x331e18,0x503327,0x251c16,0xcf9068},
    {0x345365,0x2b2524,0xba9d84,0x70322d,0x3b3133,0x392823,0x412822,0xe19b76},
    {0x303d50,0x30292a,0x672726,0x171d23,0x42352b,0x71674b,0x44231a,0xca8563},
    {0x794b2e,0x3b454f,0x534435,0x433425,0x352923,0x312624,0x2b1d17,0xac7952},
};
static_assert(sizeof(stock)/sizeof(stock[0])==crowd);
struct Suit {
    Mat coat,trousers,shirt,lining,shoe,leather,hair,skin;
    bool close=false,near=false,longhair=false;
    int n=10;
    Suit(int i){
        auto& h=stock[i];
        coat=paint(h.coat,K_TEX,.767f,0,i);trousers=paint(h.pants,K_LINEN,.846f);
        shirt=paint(h.shirt,K_TEX,.861f);lining=paint(h.lining,K_TEX);
        shoe=paint(h.boots,K_BASE,.452f);leather=paint(h.leather,K_TEX,.577f);
        hair=paint(h.hair,K_HAIR,.456f);skin=paint(h.skin,K_SKIN,.623f);
        close=i==1||i==2||i==3;near=i<8;longhair=i==1||i==2||i==4||i==5||i==9||i==11;
        n=close?18:near?14:9;
    }
};
inline Course station(const Course* c,int n,float q){
    float u=std::min(n-1.00001f,sat(q)*(n-1));int k=int(u);
    auto a=c[k],b=c[k+1];float t=u-k;
    return {mix(a.y,b.y,t),mix(a.x,b.x,t),mix(a.z,b.z,t),mix(a.x0,b.x0,t),mix(a.z0,b.z0,t)};
}
inline float bell(float t){return 1.f/sq(1+t*t);}
 }
#include "portrait.hpp"
