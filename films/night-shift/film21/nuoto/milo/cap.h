#pragma once
#include "regard.h"

namespace milo {
struct Helmet {
    const Bust&b;
    float scallop(float a)const{
        float k=abs(a);
        float y=score(k,{{0,53.67f},{.35f,51.17f,-10.29f},{.731f,40.5f,-48.6f},
         {1.13f,13.62f,-51.f},{1.304f,7.21f,-14.f},{1.53f,5.48f,-8.8f},
         {1.716f,-.68f,-82.76f},{1.955f,-43.2f,-132.f},{2.21f,-59.f,-29.f},
         {2.64f,-67.5f,-6.4f},{pi,-69.12f}});
        return y+1.71f*sinf(a*3.0f)+.68f*sinf(a*6.f-.44f)+1.83f*b.older*step(2.42f,.35f,k);
    }
    float angle(float a)const{return asinf(scallop(a)/121.f);}
    V rubber(float a,float latitude,float off=0.f)const{
        float x=cosf(latitude),y=sinf(latitude),c=cosf(a),d=sinf(a);
        float k=x*(1.f+.00371f*sinf(5*a-1.36f*y)*x+.00262f*cosf(12*a+2.4f*y)*x);
        float z=109.f;
        float tension=expf(-sq((latitude-angle(a))/.153f));
        k+=x*tension*(.0063f*sinf(23*a+6*latitude)+.0032f*cosf(39*a-7*y));
        float n=off+.38f*x*x*sinf(19*a+3.6f*y)*sinf(9*y+.31f);
        return b.pos((100*k+n*x)*d,(121.f+n)*y,(z*k+n*x)*c);
    }
    V P(float a,float u,float off=0)const{return rubber(a,blend(angle(a),pi*.5f,u),off);}
    V sphere(float x,float phi,float off=0)const{
        float r=sqrtf(max(0.f,1-x*x));
        return rubber(atan2f(x,r*cosf(phi)),asinf(r*sinf(phi)),off);
    }
    float edgePhi(float x,bool back)const{
        float a=back?pi*.5f:-1.f,b0=back?pi*1.5f:pi*.5f;
        float r=sqrtf(1-x*x);
        for(int i=0;i<16;i++){
            float m=(a+b0)*.5f;
            float e=121*r*sinf(m)-scallop(atan2f(x,r*cosf(m)));
            if((e>0)==back)a=m;else b0=m;
        }
        return (a+b0)*.5f;
    }
};
inline void comb(const Helmet&h);
inline void Maker::capAndHair()const{
    auto&g=face;auto&q=p.head;Bust b(*this);Helmet cap0{b};
    float wet=p.act.wet;
    int cols=g.n(112,28),rows=g.n(55,14);
    C tone=cap.rgb;
    M latex{tone,PAINT};
    auto B=[&](float u,float v){return cap0.P((u-.5f)*tau,v);};
    g.grid(cols,rows,B,[&](float u,float v,int i,int j){
        float a=(u-.5f)*tau,emboss=.43f*sinf(13*a+.37f)+.48f*sinf(21*a-1.22f+4*v);
        float dye=1-.043f*step(.112f,0,v)+.014f*emboss+.015f*cosf(4*a)*sq(1-v);
        return M{tone*(dye*tintCut(i,j,133,.025f)*(1.f-.046f*wet)),latex.kind};
    },.106f,true,true);
    M dint{tone*.63f,PAINT},welt{mix(tone,C{238,219,174},.093f),PAINT};
    // The rolled lip turns under the hair before it meets the head.
    // It has a second raised rib, more taut around the forehead than
    // behind the ear, and the faint line left when the mould separates.
    g.grid(cols,g.n(10,4),[&](float u,float v){
        float a=(u-.5f)*tau,theta=cap0.angle(a);
        return cap0.rubber(a,theta+.007f-.023f*sinf(pi*v)-.006f*v,-15.f*v*v+.7f*sinf(pi*v));
    },[&](float u,float v,int i,int j){return M{tone*blend(1.03f,.56f,v),PAINT};},.08f,true);
    g.seam([&](float u){float a=tau*(u-.5f);return cap0.rubber(a,cap0.angle(a)+.001f,.07f);},123,.00195f,welt,true);
    g.seam([&](float u){float a=tau*(u-.5f);return cap0.rubber(a,cap0.angle(a)+.0304f,.44f);},126,.00074f,dint);
    g.seam([&](float u){float a=tau*(u-.5f);return cap0.rubber(a,cap0.angle(a)+.045f,.39f);},124,.00104f,welt,g.quality>=2);
    // The two raised seams are cut on small circles. They keep a constant
    // distance apart across the crown where meridians would pinch.
    for(int side0=0;side0<2;side0++){
        float s=side(side0),x=(who==2?.389f:.43f)*s+(who==1?.03f:-.013f);
        float lo=cap0.edgePhi(x,false),hi=cap0.edgePhi(x,true);
        auto seam=[&](float u,float w,float off){
            return cap0.sphere(x+w,blend(lo+.059f,hi-.032f,u),off);
        };
        g.seam([&](float u){return seam(u,-.021f*s,.22f);},68,.00068f,M(tone*.72f,PAINT));
        g.seam([&](float u){return seam(u,0,.04f);},73,.00165f,welt,true);
        if(g.quality>=2){
            g.seam([&](float u){return seam(u,.026f*s,.26f);},74,.0004f,M(tone*1.14f,PAINT));
            for(int j=0;j<g.count(44);j++){
                float u=(.54f+j)/g.count(44);
                line(seam(u,-.011f,.9f),seam(u,.012f,1.f),.00015f,welt);
            }
        }
    }
    // A small enamel flying gull is the bathing-club stamp. One on each
    // helmet, on the left, raised from the latex by less than a millimetre.
    if(g.quality>=1){
        float s=who==2?-1.f:1.f;
        auto stamp=[&](float x,float y,float d){
            return cap0.rubber(s*(1.467f-.0107f*x),.321f+y*.00846f,d);
        };
        M ivory{C{244,220,173},PAINT};
        M gold{who==1?C{194,67,42}:C{235,166,59},PAINT};
        g.patch(g.n(28,10),g.n(6,2),[&](float u,float v){
            return stamp(8.9f+v*5.21f*cosf(tau*u),6.2f+v*5.21f*sinf(tau*u),.81f);
        },gold,.065f,true);
        for(int j=0;j<2;j++){
            float d=side(j);
            g.patch(g.n(21,7),g.n(5,2),[&](float u,float v){
                float x=-.4f+d*19.94f*u;
                float y=-3.48f+(j?6.17f:8.5f)*sinf(pi*.76f*u)-u*(j?1.2f:.42f);
                float w=3.51f*powf(1-sat(u),.67f)+1.11f*sinf(pi*u);
                return stamp(x,y+w*(v-.5f),1.19f);
            },ivory,.085f);
        }
        g.filament([&](float t){return stamp(-12.5f+24*t,-7.62f+.98f*sinf(tau*(t+.058f)),.96f);},
            .00069f,.00034f,ivory,21);
    }
    if(wet>.18f&&g.quality>=2){
        Chisel dr(193+who);
        for(int j=0;j<g.count(121);j++){
            float a=dr(-pi,pi),v=dr(.018f,.79f);
            float r=.00029f+.00124f*sq(dr())+.00052f*(j%19==0);
            V o=cap0.P(a,v,.033f);
            V d=unit(o-q.o),right=project(q.r,d),up=unit(cross(d,right));
            V light=safe(V{-.31f,.83f,-.57f}+safe(c.eye-o));
            float gloss=dot(d,light);
            C base=mix(tone,C{177,188,186},.069f+.153f*max(gloss,0.f));
            float h=r*dr(1.f,1.62f),depth=r*dr(.28f,.52f);
            g.bead(o,right,up,{r,h,depth},M(base,VARNISH),9,5);
            if(r>.0009f&&gloss>-.15f){
                V spot=o+right*(r*.44f*dot(light,right))+up*(h*.44f*dot(light,up))+d*(depth*.94f);
                g.bead(spot,right,up,{r*.23f,r*.16f,r*.066f},M(222,228,211,IVORY),6,4);
            }
        }
    }
    comb(cap0);
}
} // namespace milo
#include "coiffure.h"
namespace milo {inline void comb(const Helmet&h){Coiffure(h).run();}}
