#pragma once
#include "../base.h"
#include "atlas.h"

namespace cetus {
enum Mode:int { FALLEN, MOTHER, CALF, BED };
struct Section {
    V p,along,up,across;
    V at(float y,float z)const{return p+up*y+across*z;}
};
inline constexpr float knuckles[11]={.313f,.398f,.478f,.557f,.635f,.706f,.767f,.826f,.881f,.928f,.967f};
inline constexpr float heights[11]={.133f,.089f,.111f,.161f,.114f,.099f,.086f,.083f,.072f,.057f,.039f};
inline float bell(float x){return expf(-x*x);}
struct Pose {
    // Neutral atlas, in metres. Nose left, dorsum up, near side -Z.
    // Rotate about local X (positive brings -Z up), then about -Z
    // (positive raises the nose), then -Y (positive sends tail into +Z).
    V root=0;
    float s=0,scale=1,yaw=0,pitch=0,roll=0;
    Mode mode=FALLEN;
    float nearLift=0,farLift=0,sweep=0,twist=0;
    float tailLift=0,tailSide=0,phase=0,loss=0;
    float (*floor)(float x,float z)=nullptr;
    bool live()const{return mode==MOTHER||mode==CALF;}
    V axis(V a)const{
        float c=cosf(roll),d=sinf(roll);
        float y=c*a.y-d*a.z,z=d*a.y+c*a.z;
        c=cosf(pitch);d=sinf(pitch);
        float x=a.x*c+y*d;
        y=y*c-a.x*d;
        c=cosf(yaw);d=sinf(yaw);
        return {x*c-z*d,y,x*d+z*c};
    }
    V world(V a)const{return root+axis(a)*scale;}
    V local(V p)const{
        V d=(p-root)/scale;
        return {dot(d,axis(X)),dot(d,axis(Y)),dot(d,axis(Z))};
    }
    float settle()const{return mode==BED?ss(54.53f,57.13f,s):0.f;}
    float beat()const{
        float t=s-161.f;
        return (mode==CALF?2.11f:1.396f)*t+phase+
            (mode==CALF?1.12f:.24f)+.248f*sinf(.71f*t);
    }
    // The calf makes one extra, quick stroke as it clears the flank.
    // The mother glides for part of the recovery. Keep the balancing
    // motions of the head and the pectorals on their longer cycle.
    float stroke(float beat)const{
        if(mode!=CALF)return beat;
        float surge=ss(171.25f,176.7f,s);
        return beat+TAU*(surge-(surge>.5f?1.f:0.f));
    }
    float drive()const{
        if(mode==CALF)return 1-.127f*ss(171.25f,173.13f,s)*ss(176.7f,175.31f,s);
        return 1-.494f*ss(172.053f,173.91f,s)*ss(176.67f,174.935f,s);
    }
    V centre(float x)const{
        float a=sat((x-.24f)/5.52f),e=a*a*(1.48f-.48f*a);
        float p=sat((-x-1.21f)/5.79f);
        float head=p*p*(1.65f-.65f*p);
        float y,z;
        if(live()){
            float b=beat();
            float power=mode==CALF?1.17f:1.285f;
            y=power*e*drive()*sinf(stroke(b)-1.59f*a)-.131f*head*sinf(b+.16f);
            z=.172f*e*sinf(.56f*b-1.13f*a)+.067f*head*cosf(.79f*b);
        }else{
            float land=settle();
            float t=min(s,58.f);
            float lag=ss(15.7f,28.4f,t);
            y=e*mix(-.26f+.137f*sinf(.451f*t-.85f*a)+.724f*lag,-.814f,land);
            z=e*mix(.218f+.217f*sinf(.172f*t-.73f*a),.246f,land);
            y-=head*mix(.096f,.187f,land);
            z-=head*.061f;
        }
        y+=tailLift*e;z+=tailSide*e;
        if(mode==CALF){
            // The short stroke at the surface rolls the near lobe through
            // the swell. Soften it on recovery without lowering the head.
            y-=e*1.04f*ss(176.11f,176.837f,s)*ss(177.713f,176.894f,s);
        }
        float drag=e*(.105f*(y*y+z*z)+.030f*a);
        return V(x-drag,y,z);
    }
    V spine(float x)const{return world(centre(x));}
    Section section(float x)const{
        V t=un(centre(x+.013f)-centre(x-.013f));
        V d=un(cross(t,Y));
        return {spine(x),axis(t)*scale,axis(cross(d,t))*scale,axis(d)*scale};
    }
    float rake()const{
        return live()?.358f*(.226f+.774f*drive())*cosf(stroke(beat())-1.45f):-.092f+.087f*sinf(.44f*min(s,58.f));
    }
    // Follow the base of the flexing flukes past the last full vertebra.
    // Motion of the skin at the fork must not depart from the lobes when
    // the trailing edge changes its angle of attack during a stroke.
    Section stock(float x)const{
        Section original=section(x);
        if(x<=5.326f)return original;
        constexpr float pivot=5.62f;
        Section f=section(pivot);
        float bend=rake();
        V a=f.along*cosf(bend)-f.up*sinf(bend);
        V b=f.along*sinf(bend)+f.up*cosf(bend);
        float weight=ss(5.326f,5.797f,x);
        return {mix(original.p,f.p+a*(x-pivot),weight),mix(original.along,a,weight),
            mix(original.up,b,weight),mix(original.across,f.across,weight)};
    }
    V bend(V v)const{return stock(v.x).at(v.y,v.z);}
    V land(V p,float depth=.072f)const{
        if(!floor||mode!=BED)return p;
        float base=floor(p.x,p.z)-depth;
        if(p.y<base+.094f)p.y=base+.094f*expf((p.y-base)/.094f-1.f);
        return p;
    }
    V hidePoint(float x,V q)const{
        if(mode!=BED||!floor)return q;
        if(loss>.324f){
            float tail=ss(.11f,1.83f,x);
            float skull=ss(-2.37f,-3.54f,x);
            float shed=tail*ss(.346f,.947f,loss)+skull*ss(.531f,.988f,loss);
            if(shed>.0001f){
                float base=floor(q.x,q.z);
                q.y=mix(q.y,base+.093f+.043f*skull,shed);
            }
        }
        return land(q);
    }
    V skin(float x,float a,int side=-1)const{
        return hidePoint(x,bend(skinLocal(profile(x),a,side,loss,mode==CALF)));
    }
    float margin(float x,float a,int side)const{
        if(loss<=.066f)return 1.f;
        float gate;
        skinLocal(profile(x),a,side,loss,false,&gate);
        return gate;
    }
    float roof(float worldX,float worldZ)const;
    float distance(V worldPoint)const;
    V normal(V worldPoint)const;
    V eye(int side=-1)const{
        Breadth b=profile(-3.072f);
        return skin(b.x,skinArc(b,.047f),side)+section(b.x).across*(side*.033f);
    }
    V jaw(int side,float u,bool upper=true)const{
        Breadth b=profile(mix(-6.982f,-3.213f,u));
        return skin(b.x,skinArc(b,b.line+(upper?.038f:-.052f)),side);
    }
    V fin(int side,float span,float chord=.5f,float face=0.f)const;
    V fluke(int side,float span,float chord=.5f,float face=0.f)const;
    V cover(int side,float t,float u,float face,bool tail=false)const{
        V q=tail?fluke(side,t,u,face):fin(side,t,u,face);
        if(loss<.298f||!floor||mode!=BED)return q;
        float k=ss(.311f,.963f,loss);
        float attrition=ss(.437f,.927f,loss);
        V centre=tail?fluke(side,t,.41f,0):fin(side,t,.381f,0);
        V v=mix(q,centre,attrition*(tail?.61f:.521f));
        if(!tail){
            v.x+=k*.076f*sinf(5.7f*t+1.11f)*t;
            v.z+=k*side*.051f*t;
            float reach=ss(.243f,.481f,loss)*ss(.157f,.0f,t);
            v=mix(v,centre,.817f*reach);
            v+=axis(V(-.087f,.113f,-side*.361f))*reach;
        }
        float shelf=tail?.028f:.043f+.101f*ss(.513f,.012f,t)
                        +.021f*sinf(4.6f*t+u)+.023f*(u-.41f);
        float dirt=floor(v.x,v.z);
        v.y=mix(v.y,dirt+shelf,k);
        float under=ss(.539f,.843f,loss);
        v.y=mix(v.y,dirt+.004f+.006f*sinf(4.73f*t),under);
        return land(v,.052f);
    }
    V notch()const{return fluke(-1,.713f,1.f);}
    V fork()const{return fluke(-1,0.f,1.f);}
    V nose()const{return section(-7).at(.191f,0);}
    V blow(int side=-1)const{return section(-4.18f).at(.926f,.099f*side);}
};
inline float bumps(float t){
    float r=0;
    for(int i=0;i<11;i++){
        float a=(t-knuckles[i])/(.0253f-i*.00118f);
        if(abs(a)<2.92f)r+=heights[i]*bell(a);
    }
    return r;
}
inline V Pose::fin(int side,float t,float u,float face)const{
    float k=side<0?-1.f:1.f;
    float extension=mode==CALF?3.79f:4.31f;
    float rest=settle();
    float s0=min(s,58.f);
    float down=ss(15.13f,23.68f,s0);
    float reach=live()?.462f-.144f*cosf(beat()*.51f+.42f*k):
            mix(.331f+.042f*k+.049f*sinf(.351f*s0-k),.426f,rest);
    float lift=live()?-.206f+.269f*sinf(beat()*.53f-.47f*k-.39f*t):
            mix(-.102f+.172f*k+.097f*sinf(.46f*s0-.41f*k-.82f*t)+down*.161f,-.204f,rest);
    if(mode==BED){
        float trailing=ss(54.78f,57.36f,s);
        lift=side<0?mix(.081f,-.117f,trailing):mix(-.116f,-.338f,ss(54.44f,56.47f,s));
        reach=.411f+.019f*k;
    }
    lift+=side<0?nearLift:farLift;reach+=sweep;
    if(mode==CALF&&side<0)lift-=.416f*ss(176.72f,177.932f,s);
    V d=X*sinf(reach)+Z*(k*cosf(reach));
    V width=X*cosf(reach)-Z*(k*sinf(reach));
    V along=d*cosf(lift)+Y*sinf(lift);
    V up=Y*cosf(lift)-d*sinf(lift);
    float torsion=twist-.204f+.318f*t+.129f*k+
        (live()?.164f*sinf(beat()*.53f-1.15f*t):.115f*sinf(.327f*s0-1.37f*t+k)*(1-rest));
    V c=width*cosf(torsion)+up*sinf(torsion);
    V n=up*cosf(torsion)-width*sinf(torsion);
    float flex=(live()?.29f*sinf(.49f*beat()-1.6f*t-k*.51f):
                    (-.177f+.136f*sinf(.53f*s0-1.88f*t+.92f*k))*(1-rest))*t*t;
    V anchor(-2.096f,-.188f,k*.928f);
    V centre=anchor+along*(extension*t)+width*(.476f*t*t*t-.069f*t)+up*(flex+.096f*sinf(PI*t));
    float thick=sqrtf(max(.0f,1.f-t*t));
    float breadth=(.842f+.172f*ss(.025f,.369f,t)-.137f*t)*thick;
    float lump=bumps(t);
    float worn=ss(.184f,.39f,t)*thick*(.011f*sinf(81.3f*t+1.24f*k)+.008f*sinf(128.f*t-1.3f));
    float e=(u-.431f)*breadth-lump*(1-u)+worn*u;
    float profile=sqrtf(max(0.f,u*(1-u)))*(.306f-.187f*u);
    float height=((breadth+lump)*profile+.044f*bell(t*6.2f)*sinf(PI*u))*face;
    return land(world(centre+c*e+n*height),.052f);
}
inline V Pose::fluke(int side,float t,float u,float face)const{
    float k=side<0?-1.f:1.f;
    float extent=mode==CALF?2.288f:2.464f;
    float span=extent*t;
    float lead=5.374f+1.743f*powf(t,1.926f);
    float rip=(.021f*sinf(77.f*t+1.17f*k)+.0112f*sinf(t*114.f+.83f*k)+
              .014f*sinf(49.f*t))*ss(.045f,.192f,t)*ss(1,.91f,t);
    float trailing=6.601f+.436f*(1-expf(-t*19.f))-.152f*ss(.136f,.683f,t)
                    +.232f*ss(.675f,1,t)+rip;
    if(mode!=MOTHER&&mode!=CALF&&side<0)
        trailing-=.214f*bell((t-.713f)/.029f)+.061f*bell((t-.742f)/.055f);
    float x=mix(lead,trailing,u);
    float pivot=5.62f;
    Section f=section(pivot);
    float bend=rake();
    float height=sqrtf(max(.0f,u*(1-u)))*(.263f-.194f*u)*(trailing-lead);
    float curve=.074f*sinf(PI*t)-.147f*t*t+.106f*k*t
            +(live()?.124f*drive()*cosf(stroke(beat())-.653f*t)*t*t:.041f*sinf(11.72f*t+1.46f*k)*t);
    float chord=x-pivot;
    V out=f.p+f.along*(chord*cosf(bend))-f.up*(chord*sinf(bend))+
                 f.across*(span*k)+f.up*(height*face+curve);
    return land(out);
}
}

#include "queries.h"
