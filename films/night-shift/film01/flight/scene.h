#pragma once
#include "optics.h"
enum Take{HORIZON,ABORT,CIRCLE,LAND,ANSWER};
struct Axis {
    V o,r,u,f;
    Axis()=default;
    Axis(V p,float yaw,float pitch=0,float bank=0):o(p){
        f={sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)};
        r=un(cross(Y,f));u=cross(f,r);
        V a=r*cosf(bank)+u*sinf(bank);u=u*cosf(bank)-r*sinf(bank);r=a;
    }
    V at(V p)const{return o+r*p.x+u*p.y+f*p.z;}
    V to(V p)const{p-=o;return {dot(p,r),dot(p,u),dot(p,f)};}
    V rot(V p)const{return r*p.x+u*p.y+f*p.z;}
};
float pulse(float frame,float when,float width=5.5f){
    return ss(when-.25f,when+.4f,frame)*ss(when+width+.73f,when+width-.42f,frame);
}
float sqr(float a){return a*a;}
float bell(float x,float a,float b){return gaussian((x-a)/b);}
V cWarm=V(1.f,.648f,.352f),coldBlue=V(.047f,.361f,1.f);
struct Action{
    Take take;float t,s,frame;
    Axis ship,van;
    V eye,look;
    float lens,roll,beam,blue,bump,rev;
    Action(Take take,float frame,float total):take(take),frame(frame),t(frame/max(1.f,total-1)),s(frame/24){
        rev=1;roll=0;bump=0;beam=1;blue=0;van=Axis({0,-60,0},0);
        float a=t,l=s;
        if(take==HORIZON){
            ship=Axis({.53f*sinf(1.1f*l),103.f-2.35f*l+.63f*sinf(1.37f*l),-1590.f+54.f*l},
                -.026f+.018f*sinf(.83f*l),.013f+.013f*cosf(1.22f*l),.21f-.36f*ss(.05f,.91f,a)+.019f*sinf(2.22f*l));
            eye=V(24.5f+8.f*sq(a-.48f)-3.3f*sinf(PI*a),ship.o.y+3.28f+1.26f*sinf(1.18f*l)-1.11f*bell(l,2.39f,1.7f)+4.1f*ss(.41f,.79f,a),-1555.f+42.83f*l);
            look=ship.o+V(-2.5f+2.f*a,2.11f-.23f*sinf(a*PI),5.9f-10.9f*a);
            lens=.887f+.08f*a;roll=-.041f+.049f*ss(.04f,.93f,a);
            beam=.81f;
        }else if(take==ABORT){
            float b=l-2.32f,turn=max(0.f,l-2.71f);
            ship=Axis({-1.8f*turn*turn,3.f+.38f*sq(l-.18f)+1.02f*sq(max(0.f,l-1.1f)),49.1f*b+761},
                -.076f*turn,.066f+.149f*ss(.43f,2.7f,l),.012f+.53f*ss(2.32f,5.79f,l));
            eye=V(12.95f-.34f*l,1.69f+ss(1.62f,3.81f,l)*1.083f,761.6f+.63f*l);
            look=ship.o+V(0,2.86f+.6f*cosf(l*2.3f)-18.13f*ss(3.18f,6.18f,l),2.1f-.9f*l);
            lens=1.77f-.98f*bell(l,2.36f,1.49f)-.509f*ss(3.57f,6.22f,l);
            roll=.041f*sinf(1.8f*l-.88f)+.098f*bell(l,2.57f,.51f);
        }else if(take==CIRCLE){
            float ang=.053f+.154f*l,radius=375.f;
            ship=Axis({-427.f+radius*(cosf(ang)-1.f),169.f+6.7f*l,-171.f+radius*sinf(ang)},
                -ang,.081f,.275f+.474f*ss(.03f,.71f,a)-.147f*ss(.66f,1.f,a));
            eye=V(-370.f-12.3f*l,ship.o.y-2.44f+7.81f*a,-175.f+36.8f*l);
            look=ship.o+V(-5.3f+5.f*a,2.45f+1.9f*a,3.25f-6.8f*a);
            lens=1.67f+1.08f*a;roll=-.12f+.165f*sinf(a*PI);
        }else if(take==LAND){
            float b=(frame-56)/24.f,q=max(0.f,b);
            bump=.117f*ss(-.018f,.11f,b)-.065f*ss(.11f,.32f,b)+.039f*ss(.32f,.51f,b)+.011f*sinf(q*16.f)*expf(-q*.62f);
            float pitch=.072f-.010f*ss(-2.2f,0.f,b)-.062f*ss(.11f,1.17f,b)-.009f*bell(b,1.19f,.12f);
            float ht=max(0.f,-b)*(1.24f-.11f*b)+.87f*sinf(pitch)+.021f*ss(0.f,.33f,b)*sinf(24.1f*q)*expf(-q*.68f);
            ship=Axis({.3f*cosf(l*.81f),ht,85.f+37.7f*b-1.71f*q*q-.873f*sq(max(0.f,q-1.401f))},-.012f*ss(1.87f,-1.3f,b),pitch,.022f*ss(.3f,-1.21f,b)*sinf(1.95f*l));
            eye=V(21.1f+6.6f*sq(a*2-1),1.77f+.62f*sq(a*2-1)+2.76f*ss(.49f,.98f,a),ship.o.z+12.7f-35.2f*a);
            look=ship.o+V(-1.12f,1.95f+.33f*cosf(l*1.08f),1.f+1.37f*sinf(a*PI));
            lens=1.003f+.057f*sinf(a*PI);roll=-.013f+.005f*sinf(2.34f*l);
        }else{
            ship=Axis({15.9f,-.002f,394.2f+5.29f*(1.f-sq(1-ss(-.53f,.67f,a)))},.18f,0,0);
            bump=.084f;rev=.74f-.67f*ss(.05f,.96f,a);
            beam=pulse(frame,82,6.26f)+pulse(frame,109,6.51f);
            float q=1-ss(-.26f,.8f,a);
            van=Axis({22.47f+q*(2.98f+q*7.73f),.0f,395.6f+q*24.4f},PI+.62f*q+.078f*(1-q),.004f*sinf(7.34f*l)*q);
            blue=.1f+1.18f*q8(max(0.f,cosf(10.81f*l-1.4f)))+.72f*q8(max(0.f,cosf(10.81f*l+1.83f)));
            eye=V(25.6f-4.43f*a,1.43f+.78f*a,424.8f-3.84f*a);look=ship.o+V(1.43f-.53f*a,2.31f,1.f);
            lens=.917f-.018f*a;roll=-.009f;
        }
        ship.o.y-=bump;
    }
    Camera camera(int w,int h)const{
        V v=look-eye;
        float f=.00237f*(take==ABORT?2.34f:1.f);
        float wobble=f*(.54f*sinf(1.71f*s)+.17f*sinf(7.16f*s)+.13f*(noise(s*12.62f,4)-.5f));
        float rock=f*(.49f*sinf(1.36f*s+.51f)+.23f*sinf(4.31f*s+1.3f)+.19f*(noise(s*9.52f,6)-.5f));
        return Camera(w,h,eye,atan2f(v.x,v.z)+wobble/lens,asinf(un(v).y)+rock/lens,roll+wobble*.77f,lens);
    }
};
struct Unit{
    Stage&g;const Axis&a;
    void line(V p,V q,float d,M m){g.wire(a.at(p),a.at(q),d,m);}
    void quad(V p,V q,V r,V s,M m){g.quad(a.at(p),a.at(q),a.at(r),a.at(s),m);}
    void tri(V p,V q,V r,M m){g.tri(a.at(p),a.at(q),a.at(r),m);}
    void box(V p,V dim,M m){g.block(a.at(p),a.r*dim.x,a.u*dim.y,a.f*dim.z,m);}
    void oval(V p,V dim,M m,int sides=16,int lat=10){g.oval(a.at(p),a.r*dim.x,a.u*dim.y,a.f*dim.z,m,sides,lat);}
    void tube(V p,V q,float r,M m,int n=10,float r2=-1){g.cyl(a.at(p),a.at(q),r,m,n,r2);}
    void face(V p,V u,V v,M m){g.face(a.at(p),a.rot(u),a.rot(v),m);}
    void dotlight(V p,V c,float size,float occl=.12f){g.spot(a.at(p),c,size,occl);}
    void rim(V p,V u,V v,float r,float width,M m,int n=24){g.rim(a.at(p),a.rot(u),a.rot(v),r,width,m,n);}
};
