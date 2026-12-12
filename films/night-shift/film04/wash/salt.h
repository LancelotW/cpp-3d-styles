#pragma once
#include "aperture.h"
namespace littoral {
// Keep the short-lived film of salt water in material coordinates. Follow
// a point through its previous encounters with the moving interface, even
// while the exposed surface is rolling over and the light is on the far side.
struct Rind {
    static constexpr int U=194,W=151;
    static constexpr float reach=7.21f;
    Field life{U+1,W+1};
    Pic pos{U+1,W+1};
    bool ready=false,active=false;
    float s=0;
    ShellPose plate;
    Film get(float u,float v)const{
        float angle=u>=0?u:max(0.f,-u-.094f);
        float y=fr(v/TAU);
        return life.sample(angle*(U/reach),y*W);
    }
    void setup(Stage&g,int start,const ShellPose&p){
        s=g.s;plate=p;
        active=s>15.31f&&s<20.f;
        if(!active)return;
        if(!ready){
            for(int i=0;i<=U;i++){
                shellwork::Ring ring(5,reach*i/U);
                for(int j=0;j<=W;j++)pos(i,j)=ring.point(TAU*j/W)*6.7f;
            }
            ready=true;
        }
        std::fill(life.a.begin(),life.a.end(),Film{});
        for(int k=17;k>=0;k--){
            float t=s-k*(1.f/24);
            if(t<14.66f)continue;
            auto sample=honey::ride().drop(t);
            Swash wave;wave.clock(t);
            float fade=expf(-.108f*k);
            float cascade=ss(19.93f,18.81f,s);
            for(int j=0;j<=W;j++)for(int i=0;i<=U;i++){
                V u=pos(i,j);
                V P=sample.p+sample.q.world(u-honey::massCentre);
                Film &r=life(i,j);
                if(P.y>4.37f){
                    if(k==0)r.h=P.y-1.37f;
                    continue;
                }
                Film q=water.sample(t,P);
                auto wavelet=wave.roller(P.x,P.z);
                float h=q.h+ground(P.x,P.z)+wavelet.h;
                if(!k)h+=.86f*shoal.contact(P).x;
                float y=P.y-h;
                if(!k)r.h=y;
                float touchdown=ss(.14f,-.08f,y)*ss(.004f,.18f,q.h);
                float rise=touchdown*fade*cascade;
                if(r.u<rise){r.u=rise;r.v=k*(1.f/24);}
                float shear=ss(9.f,48.f,len(sample.v+cross(sample.w,P-sample.p)-V(q.u,0,q.v)));
                r.f=max(r.f,fade*ss(.174f,-.117f,y)*sat(.054f+.81f*q.f+.47f*wavelet.u+.17f*shear)*cascade);
            }
        }
    }
    void pearl(Texel&t)const{
        shellwork::paintShell(t);
        if(!active||t.u>reach)return;
        Film history=get(t.u,t.v);
        float gap=t.p.y-ground(t.p.x,t.p.z)-honey::dent(t.p.x,t.p.z,s);
        if(gap<.42f){
            // The recess between the low overhang and sand sees only a strip
            // of sky. A dry light crease here would lift the bowl off the bed.
            float visor=ss(.377f,.014f,gap)*ss(.29f,-.23f,t.n.y);
            t.c*=1-.72f*visor;t.m.e*=1-.763f*visor;
        }
        if(history.u<.002f&&history.h>.41f)return;
        float u=max(0.f,t.u),v=t.v;
        float x=(u+.37f*sinf(v))*2.42f,y=3.41f*cosf(v)+.37f*sin(4.f*v)+.21f*sinf(2.53f*u);
        float wet=history.u,yet=history.h;
        float fall=history.v;
        float a=noise(1.67f*x,.57f*y+.21f*sinf(v)-.94f*fall,571);
        float b=noise(x*3.77f+a,y*3.19f+1.47f*a-1.573f*fall,327);
        float tangle=noise(x*9.86f+2.88f*b,y*8.29f+.964f*a,374);
        float rime=ss(.79f,.043f,yet)*ss(.007f,.27f,history.u+.37f*history.f);
        float ripple=ss(.52f,.768f,a*.54f+.27f*b+.19f*tangle);
        float brine=wet*(.061f+.57f*history.f)*(.21f+.82f*ripple);
        float drag=ss(.051f,.378f,fall);
        float line=ss(.07f,.003f,abs(yet-.07f-.113f*(b-.5f)));
        float froth=history.f*(rime*(.36f+.62f*a)+brine+.52f*line);
        float salt=ss(-.105f,.324f,(a-.56f)*.488f+.616f*(b-.5f)+.48f*(tangle-.478f)+froth-.53f);
        V d=wash::ripple(15.13f*x+.31f*y,16.84f*y+1.371f*b,504);
        auto pearl=wash::pocket(x*7.41f+.72f*d.y,y*7.62f+.49f*a,945);
        float rim=ss(.042f,.005f,abs(pearl.r-.17f-.233f*pearl.id));
        float drop=ss(.329f,.033f,pearl.r);
        float gloss=(rime*.88f+.19f*brine)*sat(1.14f*a+.51f*b-.21f);
        float body=ss(.39f,.018f,yet);
        float edge=ss(.123f,.003f,abs(yet-.089f-.071f*(a-.5f)));
        float bias=ss(.0f,.069f,history.u+.36f*history.f);
        float cover=sat(salt*(.38f+.37f*b+.31f*d.y)+rim*.31f*rime);
        cover*=ss(19.8f,18.41f,s)*bias;
        V clear=V(.118f,.281f,.294f);
        t.c=mix(t.c,t.c*V(.47f,.784f,.772f)+clear*.408f,body*bias);
        t.c=mix(t.c,V(.736f,.852f,.844f),cover);
        t.m.rough=mix(t.m.rough,.121f,sat(gloss+.26f*wet));
        t.n=un(t.n+V(d.x,.46f*d.z,d.z)*(.103f*gloss+.296f*cover));
        t.m.e+=V(.116f,.181f,.175f)*(cover+.23f*rime)+V(.209f,.27f,.31f)*(edge*bias*(.13f+.51f*b)+rim*gloss*.33f);
    }
    void clinging(Beads&spray)const{
        if(!active||s>=19.79f)return;
        auto v=honey::ride().drop(s);
        shellwork::Mount m(plate);
        for(int i=0;i<1751;i++){
            RNG r(key(i,8314));
            float u=r(.003f,6.31f),a=r()*TAU;
            Film trail=get(u,a);if(trail.f<.005f||trail.h<-.28f)continue;
            float clump=noise(u*2.574f,4.2f*a,78);
            float intensity=ss(.18f,.8f,trail.f+.14f*trail.u+.61f*(clump-.4f));
            float shine=ss(19.76f,18.23f,s)*intensity*ss(-.25f,.061f,trail.h);
            if(shine<.01f)continue;
            auto loc=shellwork::onTurn(m,5,u,a);
            if(dot(loc.n,loc.p-v.p)<-.48f)loc.n=-loc.n;
            float mark=.012f+.051f*sq(r());
            V fall=-Y+loc.n*loc.n.y;
            V centre=loc.p+fall*(.26f*trail.v*trail.v);
            float air=ss(.29f,.88f,trail.f);
            V vel=v.v+cross(v.w,centre-v.p);
            for(int j=0,n=r()<.58f?1:6;j<n;j++){
                float size=mark*(j?r(.31f,.93f):1.f);
                V q=centre+loc.n*(size*.27f);
                if(j)q+=(loc.b*r(-1.33f,1.32f)+loc.t*r(-1.16f,1.16f))*mark;
                spray.motes.push_back({q,vel,size,air*r(.31f,.97f),shine});
            }
        }
    }
};
inline Rind residue;
inline void salt(Texel&t){residue.pearl(t);}
inline void dress(Stage&g,int base,const ShellPose&q){
    if(g.s<15.31f||g.s>=20.f||base==0)return;
    residue.setup(g,base,q);
    for(int i=base;i<g.faces.size();i++){
        auto &m=g.faces[i].m;
        if(m.paint==shellwork::paintShell&&m.seed==5)m.paint=salt;
    }
}
}
