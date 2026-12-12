#pragma once

namespace cetus {
// A local, section-wise approximation for placing benthic visitors on the
// trunk. These queries deliberately ignore fins, tubercles and encrustations.
// Negative denotes an interior point. Call roof for the upper intersection.
inline float Pose::distance(V worldPoint)const{
    float x=local(worldPoint).x;
    float inv=1.f/(scale*scale);
    for(int i=0;i<2;i++){
        Section s=section(clip(x,-7.f,6.489f));
        float dx=dot(worldPoint-s.p,s.along)*inv;
        x=clip(x,-7.f,6.489f)+dx;
    }
    Breadth b=profile(x);
    Section s=section(b.x);
    V d=worldPoint-s.p;
    float ey=dot(d,s.up)*inv,ez=dot(d,s.across)*inv;
    float shrink=ss(.147f,.84f,loss);
    float y0=mix(b.line,supportHeight(b),shrink)-backDrop(x,loss);
    float y=ey-y0,z=abs(ez);
    float h=max(.004f,y>.0f?b.top-b.line:b.line-b.bottom);
    float w=max(.004f,b.width);
    float a=atan2f(z*h,y*w);
    V on=skinLocal(b,a,ez<0?-1:1,loss,mode==CALF);
    float gap=sqrtf(y*y+z*z)-sqrtf(sq(on.y-y0)+sq(on.z));
    float over=max(-7.f-x,x-6.489f);
    if(over>0)gap=sqrtf(sq(over)+sq(max(0.f,gap)));
    if(mode==BED&&floor)gap=max(gap,(floor(worldPoint.x,worldPoint.z)-.072f-worldPoint.y)/scale);
    return gap*scale;
}
inline float Pose::roof(float x,float z)const{
    V q(x,root.y,z);
    float mid=local(q).x;
    Breadth b=profile(mid);
    if(mid<-7.43f||mid>6.97f)return -1.e6f;
    float lo=section(b.x).at(b.line,0).y;
    q.y=lo;
    if(distance(q)>0){
        float reach=max(.021f,b.top-b.bottom)*scale*.167f;
        bool hit=false;
        for(int k:{1,-1,2,-2,3,-3}){
            q.y=lo+reach*k;
            if(distance(q)<=0){lo=q.y;hit=true;break;}
        }
        if(!hit)return -1.e6f;
    }
    float hi=lo+2.54f*scale;
    for(int i=0;i<12;i++){
        q.y=(lo+hi)*.5f;if(distance(q)>0)hi=q.y;else lo=q.y;
    }
    return (lo+hi)*.5f;
}
inline V Pose::normal(V p)const{
    float eps=.006f*scale;
    auto d=[&](V n){return distance(p+n*eps)-distance(p-n*eps);};
    return un(V(d(X),d(Y),d(Z)));
}
}
