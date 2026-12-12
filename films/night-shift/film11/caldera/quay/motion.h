#pragma once
#include "../camera.h"

namespace quay {
// Local deck coordinates. Here one unit is one metre. The long axis runs
// from the shingle out to sea. The near edge is on our right as we run.
constexpr float deck=.813f;
constexpr V zero(-34.32f,deck,-.789f);
constexpr V D(.27999999f,0,-.96f),R(-.96f,0,-.28f);
inline V walk(float yaw){return D*cosf(yaw)+R*sinf(yaw);}
inline V at(float x,float y,float s){return zero+R*x+Y*y+D*s;}
inline V local(V p){p-=zero;return V(dot(p,R),p.y,dot(p,D));}
inline V along(V p,V n){return p-n*dot(n,p);}
inline V plane(V p){return {p.x,0,p.z};}
inline V unit(V a,V b){return len2(a)>.000001f?un(a):b;}
inline V capLength(V a,float radius){return len2(a)>sq(radius)?un(a)*radius:a;}
inline float window(float a,float b,float c,float d,float t){return ss(a,b,t)*ss(d,c,t);}
inline float rad(float y){return y*PI/180;}
inline V axisTurn(V v,V axis,float t){
    float c=cosf(t),s=sinf(t);
    return v*c+cross(axis,v)*s+axis*(dot(axis,v)*(1-c));
}
struct Axes {
    V p,r,u,f;
    V dir(float x,float y,float z)const{return r*x+u*y+f*z;}
    V P(float x=0,float y=0,float z=0)const{return p+dir(x,y,z);}
    V P(V v)const{return P(v.x,v.y,v.z);}
    V dir(V v)const{return dir(v.x,v.y,v.z);}
};
inline Axes stand(V p,V f,float lean=0,float bank=0){
    V r=un(cross(Y,f));
    V u=Y*cosf(lean)+f*sinf(lean),v=f*cosf(lean)-Y*sinf(lean);
    return {p,r*cosf(bank)-u*sinf(bank),u*cosf(bank)+r*sinf(bank),v};
}
struct Key {float t,q;};
// Shape preserving cubics. A foot may settle, stop completely, and take
// weight in the other direction without overshooting the painted mark.
template<int N> inline float cue(float t,const Key (&k)[N]){
    if(t<=k[0].t)return k[0].q;
    if(t>=k[N-1].t)return k[N-1].q;
    int i=0;while(t>k[i+1].t)++i;
    auto derivative=[&](int j){
        if(j==0||j==N-1)return 0.f;
        float a=(k[j].q-k[j-1].q)/(k[j].t-k[j-1].t);
        float b=(k[j+1].q-k[j].q)/(k[j+1].t-k[j].t);
        return a*b<=0?0.f:2*a*b/(a+b);
    };
    float d=k[i+1].t-k[i].t,u=(t-k[i].t)/d;
    return mix(k[i].q,k[i+1].q,sm(u))+u*(1-u)*d*((1-u)*derivative(i)-u*derivative(i+1));
}
struct Foot {
    V ankle,heel,toe,flat,dir,up;
    float force=0;
    V point(float x,float y,float z)const{return flat+cross(up,dir)*x+up*y+dir*z;}
};
inline Foot shoe(V p,V fore,float incline,float lift,float height,float weight){
    V up=Y*cosf(incline)-fore*sinf(incline);
    V d=fore*cosf(incline)+Y*sinf(incline);
    float cr=incline<0?.169f:-.055f;
    V q=p+(fore-d)*(cr*height)+Y*lift;
    return {q+up*(.068f*height),q-d*(.055f*height),q+d*(.169f*height),q,d,up,weight};
}
inline V joint(V a,V b,V pole,float upper,float lower){
    V v=b-a;
    float d=len(v);
    V u=d>.00001f?v/d:-Y;
    d=clip(d,abs(upper-lower)+.0001f,upper+lower-.0001f);
    float l=.5f*(d+(sq(upper)-sq(lower))/d);
    float y=sqrtf(max(.0f,sq(upper)-sq(l)));
    return a+u*l+unit(along(pole,u),ortho(u))*y;
}
struct Figure {
    int id=0;
    float k=1,body=1,height=1,face=1,t=0,speed=0,wind=0;
    Axes hip,chest,head;
    V thigh[2],knee[2],arm[2],elbow[2],wrist[2],hand[2],finger[2];
    Foot shoe[2];
    float tension[2]{};
    float compact=0;
    bool child=false;
};
inline float side(int j){return j?1.f:-1.f;}
inline float armLength(const Figure& a){return a.k*.325f;}
inline float forearm(const Figure& a){return a.k*.267f;}
inline void arm(Figure& a,int j,V target,V outside,V fingers=0){
    V shoulder=a.arm[j];
    V reach=target-shoulder;
    float A=armLength(a),B=forearm(a),C=.076f*a.k;
    a.tension[j]=max(0.f,len(reach)-(A+B+C));
    float d=len(reach),limit=A+B+C-.0036f*a.k;
    float corner=.056f*a.k;
    float q=sat(.5f+.5f*(d-limit)/corner);
    float capped=d<=limit-corner?d:limit-corner*sq(1-q);
    V fist=shoulder+reach*(capped/max(.000001f,d));
    V elbow=joint(shoulder,fist,outside,A,B+C);
    a.elbow[j]=elbow;
    a.hand[j]=fist;
    a.wrist[j]=elbow+un(fist-elbow)*B;
    a.finger[j]=unit(fingers,un(fist-elbow));
}
inline void torso(Figure& a,V base,V f,V look,float lean,float bank,float bow,float twist=0){
    a.hip=stand(base,f,.33f*lean,bank*.53f);
    V shoulders=axisTurn(f,Y,twist);
    a.chest=stand(base,shoulders,lean,bank);
    a.chest.p+=a.chest.u*((a.child?.449f:.498f)*a.k);
    a.head=stand(a.chest.P(0,a.k*.128f,.036f*a.k),look,bow,.58f*bank);
    for(int i=0;i<2;i++){
        a.thigh[i]=a.hip.P(side(i)*.1007f*a.k*a.body,.004f*a.k,0);
        a.arm[i]=a.chest.P(side(i)*(a.child?.179f:.191f)*a.k*a.body,-.019f*a.k,0);
    }
}
inline void lower(Figure& a,float d){
    a.hip.p.y-=d;a.chest.p.y-=d;a.head.p.y-=d;
    for(int i=0;i<2;i++){a.thigh[i].y-=d;a.arm[i].y-=d;}
}
inline void legs(Figure& a,V f,float spread=0){
    float A=.456f*a.height,B=.430f*a.height;
    float fall=0;
    for(int j=0;j<2;j++){
        auto& b=a.shoe[j];
        V v=a.thigh[j]-b.ankle;
        float rise=sqrtf(max(0.f,sq(A+B-.003f)-len2(plane(v))));
        if(b.force>0.f)fall=max(fall,(v.y-rise)*b.force);
    }
    if(fall>0)lower(a,fall);
    for(int j=0;j<2;j++){
        auto& b=a.shoe[j];V h=a.thigh[j];
        float reach=A+B-.001f;
        V excess=capLength(b.ankle-h,reach)-(b.ankle-h);
        if(len2(excess)>1e-10f){
            b.ankle+=excess;b.flat+=excess;b.heel+=excess;b.toe+=excess;
        }
        V pole=un(f+.355f*plane(b.dir)+a.hip.r*(side(j)*spread));
        a.knee[j]=joint(h,b.ankle,pole,A,B);
    }
}
struct Step{float a,b,wide,along,angle,kick;};
// right and left are alternating real footprints, not a loop translated
// over the boards. The left knee folds as the other foot brakes the turn.
constexpr Step leadLeft[]={
    {-.94f,-.82f,-.223f,-4.54f,-.141f,.31f},{-.381f,-.197f,-.291f,-2.54f,-.07f,.244f},
    {.163f,.35f,-.246f,-.43f,-.062f,.216f},{.654f,.948f,-.225f,.726f,-1.81f,.239f},
    {1.14f,1.36f,.055f,.072f,-3.06f,.21f},{1.575f,2.032f,.226f,-1.173f,-3.88f,.136f},
    {2.226f,2.478f,-.214f,-.657f,-5.82f,.204f},{2.817f,3.029f,-.299f,.673f,-6.32f,.22f},
    {3.435f,3.638f,-.333f,2.58f,-6.367f,.234f},{4.056f,4.32f,-.312f,4.48f,-6.143f,.125f},
    {4.536f,9.f,-.102f,5.226f,-5.81f,.17f}
};
constexpr Step leadRight[]={
    {-.666f,-.52f,.052f,-3.63f,.02f,.262f},{-.109f,.079f,.003f,-1.487f,.064f,.226f},
    {.425f,.649f,.099f,.641f,-.128f,.161f},{.896f,1.099f,-.173f,.617f,-2.782f,.245f},
    {1.39f,1.864f,-.193f,-.91f,-3.039f,.146f},{2.006f,2.232f,.137f,-.821f,-4.938f,.129f},
    {2.538f,2.734f,.026f,-.154f,-6.293f,.235f},{3.131f,3.348f,-.058f,1.615f,-6.223f,.233f},
    {3.749f,3.972f,-.047f,3.592f,-6.191f,.21f},{4.335f,9.f,.127f,4.862f,-5.618f,.1f}
};
constexpr Step littleLeft[]={
    {-.704f,-.531f,.059f,-5.17f,0,.13f},{-.174f,-.013f,.096f,-3.932f,-.17f,.147f},
    {.303f,.467f,.068f,-2.839f,-.051f,.108f},{.695f,1.117f,.063f,-2.009f,-.213f,.103f},
    {1.354f,2.78f,.064f,-1.62f,-.18f,.09f}
};
constexpr Step littleRight[]={
    {-.446f,-.264f,.207f,-4.59f,0,.141f},{.074f,.229f,.241f,-3.376f,.17f,.143f},
    {.542f,.694f,.203f,-2.312f,.134f,.091f},{.901f,2.79f,.22f,-1.819f,.074f,.07f}
};
template <int N>
inline Foot place(const Step(&steps)[N],float t,float size){
    auto set=[&](Step a,float q){
        float pitch=.113f*ss(.33f,0.f,q)-.452f*ss(.607f,1.f,q);
        pitch*=ss(.76f,.376f,a.b-a.a);
        return shoe(at(a.wide,0,a.along),walk(a.angle),pitch,0,size,1);
    };
    if(t<steps[0].a)return set(steps[0],0);
    for(int i=0;i<N;i++){
        auto a=steps[i];
        if(t<=a.b||i==N-1)return set(a,sat((t-a.a)/(a.b-a.a)));
        Step b=steps[i+1];if(t>b.a)continue;
        auto s=set(a,1),e=set(b,0);
        float q=(t-a.b)/(b.a-a.b),m=sm(q),u=m*(.52f+.48f*q);
        V p=mix(at(a.wide,0,a.along),at(b.wide,0,b.along),u);
        float angle=mix(a.angle,b.angle,m);
        float h=sinf(PI*q);
        float pitch=mix(asinf(clip(s.dir.y,-1,1)),asinf(clip(e.dir.y,-1,1)),m)-.902f*h*(1-.59f*q);
        float lift=a.kick*h*(1.f+.353f*cosf(PI*q));
        float arriving=ss(.671f,1.f,q),leaving=ss(.342f,0.f,q);
        return shoe(p,walk(angle),pitch,lift,size,arriving+leaving);
    }
    return {};
}
inline float track(float t){
    constexpr Key keys[]={{-1.1f,-5.61f},{-.45f,-3.17f},{0,-1.423f},{.365f,-.023f},{.58f,.641f},
      {.775f,.873f},{1.03f,.516f},{1.24f,-.138f},{1.505f,-.903f},{1.72f,-1.059f},{1.94f,-1.016f},
      {2.23f,-.8f},{2.441f,-.542f},{2.685f,.01f},{3.10f,1.229f},{3.73f,3.218f},{4.07f,4.202f},
      {4.4f,4.877f},{4.73f,5.034f},{5.34f,4.986f},{6.15f,4.843f}};
    return cue(t,keys);
}
inline float across(float t){
    constexpr Key keys[]={{-1,-.104f},{0,-.143f},{.4f,-.112f},{.81f,-.045f},{1.383f,-.052f},
      {1.75f,.031f},{2.058f,.101f},{2.473f,-.069f},{2.93f,-.16f},{3.56f,-.186f},
      {4.23f,-.152f},{4.639f,.023f},{4.9f,.071f},{5.58f,-.022f}};
    return cue(t,keys);
}
inline float turn(float t){
    constexpr Key keys[]={{-.86f,.023f},{.31f,.039f},{.46f,-.093f},{.72f,-1.092f},{.965f,-2.74f},
        {1.24f,-3.056f},{1.56f,-2.984f},{1.755f,-3.101f},{1.938f,-3.71f},{2.236f,-5.26f},
        {2.47f,-6.182f},{2.87f,-6.301f},{3.8f,-6.212f},{4.2f,-5.997f},{4.68f,-5.558f},{5.65f,-5.327f}};
    return cue(t,keys);
}
inline Figure mother(float t){
    Figure a;
    a.t=t;a.wind=1;a.body=.974f;a.speed=(track(t+.015f)-track(t-.015f))/.03f;
    float yaw=turn(t);V f=walk(yaw);
    float catchDown=window(1.226f,1.701f,1.757f,2.174f,t);
    float a0=TAU*(t+.002f)/.547f,a1=TAU*(t-2.633f)/.613f;
    float phase=mix(a0,a1,ss(1.36f,2.f,t));
    float run=(1-ss(.36f,.63f,t))+.827f*window(.845f,1.034f,1.28f,1.545f,t)+.871f*window(2.27f,2.72f,4.19f,4.5f,t);
    float lift=ss(1.701f,2.027f,t)*ss(2.378f,2.011f,t);
    float brace=window(.413f,.706f,.77f,1.02f,t)+.81f*window(4.128f,4.48f,4.562f,4.781f,t);
    float y=.897f-.034f*cosf(2*phase)*run-.036f*run-.116f*brace-.363f*catchDown+.044f*lift-.042f*window(.36f,.42f,.433f,.461f,t);
    float sway=.026f*cosf(phase)*run;
    V p=at(across(t)+sway,y,track(t));
    float pitch=.063f+.225f*run+.76f*catchDown+.161f*lift-.088f*brace+.14f*window(3.96f,4.261f,4.81f,5.43f,t);
    float lean=-.056f*run*cosf(phase)-.11f*window(.466f,.715f,.841f,1.114f,t)
        +.118f*window(1.476f,1.732f,1.95f,2.254f,t)-.107f*ss(2.09f,2.51f,t);
    float head=yaw-1.32f*window(.301f,.576f,.605f,.963f,t)-.416f*window(1.718f,2.023f,2.172f,2.42f,t)
        +.22f*window(.98f,1.59f,1.74f,1.98f,t)+.267f*ss(3.14f,4.07f,t)-.618f*ss(3.83f,4.73f,t);
    float under=.272f+.156f*run+.43f*window(.621f,1.396f,1.866f,2.262f,t)-.428f*ss(3.31f,4.075f,t);
    float twist=-.512f*window(.333f,.649f,.725f,1.022f,t)-.259f*window(1.763f,2.123f,2.27f,2.614f,t)-.089f*sinf(phase)*run;
    torso(a,p,f,walk(head),pitch,lean,under,twist);
    a.shoe[0]=place(leadLeft,t,1);a.shoe[1]=place(leadRight,t,1);
    a.compact=catchDown;
    legs(a,f,.155f+catchDown*.733f);
    return a;
}
}
