#pragma once
#include "api.h"

namespace blue {
// All blocking is in metres. The camera moves through a fixed water column.
// Elapsed time between cuts is left open. The speed of the body remains finite.
constexpr float begins[]  ={0,8,17,29,39,161};
constexpr int frames[]    ={192,216,288,240,264,408};
constexpr const char* names[]={"markings","still","below","weight","veil","breath"};
inline int shotID(const string& s){for(int i=0;i<6;i++)if(names[i]==s)return i;return -1;}
inline float soft(float x,float width){return .5f*(x+sqrtf(width*width+x*x));}
inline float ramp(float x,float k=.5f){return mix(x,sm(x),k);}
inline V bez(V a,V b,V c,V d,float t){return mix(mix(mix(a,b,t),mix(b,c,t),t),mix(mix(b,c,t),mix(c,d,t),t),t);}
inline V bend3(V a,V b,V c,float t){return mix(mix(a,b,t),mix(b,c,t),t);}
inline V sunInWater(int shot){
    if(shot==BREATH)return un(V(-.228f,.806f,.548f));
    if(shot==WEIGHT)return un(V(-.66f,.743f,-.165f));
    if(shot==STILL)return un(V(.207f,.778f,-.592f));
    return un(V(.318f,.86f,-.401f));
}
inline cetus::Pose drifter(int shot,float t,float s){
    cetus::Pose p;p.s=s;
    if(shot<=BELOW){
        float b=ss(15.5f,30.f,s),u=soft(s-18.66f,1.51f);
        p.root=V(.021f*s+.073f*sinf(.82f*s),-1.575f+.079f*sinf(1.077f*s-.61f)-.0106f*s-.758f*u,.046f*s+.118f*cosf(.73f*s));
        p.roll=.079f+.086f*sinf(.458f*s-.96f)+.57f*b-.17f*ss(4,11,s)*ss(20,13,s);
        p.yaw=.026f*sinf(.329f*s+.3f)-.118f*b;
        p.pitch=.017f+.027f*sinf(.70f*s+.4f)-.194f*b;
        p.twist=-.039f;
    }else if(shot==WEIGHT){
        p.root=V(1.03f*t,-21.5f-10.25f*t,1.78f*t);
        p.roll=.674f+.882f*ramp(t,.32f);
        p.yaw=-.168f-.332f*t;
        p.pitch=-.21f-.254f*t;
        p.tailLift=.34f*t;
    }else if(shot==VEIL){
        p.root=V(.81f*t,3.04f-10.66f*t,-1.34f*t);
        p.roll=1.804f+.498f*t;
        p.yaw=-.316f-.12f*t;
        p.pitch=-.399f+.197f*t;
        p.tailLift=.34f-.4f*t;
    }
    return p;
}
inline cetus::Pose swimmer(float s,bool young){
    float a=s-161, t=a/17, u=ss(0,1,t), reach=ss(8.8f,16.2f,a);
    cetus::Pose p;p.mode=young?cetus::CALF:cetus::MOTHER;p.scale=young?.375f:1;
    p.s=s;p.phase=young?.87f:.11f;
    p.root=V(-1.184f*a,-6.73f+1.05f*t+4.77f*ss(.16f,1.03f,t),-.571f*a+2.27f*sinf(.218f*a));
    p.yaw=.084f+.57f*ss(.018f,.946f,t);
    p.pitch=.065f+.285f*ss(.11f,.63f,t)-.254f*ss(.69f,.99f,t);
    p.roll=-.24f+.51f*ss(0,.71f,t)-.21f*reach+.08f*sinf(.61f*a);
    if(young){
        V q=p.root+p.axis(V(-1.81f-2.23f*reach,1.96f-.8f*reach,-.29f-3.70f*ss(6.997f,11.78f,a)));
        p.root=q+V(.17f*cosf(.971f*a),.13f*sinf(1.153f*a),.18f*cosf(1.367f*a));
        // Keep the calf's near appendages clear of the broad adult back
        // as it crosses the shelter of the mother's wake.
        float t1=gaussian((s-163.16f)/1.32f),t2=gaussian((s-170.14f)/1.37f);
        p.root+=p.axis(V(0,.198f*t1+.231f*t2,-.121f*t2));
        p.pitch+=.118f*sinf(.66f*a)-.05f*u;
        p.tailSide=.90f*ss(176.25f,178.f,s);
        p.tailLift=-.518f*ss(15.76f,17.09f,a);
        p.roll+=.216f*sinf(.78f*a+.607f)+.337f*reach;
        p.yaw+=.179f*cosf(.56f*a+.53f);
        float crest=-.142f+.207f*ss(13.49f,14.8f,a)+.085f*cosf(1.556f*a-.8f);
        p.root.y-=soft(p.blow().y-crest,.18f);
    }
    // A small change of trim brings the blowholes through the moving
    // surface on the two breaths. Rotate about the lumbar vertebrae,
    // leaving the reach of the tail and the final coasting pose intact.
    float at=young?175.41f:174.52f;
    float d=ss(at-.93f,at+.079f,s)*ss(at+1.51f,at+.374f,s);
    if(d>0){
        V pivot=p.spine(4.61f);
        p.pitch+=(young?.0825f:.0161f)*d;
        p.root+=pivot-p.spine(4.61f);
    }
    return p;
}
inline Stage stage(int shot,int w,int h,float t){
    float d=(frames[shot]-1)/24.f,l=t*d,s=begins[shot]+l;
    cetus::Pose p=shot==BREATH?swimmer(s,false):drifter(shot,t,s);
    V eye,look,up=Y;
    float lens=.7f,roll=0,focus=0,iris=.0062f;
    float a=ramp(t,.44f);
    if(shot==MARKINGS){
        // Keep skimming along the barnacle-encrusted leading edge, then
        // let it pass off our right shoulder as we slip beneath the wing.
        float b=ss(.24f,1,t),e=ss(.56f,1.05f,t);
        float span=.555f+.406f*a-.015f*e;

        V rim=un(p.fin(-1,span,.75f)-p.fin(-1,span,.15f));

        V outward=un(p.fin(-1,span+.023f,.86f)-p.fin(-1,span-.023f,.86f));
        V lift=un(cross(rim,outward));
        // The operator follows a fair curve along the wing. Individual
        // tubercles move past the lens without pulling it out of line.
        outward=un(cross(lift,rim));
        float width=(1.014f-.137f*span)*sqrtf(1-span*span);
        V anchor=p.fin(-1,span,0,0)+rim*(cetus::bumps(span)+.08f*width-.115f*ss(.96f,.51f,span))+lift*(.053f*width);
        eye=anchor-rim*(.638f+.296f*b)+outward*(.184f+.626f*b)+lift*(.063f+.074f*sinf(.864f*l)-.606f*e);
        look=anchor+rim*(.042f+.026f*sinf(.81f*l)) - outward*(.126f+.624f*b) +lift*(.047f+.113f*b-.887f*e+.187f*ss(.12f,.51f,t)*ss(.735f,.56f,t));
        look+=V(-.93f,-1.08f,.76f)*ss(.64f,1.06f,t);
        roll=mix(.139f,-.332f,b)+.038f*sinf(.74f*l);
        lens=.652f-.127f*b;iris=.0038f;
        focus=len(anchor-eye)-.081f+.208f*b;
    }else if(shot==STILL){
        float f=ramp(t,.78f);
        V pupil=p.eye();
        V n=p.axis(-Z);
        eye=pupil+n*mix(3.71f,1.193f,f)+X*mix(-2.36f,-.378f,f)+Y*(.264f*cosf(.421f*l)-.264f-.065f*f);
        look=mix(p.jaw(-1,.575f),pupil+X*.039f,f);
        look.y+=.05f+.067f*cosf(.527f*l+.79f);
        lens=.8f+.158f*f;roll=.082f*sinf(.438f*l+.43f)-.036f;
        focus=len(eye-mix(p.jaw(-1,.718f),pupil,ss(0,.68f,t)));
        iris=.0083f;
    }else if(shot==BELOW){
        up=-Z;
        V head=p.spine(0);
        float right=ss(.171f,.791f,t),e=ss(.58f,1.14f,t);
        eye=V(-3.73f+10.76f*right+3.38f*e,-12.736f+.87f*a-1.64f*e,9.875f-7.91f*ss(.026f,.687f,t)-2.93f*e);
        look=mix(head+Z*.14f,p.fluke(-1,.212f,.385f),ss(.21f,.766f,t));
        look+=V(.37f+.407f*sinf(.58f*l),0,-.18f+.375f*sinf(.47f*l));
        roll=-.203f+.474f*ss(0,1,t)+.183f*e;
        lens=.698f-.099f*a;iris=.013f;
    }else if(shot==WEIGHT){
        eye=V(-2.23f+6.85f*t,-25.53f-4.05f*t,-15.94f-3.8f*a);
        look=p.root+V(.73f-.69f*a,-.82f+2.54f*a,-.08f);
        roll=-.116f+.092f*a;lens=.771f-.083f*a;
        iris=.018f;
    }else if(shot==VEIL){
        // The origin here is a small patch of deep water lit from our port.
        // A great pale lobe enters the pool of light just beyond a medusa.
        eye=V(7.48f+.246f*t,.18f-.315f*t,-5.41f+.531f*t);
        look=eye+un(V(-.41f+.053f*t,.33f-.712f*t,1))*4.17f;
        roll=-.16f+.26f*t;lens=.69f+.054f*t;iris=.00115f;
        focus=mix(.31f,.162f,a);
    }else{
        // Match the reach of the buried fin, then fall back into open water.
        up=-Z;
        V q=p.fin(1,.381f,.39f,-1);
        float b=ss(.008f,.709f,t),e=ss(.466f,1.031f,t);
        V start=q+V(-.81f,-5.48f,-.006f);
        V finish=p.root+V(-2.57f+7.96f*e,-10.87f-.384f*e,3.09f-13.647f*e);
        eye=mix(start,finish,b);
        look=mix(q,p.spine(.14f)+V(.13f-.845f*e,-.18f+.59f*e,-.53f*e),b);
        roll=-.505f+.514f*b+.078f*e;
        up=un(mix(-Z,Y,ss(.43f,.924f,t)));
        lens=.683f-.15f*b+.147f*e;iris=.0114f;
    }
    V v=un(look-eye),side=un(cross(up,v)),y=un(cross(v,side));
    float drift=(shot==MARKINGS?.17f:shot==STILL?.56f:shot==VEIL?.3f:1);
    V lag=(side*(.044f*sinf(.965f*s)+.016f*sinf(1.553f*s+.282f))+
           y*(.078f*cosf(.84f*s+.681f)+.029f*cosf(1.471f*s)))*drift;
    eye+=lag;
    look+=lag*.61f+(side*(.007f*sinf(1.08f*s-.311f))+y*(.006f*sinf(1.57f*s+.763f)))*len(look-eye);
    roll+=.013f*sinf(1.23f*s-.92f)+.007f*sinf(.669f*s+1.84f);
    Camera c(w,h,eye,look,lens,roll,.5f,up);
    if(focus>0)c.focus=focus;
    c.iris=iris;Stage g(c,s,shot,t);g.whales.push_back(p);
    if(shot==BREATH)g.whales.push_back(swimmer(s,true));
    return g;
}
}
