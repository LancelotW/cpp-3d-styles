#pragma once
#include "grotto.h"
namespace animals::driftwood {
// A few smaller carideans live just outside the bone shadow. The first
// curl accelerates the abdomen. The second opens the fan and brakes the
// retreat. Between flicks the little propulsive paddles keep on going.
struct Skitter {
    int id;
    float L,flash;
    V perch;
    float heading,bank,lift,drive,interval;
    float reflex(float q)const{return ss(-.003f,.239f,q);}
    float second(float q)const{return interval>0?ss(.027f,.298f,q-interval):0.f;}
    V at(float sec)const{
        float age=sec-flash;
        float p=h(id,64)*TAU;
        float t=age*(1.731f+.527f*h(id,212))+p;
        V back=horizon(heading),side=cross(back,Y);
        float scan=.19f*sinf(t)+.11f*sinf(t*1.418f+.36f*id);
        float glide=1.678f*tanhf(-age*.536f);
        float thrust=reflex(age),slip=second(age);
        float wash=ss(.136f,.849f,age)*.38f;
        float jump=drive*(thrust+.714f*slip);
        float drop=ss(.83f,2.49f,age)*.71f;
        float height=(jump*(.641f+.51f*lift)-drop)*lift;
        float pitch=.128f*sinf(.814f*t-.282f)+.168f*cosf(.41f*t)+.456f*ss(-.86f,-.173f,age);
        float angle=.11f*cosf(t*.561f)+bank*(jump*.442f+wash)+.284f*sinf(.469f*age+p);
        return perch+L*(back*(scan+glide+jump+wash)+Y*(pitch+height)+side*angle);
    }
    Stroke pose(float sec)const{
        float q=sec-flash;
        float u=interval>0?q-interval:9.f;
        float curl=.932f*gaussian((q-.011f)/.086f)+.779f*gaussian((u-.016f)/.106f);
        float raise=.87f*gaussian((q-.187f)/.073f)+.863f*gaussian((u-.231f)/.083f);
        float t=q*(3.418f+.71f*h(id,156))+TAU*h(id,72);
        float turn=heading+.123f*sinf(t*.673f)+.43f*bank*reflex(q)+.262f*bank*second(q);
        float pitch=.046f+.137f*lift+.103f*cosf(.651f*t)+.247f*curl-.164f*raise;
        V a=un(horizon(turn)+Y*pitch);
        V v=(at(sec+.007f)-at(sec-.007f))*(1.f/.014f);
        return Stroke(id,sec,L,at(sec),a,v,curl,raise);
    }
};
constexpr Skitter rafters[]={
    {4,.0461f,100.681f,{-.332f,.247f,-1.267f},-.676f,.421f,.739f,1.641f,.412f},
    {5,.0315f,101.306f,{-.559f,.172f,-1.399f},2.991f,-.92f,.519f,1.34f,0},
    {6,.0382f,103.816f,{-1.191f,.642f,-1.139f},-2.946f,-.116f,.668f,1.513f,.581f},
    {7,.0274f,104.368f,{-.478f,.616f,-.57f},1.484f,.244f,.713f,.868f,0},
    {8,.0434f,105.376f,{-.819f,.786f,-.321f},-2.742f,-.242f,.962f,1.652f,.473f},
    {9,.0242f,105.542f,{-1.014f,.896f,-.431f},1.043f,.148f,.341f,1.481f,0}
};
constexpr Skitter grotto[]={
    {11,.0274f,144.223f,{-.124f,.133f,-.612f},-1.892f,.735f,.398f,1.291f,.412f},
    {12,.0347f,145.741f,{.296f,.271f,-.761f},-.971f,.482f,.751f,1.403f,.488f},
    {13,.0213f,146.123f,{.682f,.189f,-.373f},.747f,-.329f,.372f,1.218f,0},
    {14,.0371f,146.741f,{1.029f,.304f,-.539f},2.043f,-.441f,.657f,1.149f,.318f},
    {15,.0252f,147.238f,{1.194f,.138f,-.614f},-1.179f,-.528f,.968f,1.55f,0},
    {16,.0487f,148.673f,{1.717f,.427f,-.306f},2.879f,-.834f,.708f,1.642f,.594f},
    {17,.0216f,148.842f,{1.891f,.363f,-.236f},-2.313f,-.824f,.531f,1.941f,.493f},
    {18,.0291f,149.214f,{2.146f,.317f,-.467f},1.762f,.723f,.391f,1.836f,.534f},
    {19,.0414f,149.917f,{2.573f,.453f,-.441f},-.827f,-.281f,.963f,1.549f,0},
    {20,.0262f,150.063f,{2.903f,.258f,-.428f},.078f,-.736f,.318f,.917f,0},
    {21,.0318f,149.634f,{3.188f,.173f,-.532f},1.305f,-.458f,.523f,1.374f,.367f},
    {22,.0417f,150.536f,{3.51f,.391f,-.215f},-.786f,.364f,.721f,2.116f,.493f}
};
constexpr Skitter cove[]={
    {23,.0591f,151.138f,{-.564f,.568f,-1.287f},-2.642f,.374f,.683f,1.739f,.358f},
    {24,.0316f,152.279f,{-.768f,.391f,-1.673f},.815f,-.414f,.918f,1.616f,.581f},
    {25,.0523f,153.074f,{-1.411f,.381f,-1.216f},-2.532f,.41f,.761f,1.126f,0},
    {26,.0633f,154.763f,{-1.853f,.531f,-1.761f},-.686f,-.681f,.33f,1.648f,.913f},
    {27,.0571f,153.361f,{.778f,.189f,-1.591f},.989f,-.446f,.684f,1.118f,.361f},
    {28,.04f,155.976f,{-2.941f,.097f,-1.943f},-1.273f,-.587f,.601f,1.46f,0},
    {29,.063f,157.847f,{1.183f,.198f,-2.716f},.923f,.629f,.362f,1.689f,.641f},
    {30,.0422f,155.188f,{-1.236f,.219f,-2.346f},-2.943f,.171f,.762f,1.605f,.493f},
    {31,.0563f,158.572f,{-2.137f,.046f,-3.756f},.432f,-.723f,.607f,1.822f,.61f},
    {32,.0472f,159.47f,{.156f,.031f,-3.917f},1.347f,.366f,.182f,1.396f,0}
};
template<class F>inline void darts(int stage,F sample){
    if(stage==dark::VAULT)for(auto&k:rafters)sample(k);
    if(stage==dark::PARISH)for(auto&k:grotto)sample(k);
    if(stage==dark::CITY)for(auto&k:cove)sample(k);
}
// Individually lit juveniles have their own shutter group. Only the first
// mature shrimp at the cut requires a separate trajectory for each filament.
struct Brood:Scene{
    Scene& screen;
    V tint;
    Brood(Scene&s):Scene(s.cam,s.s,s.shot,s.t),screen(s){}
    void triangle(const Vertex&a,const Vertex&b,const Vertex&c,const Mat&m)override{
        Mat q=m;q.tag+=10;
        if(m.tag!=GLINT)q.base=q.base*tint;
        screen.velocity=velocity;screen.shadow=shadow;
        screen.triangle(a,b,c,q);
    }
    void expose(const Skitter&k){
        Stroke v=k.pose(s);
        if(!visible(v.p,1.49f*k.L)||k.L*detail(*this,v.p)<5.79f)return;
        float warm=::h(k.id,117),light=::h(k.id,917);
        tint=mix(V(1.184f,.827f,.711f),V(.859f,1.109f,1.197f),warm)*(.817f+.32f*light);
        Caridea(*this,v).draw();
    }
};
inline void young(Scene&s){
    if(s.shot<dark::VAULT)return;
    V old=s.velocity;bool sh=s.shadow;
    Brood batch(s);
    darts(s.shot,[&](const Skitter&k){batch.expose(k);});
    s.velocity=old;s.shadow=sh;
}
}
