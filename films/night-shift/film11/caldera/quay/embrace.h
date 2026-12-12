#pragma once
#include "motion.h"
namespace quay {
constexpr float freed=14.f/24,earth=24.f/24;
constexpr float contact=36.f/24,up=43.f/24,hold=56.f/24;
constexpr float last=92.f/24;
inline float littleTrack(float t){
    constexpr Key keys[]={{-.79f,-5.64f},{-.1f,-3.972f},{.131f,-3.426f},{.569f,-2.416f},
        {.712f,-2.132f},{.935f,-1.819f},{1.194f,-1.789f},{1.42f,-1.701f},{1.695f,-1.641f},{1.90f,-1.639f}};
    return cue(t,keys);
}
inline Figure daughter(float t,const Figure& p){
    Figure a;a.t=t;a.id=1;a.k=.585f;a.height=.556f;a.body=1.08f;a.face=.777f;a.child=true;
    float running=ss(.706f,.451f,t);
    float slip=window(.536f,.763f,.894f,1.253f,t);
    float climb=ss(1.576f,1.876f,t);
    float take=ss(up,2.289f,t);
    float step=TAU*(t-.152f)/.477f;
    float y=.481f-.014f*running-.022f*cosf(2*step)*running-.234f*slip+.011f*climb;
    float x=.144f+.021f*sin(step)*running+.063f*slip;
    V floor=at(x,y,littleTrack(t));
    float hug=ss(1.712f,2.361f,t);
    float turnback=turn(t)+PI+.389f*hug+.172f*window(1.69f,1.973f,2.26f,2.535f,t);
    float skip=.023f*sinf(14.22f*t)*window(2.5f,2.89f,4.39f,4.78f,t);
    float surge=window(1.831f,2.153f,2.191f,2.457f,t);
    V carry=p.chest.P(.222f,.0f,.292f)-Y*(.191f-.108f*surge+skip);
    // A little drift against the supporting arm after the first frantic steps.
    carry+=p.chest.r*(.021f*sinf(8.f*t-.71f)*ss(2.12f,2.57f,t))+
           p.chest.f*(.021f*sinf(t*11.47f)+.029f*ss(2.38f,3.48f,t));
    // Her hands pull the child's centre of mass inwards first. Let
    // the feet swing, but never let the child's weight hang from a wrist
    // on the outside of the turn.
    V base=mix(floor,carry,ss(up,2.127f,t));
    base.y=mix(floor.y,carry.y,take);
    float yaw=mix(-.111f-.201f*slip,turnback,ss(1.665f,2.185f,t));
    float lean=mix(.108f+.211f*running+1.084f*slip-.135f*window(1.26f,1.517f,1.751f,1.99f,t),.274f,take);
    float neck=mix(.18f+.255f*running+.73f*slip-.57f*window(.923f,1.467f,1.75f,2.108f,t),
                   .16f+.281f*ss(2.436f,2.98f,t)+.076f*sinf(t*6.1f),take);
    float look=yaw-.193f*slip-.245f*window(2.016f,2.55f,2.81f,3.229f,t)+.202f*ss(3.128f,3.791f,t);
    torso(a,base,walk(yaw),walk(look),lean,.148f*slip+.158f*surge-.081f*take,neck);
    a.compact=slip;
    a.shoe[0]=place(littleLeft,t,a.height);a.shoe[1]=place(littleRight,t,a.height);
    if(t>up)a.shoe[0].force=a.shoe[1].force=ss(up+.098f,up,t);
    legs(a,walk(yaw),.28f+.24f*slip);
    if(t>up){
        // The shins lag the body for the first half of the lift. One heel
        // kicks once as she cinches the child against her right shoulder.
        float gather=ss(up,2.222f,t),fold=ss(up,2.307f,t);
        float drag=window(1.799f,2.024f,2.119f,2.48f,t);
        for(int j=0;j<2;j++){
            float s=side(j);
            V hip=a.thigh[j];
            float angle=(-.81f+.25f*s)+.148f*cosf(5.84f*t+s*1.4f)+.188f*drag;
            V sideward=p.chest.r;
            V axis=un(plane(-p.chest.f)*(j==0?.816f:.193f)+sideward*(j==0?.863f:-1.179f));
            V out=un(axis*cosf(angle)+Y*sinf(angle));
            V upper=un(mix(a.knee[j]-hip,out*.26f,fold));
            V knee=hip+upper*(a.height*.456f);
            float kick=(j==0?.71f:.42f)*window(1.894f,2.133f,2.189f,2.42f,t);
            float angle2=.314f+.241f*sinf(9.34f*t+.86f*s)+.171f*s+.411f*drag+kick;
            V shin=un(-Y*cosf(angle2)-axis*sinf(angle2)+a.hip.r*(.13f*s));
            V bend=unit(mix(a.shoe[j].ankle-a.knee[j],shin*.24f,gather),-Y);
            V ankle=knee+bend*(.430f*a.height);
            V dir=unit(plane(mix(a.shoe[j].dir,axis,fold)),axis);
            Foot b=shoe(0,dir,-.819f*gather,0,a.height,0);
            auto offset=ankle-b.ankle;
            b.flat+=offset;b.toe+=offset;b.heel+=offset;b.ankle=ankle;
            // The last toes peel off, then the shins can swing. The
            // ankle stays linked by two rigid segments through the lift.
            float diff=deck-min(b.heel.y,b.toe.y)+.057f*ss(up,1.972f,t);
            if(diff>0){
                b.flat+=Y*diff;b.toe+=Y*diff;b.heel+=Y*diff;b.ankle+=Y*diff;
                knee=joint(hip,b.ankle,knee-hip,.456f*a.height,.43f*a.height);
            }
            b.force=0;
            a.knee[j]=knee;a.shoe[j]=b;
        }
    }
    return a;
}
inline V basketGrip(const Figure&a,float t){
    float peak=ss(.229f,.58f,t);
    float v=.182f*cosf(t*10.13f-.545f)*(1-peak);
    // The basket is let go on the outside of the turn.
    V q=a.arm[1]-Y*.568f+R*.108f+D*v;
    V end=at(.392f,1.018f,.804f);
    // The fingers open with the basket still travelling outwards.
    end+=(R*.6384f+D*2.328f+Y*.88f)*((t-freed)*window(.34f,.531f,.621f,.74f,t));
    return mix(q,end,ss(.184f,freed,t));
}
inline void meet(Figure& p,Figure& a,float t){
    float phase=TAU*(t-.152f)/.477f;
    float stumble=window(.452f,.761f,.909f,1.197f,t);
    float want=ss(.991f,1.461f,t);
    float take=ss(up,2.287f,t);
    for(int j=0;j<2;j++){
        float s=side(j);
        V target=a.arm[j]+a.chest.f*(.137f+.207f*s*cosf(phase))+a.chest.r*(.057f*s)-Y*(.189f-.103f*s*cosf(phase));
        V check=at(.215f+.089f*s,.031f+(j?0:.174f),-1.606f+(j?-.076f:.064f));
        target=mix(target,check,stumble);
        V reach=a.arm[j]+D*.239f-Y*(-.238f-.05f*s)+R*(.089f*s-.054f);
        V clutch=p.chest.P(.114f-.126f*s,.018f+.035f*s,.072f);
        target=mix(target,reach,want);
        target=mix(target,clutch,ss(1.451f,1.826f,t));
        V pole=a.chest.r*(1.67f*s)-Y*.676f-a.chest.f*.343f;
        arm(a,j,target,pole,un(mix(un(D-Y*(.89f*stumble)),p.chest.r*.6f-Y*.8f,take)));
    }
    for(int j=0;j<2;j++){
        float s=side(j);
        V shoulder=p.arm[j];
        V r=p.chest.r,f=p.chest.f;
        float wave=cosf((t-.074f)*11.25f);
        V target=shoulder+f*(.218f+.328f*wave*s)-Y*(.381f-.215f*s*wave)+r*(.095f*s);
        V pole=r*(.528f*s)-f-.438f*Y;
        if(j==1){
            float cast=ss(freed,.888f,t);
            target=mix(basketGrip(p,t),shoulder-f*.204f+r*.463f-Y*.279f,cast);
        }else{
            float brake=window(.211f,.656f,.801f,1.13f,t);
            target=mix(target,shoulder+f*.38f-r*.219f-Y*.329f,brake);
        }
        float catchup=ss(.942f,1.466f,t);
        V close=a.hip.p+R*(-.084f*s)+Y*(.144f-.068f*s)-D*.035f;
        V touch=mix(close,a.hip.P(j?-.051f:.111f,j?-.068f:.153f,j?.035f:-.063f),
                    ss(1.544f,1.978f,t));
        target=mix(target,touch,catchup);
        pole=mix(pole,r*(.78f*s)-Y*.931f+f*.207f,catchup);
        V fingers=0;
        if(j==1){
            // The weight moves to the crook of the near arm. The wrist
            // comes under the far thigh, wrapping around the seat.
            target=mix(target,a.hip.p+p.chest.r*(-.055f)+f*.074f-Y*.085f,ss(1.786f,2.259f,t));
            pole=mix(pole,r*.894f-Y*1.117f+f*.763f,ss(1.713f,2.153f,t));
            fingers=-r+.043f*Y;
        }else{
            float run=window(2.33f,2.692f,3.451f,3.796f,t);
            float pulse=cosf((t-2.646f)*TAU/.613f);
            V drive=shoulder+f*(.241f-.335f*pulse)-Y*(.329f+.214f*pulse)-r*.049f;
            target=mix(target,drive,run);
            pole=mix(pole,-f-.6f*r-.73f*Y,run);
            float call=ss(3.526f,last,t),ask=window(3.847f,4.008f,4.086f,4.235f,t);
            float stretch=window(4.204f,4.45f,4.822f,5.42f,t);
            V stand=un(D*.867f+R*.43f+Y*(.226f+.184f*ask+.447f*stretch+.119f*sinf(t*10.f)));
            target=mix(target,shoulder+stand*(.656f-.187f*ask),call);
            pole=mix(pole,-Y-.4f*r,call);
            fingers=call>.01f?un(stand+Y*.472f):0;
        }
        arm(p,j,target,pole,fingers);
    }
}
struct Pair {Figure adult,little;};
inline Pair family(float t){
    Figure a=mother(t),b=daughter(t,a);
    meet(a,b,t);
    return {a,b};
}
}
