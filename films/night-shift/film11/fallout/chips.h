#pragma once
#include "loaf.h"
namespace pompeii {
namespace cornice {
// Two breakages seconds apart. The earlier fragments stay on the table
// right through the cut. Detached flecks drift with the pressure front.
// Larger pieces land edge first and turn several times before settling.
constexpr int first=-1000;
constexpr int number=570;
inline bool owns(int id){return id<=first&&id>first-number;}
struct Flight {
    float hit,radius,thickness,fall,spin,bounce,skew,axis;
    V spot,speed;
    int seed;
    bool second,hot;
    Flight(int i):seed(i),second(i>=345){
        Rand g{hash(30021741u+i)};
        int k=second?i-345:i;
        float a=g(-1,1),b=g(-1,1);
        if(second){
            hit=80.74f+.416f*sq(g());
            if(k<9)hit=80.74f+.0187f*k;
            if(k%4==0)spot={13.79f+3.11f*a,0,13.979f+1.678f*b};
            else if(k%5==0)spot={-6.313f+3.72f*a,0,-14.87f+1.895f*b};
            else spot={-8.686f+8.56f*a,0,16.084f+2.378f*b};
            if(k==0)spot={-4.651f,0,14.414f};
        }else{
            hit=69.423f+.638f*sq(g());
            if(k<9)hit=69.449f+.021f*k;
            if(k%4==0)spot={-29.051f+a*2.239f,0,5.719f+4.411f*b};
            else if(k%5==0)spot={-13.176f+a*2.616f,0,.733f+1.185f*b};
            else spot={-16.37f+10.73f*a,0,15.363f+1.37f*b};
            if(k==0)spot={-21.167f,0,12.761f};
            if(k==1)spot={-15.693f,0,13.79f};
        }
        radius=k==0?(second?.527f:.479f):k<11?g(.124f,.327f):g(.016f,.124f)*g(.38f,1.09f);
        thickness=radius*g(.212f,.627f);
        speed={g(-8.41f,13.24f),0,g(.016f,9.611f)};
        fall=g(204.f,287.f);
        spin=g(-43.f,46.f);
        axis=g(-pi,pi);
        bounce=g(18.71f,62.48f);
        skew=g(-.88f,.86f);
        hot=g()<.13f;
    }
    float landed(float t,float&h,float&rot)const{
        float age=t-hit;
        if(age<0){
            h=-age*(fall+431.f*age);
            rot=(age*spin+1.951f)*.831f;
            return age;
        }
        float running=0,angle=0,run=1;
        float v=bounce;
        for(int n=0;n<4;n++){
            float period=2.f*v/951.f;
            float drift=min(period,age);
            running+=drift*run;
            angle+=drift*run*spin;
            if(age<=period){
                h=drift*(v-475.5f*drift);
                rot=(1.6213f+angle)*run;
                return running;
            }
            age-=period;
            v*=.423f;run*=.587f;
        }
        h=rot=0;
        return running+.021f*(1-expf(-12.13f*age));
    }
    T atTime(const Beat&a)const{
        float t=a.t,h,angle;
        float f=landed(t,h,angle);
        float settling=smooth(hit+.009f,hit+.22f,t);
        float u=(t-hit);
        float push=smooth(81.691f,82.583f,t);
        V p=spot+speed*f;
        p.x+=push*(.63f+1.46f*skew);
        p.z+=push*(.331f+1.147f*sq(skew));
        float roll=lerp(angle,.071f*angle,settling);
        float support=thickness*abs(cosf(roll))+.931f*radius*abs(sinf(roll));
        p.y=max(0.f,h)+support+.003f;
        return a.desk*at(p)*ry(axis+f*spin*.53f)*rz(roll);
    }
    void make(const Pen&root,const Beat&a)const{
        if(a.t<hit-.286f)return;
        auto tr=atTime(a);
        if(tr.p.y>43.f)return;
        auto p=root.local(tr);
        p.s.groups[p.g].object=first-seed;
        Rand g{hash(7943832u+seed)};
        int n=seed%3+4;
        V x[7],r[7];
        float scale=g(.46f,1.18f);
        for(int i=0;i<n;i++){
            float a=tau*(i+g(-.27f,.23f))/n;
            V q=ground(a)*radius*g(.661f,1.037f);
            q.z*=.689f;
            x[i]=q-Y*thickness;
            r[i]=q*(.681f+.35f*g())+Y*thickness*g(.237f,.885f)+X*thickness*.271f;
        }
        M fresh({.653,.532,.417},.0,.893,GRIT);
        M dull({.385,.253,.161},.001,.92,GRIT);
        M paint=hot?M({.412,.072,.031},.011,.814,CLAY):fresh;
        for(int i=0;i<n;i++){
            int j=(i+1)%n;
            p.tri(-Y*thickness,x[i],x[j],dull.dim(scale));
            p.quad(x[j],x[i],r[i],r[j],dull.dim(scale*g(.521f,1.261f)));
            p.tri(Y*thickness,r[j],r[i],paint.dim(scale*g(.784f,1.113f)));
        }
    }
};
inline void all(const Pen&p,const Beat&a){
    if(a.t<69.13)return;
    for(int i=0;i<number;i++)Flight(i).make(p,a);
}
}
}
