#pragma once
#include "../base.h"

namespace cetus {

// Stations on the neutral carcass. The fourth ordinate follows the edge
// of the lower lip, then passes into the widest line of the flank. The
// caudal peduncle is deep in profile but compressed in plan.
struct Breadth{
    float x,top,bottom,width,line;
};
inline constexpr Breadth stations[]={
    {-7.000f, .191f, .191f,.000f, .191f},
    {-6.982f, .267f, .074f,.153f, .218f},
    {-6.907f, .358f,-.076f,.316f, .236f},
    {-6.746f, .428f,-.269f,.451f, .231f},
    {-6.483f, .469f,-.441f,.559f, .200f},
    {-6.013f, .522f,-.633f,.662f, .135f},
    {-5.518f, .573f,-.776f,.739f, .049f},
    {-4.972f, .648f,-.908f,.826f,-.054f},
    {-4.556f, .756f,-.996f,.891f,-.124f},
    {-4.194f, .928f,-1.061f,.946f,-.191f},
    {-3.881f,1.010f,-1.108f,.979f,-.225f},
    {-3.518f,1.079f,-1.168f,1.006f,-.201f},
    {-3.228f,1.098f,-1.193f,1.029f,-.091f},
    {-2.996f,1.107f,-1.211f,1.044f,-.053f},
    {-2.693f,1.114f,-1.232f,1.089f,-.042f},
    {-2.188f,1.124f,-1.252f,1.146f,-.019f},
    {-1.642f,1.175f,-1.274f,1.171f,-.016f},
    { -.897f,1.203f,-1.249f,1.197f, .013f},
    { -.217f,1.171f,-1.187f,1.163f, .021f},
    {  .673f,1.098f,-1.067f,1.053f, .012f},
    { 1.197f,1.034f, -.996f,.939f, .027f},
    { 1.737f, .967f, -.865f,.816f, .034f},
    { 2.158f, .943f, -.783f,.712f, .062f},
    { 2.658f, .843f, -.676f,.590f, .081f},
    { 3.103f, .721f, -.589f,.477f, .076f},
    { 3.704f, .569f, -.479f,.362f, .049f},
    { 4.305f, .453f, -.412f,.282f, .016f},
    { 4.952f, .322f, -.318f,.224f,-.003f},
    { 5.342f, .225f, -.232f,.198f,-.009f},
    { 5.648f, .152f, -.164f,.213f, .000f},
    { 5.924f, .103f, -.097f,.198f, .000f},
    { 6.243f, .033f, -.037f,.136f, .000f},
    { 6.489f, .000f,  .000f,.000f, .000f}
};
inline Breadth profile(float x){
    constexpr int count=int(sizeof(stations)/sizeof(stations[0]));
    int i=0,j=count-1;
    x=clip(x,stations[0].x,stations[j].x);
    while(j>i+1){
        int m=(i+j)/2;
        if(stations[m].x<x)i=m;else j=m;
    }
    const Breadth&a=stations[max(0,i-1)],&b=stations[i],&c=stations[j],&d=stations[min(j+1,count-1)];
    float len=c.x-b.x;
    float u=(x-b.x)/len,v=1.f-u;
    float left=v*v*u*len/(c.x-a.x),right=u*u*v*len/(d.x-b.x);
    auto at=[&](float Breadth::*field){
        return b.*field+(c.*field-b.*field)*(u*u*(3-2*u))+
               left*(c.*field-a.*field)-right*(d.*field-b.*field);
    };
    return {x,at(&Breadth::top),at(&Breadth::bottom),at(&Breadth::width),at(&Breadth::line)};
}
inline float skinArc(const Breadth&b,float y){
    float h=y>b.line?b.top-b.line:b.line-b.bottom;
    return acosf(clip((y-b.line)/max(.00001f,h),-1.f,1.f));
}
inline float closing(float x){return ss(-6.998f,-6.79f,x)*ss(-3.078f,-3.334f,x);}
inline float pleatPhase(float x,float a,int side=-1){
    float w=(PI-a)*(8.982f+.251f*sinf(.962f*x+.931f));
    float ripple=.237f*sinf(.834f*w+.677f*x+.186f*side)
                +.093f*sinf(1.557f*w+.953f*x+.267f)
                +.071f*sinf(2.7f*x+.786f*w-.371f)
                +.113f*sinf(.434f*w-.381f*x+.831f*side);
    return w+ss(.0f,1.618f,w)*ripple;
}
inline float pleatWeight(float x,float a){
    return ss(1.714f+.043f*sinf(x*2.684f),2.037f,a)*ss(-6.978f,-6.431f,x)*
        ss(.941f-.34f*(PI-a),-.917f-.724f*(PI-a),x);
}
struct Pleat{
    float strength,groove,lip;
};
inline Pleat foldAt(float x,float phase){
    float pressure=.511f+.289f*sinf(1.857f*phase-.638f*x+.417f)
                      +.184f*sinf(.827f*phase+.863f*x+.743f);
    float w=.128f+.098f*pressure;
    float f=fr(phase+.5f)-.5f;
    float valley=expf(-sq(f/w));
    return {pressure,valley,expf(-sq((f-.272f)/.174f))};
}
inline float lipLevel(const Breadth&b,float a){return cosf(a)*(a<PI*.5f?b.top-b.line:b.line-b.bottom);}
inline float pit(float q){return expf(-q*q);}
inline float navel(float x,float a){
    return pit((x-.469f)/.061f)*pit((a-PI)/.029f);
}
#include "depletion.h"
inline V skinLocal(const Breadth&b,float a,int side,float loss=0.f,bool calf=false,float*edge=nullptr){
    float x=b.x;
    float snout=ss(-2.872f,-4.831f,x)*ss(.04f,.394f,b.width);
    float dome=ss(1.57f,.27f,a);
    float lip=closing(x);
    float r=max(0.f,sinf(a)),y=b.line+lipLevel(b,a);
    float z=r*b.width;
    if(snout>.0001f){
        // Broad, low rostrum and a tucked-in upper jaw. The two lips
        // meet in a sharp, recessed groove on the side of the head.
        float roof=ss(1.595f,1.114f,a);
        float w=r*(1.f+.164f*sq(1-r));
        z=mix(z,b.width*w,snout);
        z*=1.f-.074f*snout*roof;
        y-=.061f*snout*dome*sq(sinf(2.74f*a));
        y+=.047f*snout*pit(r*4.63f)*dome;
    }
    if(lip>.0f){
        float u=y-b.line;
        z+=lip*ss(.0f,.572f,r)*(.068f*pit((u+.105f)/.132f)+.024f*pit((u-.047f)/.053f)
                 -.068f*pit(u/.0161f)-.039f*pit(u/.044f));
        y+=lip*(.012f*pit((u+.067f)/.071f)-.014f*pit((u-.051f)/.058f));
    }
    if(x<.95f&&x> -6.97f&&a>1.76f){
        float phase=pleatPhase(x,a,side),weight=pleatWeight(x,a);
        Pleat fold=foldAt(x,phase);
        float amount=(.0031f+.0029f*fold.lip-(.0098f+.0121f*fold.strength)*fold.groove)*weight;
        if(calf)amount*=.681f;
        y+=amount*cosf(a);z+=amount*sinf(a);
        if(a>2.904f&&x>.03f)y+=.019f*navel(x,a);
    }
    if(x< -2.57f&&x> -3.57f){
        float dx=x+3.072f,dy=y-.047f-.112f*dx;
        float q=sqrtf(sq(dx/.217f)+sq(dy/.132f));
        z+=.016f*pit((q-.889f)/.337f)-.018f*pit(q/.64f);
    }
    if(x>-3.05f&&x<-.89f&&a>1.023f&&a<2.48f){
        // The shoulder socket rises out of the thorax. A long soft fold
        // begins above the leading edge and follows the root aft.
        float dx=x+2.021f,dy=y+.19f+.145f*dx;
        float radius=sqrtf(sq(dx/.652f)+sq(dy/.338f));
        float strength=ss(1.48f,.86f,radius);
        float socket=.061f*pit(radius/.851f)-.017f*pit((radius-1.07f)/.164f);
        float fold=.013f*pit((dy-.233f+.153f*sq(dx))/.068f);
        z+=strength*(socket+fold);
    }
    if(x>1.12f){
        float ridge=ss(1.12f,2.092f,x)*ss(5.72f,4.71f,x);
        y+=ridge*(.048f*pit(a/.372f)-.039f*pit((PI-a)/.401f));
        z*=1-.218f*ridge*sq(cosf(a));
    }
    if(x>5.821f){
        float tuck=ss(5.821f,6.489f,x);
        y*=1-.361f*tuck;
        z*=1-.497f*tuck;
    }
    if(a<=.00001f||a>=PI-.00001f)z=0;
    if(calf){
        y*=1.f+.081f*ss(1.83f,-3.12f,x);
        z*=1.f+.077f*ss(2.84f,-3.12f,x);
    }
    float margin=loss>.066f?wane(b,a,side,loss,y,z):1.f;
    if(edge)*edge=margin;
    return V(x,y,z*side);
}
}
