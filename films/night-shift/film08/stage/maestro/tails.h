#pragma once
#include "frock.h"

namespace maestro {
inline void Maker::tails()const{
    Pattern coat{f};auto& D=f.pelvis;
    float splay=clamp(abs(f.turn-f.hips)*.017f+.33f*f.whip);
    float wind=-.049f*g(f.t,28.81f,.53f)-.028f*g(f.t,29.43f,.33f)+.042f*g(f.t,47.f,.39f);
    wind+=f.hair*(.021f+.034f*f.whip);
    for(int side:{-1,1}){
        float s=side;
        auto panel=[&](float u,float v,float layer=0){
            float crease=sinf(pi*u),pull=v*v;
            float x=lerp(.0019f+.025f*pull,.171f+.018f*pull,v*.057f+u*.943f);
            float billow=.024f*splay*pull+wind*.43f*s;
            float z=-.121f+.129f*powf(u,2.57f)*(1-.51f*v)-.026f*pull-billow;
            z+=.0067f*sinf(10.7f*u+4*v+.21f*s)+.0051f*sinf(19*u-.87f*s+v*1.31f);
            z+=.003f*sinf(51*v-4*u-.72f*s)*g(v,.23f,.13f);
            z-=.018f*crease+.018f*g(u,.024f,.066f);
            float y=.094f-v*(.546f-.057f*sq(u)+.019f*s)+.0115f*sinf(4.41f*u)*pull;
            y+=.016f*pull*(splay+f.whip*.65f);
            V low=D(x*s+wind*pull,y,z+layer);
            V high=coat.surface(s*(pi-.018f-u*1.567f),.092f-.546f*v,.006f-layer);
            return mix(high,low,step(.011f,.252f,v));
        };
        surface(res(22),res(32),[&](float u,float v){return panel(u,v);},[&](float u,float v,int i,int j){
            return M(V(33,25,36)*(.96f+.05f*noise(i,j,792)+.066f*sinf(10*u)),WOOL);
        },.165f);
        patch(res(14),res(18),[&](float u,float v){return panel(u,v,.005f);},M(51,31,41,SILK),.13f);
        seam([&](float t){return panel(t,1.f);},28,.0026f,satin);
        seam([&](float t){return panel(t,.985f,-.0012f);},41,.00088f,piping,true);
        for(int k:{0,1}){
            seam([&](float u){return panel(float(k),u,-.0011f);},32,.0021f,satin);
            patch(res(5),res(22),[&](float u,float v){return panel(float(k),v,u*.005f);},shade,.09f);
        }
        seam([&](float u){return panel(.029f,u,-.0017f);},49,.00079f,piping,true);
        // A pair of black woven buttons on the two darts mark the waist.
        V base=coat.back(.077f*s,.079f,.014f);
        V n=unit(-f.coat.z+f.coat.x*(s*.39f)),w=unit(cross(n,f.coat.y));
        stud(base,w,f.coat.y,{.0143f,.0143f,.0067f},satin,16,9);
        stud(base+n*.0034f,w,f.coat.y,{.0111f,.0111f,.0058f},jet,15,8);
        line(base+n*.009f-w*.0041f,base+n*.009f+w*.0041f,.00099f,piping);
        line(base+n*.009f-f.coat.y*.0041f,base+n*.009f+f.coat.y*.0041f,.00078f,piping);
    }
    auto strap=[&](float u,float v){
        float a=pi+(u-.5f)*2.07f;
        return coat.surface(a,.060f+.030f*v-.013f*sinf(pi*u),.011f+.0016f*sinf(pi*v));
    };
    patch(res(36),res(6),strap,M(30,22,34,WOOL),.18f);
    seam([&](float u){return strap(u,0);},38,.00143f,shade);
    seam([&](float u){return strap(u,1);},39,.00134f,piping);
}
inline void Maker::trousers()const {
    const auto& D=f.pelvis;
    M twill=M(32,24,34,WOOL);
    // The upper part of the trousers and both legs overlap under the
    // cutaway. A satin braid follows the outside of each posed leg.
    stud(D(0,-.031f,0),D.x,D.y,{.164f,.113f,.109f},twill,26,16);
    for(int side:{-1,1}){
        float s=side;
        const Axis& F=side>0?f.footR:f.footL;
        V hip=D(.083f*s,-.030f,.008f),foot=F(0,.09f,-.005f);
        V knee=mix(hip,foot,.509f)+D.z*(.029f+.50f*F.p.y+.004f*f.run)+D.x*(s*.008f);
        V ax=unit(knee-hip),b=unit(foot-knee),bow=unit(D.z+F.z);
        V turn=normalTo(D.x*s,ax);
        V crease=normalTo(bow,b);
        V ankle=foot-Y*.011f;
        auto leg=tube({{hip-ax*.066f,.072f,.089f},{hip-ax*.024f,.080f,.102f},
                 {hip+ax*.049f,.082f,.099f},{mix(hip,knee,.39f),.074f,.087f},
                 {mix(hip,knee,.72f),.067f,.069f},
                 {knee-ax*.037f+bow*.004f,.065f,.068f},{knee-ax*.017f-bow*.004f,.067f,.066f},
                 {knee+bow*.003f,.061f,.066f},{knee+b*.016f,.062f,.065f},
                 {knee+b*.041f-crease*.003f,.062f,.069f},{mix(knee,foot,.46f),.067f,.070f},
                 {mix(knee,foot,.68f)-crease*.006f,.062f,.065f},
                 {foot-b*.062f+crease*.008f,.060f,.063f},
                 {foot-b*.049f+crease*.014f,.067f,.072f},
                 {foot-b*.038f+crease*.007f,.062f,.068f},
                 {foot-b*.025f+crease*.008f,.068f,.075f},
                 {ankle-b*.018f+crease*.010f,.068f,.078f},
                 {ankle+crease*.009f,.067f,.076f},{ankle+crease*.008f,.052f,.054f}},
                 turn,twill,22,2,.025f,.17f);
        patch(res(4),res(36),[&](float u,float v){
            auto section=leg.at(.10f+.844f*v);
            float a=(u-.5f)*.205f+.047f*sinf(4.25f*v);
            return section.p+(section.at(a)-section.p)*1.036f;
        },M(48,38,46,SILK),.10f);
        seam([&](float u){return leg.point(.23f+.58f*u,s*pi*.50f);},27,.00157f,M(47,38,45,WOOL));
        seam([&](float u){return leg.point(.925f,tau*u);},29,.00161f,satin);
        // Low-cut concert shoes with a turned heel, leather outsole,
        // patent toe and a short pair of flat waxed laces.
        auto shoe=[&](float u,float v,float kind){
            float a=tau*u,z=lerp(-.085f,.203f,v);
            float width=shoeWidth(v);
            float top=curve(v,{{0,.048f},{.051f,.082f},{.234f,.128f},{.35f,.137f},{.5f,.096f},
                     {.684f,.068f},{.812f,.064f},{.899f,.058f},{.977f,.039f},{1,.022f}});
            float sole=soleDepth(v);
            float x=.0077f*s*sinf(pi*v)+cosf(a)*width;
            float y=kind==0?sole+.014f+(top-sole-.014f)*sinf(a):sole+.014f*max(0.f,kind);
            if(kind!=0)x*=1.051f;
            return F(x,y,z);
        };
        patch(res(17),res(19),[&](float u,float v){return shoe(u*.5f,v,0);},M(51,31,26,LEATHER),.16f);
        // The polished toe cap is a separate piece of leather, with
        // a slightly higher finish than the ankle quarters.
        patch(res(17),res(11),[&](float u,float v){
            return shoe(.5f*u,.695f+.305f*v,0)+F.y*.0016f;
        },M(35,20,18,LACQUER),.12f);
        seam([&](float u){return shoe(.5f*u,.695f,0)+F.y*.0021f;},19,.00146f,M(85,54,40,LEATHER));
        // Close both sides of the sole. Keep a small roll at the toe
        // so that taking the bow leaves his weight on the ball.
        for(float face:{-1.f,1.f}){
            patch(res(9),20,[&](float u,float v){return shoe(u*.5f,v,face);},M(28,17,16,LEATHER),.12f);
        }
        for(int j:{0,1}){
            float a=j*.5f;
            patch(20,res(5),[&](float u,float v){return shoe(a,u,max(.00001f,v));},M(67,40,24,LEATHER),.12f);
            seam([&](float t){return shoe(a,t,1.07f);},23,.00176f,M(102,65,41,LEATHER));
        }
        stage::box(F(0,.011f,-.036f),F.x*.043f,F.y*.011f,F.z*.041f,M(37,21,17,LEATHER));
        for(int k=0;k<3;k++){
            float dz=.041f+.015f*k,l=.122f-.012f*k;
            cord(F(-.025f,l-.009f,dz),F(-.008f,l+.008f,dz-.005f),F(.018f,l+.005f,dz+.009f),
                 F(.024f,l-.009f,dz+.006f),.0026f,.0025f,jet,7);
        }
    }
}
} // namespace maestro
