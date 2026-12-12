#pragma once
#include "robes.h"
#include "sleeve.h"
namespace loge {
inline void Maker::mantle(int side)const{
    const auto&B=f.torso;float s=side;
    // The fur is turned over the shoulder, from brooch to back seam.
    // A bigger radius at the outside gives the ermine a rolled lower lip.
    auto crossSection=[&](float t){
        float a=lerp(.233f,pi+.063f,t);
        float line=step(.19f,1.51f,a);
        float x=.254f*sinf(a)*(.953f+.053f*line);
        float y=.279f-.039f*line-.038f*step(1.51f,2.83f,a)+.0034f*s+.0067f*g(a,.712f,.283f);
        float z=(.093f+.062f*step(.25f,.87f,a))*cosf(a)-.015f*line;
        V across=unit(B.x*(s*sinf(a))+B.z*cosf(a));
        V up=unit(B.y+across*.007f);
        V centre=B(s*x,y,z);
        float fall=.91f+.194f*g(a,1.23f,.411f);
        float start=step(.0f,.256f,t);
        return Slice{centre,across*(.026f+.0241f*start),up*(.036f+.0109f*start)*fall};
    };
    auto fur=[&](float t,float theta,float high=0.f){
        auto ring=crossSection(t);
        float amp=.017f*cosf(19*theta+13.71f*t)+.023f*sinf(6*theta+23.7f*t+.73f*s)+.0177f*sinf(31*t-8.1f*theta);
        float taper=(.62f+.38f*step(0,.051f,t));
        V outer=ring.u*cosf(theta)+ring.v*sinf(theta);
        return ring.p+outer*((1+amp)*taper)+unit(outer)*high;
    };
    surface(res(36,15),res(67,25),[&](float u,float v){return fur(v,tau*u);},
       [&](float u,float v,int i,int j){
           float fall=.81f+.131f*noise(i,j,724)+.072f*sinf(u*tau);
           return M(mix(V(189,162,130),V(246,236,208),clamp(fall)),WOOL);
       },.194f,true,side<0);
    // Short black tails sewn between the pelts. They have an unpainted
    // creamy root and a tapering central vane that sits proud of the pile.
    auto tail=[&](float t,float angle,float length,float run,float size){
        auto point=[&](float u,float v,float depth){
            float side=(u*2-1)*powf(max(.0f,sinf(pi*v)),.69f);
            float a=angle-length*v+.017f*sinf(7.4f*v)+side*.021f;
            float x=t+v*run+(1.f-.44f*v)*size*side+.0024f*sinf(pi*v);
            return fur(x,a,depth+.0019f*(1-fabsf(side))+.0013f*cosf(5*v));
        };
        surface(res(6,3),res(13,7),[&](float u,float v){return point(u,v,.00139f);},
            [&](float u,float v,int i,int j){
                return fade(M(19,13,17,VELVET),M(55,42,40,VELVET),.62f*g(v,.17f,.22f)+.19f*noise(i,j,82));
            },.193f);
        for(int k=0;k<trim(8);k++){
            float a=noise(k,101,side);
            seam([&](float v){return point(a,v,.0022f);},11,.00034f,M(39,28,29,HAIR));
        }
        V end=point(.51f,.983f,.00179f);
        line(end,end-B.y*.0051f+B.x*(.00131f*s),.00071f,charcoal);
    };
    for(int k=0;k<6;k++){
        float t=.021f+.082f*k+.004f*s;
        tail(t,.47f+.21f*sinf(3.625f*k+.49f*s),.474f+.060f*sin(2.14f*k),.0037f*s,.0092f);
        if(k<5)tail(t+.036f,1.31f+.171f*cosf(4.72f*k+.31f*s),.41f,.00771f*s,.0083f);
    }
    Random rng(712+side);
    for(int i=0;i<trim(1438);i++){
        float t=rng(.016f,.91f),a=rng(-1.48f,2.86f);
        float r=rng(.0011f,.0051f);
        V p=fur(t,a,.00018f),q=fur(t+rng(.001f,.004f),a+rng(-.061f,.021f),r);
        M col=fade(M(179,142,113,WOOL),M(252,241,219,WOOL),rng(.23f,1.f));
        line(p,q,rng(.00019f,.00052f),col);
    }
}
inline void Maker::arm(int side,const Wrist& wrist)const{
    const auto&B=f.torso;float s=side;
    V shoulder=f.shoulder(side);
    V point=wrist.centre;
    V elbow=f.elbow(side,wrist);
    V a=unit(elbow-shoulder),b=unit(elbow-point);
    V out=normalTo(B.x*s,a),front=normalTo(B.z,a);
    auto sleeve=tube({{shoulder-a*.036f,.038f,.041f},
              {shoulder,.073f,.067f},{shoulder+a*.039f,.079f,.073f},
              {shoulder+a*.078f+front*.004f,.075f,.070f},
              {shoulder+a*.107f,.068f,.062f},{shoulder+a*.117f,.068f,.061f},
              {shoulder+a*.132f,.059f,.054f},{shoulder+a*.138f,.061f,.056f},
              {shoulder+a*.144f,.060f,.054f},{shoulder+a*.15f,.044f,.042f}},
           out,plum,27,2,.093f,.167f,-6.f*s);
    seam([&](float u){return sleeve.point(.789f,tau*u,.00093f);},72,.00183f,gold);
    seam([&](float u){return sleeve.point(.883f,tau*u,.00088f);},65,.00087f,bronzeLight);
    int folds=lod>1?10:4;
    for(int k=0;k<folds;k++){
        float q=tau*(k+.61f)/folds;
        seam([&](float u){return sleeve.point(.167f+.487f*u,q+.21f*sinf(3.01f*u),.00079f);},25,.00119f,wine);
    }
    // Opera gloves reach just inside the velvet sleeve. Their last small
    // folds are on the inside of the elbow and disappear with extension.
    tube({{shoulder+a*.111f,.044f,.047f},
                {shoulder+a*.139f,.049f,.049f},{shoulder+a*.146f,.051f,.051f},
                {shoulder+a*.156f,.047f,.048f},{shoulder+a*.164f,.048f,.049f},
                {mix(shoulder,elbow,.739f),.044f,.044f},{elbow-a*.044f,.041f,.042f},
                {elbow-a*.028f,.044f,.041f},{elbow-a*.018f,.041f,.041f},{elbow,.041f,.040f},
                {elbow+a*.015f,.038f,.039f},{elbow+a*.032f,.023f,.029f},{elbow+a*.038f,.005f,.007f}},
             out,silk,23,2,.029f,.153f,7.f*s);
    V hinge=unit(cross(a,b));
    stud(elbow,hinge,normalTo(a,hinge),{.042f,.041f,.042f},silk,16,11);
    Sleeve glove(wrist,elbow,a);
    surface(25,res(35,13),glove,[&](float u,float t,int i,int j){
        float ivory=.983f+.039f*noise(i,j,1892)-.049f*g(t,.93f,.07f);
        return silk*ivory;
    },.116f,true);
    seam([&](float u){return glove(.0f,.031f+.90f*u);},35,.00084f,M(185,158,137,SILK));
    seam([&](float u){return glove(.48f,.05f+.827f*u);},38,.00081f,M(203,186,168,SILK));
}
}
