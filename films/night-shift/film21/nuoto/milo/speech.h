#pragma once
namespace milo {
// The hard palate and the teeth stay in the skull. The lower lip and
// tongue follow the jaw. Each tooth has a different inclination and
// crown and is clipped to the moving aperture before it is cast.
struct Mouth {
    const Bust& b;const Acting& a;const Bench& g;
    float w,gape;
    Mouth(const Bust& b):b(b),a(b.a),g(b.w.face),w(b.halfMouth()),gape(b.opening(0)){}
    float side(float x)const{return sat(1-sq(x/w));}
    V shape(float x,float y,float loft)const{
        float z=b.front(x,y,false);
        float inset=step(1.3f,11.f,b.opening(x));
        float hollow=4.5f*inset*step(.03f,.36f,side(x));
        // Deepest part of the opening is vaulted rather than flat.
        float depth=abs(y-b.lips(x))/max(.1f,b.opening(x));
        float q=hollow*step(1.12f,.61f,depth);
        return b.pos(x,y,z+.81f-q+loft);
    }
    void cavity()const{
        g.grid(g.n(61,18),g.n(20,4),[&](float u,float v){
            float x=w*(2*u-1),y=b.lips(x)+(2*v-1)*b.opening(x);
            return shape(x,y,.01f);
        },[&](float u,float v,int i,int j){
            float centre=1-sq(2*u-1);
            C colour=mix(C{84,32,27},C{47,21,22},step(.8f,5.5f,gape)*(.75f+.25f*centre));
            return M{mix(colour,C{111,41,39},.55f*step(.63f,.21f,v)*centre),MATTE};
        },.023f,false,true);
        if(gape<3.f)return;
        // Soft value at the front of the tongue, just visible on release.
        auto tongue=[&](float u,float v){
            float x=(2*u-1)*w*.84f;
            float h=b.opening(x);
            float edge=b.lips(x)-h;
            float rise=h*(.46f+.11f*a.laugh)*sqrtf(side(x))-.32f*gauss(x,1,2.73f);
            return shape(x,edge+max(0.f,rise)*v,.34f+.28f*arc(0,1,v));
        };
        g.grid(g.n(37,11),g.n(9,3),tongue,[&](float u,float v,int i,int j){
            float value=step(3.f,9.f,gape)*(.62f+.28f*cosf(pi*(u-.5f)));
            return M{mix(C{80,29,25},C{167,68,68},value*(1-.34f*v*v)),SKIN};
        },.014f,false,true);
    }
    void teeth()const{
        if(gape<1.74f)return;
        // Two fine, irregular upper central incisors, then the laterals
        // and the cuspids. The sides sink naturally into the corners.
        constexpr float cut[]={-35,-27.2f,-19.1f,-10.92f,.36f,11.35f,19.33f,27.6f,35.f};
        constexpr float tilt[]={.18f,.27f,-.36f,.47f,-.31f,.31f,-.43f,.16f};
        constexpr float shortness[]={1.52f,1.72f,1.74f,0,.4f,1.78f,1.61f,2.1f};
        const float lift=.56f*a.laugh+.34f*a.smile;
        for(int j=0;j<8;j++){
            float lo=max(-w+.05f,cut[j]+.068f),hi=min(w-.05f,cut[j+1]-.093f);
            if(hi<=lo)continue;
            float shadow=step(.21f,4.52f,gape-1.01f)*step(.89f,.41f,abs((lo+hi)*.5f)/w);
            if(shadow<.01f)continue;
            g.grid(g.n(10,5),g.n(8,2),[&](float u,float v){
                float x=blend(lo,hi,u),e=abs(2*u-1),bottom=-69.07f+shortness[j]+.0011f*x*x;
                bottom+=tilt[j]*(2*u-1)+1.04f*powf(e,5.8f)+.23f*lift;
                float lip=b.lips(x),h=b.opening(x);
                float base=std::clamp(bottom,lip-h,lip+h);
                float top=std::clamp(bottom+8.67f,lip-h,lip+h);
                float d=1.17f+.38f*(1-e*e)-.12f*sq(v-.5f)-.21f*abs(2*u-1);
                return shape(x,blend(base,top,v),d);
            },[&](float u,float v,int i,int k){
                float e=abs(2*u-1),trans=.82f+.148f*(1-v)-.18f*powf(e,3);
                C c=mix(C{101,47,40},C{243,218,177}*(1+.018f*sinf(j*1.89f)),shadow*trans);
                return M{c,IVORY};
            },.028f,false,true);
        }
        // Lower incisors appear during the strongest convulsion only.
        if(gape<9.7f)return;
        for(int j=0;j<6;j++){
            float x0=7.48f*(j-3)+.48f;
            g.grid(g.n(8,4),g.n(5,2),[&](float u,float v){
                float x=x0+7.27f*u,h=b.opening(x);
                float base=b.lips(x)-h,e=abs(2*u-1);
                float above=max(0.f,min(2.78f-.86f*e*e,(h-8.61f)*.6f-.17f*(j%3)));
                return shape(x,base+above*v,.82f+.28f*(1-e*e));
            },[&](float u,float v,int i,int k){
                return M{mix(C{117,61,43},C{225,187,142},.596f*step(9.7f,14.f,gape)*(.72f+.28f*v)),IVORY};
            },.022f,false,true);
        }
    }
    void lips(int h)const{
        auto lip=[&](float u,float v){
            float x=(2*u-1)*w,edge=b.opening(x),envelope=powf(max(.00001f,sinf(pi*u)),.81f);
            float cupid=1.04f*gauss(abs(x),6.77f,4.62f)-.83f*gauss(x,-1.f,3.54f);
            float width=(h>0?3.58f+cupid:5.51f+.27f*sinf(.17f*x))*(1-.27f*a.bite-.17f*a.laugh)*envelope;
            float y=b.lips(x)+h*(edge-.114f*envelope+width*v);
            float depth=.37f+(.64f*(1-v)+.61f*arc(0,1,v))*envelope;
            // The vermilion joins the cheek with no painted outer line.
            depth*=step(1.2f,.73f,v);
            return b.pos(x,y,b.front(x,y,false)+depth);
        };
        g.grid(g.n(57,16),g.n(12,3),lip,[&](float u,float v,int i,int j){
            float edge=powf(abs(2*u-1),5);
            C root=h>0?C{144,61,51}:C{167,69,57};
            C colour=mix(root,h>0?C{198,102,84}:C{221,122,98},step(-.074f,.49f,v));
            colour=mix(colour,b.w.skin.rgb,.17f+.65f*step(.51f,1.047f,v));
            colour=mix(colour,C{150,68,57},.4f*edge+.19f*a.bite);
            return M{colour*tintCut(i,j,477,.028f),v<.26f?WETSKIN:b.w.skin.kind};
        },.043f,false,h>0);
        if(g.quality>=2){
            if(h<0){
                for(int j=0;j<3;j++)g.filament([&](float u){
                    return lip(.346f+.071f*j+.056f*u,.46f+.092f*j+.011f*sinf(pi*u))+b.q.f*.00007f;
                },.000155f,.000048f,M(240,162,122,WETSKIN),6);
            }
            Chisel ch(213+h);
            for(int j=0;j<g.count(39);j++){
                float u=ch(.13f,.877f),v=ch(.175f,.54f);
                auto crease=[&](float t){
                    return lip(u+(u-.5f)*.018f*t,v+.26f*t)+b.q.f*.000022f;
                };
                g.filament(crease,.000054f,.000014f,M(182,97,78,b.w.skin.kind),4);
            }
        }
    }
    void turn(int i)const{
        float s=milo::side(i);
        // Alar rim, columella and the light reflected from the pavement
        // underneath the nose. These lie on the mould instead of in space.
        float wing=13.33f+.64f*a.breath+.81f*a.nostril+.61f*a.inhale-2.71f*a.pinched;
        auto pit=[&](float u,float v){
            float x=s*(wing-2.66f+(u-.5f)*(9.3f+.41f*a.nostril))-.71f;
            float y=-48.93f+.32f*s+.92f*sinf(pi*(.16f+.79f*u))+1.23f*u;
            float thick=(1.18f+.24f*a.inhale+.21f*a.nostril-.87f*a.pinched)*powf(max(0.f,sinf(pi*u)),.735f);
            return b.S(x,y+thick*(2*v-1),.61f+.18f*sinf(pi*u));
        };
        g.grid(g.n(21,8),g.n(7,3),pit,[&](float u,float v,int i,int j){
            float h=step(.09f,.72f,v)*.61f+.27f*step(.39f,.03f,v)+.23f*sq(2*u-1);
            return M{mix(C{97,47,38},C{166,87,64},h),SKIN};
        },.037f,false,true);
        if(g.quality<2)return;
        g.filament([&](float u){return pit(.074f+.69f*u,.007f);},
            .00031f,.000093f,M(217,135,91,SKIN),12);
        if(a.laugh+a.smile+a.worry>.21f)g.filament([&](float u){
            float x=s*(w+.01f+1.84f*sinf(pi*u));
            return b.S(x,b.lips(s*w)+.59f-3.73f*u,.29f);
        },.00022f,.000052f,M(184,108,77,SKIN),8);
    }
};
inline void speech(const Bust&b){
    Mouth x(b);
    x.cavity();x.teeth();x.lips(-1);x.lips(1);
    x.turn(0);x.turn(1);
}
} // namespace milo
