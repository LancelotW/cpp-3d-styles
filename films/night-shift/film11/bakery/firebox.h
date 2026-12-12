#pragma once
#include "loaf.h"
#include "fuel.h"
namespace pompeii {
struct Fuel {V start,end;float radius;};
inline constexpr Fuel woodpile[]={
    {{14.89,2.27,-16.58},{24.11,1.83,11.38},1.851f},
    {{17.76,1.31,-10.33},{19.23,1.63,5.89},1.237f},
    {{21.91,2.17,-27.13},{29.31,1.83,-2.41},2.22f},
    {{31.62,1.34,-7.05},{27.31,2.14,12.27},1.61f},
    {{17.86,3.61,-11.29},{24.24,3.907,2.93},1.197f},
    {{28.42,4.03,-10.3},{17.46,4.77,-8.41},1.021f},
    {{21.94,1.72,-35.23},{5.34,1.42,-37.91},1.431f}
};
inline V distort(V v,float grain,unsigned seed){
    return v+V(sinf(1.41f*v.x+.41f*v.z+seed),sinf(1.171f*v.z+.91f*v.x-seed),sinf(.971f*v.x+1.176f*v.y+seed))*grain;
}
inline void log(const Pen&p,Fuel f,int seed){
    Rand g{uint32_t(48872+seed*1551)};
    V axis=f.end-f.start;float lengthOfLog=length(axis),r=f.radius;
    auto s=p.local(along(f.start,axis));
    constexpr int n=29,rows=16;
    V prev[n+1]{};
    auto point=[&](int i,int j){
        float u=i/float(n),v=j/float(rows),t=6.2831853f*u;
        float k=.837f+.173f*noise(u*14.2f+.71f,v*1.97f)+.052f*sin(7*t+1.148f*v);
        float h=(j==rows||!j)?.811f*noise(19*u,seed+3.711f):0;
        return radial(t+.12f*v+.055f*sinf(6.31f*v))*(r*k)+Z*(lengthOfLog*v+h);
    };
    M charcoal0({.034f,.018f,.011f},.09,.875,LOG,.21f);
    for(int j=0;j<=rows;j++){
        V last;
        for(int i=0;i<=n;i++){
            V v=point(i,j);
            if(i&&j){
                float heat=noise((i+.731f)*.239f,j*.371f+seed*.884f);
                float hot=powf(sat(.732f*heat+.413f*g()),4.3f)*12.47f;
                M m=charcoal0.dim(g(.45f,2.461f));m.emit=hot;
                s.quad(prev[i-1],prev[i],v,last,m);
                if(g()<.27f){
                    V a=prev[i-1]*V(1.007,1.007,1),b=last*V(1.016,1.016,1);
                    s.rod(a,b,g(.006f,.048f),M({1,.144,.009},0,.78,EMBER,g(.19f,3.912f)),5);
                }
            }
            if(i&&(j==rows||j==0))s.tri(v,last,{0,0,j==0?.244f:lengthOfLog+.161f},charcoal0.dim(g(.68f,1.91f)).glow(g(0,7)));
            if(i)prev[i-1]=last;
            if(i==n)prev[i]=v;
            last=v;
        }
    }
}
inline void coals(const Pen&p){
    for(int k=0;k<int(sizeof(woodpile)/sizeof(*woodpile));k++)log(p,woodpile[k],k);
    coalField(p);
}
inline void singleBrick(const Pen&p,V centre,V size,M clay,float cut,unsigned seed){
    auto s=p.shift(centre);
    auto corner=[&](float dx,float dy,float dz){
        V q={size.x*.5f*dx,size.y*.5f*dy,size.z*.5f*dz};
        V d=distort(q+centre,cut,seed)-centre;
        if(clay.tex==FLOOR)d.y=q.y;
        return d;
    };
    V a=corner(-1,-1,-1),b=corner(1,-1,-1),c=corner(1,1,-1),d=corner(-1,1,-1);
    V e=corner(-1,-1,1),f=corner(1,-1,1),g=corner(1,1,1),h=corner(-1,1,1);
    s.quad(a,b,c,d,clay);s.quad(e,f,g,h,clay);s.quad(a,d,h,e,clay);s.quad(b,c,g,f,clay);
    s.quad(c,d,h,g,clay);s.quad(a,b,f,e,clay);
}
inline void furnace(const Pen&p){
    Rand g{23071};
    const M aurelia({.247,.088,.041},.007,.876,OVENBRICK);
    const M rim({.425,.149,.064},.013,.737,TUFF);
    // Corbelled rings. The last horizontal band below the cap is heavily
    // smoked. Leave a mouth in the near face, built again in voussoirs.
    constexpr float radius=46.7f;
    V centre{0,3.213,-3.89};
    auto v=[&](float u,float h,float r){return centre+ground(u)*(r*cosf(h))+Y*(sinf(h)*(r*.671f));};
    for(int j=-2;j<13;j++){
        float c=j*(pi/26),d=(j+1)*(pi/26);
        int n=max(7,int(2*pi*radius*cosf(c+.057f)/9.9f));float shift=g(-.081f,.083f);
        for(int i=0;i<n;i++){
            float b=i*tau/n+shift,e=(i+1)*tau/n+shift;
            if(v((b+e)*.5f,c,radius).z>24.f&&c<.798f)continue;
            float r=radius+g(-.33f,.391f);
            float w=g(.0013f,.0084f),h=g(.0017f,.0053f);
            float shade=g(.461f,1.f)*(.168f+.831f*sq(cosf(c)));
            M brick=aurelia.dim(shade);
            V a=v(b+w,c+h,r),k=v(e-w,c+h,r),l=v(e-w,d-h,r),m=v(b+w,d-h,r);
            V aa=v(b,c,r+2.48f),kk=v(e,c,r+2.48f),ll=v(e,d,r+2.48f),mm=v(b,d,r+2.48f);
            p.quad(a,k,l,m,brick);p.quad(a,k,kk,aa,brick.dim(.447f));p.quad(k,l,ll,kk,brick.dim(.57f));
            p.quad(l,m,mm,ll,brick.dim(.68f));p.quad(m,a,aa,mm,brick.dim(.388f));
            p.quad(aa,kk,ll,mm,brick.dim(.137f));
        }
    }
    // Chamotte worn smooth at the entrance, with a skin of grog and ash.
    const M stone({.244,.14,.082},0,.849,FLOOR);
    p.box({0,-3.704,-11},{130,7,88},stone.dim(.126f));
    for(int j=0;j<9;j++)for(int k=-5;k<=5;k++){
        V pos{k*13.933f+(j%2?7.95f:0),-1.091f,-48.342f+9.469f*j};
        if(pos.z>30.5f)continue;
        singleBrick(p,pos,{13.768f,2.182f,9.34f},stone.dim(g(.583f,1.01f)),.046f,g.pick(8109));
    }
    for(int j=0;j<2185;j++){
        float r=g(.029f,.21f),x=g(-41,44),z=g(-38,31);
        if(sq(x)+sq(z)<112)continue;
        if(j%4)r*=.46f;
        p.bulb({x,.021f,z},{r,.669f*r,r*.827f},j%5?charred.dim(g(.42f,1.23f)):grit.dim(g(.372f,.871f)),5,3);
    }
    // The opening is a flattened old kiln arch, mortar recessed behind
    // individual cut wedges. Its back edge receives the firelight.
    auto gate=[&](float q,float radius,float z){return V(radius*cosf(q),5.871f+.72f*radius*sinf(q),z);};
    for(int i=0;i<21;i++){
        float a=pi*i/21,b=pi*(i+1)/21,r=21.6f+g(-.224f,.251f);
        V low=gate(a+.003f,r,33.9f),high=gate(b-.003f,r,33.9f);
        V outer=gate(a+.002f,r+7.042f,33.9f),end=gate(b-.003f,r+7.07f,33.9f);
        float depth=-8.94f;
        V z=Z*depth;
        M tile=rim.dim(g(.674f,1.328f));
        p.quad(low,high,end,outer,tile);p.quad(low,low+z,high+z,high,tile.dim(.376f));
        p.quad(low+z,high+z,end+z,outer+z,tile.dim(.657f));
        p.quad(low,outer,outer+z,low+z,tile.dim(.536f));p.quad(high,end,end+z,high+z,tile.dim(.378f));
        p.quad(gate(a,22.24f,32.55f),gate(b,22.24f,32.55f),gate(b,77,32.55f),gate(a,77,32.55f),plaster.dim(.43f));
    }
    for(int k:{-1,1}){
        for(int j=0;j<2;j++)singleBrick(p,{25.09f*k,1.634f+j*3.057f,29.114f},{7.04f,2.96f,9.391f},rim.dim(.725f),.085f,g.pick(2501));
        p.box({k*65.85f,-31.24f,26.551f},{79.21f,73.4f,12.f},plaster.dim(.494f));
        p.box({k*65.85f,14.811f,26.551f},{79.21f,92.4f,11.3f},plaster.dim(.634f));
    }
    p.box({0,-49.135f,21.693f},{135,97.153f,21.6f},rim);
    p.box({0,-3.463f,31.098f},{93.473f,6.247f,12.474f},grit.finish(TUFF));
    coals(p);
}
}
