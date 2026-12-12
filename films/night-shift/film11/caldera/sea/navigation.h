#pragma once
#include "current.h"

namespace littoral {

enum Rig { PULLING, LUGGAGE, SQUARE, LENS, CABLED };
struct Keel {
    int id;
    Rig rig;
    float L,B,rail,speed,balance;
    V p,r,u,f,right,course;
    float swing;
    bool broad;
    Keel(int id,Rig rig,float L,float B,float rail,V centre,V heading,float speed,
         float yard,float t,bool broad=false):
        id(id),rig(rig),L(L),B(B),rail(rail),speed(speed),balance(t),p(centre),
        course(un(heading)),swing(yard),broad(broad) {
        right=cross(Y,course);
        float w=gale(t);
        V a,b;
        auto q=[&](V v){return largeWave(centre.x+v.x,centre.z+v.z,t,w);};
        V support=q(0)*.41f;
        for(float d:{-1.f,1.f}){
            V end=q(course*(.27f*d*L));
            support+=end*.295f;
            if(d>0)a=end;else b=end;
        }
        float pitch=(a.y-b.y)/(.54f*L)+.007f*sinf(t*2.31f+id*.65f);
        float roll=dot(right,V(support.x,0,support.z))*.98f+
                    (.021f+.028f*w)*sinf(t*2.16f+id*.96f);
        if(id==21)roll+=.093f*ss(60.48f,60.91f,t)-.041f*ss(61.26f,62.22f,t);
        p.y+=support.y;
        if(rig==LENS){
            float m=sinf(t*2.32f+.25f)+.37f*sinf(t*4.14f);
            p.y= .116f*m+.020f*sinf(t*3.46f+.52f);
            pitch=.016f*sinf(t*2.11f+.72f)+.0054f*sinf(t*3.97f);
            roll=.029f*sinf(1.46f*t+.071f)+.012f*sinf(2.47f*t+.38f);
        }
        f=un(course+Y*pitch);
        u=un(Y-right*roll-course*pitch);
        r=un(cross(u,f));u=cross(f,r);
    }
    V to(V a)const{return p+r*a.x+u*a.y+f*a.z;}
    V to(float x,float y,float z)const{return p+r*x+u*y+f*z;}
    float beam(float q)const{
        q=clip(q,-1,1);
        float a=q*q;
        return (.5f*B)*(.009f+.991f*powf(max(0.f,1-a*(.924f+.076f*a)),.686f))*(1-.105f*q);
    }
    float gun(float q)const{
        float t=q*q;
        return rail*(1+.145f*t+(q<0?.417f:.307f)*t*t+.040f*q)+
            .012f*sinf(q*5.42f+id*2.33f);
    }
    float trim()const{
        float t=balance;
        if(rig==LENS)return ss(7.58f,9.217f,t);
        if(id==21)return ss(60.18f,60.61f,t)*.83f+.17f*ss(60.64f,60.96f,t);
        return .83f+.087f*sinf(1.346f*t+id);
    }
};

struct Fleet{
    vector<Keel> ships;
    explicit Fleet(const Stage&g){
        float s=g.s,a=s-7;
        auto add=[&](int id,Rig rig,float l,float b,float y,V p,V heading,float speed,float yaw,bool broad=false){
            if(!g.visible(p+Y*(.22f*l),l*1.04f)&&rig!=LENS&&id!=20)return;
            ships.emplace_back(id,rig,l,b,y,p,heading,speed,yaw,s,broad);
        };
        if(g.shot==COAST||g.shot==TERRACE){
            if(g.shot==COAST){
                V D=un(V(20.77f,0,26.73f)),R=cross(Y,D);
                V eye=mix(V(-54,0,-134),V(-37,0,-106),g.t);
                V c=eye+D*2.90f+R*1.291f+R*(.083f*sinf(s*1.49f));
                add(1,LENS,12.43f,4.14f,1.13f,c,D+R*(.018f*cosf(s*1.27f)),4.08f,-.17f);
            }
            // Coasters, a little fishing boat and two empty hulls tied off
            // under the vaults. The world clock keeps running between cuts.
            add(2,SQUARE,12.62f,3.94f,1.16f,{-42.6f-.93f*a,0,-47.1f+.455f*a},
                {-.93f,0,.455f},1.04f,.493f);
            add(3,PULLING,8.45f,2.05f,.624f,{19.6f+1.73f*a,0,-28.7f-.325f*a},
                {1.73f,0,-.325f},1.76f,.0f);
            add(4,CABLED,8.75f,2.66f,.70f,{-17.82f,0,-4.23f},{.99f,0,.19f+.03f*sinf(s)},.02f,.141f);
            add(5,LUGGAGE,6.82f,1.91f,.61f,{3.29f,0,-4.8f},{-.365f,0,.922f},.0f,0);
            add(6,SQUARE,9.65f,2.83f,.885f,{-1.9f+.67f*a,0,-18.75f-.89f*a},{.67f,0,-.89f},1.114f,.313f);
            add(7,SQUARE,16.35f,5.31f,1.51f,{84.17f-1.24f*a,0,-81.42f-1.22f*a},{-1.24f,0,-1.22f},1.73f,-.211f,true);
            add(8,CABLED,7.22f,2.24f,.66f,{34.91f,0,-6.5f},{.799f,0,-.34f},.0f,-.037f);
            add(9,CABLED,12.f,3.83f,1.05f,{-66.5f,0,-7.37f},{.041f,0,.95f},.0f,.181f);
            if(g.shot==TERRACE){
                add(10,SQUARE,13.91f,4.16f,1.072f,{176.6f-1.43f*a,0,-143.1f+.28f*a},{-1.43f,0,.28f},1.45f,-.551f);
                add(11,SQUARE,11.34f,3.39f,.811f,{-35.9f+1.19f*a,0,-101.9f+.31f*a},{1.19f,0,.31f},1.23f,-.208f);
                add(12,SQUARE,13.62f,4.14f,1.004f,{26.74f+1.08f*a,0,-232.1f-1.253f*a},{1.08f,0,-1.253f},1.64f,-.42f);
                add(13,SQUARE,19.18f,5.95f,1.33f,{72.7f-.61f*a,0,-648.4f-1.77f*a},{-.61f,0,-1.77f},1.9f,.242f);
            }
        }else if(g.shot==RUN){
            float t=s-57.f;
            V row(-1.02f,0,-2.44f-.085f*t);
            add(20,PULLING,8.94f,2.18f,.67f,{-39.27f-1.02f*t,0,-4.68f-2.44f*t-.0425f*t*t},
                row,len(row),0);
            V d(-1.13f-.164f*t,0,-.771f-.132f*t);
            add(21,SQUARE,12.84f,4.02f,1.135f,{-7.35f-1.13f*t-.082f*t*t,0,-14.73f-.771f*t-.066f*t*t},
                d,len(d),.188f+.136f*ss(60.16f,60.75f,s));
            V red(-1.86f,0,-1.36f-.25f*t);
            add(22,SQUARE,10.72f,3.34f,.908f,{22.83f-1.86f*t,0,-4.52f-1.36f*t-.125f*t*t},
                red,len(red),.34f,true);
            add(23,CABLED,6.87f,2.22f,.62f,{38.1f,0,-3.012f},{-.85f,0,-.184f},.027f,-.3f);
        }else if(g.shot==SURGE){
            add(23,CABLED,6.87f,2.22f,.62f,{38.1f,0,-3.012f},{-.85f,0,-.184f},.027f,-.3f);
            add(4,CABLED,8.75f,2.66f,.70f,{-17.82f,0,-4.23f},{.99f,0,.17f+.03f*sinf(s)},.02f,.141f);
        }
    }
};

inline float oarBeat(float t,int row,int side){
    return (t-57.43f-.027f*row-.014f*side)/1.25f;
}
struct Stroke{
    V pin,blade,grip;
    float bite;
    Stroke(const Keel&b,float t,int row,int side){
        float tau=fr(oarBeat(t,row,side));
        float q=(row-1)*.267f-.022f;
        float z=b.L*.5f*q;
        float w=b.beam(q);
        float stroke=cosf(TAU*tau);
        float dip=ss(.61f,.48f,tau)+ss(.92f,1,tau);
        float feather=ss(.02f,.124f,tau)*ss(.588f,.463f,tau);
        bite=dip*.744f+.256f*feather;
        float x=(w+.057f)*side,y=b.gun(q)+.043f;
        pin={x,y,z};
        float scale=b.L/8.94f;
        float dz=1.216f*stroke*scale;
        float dy=mix(-.22f,-.941f,bite)*scale;
        float dx=side*sqrtf(max(.05f,sq(2.48f*scale)-sq(dy)-sq(dz)));
        if(b.id==20){
            // Even at the crest of a roll a sculler can feel the resistance
            // of the blade. Follow about two thirds of the local swell while
            // the blade is buried, rotating about the pin at fixed length.
            V trial=b.to(pin+V(dx,dy,dz));
            float surface=largeWave(trial.x,trial.z,t,gale(t)).y;
            float target=mix(.41f,-.249f,bite);
            float adjust=clip(surface+target-trial.y,-.336f,.33f);
            dy+=.711f*adjust*ss(.19f,.92f,bite);
            dx=side*sqrtf(max(.05f,sq(2.48f*scale)-sq(dy)-sq(dz)));
        }
        blade=pin+V(dx,dy,dz);
        grip=pin-(blade-pin)*.398f;
    }
};

}
