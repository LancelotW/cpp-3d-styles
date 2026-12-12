#pragma once
#include "bridge.h"
#include "../stage/maestro/axis.h"
namespace loge {
using namespace stage;
using std::max;
using std::min;
using std::abs;
using maestro::Axis;
using maestro::Random;
using maestro::step;
using maestro::deg;
using maestro::sq;
using maestro::g;
using maestro::wave;
using maestro::clamp;
using maestro::spline;
using maestro::normalTo;
using maestro::polar;
using maestro::bez;
using maestro::lerp;
using maestro::noise;
using maestro::spin;
using maestro::bell;
using maestro::iq;
using maestro::pi;
using maestro::tau;
inline Mount mount(Axis a){return {a.p,a.x,a.y,a.z};}
inline float bump(float t,float a,float b,float c){return wave(a,b,b,c,t);}
inline float blink(float f,float at){return wave(at-1.97f,at-.27f,at+.37f,at+2.95f,f);}
inline float lag(float f,float at,float period,float damping){
    float t=max(0.f,f-at);
    return sinf(t*tau/period)*expf(-t/damping);
}
struct Act {
    Axis space,torso,head,offer;
    V sight;
    float watch=0;
    float frame,pose,macro;
    float guilty=0,wary=0,question=0,alarm=0,decide=0,proud=0,shame=0,relish=0;
    float brows[2]{},part=0,purse=0,cheek=0,lid=0,shut=0;
    float catchBreath=0,dip=0,lift=0,pearlSwing=0,hairDrag=0;
    bool far=false,solo=false;
    Clip clip;
    explicit Act(float frame,bool far=false,bool solo=false):frame(frame),
           pose(solo&&frame>82?frame:2*floorf(frame*.5f)),far(far),solo(solo),
           clip(far?Clip::Chance:solo?Clip::Solo:Clip::Who){
        if(far){
            V outward=unit(V{6.6f,0,-8.25f});
            space=Axis({6.60f,4.171f,-8.25f},unit(cross(Y,outward)),Y,-outward);
        }else space=Axis({0,1.10f,0},X,Y,-Z);
        if(far){recognition(pose);return;}
        if(solo){cadenza(pose);return;}
        float f=pose;
        // At first she hopes he means one of her neighbours. The eyes
        // move first. Her chin is still over the sugar when he finds her.
        macro=max(0.f,f);
        float lookAside=wave(12,18,22,28,f);
        float turn=wave(14,22,24,32,f);
        float startle=bump(f,22,30,41);
        float breathe=step(42,61,f);
        float gather=step(43,76,f);
        float right=wave(26,32,36,53,f);
        float beat=step(61,76,f);
        float last=bump(f,71,76,84);
        float onset=step(-1,7,f);
        dip=bump(f,38,44,56);
        alarm=startle;
        question=wave(16,26,36,49,f);
        guilty=1-step(37,55,f);
        wary=wave(-2,6,15,29,f);
        decide=step(44,64,f);
        proud=step(53,76,f);
        relish=.36f*step(70,80,f);
        shame=wave(23,34,39,53,f);
        catchBreath=.92f*g(f,30,5.12f)+.35f*breathe+.61f*gather+.16f*last;
        lift=gather;
        // The breathing mantle and the floating head have different
        // pivots. A bobble in the earring is the last thing to stop.
        float shrug=.0081f*startle+.0038f*turn-.0085f*dip+.0121f*gather;
        float yaw=-3.92f+2.55f*turn-.74f*startle+3.03f*gather;
        float forward=2.9f+2.73f*dip-4.8f*gather-1.84f*startle;
        float bank=-1.84f+1.53f*gather-.65f*turn;
        V centre{.013f-.009f*turn+.007f*dip-.0097f*gather,
                 .031f+shrug+.0021f*sinf(.105f*f),
                 -.278f-.012f*startle+.0071f*dip-.018f*gather};
        torso=Axis(centre,yaw,-forward,bank);
        float nod=-9.6f-.89f*onset+3.9f*startle-4.71f*dip+8.42f*gather+1.42f*last;
        float bearing=-6.13f+11.49f*turn-2.04f*right+2.14f*beat;
        float cock=-2.34f-5.76f*turn+3.62f*right-1.03f*dip+2.12f*gather;
        V socket=torso(.002f,.310f,.017f);
        Axis axis({},bearing,nod,cock);
        V centreHead=socket+axis.orient({.001f,.135f,.042f})+
                       V{-.0003f-.0027f*right,.005f*catchBreath-.0048f*dip,-.007f*startle};
        head=axis.at(centreHead);
        V maestro{-.738f,-2.412f,10.516f};
        V other{2.541f,.424f,2.872f};
        sight=mix(maestro,other,lookAside);
        // A downward glance at her gloves lasts scarcely longer than
        // the breath that she takes before accepting the invitation.
        watch=wave(38,43,46,51,f);
        float settle=step(74,80,f);
        brows[0]=.24f+.17f*onset+.54f*question+.32f*startle-.19f*dip-.14f*proud;
        brows[1]=.04f-.16f*wary+.57f*turn+.45f*startle+.27f*question+.05f*proud;
        shut=max({blink(f,10.f),blink(f,24.f),blink(f,42.f),.81f*blink(f,56.f)});
        lid=.26f+.11f*wary-.32f*startle-.17f*question+.10f*dip-.15f*decide+.17f*settle;
        purse=.73f+.17f*onset-.18f*turn-.16f*startle+.18f*shame-.59f*decide+.17f*settle;
        part=.036f+.74f*startle+.21f*question+.22f*bump(f,48,55,67);
        cheek=.03f+.32f*shame-.11f*startle+.225f*decide;
        hairDrag=.56f*lag(f,17,10,9.4f)-.391f*lag(f,28,10.6f,9.7f)+.36f*lag(f,45,12,6.2f)+.47f*lag(f,72,11,6.1f);
        pearlSwing=.86f*lag(f,17,12.4f,10.6f)-.91f*lag(f,27,12.3f,9.5f)+.49f*lag(f,42,13,10)+.62f*lag(f,71,13.8f,10.6f);
        float high=.244f-.0035f*onset-.0075f*dip+.016f*gather;
        // The angle is a reversal of the insert camera. The actual
        // tightening of the right ear comes from the insert mechanism.
        offer=Axis({.028f-.023f*gather,high,.052f-.0086f*gather-.009f*dip},
                   5.6f+3.74f*gather,-5.7f+2.53f*gather,2.3f-2.3f*gather);
    }

    // The insert solver gives us the centre of the wrapped sweet.
    // Ease between its direction and the distant mark. At
    // rest both glass pupils address one and the same point in space.
    void focus(V sweet){
        if(watch<=0)return;
        if(watch>=1){sight=sweet;return;}
        V eye=head(0,-.003f,.082f);
        float a=watch*len(sight-eye),b=(1-watch)*len(sweet-eye);
        sight=mix(sight,sweet,a/max(.00001f,a+b));
    }
    V shoulder(int side)const{
        return torso(side*.198f,.234f,-.013f+.011f*lift);
    }
    V elbow(int s,const Wrist& wrist)const{
        V a=shoulder(s);
        float flourish=solo&&s>0?step(95,106,pose):0;
        float plane=.43f+.16f*lift+.64f*flourish;
        V relax=torso.orient({s*plane,-1.f,-.09f});
        // Her elbow follows the hand round the crease at the wrist.
        // A short delay in opening the right elbow gives the other hand
        // room to pivot on the final rising flourish.
        V d=unit(wrist.centre-a);
        V first=normalTo(relax,d);
        V tilt=normalTo(wrist.axis,d);
        V pole=mix(first,tilt,.132f*lift+.263f*flourish);
        return iq(a,wrist.centre,pole,.252f,.222f);
    }
    // Over his shoulder an arc a few pixels high is everything. Her
    // first instinct is to lower the sweet. She looks up much too late.
    void recognition(float f){
        macro=82;
        float h=step(69,87,f),liftHead=step(71,85,f);
        float retreat=bump(f,75,84,96);
        float still=step(80,94,f);
        float gulp=bump(f,76,80,92);
        float eyes=step(68,74,f);
        guilty=1;wary=step(69,80,f);
        purse=.47f+.26f*wary;
        part=.47f*bump(f,73,79,88);
        cheek=.048f;shame=.43f*step(76,93,f);
        catchBreath=.68f*gulp+.28f*h;
        torso=Axis({-.003f+.016f*h,.0156f+.015f*h+.0061f*retreat,-.249f-.031f*h},
                   -4.3f-.9f*retreat,-8.63f+5.41f*h,-2.34f+.93f*h);
        Axis n({},5.7f-11.84f*liftHead,-24.66f+15.01f*liftHead+2.1f*retreat,-3.5f+.73f*h);
        head=n.at(torso(.002f,.310f,.017f)+n.orient({.001f,.135f,.042f})+
                  V{0,.005f*gulp,-.011f*retreat});
        offer=Axis({.009f-.015f*h,.215f-.021f*h-.006f*gulp,.032f-.014f*h},
                    3.8f+3.1f*still,-4.6f+1.4f*still,2.4f-1.76f*h);
        sight={-.312f,-2.59f,10.57f};watch=1-eyes;
        brows[0]=.1f+.59f*gulp+.17f*h;brows[1]=.02f+.41f*gulp;
        lid=.36f-.36f*gulp-.1f*h;shut=blink(f,74);
        pearlSwing=.64f*lag(f,78,13,10);
        hairDrag=.49f*lag(f,77,10,9);
    }

    // Six frames to cock her head, two clipped notes, one long ripping
    // downbeat. The forearms conduct. The chin plays the off-beat. By the
    // last three frames her eyes have already gone back to the maestro.
    void cadenza(float f){
        macro=f;
        float left=bump(f,81.8f,84,88.3f),right=bump(f,87.1f,90,94.3f);
        float forte=bump(f,92.35f,96,103.8f);
        float lean=wave(77,83,91,98,f);
        float rise=step(93.3f,102.5f,f);
        float snap=step(100,106,f);
        float flick=bump(f,94.1f,97.3f,101.2f);
        float stretch=wave(90,94.8f,99.5f,105.6f,f);
        float set=step(77,82.7f,f);
        float next=bump(f,102,108,113);
        float lead=bump(f,78,81.4f,84.15f);
        float recovery=lag(f,96.7f,7.9f,4.8f);
        float swing=-.74f*left+.93f*right-1.1f*forte+.62f*next;
        float accent=.63f*left+.84f*right+forte;
        catchBreath=.54f+.28f*lead-.24f*left+.1f*right+.43f*stretch-.29f*snap;
        lift=.91f+.09f*rise;
        proud=.67f-.11f*lean+.24f*snap;
        decide=1;
        relish=.93f*step(100.6f,106.7f,f);
        float bank=-.41f-1.16f*lean+1.91f*rise;
        torso=Axis({.012f-.018f*lean+.011f*swing+.008f*rise,
                    .038f-.0072f*lean-.0085f*forte+.0113f*rise+.0041f*lead,
                    -.274f+.0171f*lean-.0221f*rise+.0061f*accent},
                   -1.01f+2.6f*lean+2.33f*swing-3.4f*rise,
                   -1.54f-4.61f*lean-2.67f*forte+3.91f*rise,bank);
        float tip=-12.1f-6.4f*lean+3.1f*lead-2.29f*left-3.37f*right-8.1f*flick
                  +5.7f*rise+3.4f*snap+1.37f*recovery;
        float yaw=3.64f+2.61f*lean-3.13f*swing-7.73f*rise-3.32f*snap;
        float cock=-5.81f-2.6f*set+.77f*left+4.39f*right+14.21f*rise+2.97f*forte;
        Axis n({},yaw,tip,cock);
        head=n.at(torso(.002f,.310f,.017f)+n.orient({.001f,.135f,.042f})+
                  V{.0027f*swing,.003f*catchBreath-.004f*flick,-.004f*stretch});
        float high=.267f+.0156f*lead-.003f*left-.0051f*right-.012f*forte-.0171f*rise;
        offer=Axis({.008f+.006f*swing-.0074f*rise,high,.047f-.011f*lean+.0038f*rise},
                   7.3f+3.7f*rise,-6.7f+2.13f*rise,1.1f-6.17f*rise);
        sight={-.65f,-2.44f,10.56f};
        watch=1-step(100.68f,103.11f,f);
        brows[0]=-.16f-.31f*set-.17f*left-.33f*forte+.51f*rise+.62f*snap;
        brows[1]=-.02f+.17f*lead-.11f*set-.31f*right-.26f*forte+.18f*rise-.17f*snap;
        shut=.69f*blink(f,96.14f);lid=.12f+.093f*lean+.15f*flick-.16f*snap;
        purse=.59f+.26f*set+.14f*accent-.49f*rise-.13f*snap;
        part=.23f*(1-set)+.33f*lead+.021f*accent+.42f*flick-.17f*forte+.11f*snap;
        cheek=.11f-.091f*lean+.24f*accent+.32f*snap;
        pearlSwing=.78f*lag(f,82,11.97f,7.1f)-.79f*lag(f,88,11.83f,8.3f)
                   +1.26f*lag(f,94.1f,11.91f,12.1f)-.43f*lag(f,103,10.4f,10.6f);
        hairDrag=.64f*lag(f,81.7f,8.7f,6.4f)-.52f*lag(f,89,9.01f,6.8f)
                 +.91f*lag(f,95,10.1f,8.3f);
    }
};
}
