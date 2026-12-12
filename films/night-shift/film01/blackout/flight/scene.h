#pragma once
#include "optics.h"
#include "performance.h"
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
            ship=Axis({.53f*sinf(1.1f*l),171.57f-2.35f*l+.63f*sinf(1.37f*l),-1300.f+54.f*l},
                -.026f+.018f*sinf(.83f*l),.013f+.013f*cosf(1.22f*l),.21f-.36f*ss(.05f,.91f,a)+.019f*sinf(2.22f*l));
            eye=V(24.5f+8.f*sq(a-.48f)-3.3f*sinf(PI*a),ship.o.y+3.28f+1.26f*sinf(1.18f*l)-1.11f*bell(l,2.39f,1.7f)+4.1f*ss(.41f,.79f,a),-1265.f+42.83f*l);
            look=ship.o+V(-2.5f+2.f*a,2.11f-.23f*sinf(a*PI),5.9f-10.9f*a);
            lens=.887f+.08f*a;roll=-.041f+.049f*ss(.04f,.93f,a);
            beam=.81f;
        }else if(take==ABORT){
            // Continuing the right bank from the cockpit. A 341 m radius at
            // 53.5 m/s keeps the entire arc over the water. In the new cut
            // there is no low pass, no runway set and no displaced snow.
            float a0=.475f,omega=.157f,ang=a0+omega*l,radius=341.f;
            float rise=4.47f*l+.47f*sinf(1.57f*l);
            ship=Axis({58.f+radius*(cosf(a0)-cosf(ang)),154.f+rise,-512.f+radius*(sinf(ang)-sinf(a0))},
                ang,.101f+.013f*cosf(1.11f*l),-.552f-.174f*ss(.0f,2.23f,l)+.074f*ss(3.26f,6.f,l)+.016f*sinf(2.38f*l));
            eye=V(95.f+5.48f*l,165.9f+5.73f*l+18.4f*ss(.83f,4.73f,l),-374.f+7.96f*l);
            V right=un(cross(Y,ship.o-eye));
            float lag=mix(-.105f,.121f,ss(.12f,.945f,a));
            lens=1.342f-.288f*bell(l,2.61f,1.62f)+.247f*ss(3.71f,5.8f,l);
            look=ship.o+V(0,3.f+.76f*cosf(l*1.43f)+3.2f*ss(.37f,.78f,a),0)+right*(lag*len(ship.o-eye)/lens);
            roll=.012f-.063f*bell(l,2.97f,1.446f)+.021f*ss(.61f,.988f,a);
            beam=1;
        }else if(take==CIRCLE){
            // We find the same aircraft twenty-three seconds into the same
            // turn. The camera ship tracks the tangent at the outer wing.
            float a0=.475f,omega=.157f,radius=341.f;
            float ang=a0+omega*(23.f+l);
            float phi=a0+omega*23.f-.053f;
            V forward=V(sinf(phi),0,cosf(phi)),right=cross(Y,forward);
            V start(58.f+radius*(cosf(a0)-cosf(phi)),0,-512.f+radius*(sinf(phi)-sinf(a0)));
            float rise=206.f+3.81f*l+.47f*sinf(1.346f*l);
            ship=Axis({58.f+radius*(cosf(a0)-cosf(ang)),rise,-512.f+radius*(sinf(ang)-sinf(a0))},
               ang,.071f,-.423f-.317f*ss(.01f,.69f,a)+.113f*ss(.68f,1.f,a));
            eye=start-right*(55.912f-11.84f*l)+Y*(ship.o.y-2.94f+7.81f*a)+forward*(-5.81f+33.16f*l);
            look=ship.o+right*(5.3f-5.f*a)+Y*(2.45f+1.9f*a)+forward*(3.25f-6.8f*a);
            lens=1.57f+1.01f*a;roll=.107f-.153f*sinf(a*PI);
        }else if(take==LAND){
            float b=(frame-Rescue::mains)/24.f,q=max(0.f,b);
            bump=.117f*ss(-.018f,.11f,b)-.065f*ss(.11f,.32f,b)+.039f*ss(.32f,.51f,b)+.011f*sinf(q*16.f)*expf(-q*.62f);
            float pitch=.072f-.010f*ss(-2.2f,0.f,b)-.047f*ss(.12f,.985f,b)-.019f*ss(.91f,1.14f,b)+.004f*ss(1.15f,1.41f,b);
            float ht=max(0.f,-b)*(1.24f+.113f*b)+.854f*sinf(pitch)+.008f*ss(0.f,.33f,b)*sinf(24.1f*q)*expf(-q*.68f);
            ship=Axis({.3f*cosf(l*.81f),ht,float(Rescue::downstrip(l))},-.012f*ss(1.87f,-1.3f,b),pitch,.022f*ss(.3f,-1.21f,b)*sinf(1.95f*l));
            eye=V(21.1f+6.6f*sq(a*2-1),1.77f+.62f*sq(a*2-1)+2.76f*ss(.49f,.98f,a),ship.o.z+12.7f-35.2f*a);
            look=ship.o+V(-1.12f,1.95f+.33f*cosf(l*1.08f),1.f+1.37f*sinf(a*PI));
            lens=1.003f+.057f*sinf(a*PI);roll=-.013f+.005f*sinf(2.34f*l);
        }else{
            ship=Axis({15.9f,-.002f,394.2f+5.29f*(1.f-sq(1-ss(-.53f,.67f,a)))},.18f,0,0);
            bump=.084f;rev=.74f-.67f*ss(.05f,.96f,a);
            beam=pulse(frame,Rescue::thanks(0),6.26f)+pulse(frame,Rescue::thanks(1),6.51f);
            // The ambulance brakes in its own lane, outside the wingtip.
            // Its nose follows the bend in the tyre path even at a crawl.
            float q=Rescue::vanRemaining(l);
            float rock=.0027f*sinf(7.34f*l)*q-.006f*bell(l,4.41f,.265f)+.002f*bell(l,4.82f,.187f);
            van=Axis({float(Rescue::vanX(l)),0,float(Rescue::vanZ(l))},PI+Rescue::vanYaw(l),rock);
            blue=.1f+1.18f*q8(max(0.f,cosf(10.81f*l-1.4f)))+.72f*q8(max(0.f,cosf(10.81f*l+1.83f)));
            eye=V(29.4f-7.47f*a,1.43f+.78f*a,424.8f-3.84f*a);look=ship.o+V(3.29f-1.29f*a,2.31f,1.f);
            lens=.856f-.052f*a;roll=-.009f;
        }
        ship.o.y-=bump;
    }
    // Solve each strut against the strip after pitch, roll and recoil.
    // Landing load moves the fuselage and flattens the contact patch, while
    // keeping both main wheels planted as the nose leg takes its share.
    V hub(int side)const{
        bool nose=side==0;
        V p(1.796f*side,nose?.284f:.381f,nose?5.144f:-.854f);
        if(take!=LAND&&take!=ANSWER)return p;
        const float age=take==LAND?float(s-Rescue::axle(nose)):5.f;
        float load=ss(0,.12f,age)-.31f*ss(.12f,.3f,age)+.13f*ss(.3f,.51f,age);
        float ground=(nose?.284f:.384f)*(1.007f-.046f*load);
        float lift=(ground-ship.at(p).y)/ship.u.y;
        p.y+=age<-.0001f?max(0.f,lift):lift;
        return p;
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
