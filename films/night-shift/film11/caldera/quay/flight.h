#pragma once
#include "cloth.h"
namespace quay {
// Sea and arch heights are sampled from the original triangulated bank.
// This is also the reference used by the foot and prop clearance survey.
inline V beachPoint(float x,float z){
    constexpr float dx=254.f/610, dz=27.f/43;
    int i=int(floorf((x+84.f)/dx)),j=int(floorf((z+9.f)/dz));
    float x0=i*dx-84.f,z0=j*dz-9.f;
    float u=sat((x-x0)/dx),v=sat((z-z0)/dz);
    float a=beach(x0,z0),c=beach(x0+dx,z0+dz),y;
    if(u>v)y=a*(1-u)+beach(x0+dx,z0)*(u-v)+v*c;
    else y=a*(1-v)+beach(x0,z0+dz)*(v-u)+u*c;
    return {x,y,z};
}
constexpr float tread=13.6f/37.f, riser=7.189f/37.f;
enum Burden:int { FLEE, BUNDLE, SHIELD, HOIST, BRACE, LEAD, LIMP, GOAD, LAMP };
struct Route{
    float x,z,mx,mz,end,ez,size;
    Burden crisis;
    float stair=-1,tempo=.30f;
    float tempoAt(int id)const{
        if(stair>=0)return tempo;
        return .276f+.063f*h(id,221);
    }
    V mark(float t,int id)const{
        if(stair>=0){
            float d=stair-t/tempo;
            float spill=max(-d-.47f,0.f);
            float sway=.047f*sinf(.359f*d+.31f*id);
            float y=7.5f+tread*(d+.562f);
            float z1=y-spill*.265f+max(0.f,spill-6.43f)*.416f;
            float dx=spill*spill*.031f*(x>.48f?1.f:-1.f);
            float x1=x+sway+dx;
            if(d>=-.56f)return V(x1,1.201f+(d+1)*riser,y);
            V p=beachPoint(x1,z1);
            p.y=mix(1.201f+.44f*riser,p.y,ss(-.56f,-1.236f,d));return p;
        }
        float u=.25f*t,mid=u*(u-1)*.5f;
        float x1=x+(mx-x)*u+(end-2*mx+x)*mid;
        float z1=z+(mz-z)*u+(ez-2*mz+z)*mid;
        V a(end-x,0,ez-z);V r=unit(cross(Y,a),X);
        V p=V(x1,0,z1)+r*(.096f*sinf(1.23f*t+id*5.41f)+.119f*cosf(.663f*t+id*.77f));
        return beachPoint(p.x,p.z);
    }
    V ground(V place)const{
        if(stair>=0&&place.z>7.5f){
            int n=int(floorf((place.z-7.5f)/tread))+1;
            return {place.x,1.201f+riser*n,place.z};
        }
        return beachPoint(place.x,place.z);
    }
    V heading(float t,int id)const{
        return unit(plane(mark(t+.093f,id)-mark(t-.093f,id)),-Z);
    }
};
// Several parties have already made up their minds. Others double back
// against them, or turn to wave people into the shadow of the arches.
constexpr Route people[]={
    {-39.09f,4.59f,-44.98f,3.46f,-52.17f,2.91f,.952f,HOIST},
    {-40.37f,3.4313f,-47.16f,2.5242f,-53.18f,2.3696f,1.038f,GOAD},
    {-38.91f,5.63f,-44.08f,4.67f,-50.71f,4.03f,.759f,FLEE},
    {-37.8536f,6.096f,-41.4413f,4.7567f,-46.0373f,3.7708f,1.067f,SHIELD},
    {-33.93f,7.4796f,-33.51f,9.4929f,-32.41f,9.5936f,.94f,BUNDLE},
    {39.0602f,5.4792f,47.111f,4.7065f,56.1299f,4.8705f,1.034f,FLEE},
    {38.3583f,6.3082f,48.6205f,6.1448f,59.6833f,4.9015f,.967f,LIMP},
    {53.1666f,7.5839f,43.0957f,5.1771f,37.0912f,4.9055f,.986f,BRACE},
    {54.9107f,8.0337f,44.779f,5.4487f,38.7131f,5.2203f,.715f,FLEE},
    {-12.19f,4.79f,-20.37f,5.51f,-30.23f,7.09f,.943f,HOIST},
    {-10.63f,4.87f,-18.73f,5.11f,-28.18f,6.47f,1.067f,LIMP},
    {-9.9412f,6.5435f,-16.9177f,5.6523f,-26.3137f,5.7074f,.83f,FLEE},
    {-15.5694f,9.3863f,-13.1839f,3.8528f,-8.263f,2.7959f,1.042f,LEAD},
    {-15.0586f,9.8449f,-11.944f,4.9482f,-7.8236f,3.4829f,.92f,BUNDLE},
    {-4.868f,8.6642f,-11.1499f,5.8655f,-17.7446f,2.7075f,1.031f,SHIELD},
    {-6.09f,9.71f,-9.42f,7.64f,-15.37f,6.83f,.722f,FLEE},
    {-3.8437f,4.7093f,-10.6414f,2.3931f,-20.1126f,1.7758f,1.063f,FLEE},
    {4.8918f,4.1508f,-4.3693f,3.3037f,-12.0386f,1.2371f,.91f,LAMP},
    {6.22f,9.4f,4.81f,3.58f,-1.16f,2.23f,1.001f,GOAD},
    {5.04f,8.57f,3.98f,3.08f,-0.374f,1.25f,.746f,SHIELD},
    {12.0733f,9.5923f,7.4136f,4.8577f,5.6936f,1.7807f,1.011f,HOIST},
    {11.78f,7.6291f,11.79f,5.1137f,10.37f,1.6501f,.95f,BRACE},
    {15.7937f,5.4488f,10.0586f,3.679f,4.6129f,3.0604f,.79f,FLEE},
    {17.57f,5.89f,10.34f,4.43f,3.71f,3.5953f,.984f,GOAD},
    {20.17f,5.51f,27.32f,4.43f,36.21f,3.11f,1.033f,BUNDLE},
    {22.93f,5.04f,31.72f,3.83f,40.75f,2.51f,.915f,FLEE},
    {28.09f,3.54f,19.77f,2.31f,11.73f,1.73f,.994f,SHIELD},
    {32.23f,7.83f,24.16f,5.39f,14.88f,2.71f,1.04f,LIMP},
    {-1.31f,0,0,0,0,0,1.031f,SHIELD,20,.293f},
    {-.879f,0,0,0,0,0,.929f,FLEE,24,.304f},
    {-.037f,0,0,0,0,0,1.049f,LEAD,14,.315f},
    { 1.24f,0,0,0,0,0,.95f,BUNDLE,15,.304f},
    { 1.71f,0,0,0,0,0,1.02f,FLEE,20,.297f},
    {-.127f,0,0,0,0,0,1.048f,LAMP,28,.269f},
    { 1.08f,0,0,0,0,0,.83f,GOAD,25,.316f},
    { 1.72f,0,0,0,0,0,.986f,SHIELD,32,.296f},
    {-1.77f,0,0,0,0,0,1.011f,HOIST,30,.281f},
    {-.691f,0,0,0,0,0,.862f,FLEE,34,.291f}
};
inline Figure party(const Route& way,int id,float t){
    float size=way.size;
    Figure a;a.id=id;a.t=t;a.k=size;a.body=.884f+.199f*h(id,441);a.height=size;
    a.child=size<.81f;a.face=size*.754f+.246f;
    float onset=way.stair>=0?.321f:h(id,96)*.991f;
    float beat=way.tempoAt(id);
    float count=t/beat+onset;
    V f=way.heading(t,id);
    V pos=way.mark(t,id),sideward=un(cross(Y,f));
    float rate=len(plane(way.mark(t+.053f,id)-way.mark(t-.053f,id)))/.106f;
    float drive=ss(.316f,1.8f,rate);
    a.speed=rate;
    float stagger=(way.crisis==LIMP?.171f:.043f);
    float stride=cosf(PI*(count-.317f));
    float accent=stagger*ss(0.f,.943f,stride);
    float run=drive*(.046f+.027f*cosf(TAU*(count-.33f)));
    float duck=way.crisis==SHIELD?.093f*ss(.26f,1.0f,sinf(2.29f*t+.693f*id)):0;
    float hgt=.883f-run-accent*.314f-duck;
    float head=way.crisis==GOAD?1.073f*window(1.4f,2.4f,3.63f,4.62f,t):.339f*sinf(3.2f*t+.9501f*id);
    float dip=.171f+.148f*drive+duck*2.441f;
    float yaw=.126f*stride+accent;
    torso(a,pos+Y*(hgt*size)+sideward*(.019f*stride*size),f,axisTurn(f,Y,head),.086f+.196f*drive+duck,
        .063f*stride+accent,dip,yaw);
    float span=way.stair>=0?.967f:.703f;
    for(int j=0;j<2;j++){
        float prior=floorf((count-j)*.5f)*2.f+j;
        float k=count-prior;
        auto contact=[&](float q){
            float time=(q-onset+.355f)*beat;
            V f0=way.heading(time,id);
            V p=way.mark(time,id)+cross(Y,f0)*(.106f*size*side(j));
            p=way.ground(p);
            return std::pair<V,V>{p,axisTurn(f0,Y,side(j)*.086f)};
        };
        auto start=contact(prior);
        auto stop=contact(prior+2);
        float k0=sat((k-span)/(2-span)),q=sm(k0),v=sinf(k0*PI);
        V foot=mix(start.first,stop.first,q);
        if(way.stair>=0&&start.first.y>stop.first.y){
            foot.y=mix(start.first.y,stop.first.y,ss(.363f,1.f,k0));
        }
        float lift=(.122f+.063f*h(id,82)+.056f*max(.0f,side(j)*stride))*v*size*drive;
        V turn=unit(mix(start.second,stop.second,q),f);
        float angle=.082f*ss(.264f,0.f,k)-.316f*ss(.443f,span,k)*ss(1.539f,.893f,k)-.714f*v;
        float weight=ss(.42f,0.f,k0)+ss(.746f,1.f,k0);
        a.shoe[j]=shoe(foot,turn,angle,lift,size,weight);
    }
    legs(a,f,.131f);
    for(int j=0;j<2;j++){
        float s=side(j),swing=s*stride;
        V p=a.arm[j],r=a.chest.r;
        V target=p+(f*(.177f+.336f*swing)-Y*(.371f-.143f*swing)+r*(s*.106f))*size;
        V pole=r*(.831f*s)-Y*.833f-f;
        auto hold=[&](V pt){target=a.chest.P(pt*size);};
        switch(way.crisis){
        case HOIST: hold(V(s*.18f,.182f+.029f*s,.069f));break;
        case BUNDLE:hold(V(s*.099f,-.204f,.34f));break;
        case LEAD:if(j==0)hold(V(-.511f,.14f+.191f*sinf(5.147f*t),.503f));break;
        case LIMP:if(j)hold(V(-.037f,-.302f,.152f));break;
        case SHIELD:if(j)hold(V(-.026f,.196f,.163f));break;
        case GOAD:if(j)hold(V(.491f,-.069f,-.44f));break;
        case BRACE:hold(V(s*.241f,.199f+.214f*cosf(3.103f*t+id),.421f));break;
        case LAMP:if(j)hold(V(.32f,-.216f,.491f));break;
        default: break;
        }
        arm(a,j,target,pole);
    }
    return a;
}
inline void burden(Stage&g,const Route& way,const Figure& a){
    auto p=a.chest;
    float k=a.k;
    M tie(rgb(85,62,41),ROPE,a.id);
    if(way.crisis==HOIST||way.crisis==BUNDLE){
        bool high=way.crisis==HOIST;
        V c=high?a.head.P(.012f*k,.338f*k,-.018f*k):p.P(.0f,-.184f*k,.241f*k);
        V x=p.r*(k*(high?.267f:.226f)),y=Y*(k*(high?.142f:.167f)),z=un(plane(p.f))*(k*(high?.207f:.138f));
        M sacks(mix(rgb(151,121,89),rgb(196,166,124),h(a.id,217)),LINEN,a.id);
        g.oval(c,x,y,z,sacks,9,5);
        for(float d:{-.338f,.291f})g.rim(c+x*d,un(y),un(z),k*(high?.174f:.154f),.016f,tie,10);
        g.oval(c+y*.797f+x*.443f,x*.284f,y*.387f,z*.429f,sacks,6,4);
    }
    if(way.crisis==LAMP){
        float burn=ss(58.5f,62.8f,g.s);
        V c=a.hand[1]-Y*.092f;
        g.ell(c,{.091f,.049f,.074f},M(rgb(128,71,42),POTTERY,a.id),8);
        g.wire(c-X*.061f,a.hand[1],.014f,tie);
        g.wire(c+X*.062f,a.hand[1],.014f,tie);
        V tip=c+Y*.073f+X*.049f;
        V plume=Y*(.041f+.013f*sinf(a.id+g.s*18.32f))+X*.023f-Z*.017f;
        g.oval(tip,X*.018f,plume,Z*.017f,M(V(2.68f,.821f,.103f)*burn,LUMEN,154),7,4);
        if(burn>0)g.lum(tip,V(1.2f,.47f,.099f)*(.039f*burn),.043f,.931f);
    }
}
inline void shore(Stage&g,float t){
    int id=1;
    for(const Route&way:people){
        ++id;
        if(!g.visible(way.mark(t,id)+Y*.96f,2.26f))continue;
        Figure a=party(way,id,t);
        Wardrobe(g,a).dress();
        burden(g,way,a);
        for(auto& step:a.shoe){
            g.foot(step.flat+step.dir*(.044f*a.k),.131f*a.k,.735f,.153f*a.k);
        }
        if(way.stair<0)g.foot(way.mark(t,id),.342f*a.k,.517f,.205f*a.k);
    }
}
}
