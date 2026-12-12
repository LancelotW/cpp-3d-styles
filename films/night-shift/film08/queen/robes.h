#pragma once
#include "studio.h"
namespace loge {
struct Brocade {
    const Act& f;
    // Toile for the seated position. The cotton fibres at the waist
    // compress, the stays hold the bust while she draws breath.
    struct Cut {float y,w,front,back;};
    static constexpr Cut roll[]={
        {-.234f,.261f,.152f,-.172f},{-.194f,.242f,.151f,-.167f},
        {-.157f,.208f,.148f,-.163f},{-.117f,.187f,.138f,-.155f},
        {-.064f,.154f,.119f,-.137f},{-.023f,.147f,.110f,-.125f},
        {.041f,.151f,.109f,-.121f},{.087f,.171f,.139f,-.124f},
        {.145f,.186f,.157f,-.125f},{.178f,.183f,.151f,-.114f},
        {.211f,.182f,.132f,-.113f},{.238f,.188f,.116f,-.117f},
        {.265f,.201f,.101f,-.112f},{.278f,.191f,.092f,-.100f},
        {.289f,.149f,.081f,-.089f},{.302f,.104f,.067f,-.078f},
        {.312f,.072f,.056f,-.066f},{.318f,.049f,.045f,-.049f}};
    Cut at(float y)const{
        int i=0;constexpr int n=sizeof(roll)/sizeof(Cut);
        while(i<n-2&&y>roll[i+1].y)++i;
        auto &a=roll[max(0,i-1)],&b=roll[i],&c=roll[i+1],&d=roll[min(n-1,i+2)];
        float s=clamp((y-b.y)/(c.y-b.y));
        return {y,spline(a.w,b.w,c.w,d.w,s),spline(a.front,b.front,c.front,d.front,s),
                      spline(a.back,b.back,c.back,d.back,s)};
    }
    V bodice(float angle,float y,float out=0.f)const{
        auto r=at(y);float ca=cosf(angle),sa=sinf(angle);
        float x=r.w*sa;
        float fold=.0012f*sinf(35.f*angle+7.f*y)+.0019f*cosf(17*angle+4.11f*y);
        float pinch=.012f*step(.051f,-.183f,y)*sinf(25*angle+2.37f+4.37f*y);
        float dart=.00341f*g(y,.111f,.106f)*g(abs(x),.076f,.00991f);
        float h=fold+pinch+out+dart;
        float z=lerp(r.back,r.front,.5f+.5f*ca)+h*ca;
        z+=g(y,.157f,.050f)*step(.11f,.93f,ca)*(.0071f*g(abs(x),.073f,.052f)-.0079f*g(x,.0f,.015f));
        z+=.0046f*f.catchBreath*step(-.13f,.131f,y)*step(-.037f,.63f,ca);
        float shoulder=step(.144f,.286f,y)*step(.04f,.146f,abs(x));
        return f.torso(x+h*sa,y+shoulder*(.0021f*sa-.0063f+.0043f*f.alarm),z);
    }
    V front(float x,float y,float out=0.f)const{
        return bodice(asinf(clamp(x/at(y).w,-.998f,.998f)),y,out);
    }
    float rim(float a)const{
        float cup=step(.33f,1.f,cosf(a));
        return .296f-.086f*step(-.67f,.89f,cosf(a))-.0181f*cup+.0271f*sq(sinf(a));
    }
    V collarbone(float a,float u)const{
        float y=lerp(rim(a)-.0097f,.305f,u);
        float ca=cosf(a),sa=sinf(a);
        float slide=step(.263f,.315f,y);
        V p=bodice(a,y,-.003f);
        // The front edge of the corset compresses a little. The exposed
        // collarbone continues to the nape underneath both turns of fur.
        float d=.00271f*g(y,rim(a)+.008f,.009f);
        d+=.00231f*g(y,.238f+.012f*abs(sa),.0068f);
        d-=.00298f*g(y,.249f,.0181f)*g(sa,0,.092f);
        p+=f.torso.z*(d*step(.29f,.89f,ca));
        return mix(p,f.torso(sa*.049f,y,.004f+.044f*ca),slide);
    }
    V necklace(int row,float u)const{
        const auto& B=f.torso;
        float phase=.017f*row;
        float a=lerp(-1.86f,1.86f,u)+phase;
        float y=.297f-.00941f*row-(.0257f+.008f*row)*cosf(a)+.0023f*sinf(2*a+.17f);
        float x=(.067f+.005f*row)*sinf(a);
        float z=.0151f+(.0674f+.0097f*row)*cosf(a);
        V p=B(x,y,z);
        if(cosf(a)>.14f){
            V skin=front(x,y,.0091f+.00173f*row);
            float excess=dot(skin-p,B.z);
            p+=B.z*(.5f*(excess+sqrtf(excess*excess+.000031f))*step(.11f,.56f,cosf(a)));
        }
        return p;
    }
    V sash(float u,float v)const{
        float x=lerp(-.114f,.101f,u)+.008f*sinf(u*pi)+(v-.5f)*.0691f;
        float y=lerp(.279f,-.118f,u)+(v-.5f)*.0381f;
        float roll=.0093f+.0045f*sinf(pi*v)+.0021f*cosf(21.f*u+1.f*v);
        roll+=.00073f*sinf(11.12f*pi*v+1.71f*sin(11.f*u))+.0022f*g(v,.042f,.023f)+.00171f*g(v,.948f,.033f);
        return front(x,y,roll);
    }
};
inline void Maker::gown()const{
    Brocade dress{f};auto&B=f.torso;
    auto bodice=[&](float u,float v){
        float a=tau*u-pi;
        float height=dress.rim(a);
        return dress.bodice(a,lerp(-.232f,height,v));
    };
    surface(res(83,34),res(54,22),bodice,[&](float u,float v,int i,int j){
        float silk=.35f+.13f*sinf(51*u+4*v)+.12f*noise(i,j,243);
        return M(mix(V(19,11,24),V(59,34,49),silk),SILK);
    },.136f,true);
    // The scalloped ribbon follows the top of her evening dress.
    patch(res(94,34),res(7),[&](float u,float v){
        auto p=bodice(u,1);auto q=bodice(u,.966f);
        float a=tau*u-pi;
        return mix(p,q,v)+B.orient({sinf(a),.17f,cosf(a)})*(.0034f+.0017f*sinf(pi*v));
    },M(46,20,29,VELVET),.071f,true);
    seam([&](float u){return bodice(u,.999f)+B.y*.00076f;},113,.00161f,gold);
    for(int side:{-1,1}){
        seam([&](float u){return dress.front(side*(.053f+.041f*u),-.121f+.264f*u,.0018f);},
             32,.00118f,M(91,58,60,SILK));
        seam([&](float u){return dress.front(side*(.057f+.041f*u),-.121f+.264f*u,.0021f);},
             51,.00082f,M(115,85,67,SILK),true);
    }
    surface(res(75,31),res(18,8),[&](float u,float v){return dress.sash(u,v);},
       [&](float u,float v,int i,int j){
            float k=.382f+.092f*sin(3.4f*pi*v-2.53f*u)+.14f*noise(i,j,663);
            return fade(moire,azure,k);
       },.119f);
    for(int j:{0,1}){
        float sign=j?1:-1;
        auto trace=[&](float u,float offset){return dress.sash(u,j-sign*offset)+B.z*.00108f;};
        seam([&](float u){return trace(u,.008f);},82,.00168f,M(99,121,150,SILK));
        seam([&](float u){return trace(u,.067f);},78,.00109f,M(181,152,92,SILK));
        seam([&](float u){return trace(u,.115f);},89,.00074f,azure,true);
    }
    // Near-black wine velvet, lined in a separate nap. It remains open
    // in a V so that a little of the ribbed blue sash shows at the waist.
    for(int side:{-1,1}){
        float s=side;
        auto cape=[&](float u,float v){
            float theta=lerp(1.197f+.712f*step(.01f,.41f,v)+.071f*sinf(3.f*v+.71f),pi+.012f,u);
            float a=theta*s,c=cosf(a);
            float roll=.0312f+.031f*g(v,.25f,.27f)+.072f*step(.51f,.99f,v);
            float back=step(.18f,-.71f,c);
            float pleat=.016f*sinf(14.63f*theta+7.15f*v+1.13f*s)+.009f*sinf(33*theta-2.01f*v);
            float y=.266f-.446f*v+.014f*cosf(theta*4.66f)*v;
            float r=.223f+roll+pleat*(.22f+.87f*v);
            float x=sinf(a)*r;
            return B(x,y,c*(r-.047f)-back*.057f+pleat*.69f-.069f*step(.011f,.311f,v));
        };
        surface(res(48,17),res(36,14),cape,[&](float u,float v,int i,int j){
            float colour=.67f+.146f*sinf(21.1f*u+5.2f*v)+.081f*noise(i,j,253);
            return fade(plum,wine,colour);
        },.141f,false,side>0);
        seam([&](float t){return cape(.014f,t)+B.z*.002f;},39,.00372f,bronze);
        seam([&](float t){return cape(.029f,t)+B.z*.002f;},46,.00132f,gold);
        mantle(side);
    }
    order();
}
inline void Maker::neck()const{
    Brocade dress{f};auto&B=f.torso;
    V throat=B(0,.304f,.007f),nape=f.head(.0008f,-.064f,-.0237f);
    tube({{B(.004f,.182f,.027f),.089f,.084f},
               {B(.004f,.211f,.028f),.087f,.075f},
               {B(.0009f,.236f,.024f),.077f,.067f},
               {B(.0001f,.257f,.018f),.0675f,.061f},
               {throat-B.y*.022f,.0642f,.0601f},
               {throat,.0608f,.0581f},{mix(throat,nape,.427f),.0611f,.0617f},
               {mix(throat,nape,.709f),.067f,.064f},{nape,.068f,.073f}},B.x,
               fade(flesh,crease,.14f),32,3,.011f,.136f);
    surface(res(86,36),res(26,10),[&](float u,float v){
        return dress.collarbone(tau*u-pi,v);
    },[&](float u,float v,int i,int j){
        float w=.19f+.091f*noise(i,j,51)+.19f*g(v,.11f,.115f);
        return fade(flesh,crease,w);
    },.12f,true);
    // Three swags. Pearls are spaced by distance along the string so
    // that they never separate at the sharp rise below the earring.
    for(int row=0;row<3;row++){
        auto string=[&](float u){return dress.necklace(row,u);};
        int n=res(80,38);std::vector<float> length(n+1);
        for(int j=1;j<=n;j++)length[j]=length[j-1]+len(string(j/float(n))-string((j-1.f)/n));
        float size=.00521f+.00043f*row;
        // The cord tightens as her chest rises. The upper strand
        // retains its thirty pearls, even at the shortest circumference.
        int count=30+row;
        seam(string,69,.0013f,bronzeLight);
        for(int i=0;i<count;i++){
            float target=(i+.38f)*length[n]/count;
            int j=std::clamp(int(std::lower_bound(length.begin(),length.end(),target)-length.begin()),1,n);
            float t=(j-1+(target-length[j-1])/max(1.e-7f,length[j]-length[j-1]))/n;
            V p=string(t);
            float r=size*(.979f+.039f*noise(row,i,311)+.049f*sinf(pi*t));
            stud(p,B.x,B.y,{r,r*1.043f,r*1.01f},fade(pearl,M(207,189,150,IVORY),noise(row,i,412)*.34f),11,7);
        }
    }
}
inline void Maker::order()const{
    const auto&B=f.torso;Brocade coat{f};
    V p=coat.front(.101f,.194f,.024f),n=unit(B.z+.37f*B.x+.23f*B.y);
    V x=normalTo(B.x,n),y=unit(cross(n,x));
    auto polar=[&](float a,float r,float z){return p+(x*cosf(a)+y*sinf(a))*r+n*z;};
    for(int i=0;i<8;i++){
        float a=i*pi*.25f+.09f;
        for(int k=-2;k<=2;k++){
            float t=a+.089f*k,l=(i%2?.032f:.038f)-.00482f*abs(k);
            V u=polar(t-.169f,.0153f,0),v=polar(t+.169f,.0153f,0);
            V b=polar(t,l,.0031f),d=polar(t,.011f,.0072f);
            tri(u,d,b,k&1?silver:gold);tri(d,v,b,k&1?bronzeLight:enamel);
        }
        gem(polar(a,.0211f,.0069f),x,y,{.0031f,.00313f,.00282f},enamel,7);
    }
    rod(p+n*.005f,p+n*.009f,.0161f,gold,res(23,10));
    rod(p+n*.009f,p+n*.011f,.0128f,M(96,14,27,LACQUER),res(23,10));
    gem(p+n*.012f,x,y,{.0082f,.0097f,.0057f},enamel,9);
}
}
