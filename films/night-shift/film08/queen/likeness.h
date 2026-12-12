#pragma once
#include "studio.h"

namespace loge {
// A plaster positive. Each horizontal station gives the height, half
// width, front and nape. The cheek and the mouth are cut into the same
// block, so a lifted cheek is already lifting the rim of the lower lid.
struct Mask {
    const Act& f;
    struct Section {float y,w,fore,back;};
    static constexpr Section draft[]={
        {-.155f,.003f,.060f,.054f},{-.153f,.023f,.085f,.032f},
        {-.148f,.043f,.099f,.001f},{-.141f,.059f,.106f,-.018f},
        {-.131f,.073f,.108f,-.051f},{-.122f,.083f,.105f,-.066f},
        {-.108f,.092f,.106f,-.079f},{-.088f,.099f,.110f,-.092f},
        {-.064f,.104f,.111f,-.106f},{-.046f,.112f,.110f,-.119f},
        {-.028f,.119f,.112f,-.128f},{-.013f,.120f,.110f,-.129f},
        { .009f,.120f,.112f,-.128f},{ .025f,.122f,.115f,-.128f},
        { .051f,.122f,.115f,-.126f},{ .080f,.118f,.110f,-.121f},
        { .103f,.110f,.099f,-.103f},{ .123f,.094f,.079f,-.083f},
        { .139f,.071f,.053f,-.065f},{ .148f,.047f,.032f,-.043f},
        { .153f,.018f,.011f,-.026f},{ .154f,.002f,-.006f,-.009f}};
    Section at(float y)const{
        constexpr int n=sizeof(draft)/sizeof(Section);
        int k=0;while(k<n-2&&draft[k+1].y<y)++k;
        const auto &a=draft[max(0,k-1)],&b=draft[k],&c=draft[k+1],&d=draft[min(k+2,n-1)];
        float t=clamp((y-b.y)/(c.y-b.y));
        return {y,spline(a.w,b.w,c.w,d.w,t),spline(a.fore,b.fore,c.fore,d.fore,t),spline(a.back,b.back,c.back,d.back,t)};
    }
    float mid(float y)const{return .0017f*sinf(27.91f*y+.09f)+.00093f*y;}
    float lipWidth()const{return .0351f-.0092f*f.purse+.0041f*f.proud;}
    float line(float x)const{
        float v=x/lipWidth();
        return -.0928f-.00241f*v-.00487f*v*v+.0019f*g(abs(x),.008f,.006f)
             -.0012f*g(x,.001f,.0037f)+.0025f*f.cheek*v*v+.0021f*f.shame*v
             +f.relish*(.0031f*step(-.25f,-.96f,v)+.0008f*step(.41f,1.f,v));
    }
    float edge(float y)const{return .0264f-.397f*(y+.064f);}
    float bridge(float x,float y)const{
        // Blunt gouge on the tip, two sharper cuts beside the wings.
        float axis=.0014f+.0011f*sinf(57.3f*y-.14f);
        float tip=.0437f*g(y,-.049f,.0211f);
        float ridge=.0387f*step(.047f,-.033f,y)*step(-.071f,-.028f,y);
        float width=.0113f+.0056f*g(y,-.048f,.0189f)+.0048f*g(y,.027f,.029f);
        float r=bell((x-axis)/width);
        float nose=(.786f*tip+ridge)*r*step(-.0661f,-.053f,y);
        float nostril=g(abs(x-.001f),.0188f,.0091f)*g(y,-.055f,.0085f);
        nose+=.0128f*nostril-.0035f*g(abs(x-.00071f),.0256f,.0043f)*g(y,-.062f,.008f);
        nose+=.0049f*g(x,.0006f,.0052f)*g(y,-.062f,.0064f);
        return nose;
    }
    float form(float x,float y)const{
        float a=abs(x),s=x>0?1.f:-1.f,e=a-.0474f-.0017f*s;
        float z=bridge(x,y);
        // Orbital shelf, mandible, two planes of the cheek, and a small
        // pouch that is quite visible when she lifts her head.
        float lift=.0029f*f.cheek;
        z-=.0177f*g(e,-.0012f,.0297f)*g(y,-.004f+.043f*e,.0194f);
        z+=.0097f*g(e,.0003f,.0397f)*g(y,.0238f+.119f*e+.0042f*f.brows[s>0],.0131f);
        z-=.0057f*g(a,.095f,.0182f)*g(y,.0171f,.0274f);
        z+=.0141f*g(a,.0727f,.0278f)*g(y,-.0375f+.052f*e+lift,.0244f);
        z+=.0031f*g(a,.0578f,.028f)*g(y,-.0235f+.169f*e+lift,.0093f);
        z-=.0091f*g(a,.0827f,.0251f)*g(y,-.0757f,.029f);
        z-=.0043f*g(a,.054f,.0205f)*g(y,-.1011f,.0164f);
        z+=.0045f*g(a,.068f,.0199f)*g(y,-.102f,.0243f);
        z-=.0032f*g(a,edge(y),.0043f)*g(y,-.086f,.0217f);
        z-=.0026f*g(a,.0347f+.31f*(-.097f-y),.0058f)*g(y,-.1098f,.016f);
        z+=.0041f*g(a,.0047f,.0028f)*g(y,-.077f,.0117f);
        float l=y-line(x),r=x/lipWidth();
        z+=.0049f*g(l,.0042f,.0048f)*bell(r*.974f);
        z+=.0063f*g(l,-.0057f,.0067f)*bell(r*1.14f);
        z+=f.purse*.005f*bell(l/.016f)*bell(r*.913f);
        z-=.0031f*g(l,-.0151f,.0058f)*bell(r*.87f);
        z+=.0044f*g(x,.0017f,.0234f)*g(y,-.1262f,.0109f);
        z-=.0019f*g(x,.0041f,.0083f)*g(y,-.1276f,.0089f);
        z+=.00064f*sinf(89.43f*x-1.3f*y)*cosf(31*y-6.94f*x-.41f)
           +.00039f*sinf(45.1f*y+111.27f*x)*cosf(132*x-66*y)+.00016f*cosf(238*x-211*y);
        return z;
    }
    V local(float x,float y)const{
        Section s=at(y);float q=clamp((x-mid(y))/s.w,-.99997f,.99997f);
        float c=sqrtf(max(0.f,1-q*q));
        return {x,y,lerp(s.back,s.fore,.5f+.5f*c)+form(x,y)*step(.04f,.64f,c)};
    }
    V on(float x,float y,float extra=0)const{return f.head(local(x,y)+Z*extra);}
    V contour(float a,float y,float distance=0)const{
        Section s=at(y);float c=cosf(a),sn=sinf(a),x=s.w*sn+mid(y);
        float z=lerp(s.back,s.fore,.5f+.5f*c)+form(x,y)*step(.04f,.64f,c);
        return {x+sn*distance,y,z+c*distance};
    }
    M colour(float x,float y,float cs,int i,int j)const{
        float a=abs(x);
        float apple=g(a,.071f,.0291f)*g(y,-.044f+.003f*f.cheek,.021f);
        float nose=g(x,.0007f,.018f)*g(y,-.0511f,.018f);
        float temple=g(a,.093f,.021f)*g(y,-.006f,.023f);
        float socket=g(a,.048f,.031f)*g(y,-.0038f,.0254f);
        float sand=step(.22f,.76f,cs);
        V c=mix(V(188,120,89),V(215,156,121),step(-.11f,.043f,y));
        c=mix(c,V(221,162,124),.37f*sand);
        c=mix(c,V(188,83,82),sand*clamp(apple*(.73f+.23f*f.shame)+nose*.46f+temple*.13f));
        c=mix(c,V(119,76,74),socket*.52f*sand);
        c=mix(c,V(231,186,142),.161f*g(a,.029f,.038f)*g(y,.062f,.031f));
        c*=.983f+.044f*noise(i,j,512)+.012f*sinf(161.f*x+7.f*y)*cosf(57.f*x-102.f*y);
        return M(c,SKIN);
    }
};
inline void Maker::visage()const{
    Mask face{f};const auto& H=f.head;
    auto theta=[](float u){float q=2*u-1;return pi*(.453f*q+.547f*q*q*q);};
    auto yAt=[](float v){return -.155f+.309f*(v-.024f*sinf(v*pi));};
    surface(res(157,49),res(127,46),[&](float u,float v){
        return H(face.contour(theta(u),yAt(v)));
    },[&](float u,float v,int i,int j){
        float a=theta(u),y=yAt(v);
        return face.colour(face.at(y).w*sinf(a),y,cosf(a),i,j);
    },.194f,true);
    for(int side:{-1,1}){
        float s=side;
        eyes(side);ear(side);
        // A shaded nostril under a soft reflected edge.
        auto cut=[&](float u,float v){
            float x=.0006f+s*(.0078f+.015f*u),arc=sinf(pi*u);
            float y=-.0606f+.00247f*arc+.0013f*u+.0005f*s+(.00242f*v-.00135f)*arc;
            return face.on(x,y,.00115f);
        };
        patch(res(14,5),res(4,2),cut,M(83,38,39,SKIN),.11f);
        seam([&](float t){return cut(t,1)+H.y*.00082f;},15,.00053f,M(225,131,91,SKIN));
        // A hand-painted run of fine wrinkles, not an outline of the cheek.
        auto stroke=[&](auto path,int n,float width,M m){
            V last=path(.0f);
            for(int k=1;k<=n;k++){
                float u=k/float(n);V p=path(u);
                line(last,p,width*(.21f+.83f*max(0.f,sinf((u-.46f/n)*pi))),m);last=p;
            }
        };
        stroke([&](float u){
            float y=-.0631f-.042f*u+.0018f*s;
            float x=face.edge(y)+.00361f*sinf(pi*u)-.001f*s;
            return face.on(s*x,y,.00072f);
        },22,.00083f,M(146,76,62,SKIN));
        stroke([&](float u){
            float y=-.0681f-.038f*u+.0021f*s;
            return face.on(s*(face.edge(y)+.0071f*sinf(pi*u)+.0004f),y,.0007f);
        },18,.00052f,M(234,163,117,SKIN));
        stroke([&](float u){
            float x=.0348f+.0048f*sin(pi*u)+.0069f*u;
            return face.on(s*x,-.0982f-.0227f*u+.0013f*s,.00071f);
        },13,.00059f,M(143,76,62,SKIN));
        if(lod>1)for(int k=0;k<4;k++){
            stroke([&](float u){
                float x=.0681f+.0258f*u+.0039f*k;
                float y=-.0083f+.00097f*s-.0047f*k+(.0044f-.0047f*k)*u-.0012f*sinf(tau*u+.48f*s);
                return face.on(s*x,y,.00083f);
            },11,.00039f+.00006f*k,M(139,82,66,SKIN));
        }
    }
    // Small painted rose mouth. An uneven Cupid's bow, over a plain
    // garnet lining. The colour narrows as the lips begin to pucker.
    auto mouth=[&](float u,float h){
        float q=u*2-1,r=max(.0002f,1-q*q),x=q*face.lipWidth()+.00071f;
        float y=face.line(x);
        float opening=(.00032f+.0044f*f.part)*powf(r,1.44f);
        float t=h>0?.0071f+.00169f*g(abs(x),.008f,.0056f):.00815f+.00068f*g(x,0,.009f);
        y+=t*h*powf(r,.74f)+opening*(h>=0?1.f:-1.f);
        float p=.00121f+(.0037f+.0034f*f.purse)*r*(.25f+.75f*sin(pi*abs(h)));
        return face.on(x,y,p);
    };
    patch(res(37,13),res(5,2),[&](float u,float v){return mix(mouth(u,-.0008f),mouth(u,.0008f),v)-H.z*.00017f;},M(66,21,22,VELVET),.07f);
    for(int side:{-1,1}){
        surface(res(39,14),res(9,4),[&](float u,float v){
            return mouth(u,side*(.00061f+.99939f*v));
        },[&](float u,float v,int i,int j){
            float k=.887f+.144f*sinf(pi*v)+.042f*noise(i,j,80);
            return (side>0?M(133,40,48,PAINT):M(175,57,59,PAINT))*k;
        },.102f);
    }
    seam([&](float u){return mouth(.257f+.406f*u,-.501f)+H.z*.00035f;},15,.00047f,M(235,127,114,PAINT));
    for(int i=0;i<3;i++){
        float w=.0481f+.0084f*i;
        auto wrinkle=[&](float u,float offset){
            float x=-w+2*w*u;
            float y=.0611f+.0064f*i+.00143f*sinf(67.f*x+.27f*i)-.0021f*sq(2*u-1)+offset+
                    .0021f*f.question*g(x,-.026f,.038f);
            return face.on(x,y,.00059f);
        };
        seam([&](float u){return wrinkle(u,.0f);},31,.00043f,M(164,105,82,SKIN));
        seam([&](float u){return wrinkle(.13f+.71f*u,.00099f);},26,.00031f,M(227,168,135,SKIN));
    }
    if(lod>1){
        Random r(9745);
        for(int side:{-1,1})for(int i=0;i<47;i++){
            float x=r(.045f,.099f)*side,y=r(-.080f,-.031f);
            if(abs(x)>face.at(y).w*.929f)continue;
            float rad=r(.00021f,.00096f);
            M paint=fade(M(184,96,83,SKIN),M(144,72,58,SKIN),r(.08f,.78f));
            line(face.on(x-rad*.49f,y,.0007f),face.on(x+rad*.54f,y+rad*.39f,.00076f),rad,paint);
        }
        V nevis=face.on(.067f,-.0578f,.00129f);
        stud(nevis,H.x,H.y,{.00158f,.0017f,.00127f},M(102,57,39,SKIN),9,5);
    }
}
} // namespace loge
