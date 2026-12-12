#pragma once
#include "atelier.h"

namespace maestro {
// The plaster positive for the head. Horizontal templates, chin first.
// Each value gives its height, half-breadth, front and nape in metres.
struct Skull {
    const Frame& f;
    struct Section{float y,w,fore,nape;};
    inline static constexpr Section shape[]={
      {-.182f,.006f,.088f,.074f},{-.180f,.025f,.105f,.052f},
      {-.171f,.048f,.122f,.010f},{-.159f,.068f,.131f,-.022f},
      {-.144f,.086f,.129f,-.053f},{-.125f,.097f,.118f,-.070f},
      {-.106f,.105f,.123f,-.081f},{-.084f,.109f,.128f,-.095f},
      {-.067f,.114f,.127f,-.107f},{-.047f,.124f,.122f,-.123f},
      {-.023f,.131f,.116f,-.131f},{ .001f,.132f,.112f,-.136f},
      { .031f,.137f,.119f,-.141f},{ .058f,.136f,.121f,-.138f},
      { .087f,.132f,.115f,-.131f},{ .110f,.124f,.105f,-.118f},
      { .132f,.104f,.084f,-.096f},{ .149f,.077f,.064f,-.071f},
      { .158f,.048f,.037f,-.054f},{ .164f,.006f,-.002f,-.016f}};
    inline Section station(float y)const{
        constexpr int n=sizeof(shape)/sizeof(Section);int i=0;
        while(i<n-2&&shape[i+1].y<y)++i;
        auto& a=shape[max(0,i-1)];auto& b=shape[i];auto& c=shape[i+1];auto& d=shape[min(n-1,i+2)];
        float t=clamp((y-b.y)/(c.y-b.y));
        return {y,spline(a.w,b.w,c.w,d.w,t),spline(a.fore,b.fore,c.fore,d.fore,t),spline(a.nape,b.nape,c.nape,d.nape,t)};
    }
    float lip(float x)const{
        float q=x/.047f;
        return -.1066f+.0021f*x/.042f-.0056f*q*q-.00175f*bell((x+.0004f)/.0067f)
            +.0018f*bell((x+.016f)/.009f)*f.disdain;
    }
    float wing(float x,float y)const{
        return .0158f*g(abs(x+.0017f),.0239f,.013f)*g(y,-.063f,.0126f);
    }
    float carve(float x,float y)const{
        float z=0,a=abs(x),s=x>0?1.f:-1.f;
        float eye=a-.057f+.0018f*s;
        // A few broad cuts establish the orbital shelf, temple, malar bone
        // and hollow. The two sides of the head were filed independently.
        z-=.0192f*bell(eye/.033f)*g(y,-.0006f,.0191f);
        z+=.0107f*bell((eye+.005f)/.044f)*g(y,.028f+.16f*eye,.0128f);
        z+=.0034f*g(a,.0134f,.011f)*g(y,.047f,.025f);
        z-=.0075f*g(a,.112f,.017f)*g(y,.015f,.041f);
        z+=.0134f*g(a,.074f,.036f)*g(y,-.032f-.104f*eye,.027f);
        z-=.0124f*g(a,.083f,.023f)*g(y,-.080f,.037f);
        z-=.0061f*g(a,.055f,.029f)*g(y,-.115f,.026f);
        z-=.0039f*g(a,.006f,.008f)*g(y,-.151f,.012f);
        // Hooked nasal ridge carved from this same block of wood.
        float u=y+.014f;
        float ridge=curve(y,{{-.102f,0},{-.088f,0},{-.083f,.011f},{-.079f,.044f},{-.074f,.069f},
           {-.065f,.077f},{-.051f,.070f},{-.031f,.059f},{-.010f,.044f},{.013f,.026f},{.038f,.0077f},{.063f,0}});
        float w=.0151f+.0052f*g(y,-.064f,.019f)+.007f*g(y,.027f,.027f);
        float mid=-.0017f+.0033f*sinf(u*22.9f);
        float v=(x-mid)/w;
        z+=ridge*bell(v)*(.97f+.035f*bell(v*3));
        z+=wing(x,y);
        z-=.0045f*g(a,.029f,.006f)*g(y,-.073f,.009f);
        z+=.0036f*g(a,.0068f,.004f)*g(y,-.094f,.011f);
        // Pull up the top lip and plane off a deep, angular chin. Small
        // folds either side of the nose frame the tight unspoken mouth.
        float l=y-lip(x);
        z+=.0059f*bell((l-.0045f)/.0039f)*bell(x/.033f);
        z+=.0085f*bell((l+.0051f)/.0056f)*bell(x/.031f);
        z-=.0037f*bell((l+.0157f)/.0048f)*bell(x/.028f);
        z-=.0049f*bell((a-(.032f-.48f*(y+.073f)))/.0048f)*g(y,-.093f,.023f);
        z+=.0027f*g(a,.094f,.024f)*g(y,-.107f,.029f);
        z+=.00064f*sinf(115*x+17*y)*sinf(19.57f*x-12.41f*y+.6f);
        z+=.00032f*sinf(25*y-311*x)*cosf(61*y+97*x);
        return z;
    }
    float offset(float y)const{return .0023f*sinf(21*y-.26f)-.0014f*y;}
    V local(float x,float y)const{
        auto s=station(y);float a=clamp((x-offset(y))/s.w,-.9999f,.9999f);
        float c=sqrtf(max(0.f,1-a*a));
        float z=lerp(s.nape,s.fore,.5f+.5f*c)+carve(x,y)*step(.01f,.61f,c);
        return {x,y,z};
    }
    V P(float x,float y,float z=0)const {return f.head(local(x,y)+Z*z);}
    V polarPoint(float a,float y)const{
        auto s=station(y);float ca=cosf(a),sa=sinf(a);
        float x=s.w*sa+offset(y);
        float z=lerp(s.nape,s.fore,.5f+.5f*ca)+carve(x,y)*step(.01f,.61f,ca);
        return {x,y,z};
    }
    C pigment(float x,float y,float a)const {
        float d=abs(x),fade=step(.04f,.59f,cosf(a)),s=x>0?1.f:-1.f;
        V c=V(181,116,76);
        c=mix(c,V(224,163,108),.54f*g(y,.075f,.079f)*g(x,0,.127f));
        c=mix(c,V(128,67,47),.30f*(1-step(-.161f,-.080f,y)));
        c=mix(c,V(191,85,52),.68f*g(d,.072f,.036f)*g(y,-.041f,.034f));
        c=mix(c,V(187,75,48),.54f*g(x,-.002f,.026f)*g(y,-.064f,.022f)*fade);
        c=mix(c,V(212,151,95),.49f*g(x,-.003f,.011f)*g(y,-.008f,.041f)*fade);
        c=mix(c,V(118,57,37),.64f*g(d,.052f,.034f)*g(y,-.001f,.022f)*fade);
        c=mix(c,V(148,73,49),.49f*g(d,.084f,.030f)*g(y,-.083f,.030f));
        c=mix(c,V(181,100,67),.36f*g(x,.003f,.062f)*g(y,-.147f,.025f));
        float grain=.5f+.5f*sinf(285.f*x+41.f*y+2.72f*sinf(51*x+7.4f*y)+1.7f*sinf(25*y));
        float dry=.5f+.5f*cosf(173.f*y-42.f*x+.68f*sinf(47.f*x));
        c+=V(7.1f,5.1f,3.1f)*(grain-.51f)+V(3,5,4)*(dry-.5f);
        c*=.988f+s*.012f;
        return c;
    }
};
inline void Maker::visage()const{
    Skull h{f};
    auto& q=f.head;
    auto theta=[](float u){float x=(2*u-1)*pi;return x-.57f*sinf(x);};
    auto height=[](float v){return lerp(-.182f,.164f,v)-.008f*sinf(tau*v);};
    surface(res(162,42),res(109,36),[&](float u,float v){
          return q(h.polarPoint(theta(u),height(v)));
        },[&](float u,float v,int i,int j){
            float a=theta(u),y=height(v);auto b=h.station(y);
            float x=b.w*sinf(a)+h.offset(y);
            return M(h.pigment(x,y,a)*(.977f+.046f*noise(i,j,613)),SKIN);
        },.265f,true);
    for(int side:{-1,1}){
        float s=side;
        // The point of the gouge under each nostril. Both a dark inner
        // plane and the thin russet-painted edge are visible from below.
        auto nasal=[&](float u,float v){
            float x=s*(.012f+.0165f*u)-.00197f,y=-.0713f+.0039f*sinf((u*.87f+.04f)*pi)+.00057f*s;
            y+=v*.0033f*sqrtf(max(0.f,sinf(pi*u)));
            return h.P(x,y,.00159f);
        };
        patch(res(13),res(5,2),[&](float u,float v){return nasal(u,2*v-1);},M(66,33,25,PAINT));
        seam([&](float u){return nasal(u,1.04f);},13,.0008f,M(146,64,38,SKIN));
        seam([&](float u){return nasal(u,-1.07f);},13,.00057f,honey);
        auto groove=[&](float u,float side){
            float y=-.064f-.062f*u,x=(.029f+.016f*u+.0125f*sinf(u*2.24f))*s+side;
            return h.P(x,y,.00071f);
        };
        seam([&](float u){return groove(.21f+.646f*u,0);},13,.00068f,M(126,66,43,PAINT));
        seam([&](float u){return groove(.38f+.416f*u,.0027f*s);},12,.00061f,M(203,136,87,WOOD));
        for(int j=0;j<3;j++)seam([&](float u){
            float x=s*(.089f+.023f*u-.0016f*j),y=-.002f-.00437f*j-.011f*u+.0075f*u*j;
            return h.P(x,y,.00061f);
        },8,.00043f,M(143,81,53,PAINT));
        eyes(side);ears(side);
    }
    // A single, pinched cut across the block forms the mouth. One side
    // is filed away a fraction more. Neither corner ever opens to speak.
    auto mouth=[&](float u,float v){
        float x=(u-.5f)*.095f-.001f;
        float w=sqrtf(max(0.f,sinf(pi*u)));
        return h.P(x,h.lip(x)+v*w,.00175f);
    };
    patch(res(32),res(7),[&](float u,float v){return mouth(u,.0018f+.006f*v);},
          M(152,66,45,PAINT),.21f);
    patch(res(32),res(7),[&](float u,float v){return mouth(u,-.002f-.0058f*v);},
          M(178,91,64,PAINT),.18f);
    patch(res(31),res(4),[&](float u,float v){return mouth(u,(v-.5f)*.0043f);},
          M(67,31,25,PAINT),.26f);
    seam([&](float u){return mouth(.254f+.49f*u,-.0057f);},17,.00056f,M(221,141,91,PAINT));
    if(lod>0){
        for(int j=0;j<3;j++){
            float span=.049f+.014f*j;
            auto age=[&](float u,float dy){
                float x=(u-.5f)*span*2;
                float y=.067f+.0087f*j+.0046f*cosf(34.2f*x+.42f*j)+.00112f*sinf(97.1f*x-.62f*j);
                return h.P(x,y+dy,.00066f);
            };
            seam([&](float u){return age(u,0);},21,.00047f,M(165,98,63,PAINT));
            seam([&](float u){return age(.15f+.54f*u,-.00131f);},19,.00037f,M(222,166,113,PAINT));
        }
        // Uneven old shellac and narrow scars from the knife, never drawn
        // in screen space. They stay registered to individual lathe cuts.
        Random rng(1954);
        for(int i=0;i<trim(129);i++){
            float x=rng(-.118f,.121f),y=rng(-.149f,.119f);
            if(abs(x)>.90f*h.station(y).w||abs(y)<.029f||abs(x)<.029f)continue;
            float l=rng(.0016f,.011f);
            V p=h.P(x,y,.00071f),e=h.P(x+.17f*l,y+l,.00065f);
            M stain=fade(M(109,58,35,PAINT),M(231,174,116,PAINT),rng(.19f,.93f));
            line(p,e,rng(.00019f,.00051f),stain);
        }
        for(int i=0;i<trim(62);i++){
            float s=i%2?-1:1;
            float x=s*rng(.047f,.099f),y=rng(-.073f,-.025f);
            V p=h.P(x,y,.00094f),d=q.x*rng(.0006f,.00195f),w=q.y*rng(.00031f,.00129f);
            tri(p-w,p+d+w,p-d*.43f,fade(sienna,rouge,rng()));
        }
    }
}
} // namespace maestro
