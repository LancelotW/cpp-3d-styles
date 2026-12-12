#pragma once
#include "../shore/spiralPose.h"
namespace honey {
// The pose stores a reflected local z, so all angular motion is evaluated in
// the fixed right-handed beach coordinates. The integration centre is the
// mass centroid of the wall, not the origin at the aperture.
struct Axes {
    V a,b,c;
    Axes()=default;
    explicit Axes(const Pose& p):a(p.r()),b(p.u()),c(p.f()){}
    V world(V v)const{return a*v.x+b*v.y+c*v.z;}
    V body(V v)const{return {dot(a,v),dot(b,v),dot(c,v)};}
    void turn(V omega){
        float r2=len2(omega);
        float k=r2<.0001f?1.f-r2/6:sinf(sqrtf(r2))/sqrtf(r2);
        float j=r2<.0001f?.5f-r2/24:(1-cosf(sqrtf(r2)))/r2;
        auto swing=[&](V v){V d=cross(omega,v);return v+d*k+cross(omega,d)*j;};
        c=un(swing(c));b=un(cross(swing(a),c));a=cross(c,b);
    }
    ShellPose at(V p)const{
        ShellPose q=rest();
        q.yaw=atan2f(c.x,-c.z);q.pitch=atan2f(c.y,sqrtf(c.x*c.x+c.z*c.z));
        V r0=un(cross(c,Y));q.roll=atan2f(dot(a,cross(r0,c)),dot(a,r0));
        q.p=p-world(massCentre);
        return q;
    }
    float difference(const Axes&q)const{return sqrtf((len2(a-q.a)+len2(b-q.b)+len2(c-q.c))*.5f);}
};
struct SurfaceMass {
    struct Fragment {V p;float area,lip;};
    vector<Fragment> fragments;
    V inert;
    float mass=0;
    SurfaceMass(int n=62,int step=96){
        // Integrate the load-bearing outer turn, rolled edge and the corkscrew
        // of smaller turns. The inner wall overlaps the outer in projection.
        vector<V> prev(n+1),cur(n+1);
        for(int i=-4;i<=step*6;i++){
            float angle=TAU*max(0,i)/step;
            shellwork::Ring ring(5,angle);
            for(int j=0;j<=n;++j){
                float a=TAU*j/n;
                float t=ss(.05f,.95f,-cosf(a));
                float wall=.0165f+.003f*t+(.022f+.015f*t+.003f*sinf(4*a+5.f))*expf(-5*angle);
                float tip=-min(0,i)*.25f;
                V p=ring.point(a,.5f*wall*(1-cosf(PI*tip)),(.51f*wall+.003f)*sinf(PI*tip))*6.7f-massCentre;
                cur[j]=p;
                if(i==-4||j==0)continue;
                float area=len(cross(p-cur[j-1],prev[j]-p));
                float measure=area*wall*(i<0?.46f:1.f);
                mass+=measure; inert+=(V(len2(p))-sq(p))*measure;
                if(i<step*1.1f||((j&3)==0&&(i&3)==0))fragments.push_back({p,area*(i<step*1.1f?1:16),ss(.46f,.15f,angle)});
            }
            swap(cur,prev);
        }
        inert=inert/mass;
    }
};
struct Launch {
    float bearing=.69f;
    float angle=4.27f,skew=.19f,cant=.18f,rot=.0f;
    float speed=36,spin=11.5f,dive=3.7f,clear=.33f;
    float flow=32,run=.192f,spinLoss=1.7f,bed=1;
    float carve=-.093f,lift=.121f,wind=0;
};
struct Body {
    V p,v,w;
    Axes q;
    V heel,lip;
    float normal=0,edge=0,sink=0,slide=0;
    ShellPose pose()const{return q.at(p);}
};
struct Run{
    static constexpr int hz=1200;
    static constexpr float dt=1.f/hz;
    vector<Body> tape;
    V upstream;
    Launch l;
    void solve(const Launch& start,const SurfaceMass& model,float duration=.86f){
        l=start; tape.clear();
        V d=un(V(-sinf(l.bearing),0,-cosf(l.bearing))),k=cross(Y,d);
        upstream=-d;
        Body a;
        a.q=Axes(rest());
        a.q.turn(un(k+(d*l.carve+Y*l.lift)*l.wind)*(-l.angle));
        a.q.turn(d*l.cant+k*l.rot+Y*l.skew);
        a.v=d*l.speed-Y*l.dive;
        a.w=k*l.spin+Y*(l.spin*l.lift)+d*(l.spin*l.carve);
        float highest=-99;V up=a.q.body(Y);
        for(auto&e:model.fragments)highest=max(highest,-dot(e.p,up));
        a.p=Y*(highest+l.clear);
        tape.push_back(a);
        V moment=model.inert;
        for(int step=1;step<=int(duration*hz);step++){
            float t=step*dt,foam=ss(.33f,.028f,t);
            float push=ss(l.run+.123f,l.run-.108f,t);
            V flow=d*l.flow*push;
            V through=flow-a.v;
            float drag=(.37f+.73f*foam)+(.022f+.044f*foam)*len(through);
            V F=through*drag-Y*(981.f*(1-.47f*foam));
            V torque=0;
            float maxDip=0,force=0,edge=0,skate=0;
            V heel=0,lip=0;
            V up=a.q.body(Y);float sea=a.p.y;
            for(auto& node:model.fragments){
                float h=-dot(node.p,up)-sea;
                if(h<=0)continue;
                maxDip=max(maxDip,h);
                V r=a.q.world(node.p);
                V speed=a.v+cross(a.w,r);
                float pressure=max(.0f,(5350.f*h*(.47f+1.27f*h)-(80.f+39.f*ss(.201f,.363f,t))*sqrtf(h)*speed.y)*node.area);
                V side=speed-Y*speed.y;
                float slip=len(side),mu=(.328f-.19f*foam)+min(.168f,h*1.28f);
                V reaction=(Y-side*(mu/sqrtf(len2(side)+.183f)))*pressure;
                F+=reaction;torque+=cross(r,reaction);
                force+=pressure;edge+=pressure*node.lip;
                heel+=(a.p+r)*pressure;lip+=(a.p+r)*(pressure*node.lip);
                skate+=slip*pressure;
            }
            a.heel=heel/max(.00001f,force);a.lip=lip/max(.00001f,edge);
            a.normal=force;a.edge=edge;a.sink=maxDip;a.slide=skate/max(.00001f,force);
            V wb=a.q.body(a.w),inertia=wb*moment;
            V L=a.q.world(inertia);
            V net=torque-cross(a.w,L);
            a.w+=a.q.world(a.q.body(net)*(V(1/moment.x,1/moment.y,1/moment.z)))*dt;
            float wetted=sat(force/510.f);
            a.w*=1.f-dt*(l.spinLoss*(.52f+.48f*foam)+wetted*l.bed*(2.23f-.95f*foam+7.2f*ss(.237f,.427f,t)+6.8f*ss(4.1f,.61f,len(a.w))));
            a.v+=F*dt;
            a.v*=1.f-dt*wetted*(1.66f-.515f*foam);
            a.p+=a.v*dt;
            a.q.turn(a.w*dt);
            tape.push_back(a);
        }
    }
    Body state(float t)const{
        float x=clip(t*hz,0.f,float(tape.size()-1));int i=min(int(x),int(tape.size())-2);
        const Body& a=tape[i];const Body& b=tape[i+1];
        Body r=a;
        float u=x-i;
        r.p=mix(a.p,b.p,u);r.v=mix(a.v,b.v,u);r.w=mix(a.w,b.w,u);
        r.q.turn(r.w*(u*dt));
        if(t<0){r.p+=r.v*t;r.q.turn(r.w*t);}
        return r;
    }
};
}
