#pragma once
#include "paving.hpp"

namespace water {
inline void studs(Scene &s){
    Mat shell(V(.217f,.134f,.042f),.31f,.54f,.49f);
    Mat trim(V(.379f,.245f,.085f),.27f,.50f,.64f);
    for(int n=-131;n<=36;n++){
        float z=n*13.45f-5.73f;
        auto r=road(z);
        if(!s.visible(r.p,.11f))continue;
        V eye=s.cam.p-r.p;
        if(dot(eye,eye)>155*155)continue;
        float on=0;
        for(auto &c:s.car){
            V p=c.local(r.p);
            if(p.z<2||p.z>95)continue;
            float detect=std::max(.13f,1.f-std::abs(dot(norm(eye),norm(c.p-r.p))-1)*7.f);
            on+=detect*ramp(88,10,p.z)*ramp(3.f+.32f*p.z,.2f,std::abs(p.x))*c.lights;
        }
        V a=r.r*.061f,b=r.u*.004f,d=r.f*.061f;
        V p=r.p+b;
        // A low cast shell with slopes on all four sides.
        V o=p-b*.92f,t=p+b*1.15f;
        for(int k:{-1,1}){
            s.quad(o+k*d-a,o+k*d+a,t+k*d*.72f+a*.92f,t+k*d*.72f-a*.92f,shell);
            s.quad(o+k*a-d,o+k*a+d,t+k*a*.92f+d*.72f,t+k*a*.92f-d*.72f,shell);
        }
        s.quad(t-.92f*a-.72f*d,t+.92f*a-.72f*d,t+.92f*a+.72f*d,t-.92f*a+.72f*d,trim);
        if(dot(eye,eye)<36*36){
            s.box(p+1.60f*b,.78f*a,.64f*b,.61f*d,trim);
            if(dot(eye,eye)<11*11)for(int k:{-1,0,1})s.box(t+.39f*b+.35f*k*d,.635f*a,.21f*b,.065f*d,shell);
            for(int k:{-1,1})s.box(p+1.69f*b+.86f*k*a,.119f*a,1.12f*b,.83f*d,shell);
        }
        Mat marker(V(.45f,.174f,.012f),.22f,.08f,.86f,V(1,.425f,.042f)*(.076f+3.48f*on),K_LAMP);
        for(int k:{-1,1}){
            V q=p+b+k*d*.95f;
            s.quad(q-.69f*a-.95f*b,q+.69f*a-.95f*b,q+.69f*a+1.62f*b-k*d*.26f,q-.69f*a+1.62f*b-k*d*.26f,marker);
        }
    }
}

// Low raised chips break the silhouette of the sheet of water in the macro shots.
// Each facet is separately cut. Most of each stone is below the asphalt.
inline void loose(Scene &s){
    bool crossing=s.shot=="pilgrims";
    if(!paving.macro&&!crossing)return;
    if(crossing&&len(s.cam.p-V(-1.28f,0,6.25f))>s.cam.focal*.0045f+1.2f)return;
    for(int i=0;i<(crossing?1230:7300);i++){
        uint32_t h=scramble(i+(crossing?77639:38212));
        float x=crossing?-1.94f+1.36f*unorm(h):.251f+2.33f*unorm(h);
        float z=crossing?5.917f+.776f*roll(h+41):2.016f+1.117f*roll(h+41);
        V p(x,0,z);
        float bank=crossing?ramp(.114f,.025f,std::abs(z-6.25f)+.075f*(noise(14*x,17*z,58)-.5f)):pool(x,z);
        if(bank>.51f||!s.visible(p,.011f))continue;
        float f=roll(h+714);
        float r=.00048f+(crossing?.00222f:.0028f)*f*f*f;
        float projected=r*s.cam.focal/len(s.cam.p-p);
        if(projected<.68f)continue;
        float height=(.32f+.35f*roll(h+194))*r*(1-.61f*bank);
        if(crossing){
            // As the crane rises, sink the last subpixel flakes into the bed.
            height*=ramp(.68f,1.64f,projected);
            if(height<.000045f)continue;
        }
        float a=TAU*roll(h+8);
        V u(std::cos(a)*r,0,std::sin(a)*r);
        V v=V(-u.z,0,u.x)*(.44f+.54f*roll(h+5));
        V b=p+V(0,-.00035f,0), t=p+V(0,height,0)+u*(.42f*roll(h+72)-.21f);
        V edge[5]={b+u,b+u*(.54f*roll(h+70))+v,b-(.62f+.34f*roll(h+90))*u+.31f*v,b-.70f*u-.61f*v,b+.54f*u-.73f*v};
        V cap[5];
        for(int k=0;k<5;k++)cap[k]=t+(edge[k]-b)*(.27f+.42f*roll(h+21+k))+V(0,height*(.4f*roll(h+134+k)-.29f),0);
        float albedo=.021f+.086f*sq(roll(h+7));
        V colour=V(.96f+.19f*roll(h+75),1,1.01f-.15f*roll(h+15))*albedo;
        Mat m(colour,.178f+.24f*roll(h+2),.04f,.60f);
        for(int k=0;k<5;k++){
            int l=(k+1)%5;
            s.quad(edge[k],cap[k],cap[l],edge[l],m);
            s.tri(t,cap[k],cap[l],m);
        }
    }
    if(crossing)return;
    // Fallen, soaked cedar needles. Keep the pool and the frog's path clear.
    for(int i=0;i<58;i++){
        uint32_t h=scramble(83080+i);
        float x=.27f+unorm(h)*2.171f,z=2.131f+roll(h+4)*.829f;
        V p(x,.00019f,z);
        if(pool(x,z)>.20f||!s.visible(p,.043f)||std::abs(z-2.458f)<.059f)continue;
        float phi=roll(h+11)*TAU,d=.011f+.025f*roll(h+51);
        V u(std::cos(phi)*d,0,std::sin(phi)*d);
        V v=V(-u.z,0,u.x)*((.00018f+.000264f*roll(h+77))/d);
        Mat m(V(.137f,.055f,.018f)*(.32f+roll(h+13)),.26f,0,.62f);
        V middle=p+.47f*u+v*4.f+V(0,.00046f,0);
        s.quad(p-v*.52f,p+v*.52f,middle+v,middle-v,m);
        s.tri(middle-v,middle+v,p+u,m);
    }
}
inline void crown(Scene &s){
    if(s.shot!="visitor"||impulses.empty())return;
    const auto &drop=impulses.front();
    float t=s.time-drop.t;
    if(t<0||t>.150f)return;
    eject(drop,t,[&](V p,V velocity,float r,float radiance){
        // Real depth matters here. A bead in focus needs to stay sharp even
        // when its backdrop is under the distant chassis, deep in defocus.
        Mat m(V(.040f,.061f,.078f),.083f,.34f,.93f,V(.146f,.201f,.222f)*radiance,K_GLASS);
        if(r*s.cam.focal<.38f*len(s.cam.p-p))return;
        V stretch=r*V(1.f,1.f+.86f*std::abs(velocity.y),1.f);
        s.ball(p,stretch,m,8);
    });
    V p=drop.p;
    // A transient hollow cylinder and a returning jet. The little raised
    // teeth are actual facets reflected back into the water around their base.
    Mat skin(V(.027f,.049f,.062f),.106f,.08f,.97f,V(.012f,.020f,.028f),K_GLASS);
    Mat lip(V(.29f,.355f,.392f),.108f,.43f,.93f,V(.094f,.125f,.172f),K_GLASS);
    float expand=.0021f+.169f*t;
    float height=.0079f*ramp(.0f,.013f,t)*ramp(.038f,.014f,t);
    constexpr int M=31;
    if(height>.00015f){
        V base0,edge0;
        for(int k=0;k<=M;k++){
            float a=TAU*k/M;
            V radial(std::cos(a),0,std::sin(a));
            uint32_t h=scramble(k%M+618);
            V lower=p+radial*(expand*(.68f+.09f*roll(h+7)));
            V upper=p+radial*(expand*(1.03f+.31f*unorm(h)))+V(0,height*(.47f+.24f*roll(h+8)+.57f*sq(roll(h+11))),0);
            if(k){
                s.quad(base0,edge0,upper,lower,skin);
                s.line(edge0,upper,.000078f,lip,4);
            }
            base0=lower;edge0=upper;
        }
    }
    float jet=.0072f*ramp(.008f,.036f,t)*ramp(.086f,.044f,t);
    if(jet>.0002f){
        constexpr float profile[]={.00273f,.00120f,.00065f,.00047f,.00043f,.00051f};
        V q;
        V ring[13];
        for(int j=0;j<6;j++){
            float u=j/5.f;
            q=p+V(.00045f*u*u,jet*u,.00054f*u*u);
            float radius=profile[j]*(.72f+jet*36.f);
            V last,old;
            for(int k=0;k<=12;k++){
                float a=TAU*k/12;
                V point=q+V(std::cos(a)*radius,0,std::sin(a)*radius);
                if(k>0&&j>0)s.quad(last,point,ring[k],old,skin);
                old=ring[k];ring[k]=point;last=point;
            }
        }
        s.ball(q,V(.00069f,.00097f,.00076f),lip,12);
    }
}
inline void roadMesh(Scene &s){
    Mat m(V(.045f,.046f,.048f),.125f,0,.84f,{},K_ROAD);
    for(int i=-3600;i<1000;i++){
        float a=.5f*i;
        if(s.visible(track(a+.25f),4.81f))s.roadQuad(a,a+.5f,-4.50f,4.50f,m);
    }
    studs(s);
    loose(s);
    crown(s);
}
}
