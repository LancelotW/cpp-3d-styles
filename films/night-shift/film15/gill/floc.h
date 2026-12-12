#pragma once
#include "scuttle.h"
namespace gill {
// Integral of the reversing flow. It has constant velocity on either
// side, with zero velocity at the local instant of slack water.
inline float transport(float s){
    float t=s-127.f;
    if(fabsf(t)>=1.f)return .375f-fabsf(t);
    return sq(t)*(-.75f+.125f*sq(t));
}
struct Floc {
    Glass& g;
    const Calcite& rock;
    float s;
    Floc(Glass& device,const Calcite& bone):g(device),rock(bone),s(g.q.s){}
    void mote(V p,float r,float tone,float age,unsigned int seed,int kind){
        if(!g.c.visible(p,r*6.f))return;
        float d=g.c.depth(p);
        if(d<g.c.nearZ*1.6f||p.y<rock.height(p.x,p.z)-.12f)return;
        float ppm=g.c.flen/d;
        float blur=fabsf(g.c.blur(d));
        // Keep the very near out-of-focus floc, but reject specks which
        // occupy less than a few thousandths of the iris.
        if(r*ppm<.18f||r*ppm<.024f*blur)return;
        RNG b{seed+8017u};
        V ax=b.polar(),plane=b.polar();
        V dir=turn(plane,ax,b()*TAU+s*b.range(.709f,2.96f));
        V normal=unit(cross(dir,ax));
        float angle=fabsf(dot(normal,g.lamp.f));
        float light=age*(.62f+.38f*angle);
        uint32_t id=tag(DUST,sat(tone*light),int(seed));
        if(kind==0){g.point(p,r,id);return;}
        float w=kind==1?1.52f:kind==2?2.98f:5.24f;
        V q=dir*(w*r);
        if(kind<3){
            g.cord(p-q*.68f,.56f*r,p+q,.99f*r,id,0,1,false);
            if(kind==2){
                g.cord(p-.16f*q,.71f*r,p+normal*(r*1.4f)+.45f*q,.38f*r,id,.21f,.85f,false);
                g.point(p-q*.783f,.50f*r,id,false);
            }
        }else{
            // A little shred of bacterial mat, twisting about two axes.
            V old=p-q;
            for(int i=1;i<=6;i++){
                float v=i/6.f;
                V x=p+q*(2*v-1)+normal*(r*.782f*sinf(v*5.87f+age*1.31f));
                g.cord(old,r*(.21f+.46f*sinf(v*2.79f)),x,r*mix(.712f,.10f,v),id,v-1/6.f,v,false);
                old=x;
            }
        }
    }
    void cloud(uint32_t seed,int number,V middle,V extent,float reference,float small,float large,float speed,float eddy){
        RNG r{seed};
        for(int i=0;i<number;i++){
            float a=r(),k=r(),h=r(),phase=r()*TAU;
            V v=V(r.s(),r.s(),r.s())*extent;
            V p=middle+v;
            float time=s-reference;
            float lag=r.range(-.146f,.17f)+.026f*(p.x+15.30f)-.014f*(p.z-1.52f);
            float flow=transport(s+lag)-transport(reference+lag);
            float pace=speed*(.54f+.62f*a+.27f*sinf(p.y*.439f+p.z*.369f));
            float d=pace*flow;
            p.x+=d+eddy*.18f*sinf(.83f*time+phase);
            p.z+=d*(.249f+.072f*sinf(p.x*.31f)+.481f*float(g.q.shot==DRIFT))+.078f*eddy*time+
                eddy*.22f*sinf(.57f*time+phase);
            p.y+=eddy*(.191f*sinf(phase+time*.91f)-time*(.026f+.084f*h));
            if(s>138.49f)p+=tailWake(p,s,0,true)*4.92f;
            float radius=mix(small,large,cu(h));
            int shape=k<.59f?0:k<.87f?1:k<.987f?2:3;
            mote(p,radius,.26f+.73f*r(),.78f+.22f*r(),seed+i*331u,shape);
        }
    }
    void puff(V start,int number,float at,float power,unsigned seed){
        if(s<at-.03f)return;
        RNG r{seed};
        for(int k=0;k<number;k++){
            float dt=s-at-r()*.103f;
            float spread=r(),ang=r()*TAU,force=power*(.34f+.87f*r());
            V p=start+radial(ang)*(.246f*spread*power);
            float h=rock.height(p.x,p.z);
            float life=.51f+1.19f*r()+power*.372f;
            float rr=r.range(.009f,.036f);
            if(dt<0||dt>life)continue;
            float drag=(1-expf(-dt*2.75f))*.365f;
            p+=(radial(ang)*1.11f+V(.081f,0,-.236f))*(force*drag)+V(-1.04f,0,-.73f)*dt;
            p.y=h+.008f+force*.46f*(1-expf(-4.76f*dt))*(1-.64f*dt/life);
            float fade=ss(0,.042f,dt)*ss(life,life-.35f,dt);
            mote(p,rr*fade,.43f+.56f*spread,.99f,seed+2843u*k,1+(k%7==1));
        }
    }
    void draw(){
        if(g.q.shot==BLOOM){
            cloud(287155u,4191,{0,17,24},{59,35,76},115,.014f,.115f,2.58f,1.36f);
            cloud(96271u,4219,{15,4,4},{21,11,24},115,.0041f,.041f,1.61f,.84f);
        }else if(g.q.shot==BREATHE){
            cloud(201530u,11621,{-16.29f,7.12f,3.7f},{10.8f,8.4f,9.77f},126,.00079f,.0116f,.704f,.107f);
            cloud(643918u,987,{-16.f,7.4f,3.5f},{5.87f,4.41f,4.33f},127,.0016f,.0171f,.56f,.128f);
        }else{
            cloud(156718u,3281,{-23.2f,3.21f,-18.62f},{18.2f,13.35f,19.72f},136,.0061f,.063f,1.58f,.846f);
            cloud(729603u,1510,{-20.1f,2.12f,-19.86f},{9.61f,3.77f,13.6f},136,.0027f,.031f,1.17f,.569f);
            puff({-19.44f,0,-24.78f},17,136.449f,.87f,67327u);
            puff({-19.29f,0,-24.14f},12,137.411f,.76f,278244u);
            puff({-18.05f,0,-18.426f},143,138.551f,3.82f,184932u);
            puff({-18.82f,0,-16.098f},28,139.549f,.95f,52741u);
        }
    }
};
} // gill
