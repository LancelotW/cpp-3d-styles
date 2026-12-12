#pragma once
#include "plumes.h"
#include "scuttle.h"
namespace gill {
inline Camera photograph(const Take& q,const Calcite& bone){
    Camera c;
    float t=q.t,s=q.s;V jitter={sinf(s*.87f),sinf(s*1.02f+.91f),cosf(s*1.24f-.51f)};
    if(q.shot==BLOOM){
        Organism a(named(2913),bone,s);
        float k=1-powf(1-t,1.76f),u=ss(.093f,.956f,t);
        float field=10.4f+79.2f*powf(1-t,2.13f)-1.24f*ss(.73f,1,t);
        float pan=.472f+.737f*k+.063f*sinf(5.21f*t);
        float lift=.966f-.623f*k-.321f*ss(.57f,.975f,t);
        V away=V(sinf(pan)*cosf(lift),sinf(lift),cosf(pan)*cosf(lift));
        V p=mix(V(1.1f,3.72f,-5.4f),a.axis(.73f)+V(.35f,.638f,.25f),u)+
          V(-1.84f*sinf(PI*t),.52f*sinf(TAU*t),1.22f*sinf(PI*t))+jitter*(.0031f*field);
        float d=field*(1.17f+.275f*k);
        float z=mix(d+.91f,d+.14f,ss(.43f,.903f,t));
        c.set(q,p+away*d,p,field,mix(1.43f,.258f,k),-.112f+.15f*k+.007f*jitter.z,z);
    }else if(q.shot==BREATHE){
        constexpr int id=223,index=1;
        constexpr float phase=2.164f;
        Organism a(named(id),bone,s);
        Palp front(a,index),middle(a,(index+1)%4);
        float beat=s-120.f;
        float crawl=.362f+.391f*ss(.02f,.75f,t);
        Axes frame=front.frame(crawl);
        float lag=.079f+.191f*bump(126.17f,127.36f,128.88f,s);
        Organism wait(named(id),bone,s-lag);Palp delayed(wait,index);
        V entry=mix(front.at(crawl),delayed.at(crawl),.642f);
        float rotation=phase+.408f*(t-.5f);
        V angle=unit(radial(rotation)+Y*(.253f-.329f*t));
        float field=4.01f-2.028f*ss(.01f,.469f,t)+4.292f*ss(.527f,1.084f,t);
        float d=field*1.04f+1.49f;
        V right=unit(cross(-angle,Y));
        float slide=ss(2.17f,4.37f,beat)*ss(6.313f,4.67f,beat);
        V target=entry+frame.a*(.36f-.632f*ss(.102f,.705f,t))+Y*.066f-right*(.779f*slide);
        V eye=target+angle*d+jitter*.014f;
        // First the outer rim of the near comb. Pull through the spaces
        // to a second palp, returning in time to feel the current turn.
        float rack=ss(3.26f,4.367f,beat)*ss(6.047f,5.314f,beat);
        auto point=[](const Palp& a,float u,int side){
            float k=clip((u-.022f)/.952f*a.count()-.57f-.23f*side,.01f,a.count()-1.02f);
            int j=(int)k;
            return mix(a.leaf(side,j).at(.69f),a.leaf(side,j+1).at(.69f),sstep(k-j));
        };
        float cross=.76f-.54f*ss(.22f,2.72f,beat)+.48f*ss(7.82f,9.86f,beat);
        V near=mix(point(front,crawl,-1),point(front,crawl,1),cross);
        V far=mix(middle.at(crawl+.049f),point(middle,crawl+.049f,1),.32f);
        float focus=mix(dot(near-eye,-angle)-.011f,dot(far-eye,-angle)-.036f,rack);
        c.set(q,eye,target,field,.093f-.018f*rack,.255f-.316f*t+.016f*jitter.x,focus);
    }else {
        float k=ss(-.18f,.903f,t);
        Scuttle pose(s-132,bone);
        float back=ss(6.575f,8.317f,s-132);
        float z=-17.64f-4.81f*k+5.58f*back;
        V at=V(-17.9f,Calcite::spine(-17.9f,z)+.221f,z)+Y*(5.46f-3.55f*ss(.038f,.418f,t)+1.37f*ss(.702f,1.062f,t));
        at.y+=.572f*bump(6.545f,7.273f,7.911f,s-132);
        float field=25.96f-12.81f*ss(.042f,.531f,t)+6.73f*ss(.704f,1,t);
        V n=unit({-1,.072f+.118f*k,.366f-.65f*t});
        V p=at+n*(field*1.19f)+jitter*.064f;
        float f=mix(length(p-at),dot(pose.eye(1)-p,unit(at-p))-.044f,ss(1.78f,2.73f,s-132)*(.98f-.40f*pose.jump));
        c.set(q,p,at,field,.36f+.092f*t,-.061f+.083f*k,f);
    }
    return c;
}
} // gill
