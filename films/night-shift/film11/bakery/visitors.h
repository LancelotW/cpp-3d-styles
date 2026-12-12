#pragma once
#include "loaf.h"
namespace pompeii::atrium {
inline M textile(V c,float exposure=1.f){return M(c*exposure,.003,.879,RAW);}
// Unequal shoulder profiles on a curved centre line. The people in the other
// gallery cross the image behind both layers of glass, with their own depth
// of field, and can interrupt the real path of the light over the object.
struct Course{float y,r,s,a=0,b=0;};
inline void cloth(const Pen&p,std::initializer_list<Course> rings,M dye,int pleats=0,float amount=0){
    constexpr int N=48;
    V past[N+1],normals[N+1];
    auto slice=[&](Course q,float a){
       float fold=amount*(sinf(pleats*a+q.y*.074f)+.36f*sinf((2*pleats+1)*a-q.y*.068f));
       float l=(1+fold)*q.r,d=(1+.68f*fold)*q.s;
       return V(l*cosf(a)+q.a,q.y+.017f*l*sinf(2*a),d*sinf(a)+q.b);
    };
    int count=int(rings.size());auto r=rings.begin();
    for(int j=0;j<count;j++){
       V prev,prevN,pa,pn;
       for(int i=0;i<=N;i++){
          float a=i*tau/N;V v=slice(r[j],a);
          V n=norm(cross(slice(r[min(count-1,j+1)],a)-slice(r[max(0,j-1)],a),slice(r[j],a+.014f)-slice(r[j],a-.014f)));
          if(i&&j)p.smooth(pa,past[i],v,prev,pn,normals[i],n,prevN,dye);
          pa=past[i];pn=normals[i];past[i]=v;normals[i]=n;prev=v;prevN=n;
       }
    }
}
inline void limb(const Pen&p,V a,V elbow,V end,float r,M dye){
    V f=elbow-a,g=end-elbow;
    auto half=[&](V x,V y,float A,float B){
        float d=length(y-x);V u=norm(y-x),v=axis(u);
        auto l=p.shift(T{x,v,u,cross(v,u)});
        cloth(l,{{-.08f*d,.65f*A,.69f*A},{.063f*d,A,A*1.098f},{.36f*d,.95f*A,A},
            {.56f*d,A*.97f,.94f*A},{.822f*d,B*1.107f,B*1.11f},{.85f*d,B,B},{.91f*d,B*1.124f,B*1.103f},{d,B,B}},dye,6,.049f);
    };
    half(a,elbow,r,.817f*r);half(elbow,end,r*.85f,r*.693f);
    p.bulb(elbow,{r*.837f,r*.85f,r*.847f},dye);
}
// Visitors behind the case. Arms counter the walk, a shoulder bag swings
// behind on the return, and the second visitor passes in a different bay.
inline void passer(const Pen& pen,float t,int n){
    float phase=t-96.f,dist=(phase-.49f)*91.41f;
    float x=dist-147-79.18f*n;
    if(n==2)x-=21.46f;
    if(abs(x)>185)return;
    float z=-79.676f-7.117f*n,angle=pi*.5f+.051f*sinf(phase*1.33f+n);
    float cycle=5.31f*phase+2.681f*n;
    float gait=sinf(cycle);
    auto p=pen.shift(at({x,-.74f+n*5.f-.734f*cosf(2*cycle),z})*ry(angle+.042f*gait)*rx(.054f));
    M jacket=n==0?textile({.063,.087,.093}):n==1?textile({.37,.252,.143}):textile({.133,.032,.017});
    M trouser=n==1?textile({.112,.091,.071}):textile({.021,.026,.034});
    M hand=textile({.36,.191,.108});
    cloth(p,{{-14,16.41f,11.7f},{-3,16.96f,11.7f},{12,15.37f,10.14f,0,1},{29,18.146f,12.49f},{42,19.87f,10.67f},{46,18,9.7f},{47.6f,12.6f,7.f},{50.6f,5.83f,6.11f}},jacket,9,.026f);
    p.bulb({0,56.35f,2.78f},{5.8f,9.33f,7.01f},hand);
    p.shift(ry(.171f*gait)).bulb({0,61.67f,.711f},{8.98f,12.51f,10.81f},textile({.047,.022,.013}));
    for(float s:{-1.f,1.f}){
        float kick=s*gait;
        V a={s*8.f,-3.45f,0},b=a+V(s*2.221f,-38.21f,17.f*kick),d=b+V(0,-37.f,14.f*kick);
        limb(p,a,b,d,10.1f,trouser);
        V sh={18*s,39.738f,0},elbow={20*s,11.26f,-8.21f*kick-2.64f},wr={20.373f*s,-7.34f,7.821f-16.21f*kick};
        if(n==1&&s>0)wr={s*13.f,27.f,16.9f};
        limb(p,sh,elbow,wr,6.78f,jacket);
        p.bulb(wr+norm(wr-elbow)*5.38f,{3.381f,6.169f,3.66f},hand);
    }
    if(n==1){
        M leather=textile({.144,.063,.031});
        for(int d:{-1,1})p.rope({d*.71f+15.1f,46,0},{16.71f,31.27f,13.63f},{-.177f,19.1f,16.41f},{-14,-1,13},.865f,leather,22,9);
        p.shift(at({-13,-4,-3-5.341f*gait})*rz(.087f)).bevel({},{18.15f,18.67f,15.31f},1.67f,.918f,leather,leather.dim(.716f));
    }
}
inline void reader(const Pen&pen,float t){
    // She slows at the case. A turn, a smaller turn, then the head lowers.
    float u=t-100.25f;
    if(u<-.6f)return;
    float stop=smooth(-.21f,2.37f,u),tail=1-stop;
    float read=smooth(1.43f,3.437f,u),shift=smooth(2.326f,3.694f,u);
    float breathe=.191f*sinf(u*3.67f),foot=sin(7.77f*u)*(1-smooth(1.32f,2.37f,u));
    float x=21.06f+112.04f*tail-1.011f*shift+.177f*breathe,z=36.79f+8.84f*tail-2.46f*shift;
    float tilt=-1.444f-1.047f*smooth(.88f,2.374f,u);
    auto coat=pen.shift(at({x,-9.401f-.73f*sq(foot)+breathe,z})*ry(tilt)*rx(.037f+.123f*read));
    M saffron=textile({.564f,.233f,.019f}),rib=textile({.341f,.107f,.009f}),wool=textile({.022,.036,.042});
    M skin=M({.539f,.259f,.131f},0,.697,RAW);
    M hair=M({.043f,.016f,.007f},.011,.788,RAW);
    cloth(coat,{{-34,12.7f,9.9f},{-31,14.3f,10.43f},{-19,12.47f,9.51f},{-7,12.83f,8.571f,.19f},
      {.27f,14.21f,8.09f},{5.78f,14.2f,7.54f},{9.556f,10.1f,6.292f},{10.44f,5.53f,5.623f}},saffron,5,.032f);
    coat.bulb({0,10.536f,1.67f},{4.89f,7.47f,5.631f},skin);
    cloth(coat,{{6.71f,9.8f,7.591f},{8.437f,10.71f,8.371f},{10.67f,10.3f,7.358f},{12.35f,6.314f,6.238f}},rib,6,.057f);
    for(int s:{-1,1}){
       float k=foot*s;
       V sh={12.5f*s,4.51f,0},elbow={15.3f*s,-16.4f,2.1f+6.19f*k},wr={15.243f*s,-28.4f,14.98f+9.25f*k};
       limb(coat,sh,elbow,wr,4.89f,saffron);
       coat.rope({s*9.371f,8.376f,-4.58f},{s*13.718f,11.636f,4.17f},{s*9.952f,4.936f,7.85f},{s*8.76f,-4.5f,7.27f},1.12f,wool,15,8);
       coat.rod({s*8.76f,-4.5f,7.27f},{s*12.739f,-24.58f,4.17f},.971f,wool,11);
    }
    coat.rope({.17f,7.459f,7.595f},{.7f,1.456f,8.411f},{-.17f,-18.32f,9.471f},{.876f,-29.787f,10.52f},.296f,rib,19);
    // Eyes and lashes tilt before the chin, loose hair an instant later.
    float nod=smooth(1.627f,3.464f,u);
    float yaw=-.316f*smooth(.68f,1.77f,u)+.196f*shift;
    auto h=coat.shift(at({-.41f,20.74f-.86f*nod,1.877f+2.89f*nod})*ry(yaw)*rx(.063f+.383f*nod)*rz(.026f-.133f*shift));
    cloth(h,{{-9.441f,1.38f,2.241f,0,3.47f},{-8.435f,4.217f,6.33f,0,2.86f},{-6.39f,6.139f,7.457f,0,1.06f},
      {-3.211f,7.556f,8.54f,0,.86f},{.648f,7.919f,9.036f},{5.124f,7.396f,8.785f},{8.41f,5.921f,7.34f},
      {9.904f,3.778f,4.191f},{10.991f,.061f,.066f}},skin);
    h.shift(at({0,-2.372f,9.146f})*rx(-.337f)).bulb({},{1.133f,2.196f,1.043f},skin);
    h.rope({-1.961f,-5.08f,9.181f},{-.37f,-5.477f,9.15f},{.37f,-5.37f,9.191f},{1.833f,-5.163f,9.041f},.167f,M({.279,.069,.054}));
    for(float s:{-1.f,1.f}){
       h.bulb({7.683f*s,-1.11f,.92f},{1.234f,2.38f,1.57f},skin);
       h.bulb({7.827f*s,-1.1f,1.85f},{.823f,1.48f,.671f},skin.dim(.51f));
       auto eye=h.shift(at({3.023f*s,-.61f,8.232f})*ry(.492f*s));
       eye.rope({-1.779f,.02f,.11f},{-.547f,-.691f,.267f},{.629f,-.586f,.374f},{1.489f,-.047f,.19f},.182f,hair,14,6);
       eye.rope({-1.863f,1.578f,0},{-.37f,1.97f,.617f},{.974f,1.654f,.46f},{1.687f,1.322f,.061f},.254f,hair.dim(.73f));
       h.bulb({6.62f*s,3.471f,-1.716f},{2.71f,7.16f,7.884f},hair);
       h.bulb({5.71f*s,-2.991f,-5.571f},{4.01f,8.517f,5.738f},hair.dim(.713f));
    }
    h.bulb({-.31f,4.74f,-2.58f},{9.127f,8.468f,10.42f},hair);
    h.bulb({1.174f,5.921f,-10.14f},{5.451f,5.748f,5.171f},hair.dim(.78f));
    Rand r{35161};
    for(int i=0;i<119;i++){
        float q=r(-3.124f,-.32f);
        V way=ground(q),b=way*8.935f;
        float drop=r(-8.62f,-3.93f),c=r(-.93f,1.49f);
        V low=b+V(c,drop,-1.61f);
        V high=way*12.87f+V(-.113f,r(1.12f,6.77f),-2.34f);
        h.rope({.74f,11.811f,-2.405f},way*12.0201f+V(c,11.886f,-3.04f),high,low,r(.091f,.37f),hair.dim(r(.477f,1.67f)),17,5);
    }
    for(int i=0;i<31;i++){
        float x=r(3.41f,8.76f);
        h.rope({x,6.244f,-3.147f},{x+.65f,3.23f,-7.878f},{x+1.174f,-5.38f,-7.177f},{x+r(-1.343f,3.443f),r(-11.739f,-8.434f),-5.578f},r(.036f,.103f),hair.dim(r(.774f,1.731f)),12,4);
    }
    for(int i=0;i<76;i++){
       float q=(i+.5f)/76.f*tau;
       V start=V(1.802f,11.611f,-3.484f),way=ground(q);
       float f=way.z,tail=2.66f-8.336f*max(0.f,-.3f-f);
       V end=way*9.068f+V(-.414f,f>.05f?3.261f+1.76f*way.x+r(-1.5f,1.47f):tail,-.34f);
       h.rope(start,start+way*6.348f+Y*2.771f,way*11.641f+V(-.58f,9.731f,-.8f),end,r(.106f,.291f),hair.dim(r(.67f,1.445f)),12,5);
    }
}
inline void companion(const Pen&p,float t){
    if(t<100.1f)return;
    float u=t-100.55f,l=smooth(.0f,2.745f,u),f=smooth(1.86f,3.51f,u);
    float x=35.17f+94.44f*(1-l)-2.191f*f;
    float sway=sinf(5.63f*u)*(1-f);
    auto b=p.shift(at({x,-6.137f+1.267f*sway,-44.369f+3.174f*f})*ry(-1.34f+.753f*l)*rx(.034f+.224f*f));
    M shirt=textile({.113,.155,.173}),edge=shirt.dim(.43f),khaki=textile({.211,.163,.094});
    cloth(b,{{-13.313f,15.69f,12.51f},{-2.f,14.31f,9.73f},{16.4f,16.231f,10.7f},{30.841f,17.431f,11.88f},
      {42.18f,20.236f,11.671f},{46.612f,16.22f,9.468f},{49.633f,6.772f,5.967f}},shirt,6,.027f);
    limb(b,{16.08f,40.85f,0},{19.928f,12.31f,-.45f},{21.56f,-12.384f,8.12f+7.12f*sway},6.945f,shirt);
    b.rope({18.968f,45.12f,1.331f},{18.676f,53.16f,23.857f},{7.42f,14.632f,16.119f},{-15.631f,-6.36f,10.947f},1.814f,khaki);
    b.rod({0,-4,11.33f},{0,43,12.38f},.467f,edge);
    for(int j=0;j<6;j++)b.bulb({.124f,.562f+7.021f*j,12.381f},{.691f,.69f,.501f},khaki,9,5);
    auto h=b.shift(at({.327f,59.035f,.51f})*rx(.387f*f));
    h.bulb({},{9.641f,13.511f,10.34f},textile({.336,.162,.084}));
    h.bulb({0,4.817f,-3.36f},{10.f,10.52f,9.89f},textile({.06,.033,.019}));
}
}
namespace pompeii{
inline void people(const Pen& p,const Beat& a){
    for(int i=0;i<3;i++)atrium::passer(p,a.t,i);
    atrium::companion(p,a.t);
    atrium::reader(p,a.t);
}
}
