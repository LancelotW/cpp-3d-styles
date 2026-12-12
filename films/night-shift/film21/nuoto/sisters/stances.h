#pragma once
#include "ceremony.h"
#include "../milo/milo.h"

// Blocking on the far side of the pool. The little handoff between the
// eyes and the chin is earlier than the hands. Once the wet pair arrives
// both girls transfer their weight to the foot nearer the water.
namespace sisters {
using stage::V;using stage::X;using stage::Y;using stage::Z;
using stage::M;using stage::C;using stage::Cue;
using stage::len;using stage::dot;using stage::cross;using stage::mix;using stage::unit;
using milo::Pose;using milo::Basis;using milo::Arm;using milo::place;
using milo::rad;using milo::pi;using milo::side;using milo::sq;
using milo::project;using milo::safe;using milo::blend;using milo::sat;using milo::hump;
using ceremony::ease;using ceremony::hold;using ceremony::arc;using ceremony::bell;
using std::min;using std::max;using std::abs;
using ceremony::Chart;

struct Sister {
    const Cue& c;
    Chart h;
    bool dad;
    Pose p;
    float t,u,signal,exchange,check,effort,notice,settle,poise;
    V lip;                             // actual front edge of the upper lip
    float backOfNeck=0;
    explicit Sister(const Cue& cue,int j):c(cue),h(ceremony::chart(cue.t,j)),dad(j==0),t(c.t),u(h.u){
        p.who=j;p.t=t;
        float sync=t-(dad?0.f:.104167f);
        signal=hold(105.676f,106.016f,106.33f,107.15f,sync);
        exchange=hold(104.856f,105.052f,105.364f,105.6f,sync);
        check=dad?hold(110.771f,111.427f,113.3f,113.775f,t):0;
        effort=dad?hold(111.46f,112.42f,112.79f,113.05f,t):0;
        notice=dad?hold(114.75f,115.165f,115.64f,116.33f,t):hold(110.70f,111.38f,115.19f,115.87f,t);
        settle=dad?ease(113.47f,114.17f,t):ease(115.31f,116.04f,t);
        poise=ease(106.537f,108.28f,t);
        stance();
        expression();
        kiss();
    }
    // A small recovery of balance follows the catch. Times refer to the
    // approaching swimmer. The nearer girl steps first, the elder waits
    // until the descending knee is committed. Upper and lower body resolve
    // on separate beats. The contact chart still belongs to both actors.
    float footTime()const{return t-(dad?107.882f:107.619f);}
    float advancing(float dt=0.f)const{
        return ease(.008f,.594f,footTime()-dt);
    }
    float catchAt(float dt=0.f)const{
        float x=t-dt;
        return dad?bell(x,108.788f,.292f)-.27f*bell(x,109.181f,.251f):
                   bell(x,108.445f,.251f)+.65f*bell(x,109.128f,.237f);
    }
    float chuckle(float dt=0.f)const{
        float x=t-dt;
        if(dad)return bell(x,113.584f,.105f)-.47f*bell(x,113.742f,.125f)+
                         .42f*bell(x,114.948f,.127f)+.25f*bell(x,115.186f,.106f);
        return .58f*bell(x,111.303f,.135f)+bell(x,114.643f,.153f)+.61f*bell(x,114.916f,.137f);
    }
    void stance(){
        auto&m=p.m();
        float breathe=sinf(t*3.54f+h.girl);
        float lead=dad?1.f:-1.f;
        float step=advancing(), pass=hump(step);
        float prepare=hold(-.482f,-.134f,.197f,.573f,footTime());
        float rise=bell(footTime(),.623f,.233f);
        float pressure=catchAt(),wake=catchAt(.121f),mirth=chuckle();
        float unlock=hold(106.356f,106.83f,107.123f,107.856f,t-(dad?.041f:0.f));
        float answer=dad?0.f:hold(108.9f,109.40f,109.922f,110.89f,t);
        float rock=dad?hold(111.134f,111.702f,112.355f,113.068f,t):hold(110.408f,111.7f,114.88f,115.84f,t);
        float shift=(dad?.66f:1.f)*hold(115.2f,115.86f,116.44f,117.366f,t);
        float bridge=1-ease(.07f,.69f,h.bow);
        float leanIn=(dad?.011f:.020f)*pressure+.012f*rise;
        float hipLead=.031f*prepare+.016f*unlock;
        // Absorb the approach in the hip, not in the lengths of the legs.
        V chest=h.girlShoulder+V{.045f*check-.009f*h.rebound,.0074f*signal-.006f*pass,
                                  .003f*breathe-.007f*h.squeeze};
        if(!dad)chest+=V{-.076f,-.040f,-.069f}*settle;
        chest+=V{lead*(-.022f*prepare-.010f*unlock+.015f*rise-.011f*pressure)+
                    (dad?.009f:-.016f)*rock-.007f*shift,
                 -.011f*prepare-.007f*unlock-.011f*pass-(dad?.016f:.026f)*pressure
                    +.004f*wake-.008f*rock-.012f*shift+.008f*mirth,
                  -.003f*unlock+.010f*prepare-leanIn+.014f*rock-.005f*mirth}*bridge;
        chest.y-=.008f*answer;
        float dx=lead*(-.031f*pass+.013f*step-hipLead+.010f*rise-.012f*wake)+
                 .018f*check+(dad?.024f:-.021f)*settle+.003f*breathe+
                 (dad?.011f:-.018f)*rock-.008f*shift;
        float dz=.011f*poise+.028f*step+.022f*h.bow+.027f*settle+
                 .021f*pressure-.009f*prepare-.006f*rock+.006f*shift;
        V hip=h.base+V{dx,m.hip,-dz};
        float yaw=-90.f+lead*(1.12f-5.23f*pass-2.56f*step)+2.5f*settle;
        float roll=-lead*(1.74f*pass+.40f*step)+.24f*breathe;
        yaw+=lead*(3.18f*prepare-2.24f*rise-2.46f*pressure+2.31f*rock)-1.52f*shift;
        roll+=lead*(1.88f*prepare-1.43f*pressure+.99f*rock)+.48f*shift;
        p.hip=place(hip,yaw,-2.09f*step-.81f*poise-2.3f*pressure-.96f*rock,roll);
        float d=m.shoulder-m.hip;
        float spine=sqrtf(max(.06f,sq(d)-sq(chest.x-hip.x)-sq(chest.z-hip.z)));
        float height=chest.y-spine-.003f*h.squeeze;
        Basis feet[2];float loads[2];
        for(int i=0;i<2;++i){
            float s=side(i);bool moves=s==lead;
            float send=moves?step:0,air=moves?pass:0;
            float splay=5.8f+2.9f*send+1.82f*s*lead;
            V anchor=h.base+V{s*(m.halfHip+.010f+.023f*send+.014f*air),(.034f+.006f*send)*air,
                                    -.0105f*s*lead-(dad?.096f:.061f)*send};
            feet[i]=place(anchor,-90.f+s*splay,(-15.6f+25.6f*send)*air,2.45f*s*air);
            loads[i]=1-air;
            V off=feet[i](0,m.ankle,0)-p.hip.v(s*m.halfHip,0,0);
            float rise=sqrtf(max(.05f,sq(m.leg-.00139f)-sq(off.x-hip.x)-sq(off.z-hip.z)));
            height=min(height,off.y+rise);
        }
        p.hip.o.y=height;
        for(int i=0;i<2;i++){
            // As she bends for the little one the knees turn out and
            // straddle his. Both of her heels still tell us where the
            // weight is, and the hanging cloth has room between them.
            float turnout=dad?.053f:.079f+.123f*poise+.245f*pass+.261f*h.bow+.492f*settle;
            V pole=feet[i].f+X*(turnout*side(i));
            milo::standLeg(p,i,feet[i],pole,loads[i]);
        }
        float sweep=(h.farWing-h.nearWing)*15.f;
        float pitch=atan2f(chest.z-p.hip.o.z,max(.1f,chest.y-p.hip.o.y))/rad;
        float sway=atan2f(p.hip.o.x-chest.x,max(.1f,chest.y-p.hip.o.y))/rad;
        float chestYaw=-90+lead*(.74f-1.06f*step+3.71f*pass)+sweep+
            (dad?-6.61f*h.hug:8.15f*notice)-2.47f*check;
        float inclination=pitch*1.165f-.68f+.85f*signal-1.6f*h.squeeze;
        float slope=sway*.86f-.32f*lead-1.42f*check+.63f*signal+.56f*h.rebound;
        chestYaw+=lead*(-3.05f*prepare+2.37f*rise+4.18f*pressure-2.09f*rock)
                    +(dad?3.66f:-3.23f)*mirth+1.64f*shift;
        inclination+=-2.39f*wake+1.27f*mirth+(dad?-2.74f:1.42f)*rock-.81f*prepare;
        slope+=lead*(2.35f*prepare-3.27f*pressure-1.89f*wake+1.38f*unlock)+
               (dad?-2.41f:3.36f)*rock+1.17f*mirth+1.64f*shift;
        p.chest=place(chest,chestYaw,inclination,slope);
        float turn=(dad?-1.47f:2.84f)+(dad?-7.4f:7.9f)*exchange+
                   (dad?-11.83f:38.25f)*notice;
        float watch=dad?8.82f-19.3f*h.kneel:-7.3f-6.f*poise;
        float nod=-4.f*bell(t,dad?107.46f:107.87f,.144f);
        float tilt=watch+2.99f*signal+nod+.49f*breathe;
        float cant=(dad?-.94f:1.13f)*(1-h.bow)+1.14f*exchange;
        turn=blend(turn,dad?-.98f:.71f,h.bow);
        tilt=blend(tilt,dad?-34.f:-20.8f,h.bow);
        if(dad){
            turn+=-11.1f*check+13.8f*h.hug+4.71f*h.rebound;
            tilt+=-7.32f*check-2.84f*effort+7.6f*h.rebound-3.82f*h.hug;
            cant+=-9.13f*check-13.13f*h.hug+3.51f*h.rebound;
        }else{
            turn+=2.21f*h.wrap+14.44f*settle;
            tilt+=7.69f*notice-4.28f*settle;
            cant+=2.16f*notice+11.85f*settle;
        }
        // Follow the arm that gives way. There is a quick check of the
        // falling hem, then one upward breath of laughter before contact.
        float tails=dad?0.f:hold(107.06f,107.303f,107.48f,107.834f,t);
        float alive=1.f-.91f*settle;
        turn+=bridge*(lead*(2.32f*prepare-2.23f*wake)+4.97f*tails-2.8f*chuckle(-.04f))*alive;
        tilt+=bridge*(-2.84f*wake-4.17f*tails+.91f*unlock+3.57f*chuckle(.066f)-2.20f*shift)*alive;
        cant+=bridge*(lead*(-2.1f*prepare+3.53f*wake)+1.81f*chuckle(.071f)-2.06f*shift)*alive;
        milo::attachNeck(p,place({},-90+turn,tilt,cant));
    }
    void expression(){
        auto&a=p.act;
        // The girls are trying very hard to look like their father. The
        // second set of eyelids arrives a fraction too late to match.
        float roll=dad?0.f:.084f;
        float consider=hold(105.48f,105.84f,106.095f,106.75f,t-roll);
        float game=dad?ease(113.52f,114.11f,t):ease(109.77f,110.94f,t);
        float answer=dad?hold(112.61f,112.869f,113.168f,113.41f,t):.23f*notice;
        float glance=dad?hold(104.812f,104.966f,105.277f,105.50f,t):
                          hold(104.966f,105.14f,105.407f,105.57f,t);
        float eyesOver=dad?hold(114.62f,114.92f,115.62f,116.13f,t):
                           hold(110.56f,110.893f,115.12f,115.48f,t);
        V far=h.base+V{0,dad?1.69f:1.208f,-2.24f};
        V gaze=mix(far,h.eyes,ease(106.37f,106.936f,t));
        gaze=mix(gaze,h.crown,ease(-.98f,-.37f,u)*ease(.81f,.19f,u));
        gaze=mix(gaze,h.base+V{dad?-1.05f:1.11f,dad?1.378f:1.473f,-.46f},glance);
        gaze=mix(gaze,h.base+V{-.024f,.987f+.026f*h.reach,-.675f},check);
        gaze=mix(gaze,dad?V{9.301f,1.424f,8.279f}:V{10.77f,1.477f,8.088f},eyesOver);
        a.mark=p.head.local(gaze);
        // Follow at the edge of vision without trying to converge on a
        // neighbour who is almost square to the face. Her head turns too.
        a.fix=.94f-.79f*max(glance,.75f*eyesOver)-.18f*check;
        float dx=max(.072f,a.mark.z-.056f);
        a.across=std::clamp(atan2f(a.mark.x,dx)/.76f,-.67f,.67f);
        a.rise=std::clamp(atan2f(a.mark.y+.010f,dx)/.51f,-.69f,.69f);
        a.blink=max({bell(t,105.596f+roll,.061f),bell(t,107.237f+.44f*roll,.073f),
                     hold(-.347f,-.092f,.188f,.54f,u),bell(t,111.17f-.431f*roll,.078f),
                     bell(t,113.47f+.83f*roll,.079f),bell(t,115.782f+.855f*roll,.078f)});
        if(dad)a.blink=max({a.blink,hold(113.797f,114.086f,114.48f,114.87f,t),
                               hold(115.965f,116.308f,116.88f,117.46f,t)});
        else a.blink=max(a.blink,hold(115.68f,116.073f,116.522f,117.26f,t));
        a.uneven=.105f+.15f*glance+.21f*answer+.23f*game;
        a.ask=.012f+.168f*glance+.23f*answer+.244f*check-.215f*effort+.30f*h.rebound+.14f*notice;
        a.worry=.026f+.184f*check+.048f*effort;
        a.lower=.09f+.115f*consider+.201f*effort+.14f*game+.145f*h.squeeze;
        a.aperture=.967f-.059f*consider-.081f*effort+.062f*answer-.064f*game;
        a.breath=.29f+.126f*cosf(3.37f*t+.91f*h.girl)+.32f*effort+.18f*game;
        a.swallow=bell(t,dad?106.87f:105.97f,.15f);
        a.smile=.032f+.042f*exchange+.064f*poise+.093f*h.wrap+.274f*answer+.472f*game+
                 .14f*h.squeeze+.119f*notice-.16f*check-.087f*effort;
        a.smile*=1-.93f*h.bow;
        a.purse=.21f+.206f*consider+.771f*h.bow+.331f*effort-.174f*game;
        a.part=.021f+.073f*poise*(1-h.wrap)+.17f*h.rebound+.19f*game+.09f*notice;
        a.part*=1-h.bow;
        a.wet=.9f;a.relief=.13f*h.press+.63f*game+.16f*h.squeeze;
        float breaking=dad?hold(113.49f,113.884f,114.12f,114.767f,t):
                           hold(114.03f,114.852f,115.229f,115.875f,t);
        a.squint=.035f*consider+.14f*effort+.073f*game;
        a.tension=.34f*effort+.26f*h.rebound;
        a.inhale=.24f*hold(111.93f,112.64f,113.25f,113.59f,t)*(dad?1.f:.15f);
        float laugh=std::max(0.f,chuckle(-.037f));
        a.laugh=(dad?.254f:.327f)*breaking+.216f*laugh;
        a.jaw=.21f*breaking+.132f*h.rebound+.214f*laugh;
        a.smile+=.136f*chuckle(.08f);
        a.squint+=.203f*laugh;
        a.lower+=.083f*laugh;
        a.blink=max(a.blink,.59f*bell(t,dad?115.08f:114.773f,.091f));
        a.bite=.12f*consider+.23f*effort;
        a.browSide=(dad?-.78f:.52f)*max(glance,max(answer,check));
        a.grinSide=(dad?.43f:-.35f)*game;
        a.blinkSide=(dad?.26f:-.39f)*(1-h.press);
    }
    void kiss(){
        // Measure from the same carved upper lip that will be printed.
        // The residual is absorbed through the rib cage and the nape.
        milo::Maker model(c,p);milo::Bust face(model);
        lip=face.S(.48f,face.lips(.48f)+2.28f,.97f);
        V error=h.crown-lip;
        backOfNeck=len(error);
        float close=hold(-.328f,-.029f,.122f,.392f,u);
        // Approach on a shallow convex arc. Both the tip of the nose and
        // the point of the chin clear the cap before the lips arrive.
        float skim=dad?0.f:(.00494f*bell(u,-.18f,.096f)+.0039f*bell(u,.218f,.093f));
        V move=error*close+V{0,.78f,.61f}*skim;
        p.chest.o+=move*.71f;p.head.o+=move;lip+=move;
        // The wet rim beds a little into the upper lip under the kiss.
        float press=(dad?.00148f:.00018f)*h.press;
        p.head.o.y-=press;lip.y-=press;
        if(!dad&&settle>.25f)nestle(face);
        if(dad&&settle>0){
            // Her ear brushes his cheek. They lift their heads together
            // to listen for a moment, then the little squeeze returns.
            float first=.00529f*hold(113.995f,114.145f,114.258f,114.694f,t);
            float second=.0108f*ease(115.67f,116.424f,t);
            V pull=V{-.946f,-.121f,-.301f}*(first+second);
            p.chest.o+=pull*.43f;p.head.o+=pull;lip+=pull;
        }
    }
    void nestle(const milo::Bust& face){
        // From the side the cheek and jaw settle on a rubber hemisphere.
        // Slide the small residual back through the shoulder girdle. On
        // the last breath the two profiles stay together under gravity.
        Pose kid=milo::home(t);
        V axis=unit(V{-.86f,.34f,.24f}),radius=kid.m().cap;
        auto scale=[&](V w){return V{w.x/radius.x,w.y/radius.y,w.z/radius.z};};
        V n=scale(kid.head.local(kid.head.o+axis));
        float A=dot(n,n),distance=-.026f;
        for(float y=-109;y<=-17;y+=3.35f)for(float x=-6;x<=58;x+=3.5f){
            V q=scale(kid.head.local(face.S(x,y)));
            float b=dot(q,n),d=b*b-A*(dot(q,q)-.988f);
            if(d>0)distance=max(distance,(sqrtf(d)-b)/A);
        }
        float soft=ease(.39f,.85f,settle);
        float k=max(distance,min(0.f,distance)*.91f*soft);
        V off=axis*k;
        p.chest.o+=off*.57f;p.head.o+=off;lip+=off;
    }
};
} // namespace sisters
