#pragma once
#include "assembly.h"
namespace coast {
struct Cut{const char*name;int start,length;};
const Cut takes[]={{"blue",0,8},{"beach",8,6},{"windfall",14,6},{"tooBig",20,8},{"landlord",28,6},{"queue",34,7},{"first",41,7},{"chain",48,10},{"fits",58,6},{"refuge",64,8},{"hello",72,7},{"tenancy",79,9}};
struct Shot{
    int id;
    float seconds,local,t;
    Shot(int id,float frame):id(id),seconds(takes[id].start+frame/24.f),local(frame/24.f),t(frame/(takes[id].length*24-1.f)){}
    Camera position(int w,int h,const Blocking&b)const{
        const auto&hero=b.crabs[0];
        const auto&cap=b.shells[0];
        V C=center(cap),P=center(b.shells[5]),shell=center(b.shells[1]);
        V pupil=hero.p+Y*(hero.D*.424f)+hero.f()*(hero.D*.181f);
        V point=0,eye=0,sharp=0;
        float F=1.5f,iris=.185f,tilt=0,t0=t*t*(3-2*t),s=seconds;
        switch(id){
            case 0:{
                float run=ss(2.13f,4.48f,s);
                point=mix(C,pupil,.237f+.474f*run)+V(.09f+.171f*run,-.038f,0);
                point.y=mix(.69f,1.02f,run)+.044f*sinf(s*1.57f);
                V offset=mix(V(3.34f,.631f,-9.89f),V(6.16f,.449f,-8.37f),t);
                eye=point+offset;
                eye.y=1.162f+.287f*t+.054f*sinf(1.9f*s+.34f);
                F=1.786f+.229f*ss(0,2.39f,s)-.514f*ss(2.3f,3.68f,s)+.112f*ss(4.1f,6.7f,s);
                sharp=mix(C+camToward(eye,C)*.937f,pupil,ss(.96f,2.75f,s));
                iris=.182f-.069f*run;tilt=.021f-.047f*ss(3.38f,7.99f,s);
                break;
            }
            case 1:{
                eye=V(-8.04f-1.12f*t,2.38f+1.04f*t0,-14.36f-8.28f*t);
                float yaw=.136f-.076f*t;
                F=.768f;float pitch=-.042f-.018f*t;
                point=eye+V(sinf(yaw),pitch,cosf(yaw))*17;
                float u=ss(.82f,3.88f,local);
                float focus=1/mix(1/max(.1f,dot(pupil-eye,un(point-eye))),1.f/118.f,u);
                sharp=eye+un(point-eye)*focus;
                iris=.327f;tilt=-.005f+.008f*t;
                break;
            }
            case 2:{
                float reveal=ss(.95f,3.7f,local);
                point=V(8.19f+.72f*t,2.27f+.23f*t,1.67f);
                eye=V(22.47f-3.13f*t,2.466f+1.86f*t,-10.74f-.93f*t);
                F=.823f+.137f*t;
                sharp=mix(point-Y*.627f+V(-1,0,-5.f),P+V(-1.24f,.32f,-1.673f),reveal);
                iris=.246f;tilt=.039f-.047f*t0;break;
            }
            case 3:{
                float seek=ss(0,3.27f,local),roll=ss(5.36f,7.21f,local);
                V mouse=mix(C,pupil,.76f);
                point=mix(mouse,V(8.56f,1.82f,.81f),.318f+.29f*seek-.18f*roll);
                point.y=mix(1.34f,1.56f,seek)-.471f*roll;
                point.z-=.573f*roll;
                // Dip under the seal to keep the probing claw silhouetted against
                // nacre. As the cap tips, look into the opening along its axis.
                float dip=ss(.044f,3.037f,local),arc=ss(3.011f,5.329f,local);
                point+=V(.261f,0,-.107f)*(1-arc);
                point.y-=.179f*dip*(1-arc);
                float orbit=mix(.157f+.209f*dip,-.449f,arc);
                float ey=mix(2.461f-3.024f*dip,3.511f,arc);
                float radius=12.361f+.141f*arc;
                eye=point+V(radius*sinf(orbit),ey,-radius*cosf(orbit));
                F=1.014f+.189f*seek-.15f*roll;
                sharp=mix(mouse,b.shells[5].p,.37f*seek);iris=.147f;tilt=-.013f;break;
            }
            case 4:{
                float a=ss(.27f,3.14f,local);
                auto&big=b.crabs[4];
                V head=big.p+big.f()*(big.D*.17f)+Y*(big.D*.403f);
                point=mix(V(5.047f,1.107f,-2.46f),head,.248f+.613f*a);point.y=1.136f+.761f*a-.506f*ss(1.37f,2.22f,local)*ss(3.76f,2.94f,local);
                eye=V(2.42f-.81f*t, .664f+.498f*t, -10.83f-.692f*t);
                F=.999f-.044f*t-.061f*ss(.91f,2.43f,local)*ss(4.f,2.81f,local);
                sharp=mix(pupil,head,ss(.36f,2.f,local));iris=.154f;tilt=.046f-.061f*t;
                break;
            }
            case 5:{
                float lift=ss(-.08f,.75f,t);
                point=V(2.66f-2.69f*lift,1.231f,-.76f+.96f*lift);
                eye=V(4.03f-4.85f*t,15.71f+13.63f*lift,-16.62f+5.13f*t);
                F=.936f-.063f*lift;tilt=-.04f+.069f*t0;iris=.103f;sharp=point;break;
            }
            case 6:{
                float twist=ss(3.72f,5.89f,local),lift=ss(.46f,3.98f,local);
                V head=b.crabs[4].p+Y*1.624f;
                V p=mix(center(b.shells[4]),P,.49f);
                point=mix(V(7.5f,1.37f,.52f),p,.289f);point.x-=1.038f*twist;
                point+=V(0,-.202f,-.807f)*ss(2.89f,4.21f,local);
                eye=point+V(-.694f+1.59f*t-1.57f*ss(.12f,.47f,t)*ss(.918f,.46f,t),
                    4.414f+4.14f*lift+1.23f*t,-14.46f-.937f*(1-lift));
                F=.993f+.04f*sin(t*PI)-.152f*twist;
                sharp=mix(head,center(b.shells[4]),ss(4.53f,5.73f,local));
                iris=.147f;tilt=-.014f+.028f*t;break;
            }
            case 7:{
                float a=ss(2.06f,4.53f,local),d=ss(5.38f,7.22f,local),e=ss(7.83f,9.63f,local);
                float x=1.39f-5.34f*a-4.42f*d-2.97f*e;
                point=V(x,1.513f-.446f*d,-.817f-.06f*d);
                eye=point+V(1.98f-2.88f*t,7.33f-3.01f*t,-12.05f+2.27f*t);
                F=.881f+.274f*t;iris=.123f;tilt=.014f*cosf(t*PI);
                sharp=point;break;
            }
            case 8:{
                float turns=ss(3.69f,5.34f,local);
                float release=ss(3.79f,4.56f,local)*ss(5.69f,4.93f,local);
                point=V(-11.51f+.13f*t-.206f*turns,.924f-.116f*t+.176f*release,-.227f-.413f*t);
                eye=point+V(1.76f-2.9f*t,3.69f+1.93f*turns,-9.12f);
                F=1.226f+.144f*sinf(PI*t)-.168f*turns-.053f*release;
                iris=.094f;sharp=mix(pupil,point,.451f+.314f*turns);tilt=-.016f+.031f*t0;break;
            }
            case 9:{
                point=mix(shell,pupil,.49f);point.y=1.077f+.084f*ss(4.27f,5.64f,local);
                float edge=ss(4.36f,7.53f,local);
                eye=point+V(-6.95f+.97f*t-.48f*edge,.76f+.178f*edge,-5.18f-1.316f*t+.34f*edge);
                F=1.344f-.193f*ss(2.94f,5.88f,local);tilt=.026f*cosf(t*PI);
                iris=.116f;sharp=mix(pupil,shell+un(eye-shell)*.81f,ss(3.89f,4.38f,local));break;
            }
            case 10:{
                float open=ss(1.84f,4.68f,local);
                point=mix(shell,pupil,.29f+.443f*open);point.y=.909f+.055f*open;
                float recover=ss(5.47f,6.97f,local);
                eye=point+V(-7.54f+.912f*t-.344f*recover,.38f+.151f*t,4.53f-.928f*t-5.416f*recover);
                F=1.277f+.103f*open-.108f*recover;
                sharp=mix(shell+un(eye-shell)*.97f,pupil,ss(1.73f,3.88f,local));
                iris=.142f;tilt=-.013f+.021f*t;break;
            }
            case 11:{
                float lift=ss(-.026f,.916f,t);
                point=mix(mix(shell,pupil,.39f),V(2.971f,.314f,-11.19f),lift);
                float end=ss(.754f,1.f,t);point+=V(-8.371f,0,4.611f)*end;
                eye=point+V(-3.51f+12.53f*t,4.33f+54.17f*lift,-7.51f-18.83f*lift);
                F=1.057f-.211f*lift;iris=.12f;sharp=point;tilt=.026f-.124f*lift;break;
            }
        }
        float d=len(point-eye);V f=un(point-eye),r=un(cross(Y,f)),u=un(cross(f,r));
        float x=.00237f*sinf(1.17f*s+.22f)+.00054f*sinf(4.481f*s)+.00061f*(noise(s*5.9f,3)-.5f);
        float y=.00168f*sinf(1.39f*s+.22f)+.000741f*sinf(4.17f*s)+.00054f*(noise(s*8.2f,1)-.5f);
        point+=(r*x+u*y)*(d/F);
        Camera cam(w,h,eye,point,F,tilt+x*.617f);
        cam.focus=max(.21f,dot(sharp-eye,cam.f));cam.iris=iris;
        return cam;
    }
    // Tracking is damped by the operator's arm. When an animal jerks back
    // suddenly its body leads the camera, and individual footsteps never drive
    // the lens. Shutter-time focus remains registered to the subject.
    Camera lens(int w,int h,const Blocking&b)const{
        auto cam=position(w,h,b);
        if(id==1||id==2||id==5||id==7||id==8)return cam;
        V eye=0,axis=0,across=0;float sum=0;
        float spread=id==0?.117f:id==3?.124f:id==4?.168f:id==9?.144f:id==10?.121f:.142f;
        float lag=(id==9||id==0)?.0317f:id==3?.043f:.013f;
        for(int i=-4;i<=4;i++){
            float m=i*.71f;
            float sec=clip(local+m*spread-lag,.0f,takes[id].length-1/24.f);
            float weight=expf(-.5f*m*m);
            auto q=Shot(id,sec*24.f);
            auto test=q.position(w,h,block(q.seconds));
            eye+=test.p*weight;axis+=test.f*weight;across+=test.r*weight;sum+=weight;
        }
        V plane=cam.p+cam.f*cam.focus;
        cam.p=eye/sum;cam.f=un(axis);cam.u=un(cross(cam.f,across));cam.r=un(cross(cam.u,cam.f));
        cam.focus=dot(plane-cam.p,cam.f);
        return cam;
    }
    static V camToward(V eye,V p){return un(eye-p);}
};
}
