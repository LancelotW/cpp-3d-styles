#pragma once
#include "jersey.h"

namespace milo {
// All hand measurements are made on the inner face, thumb along +x.
struct PalmSkin {
    const Maker&w;const Bench&b;const Arm&a;
    int i;
    float s,k,curl,grip,pinch;
    V down,normal,thumb,wrist;
    PalmSkin(const Maker&w,int i):w(w),b(w.hand),a(w.p.arm[i]),i(i),s(side(i)),k(w.m.hand/.132f),
        curl(a.curl),grip(a.grasp),pinch(a.blot),down(a.dir),normal(project(a.palm,down)),
        thumb(s*safe(cross(down,normal))),wrist(a.wrist){}
    V at(float x,float h,float depth)const{return wrist+(thumb*x+down*h+normal*depth)*k;}
    V cover(float theta,float offset,float radius=.0311f)const{
        V q=a.rail+Y*((offset-.0021f)*k);
        return q+(down*sinf(theta)-normal*cosf(theta))*radius;
    }
    V pad(float x,float y,float d)const{
        V p=at(x,y,d);
        if(grip<=0)return p;
        float u=sat((y+.008f)/.079f),r=.043f-.0061f*u;
        float angle=blend(-.912f,.57f,u);
        float pressure=r-d*k-.02415f;
        float padRadius=.02415f+.5f*(pressure+sqrtf(pressure*pressure+.0000021f));
        return mix(p,cover(angle,x,padRadius),grip*step(-.003f,.051f,y));
    }
    V outline(float a,float v)const{
        // Three converging pads, broad through the metacarpals and a
        // narrow hollow in the centre of the palm.
        struct Mark{float h,width,depth,x;};
        constexpr Mark pattern[]={{-.009f,.0154f,.0122f,0},{0,.0199f,.0169f,0},
            {.016f,.0234f,.0167f,.0007f},{.031f,.0277f,.0155f,.00134f},
            {.051f,.0306f,.0132f,.0007f},{.062f,.0309f,.0118f,.0001f},
            {.071f,.0271f,.0088f,.0004f},{.076f,.0216f,.0023f,.0008f}};
        float t=7*v;int j=min(6,int(t));float q=t-j;
        auto hermite=[&](float Mark::*field){
            float a0=pattern[max(0,j-1)].*field,a1=pattern[j].*field;
            float a2=pattern[j+1].*field,a3=pattern[min(7,j+2)].*field;
            return herm(a1,a2,.5f*(a2-a0),.5f*(a3-a1),q);
        };
        float breadth=hermite(&Mark::width),depth=hermite(&Mark::depth);
        float x=cosf(a)*breadth+hermite(&Mark::x),y=hermite(&Mark::h);
        float palmar=step(-.13f,.42f,sinf(a));
        float cupping=.0038f*gauss(x,0,.013f)*gauss(y,.041f,.023f);
        float thenar=.0049f*gauss(x,.015f,.011f)*gauss(y,.03f,.017f);
        float heel=.0012f*gauss(x,-.014f,.009f)*gauss(y,.027f,.021f);
        float z=depth*sinf(a)+.00051f*gauss(y,.026f,.022f)+(thenar+heel-cupping)*palmar;
        // Extensor cords under the skin, fanning out from the wrist.
        // Let light find them in relief, especially during a squeeze.
        if(b.quality>=2){
            float d=step(.003f,.031f,y)*step(.072f,.055f,y);
            for(int j=0;j<4;j++){
                float at=(.0216f-.0143f*j)*(.26f+.74f*step(-.008f,.069f,y));
                z-=(.00064f+.00029f*this->a.pressure)*gauss(x,at,.00371f)*d*(1-palmar);
                z-=.00104f*gauss(x,at,.0067f)*gauss(y,.062f,.0081f)*(1-palmar);
            }
        }
        if(w.c.shot==stage::FINGERS){
            // Four low knuckles beneath one sheet of skin. End the
            // cloth-side valleys behind the web, with the longest
            // tendons reaching halfway down the back of the hand.
            float back=step(-.014f,-.733f,sinf(a));
            float seam=step(.028f,.06f,y);
            constexpr float roots[]={.0216f,.00749f,-.00704f,-.0209f};
            constexpr float ridge[]={.0675f,.0706f,.0677f,.0633f};
            float bone=0,web=0,channel=0;
            for(int n=0;n<4;n++){
                float dx=x-((.374f+.626f*seam)*roots[n]);
                float t=y-ridge[n];
                float dome=gauss(dx,0,.0065f);
                bone+=dome*gauss(t,-.002f,.0073f)*(.00186f+.00056f*this->a.pressure);
                web+=dome*gauss(t,0,.00921f);
                channel+=gauss(dx,-.0063f,.00371f)*gauss(t,-.011f,.0132f);
            }
            float lit=step(-.023f,-.0103f,x);
            z-=(bone-.00071f*channel)*back*(.28f+.72f*lit);
            y+=back*(.0018f+.00136f*lit)*web;
            // The middle pad of the larger hand presses the space
            // below this knuckle flat before the squeeze peaks.
            z+=.00123f*back*this->a.pressure*gauss(y,.068f,.0121f)*gauss(x,-.009f,.009f);
        }
        // His father's little finger beds into the heel of the hand.
        // The skin gathers ahead of the pressure instead of disappearing
        // inside the other finger as the two hands tighten.
        if(this->a.linked>0){
            float pinch=this->a.linked*(.82f+.18f*this->a.pressure);
            float mark=gauss(y,.0442f,.0151f)*step(-.008f,-.026f,x)*pinch;
            x+=.00314f*mark;
            z+=.00297f*mark*step(.007f,-.0097f,z);
            z-=.00094f*gauss(y,.0656f,.00589f)*step(-.013f,-.026f,x)*pinch;
        }
        y-=.0086f*step(.044f,.074f,y)*step(-.009f,-.031f,x);
        return pad(x,y,z);
    }
    M tone(float angle,float v,int x,int y)const{
        float c=sinf(angle),palmar=sat(c);
        float pink=.065f+.18f*palmar+.14f*gauss(v,.9f,.13f)+.12f*gauss(v,.36f,.13f)*step(-.44f,.72f,c);
        C tone=mix(w.skin.rgb,C{213,110,81},pink);
        tone=mix(tone,C{244,188,143},.23f*step(.16f,.91f,palmar));
        if(a.linked>0){
            float tendon=.31f+.41f*a.pressure;
            float pale=tendon*step(-.18f,-.72f,c)*gauss(v,.835f,.109f);
            tone=mix(tone,C{247,193,147},pale*a.linked);
        }
        return M{tone*tintCut(x,y,716,.019f),w.skin.kind};
    }
    void hull()const{
        b.grid(b.n(47,12),b.n(31,9),[&](float u,float v){return outline(tau*u,v);},
            [&](float u,float v,int x,int y){return tone(tau*u,v,x,y);},.046f,true);
    }
};

// Transport the breadth of the palm round the wrist, rather than
// projecting it onto the forearm. At a large flexion the latter can
// disappear almost entirely or jump to the other side of the hand.
struct Carpus {
    const PalmSkin& hand;
    const Arm&a;
    V grain,axis,forearm,curve;
    float theta,trim,radius,k;
    explicit Carpus(const PalmSkin&h):hand(h),a(h.a),k(h.k){
        forearm=safe(a.wrist-a.elbow);
        axis=safe(cross(forearm,a.dir),hand.thumb);
        theta=acosf(std::clamp(dot(forearm,a.dir),-.9999f,1.f));
        curve=cross(axis,forearm);
        grain=rot(hand.thumb,axis,-theta/rad);
        radius=.0249f*k;
        float slope=tanf(.5f*theta);
        trim=min(radius*slope,.02369f*k);
        if(slope>.0001f)radius=trim/slope;
    }
    V skin(V straight,float d)const{
        if(trim<.00001f||d>=trim)return straight;
        V offset=straight-a.wrist-a.dir*d;
        if(d<=-trim)return a.wrist+forearm*d+rot(offset,axis,-theta/rad);
        float turn=theta*(.5f+.5f*d/trim);
        V centre=a.wrist-forearm*trim+curve*radius-rot(curve,axis,turn/rad)*radius;
        return centre+rot(offset,axis,(turn-theta)/rad);
    }
    V band(float angle,float distance)const{
        float d=distance/k;
        float x=cosf(angle),y=sinf(angle);
        float bone=gauss(d,-.0126f+.0039f*x,.00613f)*sq(sq(x));
        float width=.0199f-.00179f*gauss(d,-.031f,.0163f)+.00132f*bone;
        float depth=.0169f-.00103f*gauss(d,-.018f,.014f)+.0019f*step(-.02f,-.043f,d);
        float fold=step(.27f,.87f,y)*gauss(d,-.0047f-.00139f*x,.0017f);
        V raw=hand.at(x*width,d,y*depth-.000571f*fold);
        raw+=a.dir*(.00016f*k*x*y);
        raw=mix(raw,hand.outline(angle,1.f/7.f)+a.dir*distance,step(-.0087f,0.f,d));
        return skin(raw,distance);
    }
    V palm(float angle,float v)const{
        V point=hand.outline(angle,v);
        if(v>.426f)return point;
        float d=max(0.f,dot(point-a.wrist,hand.down));
        V bent=skin(point,d);
        float wrap=hand.grip*step(.191f,.383f,v);
        return mix(bent,point,wrap);
    }
    template<size_t N,class Detail,class Paint>
    void cut(const Bench&g,const Hoop(&r)[N],Detail muscle,Paint dye)const{
        const auto&b=hand.b;
        int quality=max(g.quality,b.quality);
        int first=(N-1)*(g.quality<2?1:g.quality<3?2:3);
        int rolls=quality<2?6:quality<3?9:13;
        int fingers=b.n(27,8);
        int rows=first+rolls+fingers;
        int around=max(g.n(29,11),b.n(47,12));
        float direction=dot(r[N-1].w,grain)>0?1.f:-1.f;
        float side=direction*hand.s;
        float length=dot(a.wrist-r[N-1].p,forearm);
        auto armPoint=[&](float angle,float u){
            Hoop h=interpolate(r,u);
            float d=muscle(angle,u*(N-1));
            float mark=.0042f*sinf(5*angle+2.16f*u)+.0027f*cosf(8*angle+3.28f*u);
            return h.at(angle,1+d+mark);
        };
        auto turn=[&](float angle){return atan2f(sinf(angle)*side,cosf(angle)*direction);};
        auto bridge=[&](float angle,float u){
            float t=std::clamp(u,0.f,1.f);
            V tip=armPoint(angle,1.f);
            V point=band(turn(angle),length*(t-1.f));
            return mix(tip+forearm*(length*t),point,step(0,.39f,t));
        };
        g.grid(around,rows,[&](float u,float v){
            float angle=tau*(u-.5f);
            int j=int(.5f+v*rows);
            if(j<=first)return armPoint(angle,float(j)/first);
            if(j<=first+rolls)return bridge(angle,float(j-first)/rolls);
            float t=float(j-first-rolls)/fingers;
            return palm(turn(angle),(1+6*t)/7.f);
        },[&](float u,float v,int x,int y){
            float angle=tau*(u-.5f);
            if(y<first)return dye(angle,(N-1)*(y+.5f)/first,x,y);
            float t=(y+.5f-first)/rolls;
            float y0=sat((y+.5f-first-rolls)/fingers);
            M tone=hand.tone(turn(angle),(1.f+6*y0)/7.f,x,y);
            if(t>=1.f)return tone;
            C color=dye(angle,N-1.f+t*2.41f,x,y).rgb;
            return M{mix(color,tone.rgb,step(.219f,1.f,t)),tone.kind};
        },.053f,true);
        if(quality>=2&&hand.grip<.71f){
            for(int j=0;j<2;j++)b.filament([&](float u){
                float angle=.766f+1.63f*u;
                float d=(-.00371f-.0037f*j-.00161f*sinf(pi*u)+.00043f*cosf(u*9.3f))*k;
                V p=band(angle,d);
                V n=safe(p-(a.wrist+forearm*d));
                return p+n*.000079f;
            },.000218f*k,.00007f*k,M{mix(hand.w.skin.rgb,C{147,77,52},.34f),hand.w.skin.kind},16);
        }
    }
};
} // namespace milo
