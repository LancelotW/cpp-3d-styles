#pragma once
#include "autumn_leaf.h"
// Close view of alder and willow. Keep the arc, scale and crumple of the
// storm leaves. The contour used by the little brush is the cut paper edge,
// including each worn tooth, before the surface is painted and ribbed.
namespace lamplight {
struct Lamina {
    using UV=october::UV;
    using Tissue=october::Blade::Tissue;
    october::Blade& b;
    static constexpr int divisions=54, strips=7;
    bool willow()const{return b.species==3;}
    UV spine(float t)const{return {.043f*b.asym*sinf(t*4),-.79f+t*1.92f};}
    UV outline(int side,int i)const{
        float t=float(i)/divisions;
        UV p=spine(t);
        if(i<=0||i>=divisions)return p;
        float m=sinf(october::pi*t);
        float w=willow()?.293f*m*(.734f+.576f*t):.584f*powf(m,.754f)*(1.26f-.514f*t);
        float age=.031f*sinf(26*t+side*1.7f+b.phase)+.024f*sinf(12*t+b.phase*2+side);
        float tooth=(i&1)?-.032f:((i%6)?0.f:.021f);
        float nick=.062f*october::bell((t-.466f-.213f*sinf(b.phase*side))*61);
        p.x+=side*w*(.99f+age+(willow()?.26f:1.f)*tooth-nick);
        p.y+=m*(willow()?.016f:.047f)*(tooth*9.3f+.4f*sinf(18*t+side+b.phase));
        return p;
    }
    UV at(int h,int i,float u)const{
        return october::tween(spine(float(i)/divisions),outline(h,i),u);
    }
    // The vein lies in the valley between two slightly different ochres.
    // Tapered, raised sections bend with the blade all the way to the edge.
    template<class Path>
    void rib(Path path,float rootWidth,float endWidth,int col,int count)const{
        using namespace october;
        struct Cross {V l,p,r,n;};
        Cross a{};
        for(int j=0;j<=count;j++){
            float t=float(j)/count;
            UV p=path(t);
            V n=b.surfaceNormal(p),q=b.point(p,.0057f);
            V d=norm(b.point(path(std::min(1.f,t+.006f)))-b.point(path(std::max(0.f,t-.006f))));
            V u=norm(cross(d,n));
            float r=b.r*lerp(rootWidth,endWidth,t);
            Cross c{q-u*r,q+n*(.426f*r),q+u*r,n};
            if(j){
                Mat shadow(tint(col,.785f),.58f,0,0,LEAF),edge(tint(col,1.014f),.605f,0,0,LEAF);
                b.s.smooth(a.l,a.p,c.p,a.n,a.n,c.n,edge);b.s.smooth(a.l,c.p,c.l,a.n,c.n,c.n,edge);
                b.s.smooth(a.p,a.r,c.r,a.n,a.n,c.n,shadow);b.s.smooth(a.p,c.r,c.p,a.n,c.n,c.n,shadow);
            }
            a=c;
        }
    }
    void draw()const{
        using namespace october;
        Tissue row[2][strips+1];
        int tone=b.colour;
        int rust=blend(0x913307,tone,.136f);
        int honey=blend(0xffdda1,tone,.236f);
        int vein=blend(rust,tone,.35f);
        int thin=blend(rust,tone,.566f);
        const bool hole=!willow()&&b.asym<-.026f;
        UV pit={.37f+.046f*sinf(b.phase),-.116f+.21f*cosf(2*b.phase)};
        for(int h:{1,-1}){
            for(int i=0;i<=divisions;i++){
                float t=float(i)/divisions;
                auto& cur=row[i&1];auto& prev=row[1-(i&1)];
                for(int j=0;j<=strips;j++){
                    float u=j==strips?1.f:j==strips-1?.963f:float(j)/(strips-.8f);
                    UV p=at(h,i,u);
                    cur[j]={p,b.point(p),b.surfaceNormal(p)};
                }
                if(!i)continue;
                for(int j=1;j<=strips;j++){
                    float u=(j-.5f)/strips;
                    float ripple=sinf(t*19.f+b.phase*1.25f+h)*cosf(u*7.2f-t*11.f);
                    float stain=bell((t-.39f-.169f*b.asym*h)*7.2f)*bell((u-.723f)*4.22f);
                    float colour=1+.028f*ripple+.032f*sinf(u*12.4f+t*10+h)
                        +.026f*h+.021f*b.random.pm()-.047f*sq(2*t-1);
                    int pigment=tint(tone,colour);
                    float border=(j==strips?.208f+.157f*sq(cosf(b.phase+29*t)):0.f);
                    float age=border+.087f*stain+.12f*ease(t,.815f,1)+.069f*sq(u);
                    pigment=blend(pigment,rust,age);
                    auto sector=[&](Tissue a,Tissue d,Tissue c){
                        float r=.037f;
                        if(hole&&h>0&&std::min({a.u.x,d.u.x,c.u.x})<pit.x+r&&
                            std::max({a.u.x,d.u.x,c.u.x})>pit.x-r&&
                            std::min({a.u.y,d.u.y,c.u.y})<pit.y+r&&
                            std::max({a.u.y,d.u.y,c.u.y})>pit.y-r)
                            b.bitten(a,d,c,pit,r,pigment);
                        else b.s.smooth(a.p,d.p,c.p,a.n,d.n,c.n,Mat(pigment,.536f,0,0,LEAF));
                        if(u>.375f&&u<.959f&&i>3&&i<divisions-1&&b.random.f()<.008f+.015f*stain){
                            float radius=(.0076f+.0187f*sq(b.random.f()))*b.r;
                            b.freckle((a.p+d.p+c.p)/3,norm(a.n+d.n+c.n),radius,b.random.pm()*3,pigment);
                        }
                    };
                    if(i>1)sector(prev[j-1],prev[j],cur[j]);
                    if(i<divisions)sector(prev[j-1],cur[j],cur[j-1]);
                }
            }
            for(int l=0;l<8;l++){
                int i=(l+1)*6+(h>0?2:0);
                float t=float(i)/divisions;
                UV end=at(h,i,.963f);
                UV start=spine(std::max(.011f,t-.105f-.11f*sinf(pi*t)));
                auto secondary=[&](float v){
                    UV q=tween(start,end,v);
                    q.y-=(.172f+.076f*cosf(i+b.phase))*v*(1-v);
                    q.x+=h*.071f*sinf(pi*t)*v*(1-v);
                    return q;
                };
                rib(secondary,.0087f,.00134f,vein,11);
                for(int k=0;k<2;k++){
                    UV a=secondary(k?.588f:.39f),z=at(h,i+(k?2:-3),k?.956f:.929f);
                    auto fine=[&](float v){
                        UV p=tween(a,z,v);p.y-=.059f*v*(1-v);return p;
                    };
                    rib(fine,.00424f,.00094f,thin,6);
                }
            }
        }
        rib([&](float t){return spine(t*.996f);},.0176f,.0015f,honey,37);
        b.stem(spine(0),{.088f,-1.213f},.74f);
        float k=std::exp(-std::max(.0f,b.origin.y-b.r*.06f)*15.f);
        float w=b.r+.33f*b.origin.y;
        b.s.shadow(b.origin,w,w*.91f,.54f*k);
        b.s.shadow(b.origin,b.r*.62f,b.r*.67f,.22f*k);
    }
};
}
