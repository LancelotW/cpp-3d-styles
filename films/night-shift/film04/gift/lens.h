#pragma once
#include "strike.h"
namespace gift {
inline V faceAt(const CrabPose& c){
    return c.p+Y*(.418f*c.D)+c.f()*(.204f*c.D);
}
inline V planted(const CrabPose& c,float s){
    auto p=faceAt(c);
    return p+Y*(.252f*effort(s)-.116f*pulse(s,79.72f,81.122f,82.35f,83.34f));
}
struct Shot{
    int j;float frame,s,t;
    Shot(int id,float f):j(id),frame(f),s((cuts[id].frame+f)/24.f),t(f/(cuts[id].count-1.f)){}
    Camera marks(int w,int h,const Blocking& b)const{
        auto& cap=b.shells[0];auto& shell=b.shells[1];
        auto& c=b.crabs[0];auto& d=b.crabs[1];
        V root=c.p,eyes=planted(c,s),little=faceAt(d),C=shellCenter(cap),S=shellCenter(shell);
        V at=0,eye=0,sharp=0;
        float lens=1.14f,iris=.113f,roll=0,a=sm(t);
        if(j==0){
            float track=ss(64.128f,65.885f,s);
            float find=ss(64.597f,65.609f,s);
            float swing=ss(67.723f,68.614f,s);
            float rack=pulse(s,65.275f,66.014f,67.746f,68.519f);
            eye=point(-2.021f-.519f*track+.808f*swing,
                       .978f+.444f*find-.184f*swing,-7.516f-5.748f*track);
            at=mix(mix(S,eyes,.566f),point(-.373f,1.018f,-2.611f),find);
            at.y=1.039f-.181f*find+.167f*swing;
            at=mix(at,eyes,.302f*swing);
            sharp=mix(eyes,little,rack);
            lens=1.384f-.274f*find+.065f*ss(65.902f,67.13f,s)+.084f*swing;
            iris=.127f+.136f*rack;
            roll=.018f-.036f*find+.017f*swing;
        }else if(j==1){
            float run=ss(69.567f,71.292f,s);
            float stop=pulse(s,68.436f,69.255f,69.558f,70.35f);
            V filter=mark(1.248f,-5.718f);
            at=mix(mix(S,eyes,.613f),filter,.096f*(1-run));
            at.y=.969f-.031f*stop+.066f*run;
            float reveal=ss(69.94f,71.241f,s);
            at+=away*(.201f+.341f*run);
            at=mix(at,point(-.267f,.735f,-.533f),reveal*.894f);
            float a=-.424f+1.459f*run;
            float radius=7.681f+3.21f*run;
            eye=at-(across*cosf(a)+away*sinf(a))*radius;
            eye.y=1.471f-.526f*stop+2.534f*run;
            sharp=mix(eyes,mix(C,little,.14f),.64f*reveal);iris=.118f-.044f*run;
            lens=1.514f+.294f*stop-.384f*run;
            roll=-.023f+.057f*run-.023f*pulse(s,69.738f,70.339f,70.636f,71.147f);
        }else if(j==2){
            float press=ss(71.738f,72.54f,s);
            float braceAgain=ss(73.036f,73.823f,s);
            float slip=gaussian((s-72.905f)*9.82f);
            V lip=seatOf(cap,s);
            at=mix(lip,eyes,.614f)+across*(.172f-.046f*press);
            at.y=.787f-.085f*slip+.099f*braceAgain;
            eye=point(.866f+1.144f*a,2.033f+.671f*press-.417f*slip+.57f*braceAgain,-7.481f+.728f*a);
            sharp=mix(eyes,lip,.261f+.693f*ss(71.79f,72.231f,s)-.541f*ss(73.619f,74.25f,s));
            lens=1.341f+.257f*press+.208f*braceAgain;
            iris=.092f-.032f*press;
            roll=.009f-.057f*a;
        }else if(j==3){
            float rollUp=ss(74.292f,75.283f,s),follow=ss(74.707f,75.584f,s),lean=ss(75.449f,76.26f,s);
            float jerk=gaussian((s-knock-.043f)*26.f)-.473f*gaussian((s-knock-.121f)*20.f);
            at=point(-.139f-1.989f*follow-.48f*lean,1.073f+.254f*rollUp-.263f*follow-.257f*lean+.081f*jerk,-.36f);
            eye=point(-.938f+.86f*a,2.739f-1.62f*rollUp+.927f*follow,-11.671f+1.88f*a);
            float snap=ss(74.63f,75.366f,s);
            sharp=mix(mix(eyes,seatOf(cap,s),.68f),impact(),snap);
            lens=1.18f+.085f*rollUp+.055f*follow+.323f*lean;
            iris=.084f+.087f*lean;
            roll=.021f-.049f*rollUp+.042f*follow-.011f*jerk;
        }else if(j==4){
            float low=ss(76.19f,77.646f,s);
            float lift=ss(rise-.084f,rise+.844f,s);
            float up=ss(79.292f,80.383f,s);
            V lip=flat(cap.p)+d.f()*1.242f;
            V look=mix(lip,little,lift);
            at=look+across*(.141f-.081f*low+.611f*up);
            at.y=.402f-.239f*low+.533f*lift+.039f*up;
            eye=point(-.489f-.993f*low-.211f*up,
                      .755f-.627f*low+.431f*lift+.21f*up,-6.84f+.949f*low-.643f*up);
            sharp=mix(lip+Y*.144f,little,lift);
            lens=1.741f+.594f*low-.805f*lift-.261f*up;
            roll=-.024f+.044f*low-.013f*lift;
            iris=.079f+.018f*lift;
        }else if(j==5){
            float lock=pulse(s,80.167f,81.489f,82.354f,83.546f);
            float go=ss(82.52f,83.963f,s);
            V both=mix(little,eyes,.47f);
            at=mix(both,point(-1.482f,.778f,-.901f),.41f*lock);
            at+=across*(.33f*go);at.y=.727f+.038f*lock+.199f*go;
            eye=point(-1.635f-.614f*t+.633f*go,1.296f-.39f*lock+.561f*go,-8.511f+.581f*lock-1.142f*go);
            sharp=mix(both,junction(s),.48f*lock);
            lens=1.573f+.302f*lock-.368f*go;
            iris=.077f-.029f*lock+.046f*go;
            roll=.015f-.037f*t;
        }else{
            float stop=ss(84.836f,86.191f,s),pair=ss(86.463f,88.432f,s);
            float leave=ss(88.511f,90.05f,s);
            V both=mix(mix(C,little,.579f),mix(S,eyes,.58f),.568f);
            at=both+across*(.381f+.531f*pair-.683f*leave);
            at.y=.94f+.104f*stop+.061f*pair;
            eye=at+across*(.906f+1.349f*stop+1.422f*pair)-away*(11.381f-.615f*stop-.942f*pair);
            // Dip below the brim as it catches, then hold on both faces.
            eye.y=1.288f+.202f*stop-.492f*pair+.171f*leave;
            sharp=mix(eyes,little,.298f+.408f*stop-.219f*pair);
            iris=.096f-.027f*stop+.015f*pair;
            lens=1.218f-.09f*stop+.269f*pair-.096f*leave;
            roll=.019f-.042f*stop+.028f*pair;
        }
        V f=un(at-eye),r=un(cross(Y,f)),u=un(cross(f,r));
        float x=.00134f*sinf(1.331f*s+.317f)+.000614f*sinf(4.247f*s)+.00041f*(noise(s*5.77f,3)-.5f);
        float y=.0011f*sinf(1.59f*s)+.000413f*sinf(3.828f*s)+.000381f*(noise(s*7.119f,127)-.5f);
        at+=(r*x+u*y)*(len(at-eye)/lens);
        Camera cam(w,h,eye,at,lens,roll);
        cam.focus=max(.13f,dot(sharp-eye,cam.f));cam.iris=iris;
        return cam;
    }
    Camera lens(int w,int h,const Blocking& b)const{
        Camera cam=marks(w,h,b);
        if(j==3||j==4)return cam;
        // A human follow has a little inertia. Focus is pulled at the exact
        // instant of exposure, while the heavy glass trails the performer.
        V pos=cam.p*.29f,dir=cam.f*.29f,u=cam.u*.29f;
        for(int i:{-4,-2,2,4}){
            float a=i<0?(i==-4?.175f:.266f):(i==4?.103f:.166f);
            Shot side(j,clip(frame+i,0.f,cuts[j].count-1.f));
            Camera other=side.marks(w,h,giftBlock(side.s));
            pos+=other.p*a;dir+=other.f*a;u+=other.u*a;
        }
        V plane=cam.p+cam.f*cam.focus;
        cam.p=pos;cam.f=un(dir);cam.r=un(cross(u,dir));cam.u=un(cross(cam.f,cam.r));
        cam.focus=dot(plane-cam.p,cam.f);
        return cam;
    }
};
}
