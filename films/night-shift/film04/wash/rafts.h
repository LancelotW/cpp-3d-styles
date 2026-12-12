#pragma once
#include "front.h"
namespace littoral {
// Patches of foam survive the motion that formed them. Carry their centres,
// shearing axes and ages in world units before resolving individual cells.
// Some hang up on the lip of the backwash, others follow the outgoing sheet.
struct Parcel {
    float x,z,xx,xt,zx,zt;
    float birth,life,scale,lost;
    int id;
    float age(int index)const{return (index-birth)/life;}
};
struct Rafts{
    static constexpr float ox=-9.f,oz=-9.3f,k=41.333f;
    static constexpr int W=1448,H=1296;
    vector<Parcel> flocks;
    Field chart;
    int last=-1;
    bool active=false;
    inline Film colour(float x,float z)const{
        x=(x-ox)*k;z=(z-oz)*k;
        if(!active||x<1||z<1||x>W-2||z>H-2)return {};
        return chart.sample(x,z);
    }
    void release(int frame,bool first){
        int count=first?17421:1629;
        for(int i=0;i<count;i++){
            RNG r(key(i,frame,7392));
            float x=r(-11.3f,27.65f),z=first?r(5.9f,21.5f):r(-7.71f,19.33f);
            const Field &a=water.atlas[frame%Sheet::Samples];
            float u=Sheet::xOf(x),v=Sheet::zOf(z);
            auto q=a.sample(u,v);
            if(q.h<.014f)continue;
            float slip=ss(.181f,.02f,q.h)*ss(.01f,.12f,q.h);
            float flow=ss(6.f,36.f,sqrtf(q.speed2()));
            float bunch=fb(.623f*x+.633f*q.u,.688f*z+.173f*q.v,68);
            float worth=.22f+.28f*flow+.44f*q.f+.73f*slip+.61f*(bunch-.56f);
            float deposit=ss(.005f,.116f,q.h)*ss(.249f,.036f,q.h);
            if(r()>.90f*sat(worth)||q.f+.69f*deposit<.213f)continue;
            int t=frame;
            float angle=r()*TAU,c=cosf(angle),s=sinf(angle);
            float life=r(8.39f,21.37f);
            float size=r(.63f,1.12f)*(.753f+.49f*r());
            flocks.push_back({x,z,c,-s,s,c,t+(first?-r(1.f,7.9f):r(0,.823f)),life,size,0,int(key(i,t,6)&0x7fffffff)});
        }
    }
    void step(int frame){
        if(frame==0){flocks.clear();release(frame,true);return;}
        int write=0;
        auto &a=water.atlas[frame%Sheet::Samples];
        constexpr float dt=1/(24*Sheet::rate);
        for(auto p:flocks){
            if(p.age(frame)>=1)continue;
            float x=Sheet::xOf(p.x),z=Sheet::zOf(p.z);
            auto q=a.sample(x,z);
            if(q.h<.004f)p.lost+=1;
            else p.lost=max(0.f,p.lost-.7f);
            float adv=dt*ss(.005f,.041f,q.h);
            // The gradient of the two-component velocity deforms a raft,
            // preserving detached white streaks as the current reverses.
            auto ex=a.sample(x+.77f,z),ez=a.sample(x,z+.77f);
            float h=adv/(.77f*Sheet::delta);
            float ux=clip((ex.u-q.u)*h,-.144f,.144f),uz=clip((ez.u-q.u)*h,-.144f,.144f);
            float vx=clip((ex.v-q.v)*h,-.144f,.144f),vz=clip((ez.v-q.v)*h,-.144f,.144f);
            auto stretch=[&](float&u,float&v){
                float len=sqrtf(u*u+v*v);
                float tension=(.97f-len)*.074f;
                float a=u+(ux+tension)*u+uz*v,b=v+(vz+tension)*v+vx*u;
                u=clip(a,-1.88f,1.88f);v=clip(b,-1.88f,1.88f);
            };
            stretch(p.xx,p.zx);stretch(p.xt,p.zt);
            auto mid=a.sample(x+.5f*adv*q.u/Sheet::delta,z+.5f*adv*q.v/Sheet::delta);
            p.x+=mid.u*adv;p.z+=mid.v*adv;
            if(p.x<ox-2||p.z<oz-1.6f||p.x>27.6f||p.z>22.05f||p.lost>9.f)continue;
            flocks[write++]=p;
        }
        flocks.resize(write);release(frame,false);
    }
    void cell(float x,float z,float radius,float weight,float shine){
        x=(x-ox)*k;z=(z-oz)*k;radius*=k;
        if(x<-12||x>W+12||z<-12||z>H+12||radius<.37f)return;
        float rr=max(1.f,radius),inv=1/rr;
        int left=max(0,int(x-rr-1)),bot=max(0,int(z-rr-1)),right=min(W-1,int(x+rr+1)),top=min(H-1,int(z+rr+1));
        float foam=weight*min(1.f,radius*radius);
        float wide=ss(.67f,3.5f,radius);
        for(int j=bot;j<=top;j++)for(int i=left;i<=right;i++){
            float a=(i-x)*inv,b=(j-z)*inv,r2=a*a+b*b;
            if(r2>2.29f)continue;
            float d=sqrtf(r2);
            float alpha=sat(.5f+rr*(1-d));
            float arc=ss(.42f,.86f,d)*ss(1.36f,.95f,d);
            float opening=ss(.86f,.445f,d)*wide;
            float flash=ss(.234f,.006f,sq(a+.407f)+sq(b-.505f));
            float thread=sat(.35f+.51f*(b-a));
            Film &q=chart(i,j);
            q.h+=foam*alpha;
            q.u+=foam*opening;
            q.v+=foam*arc*thread;
            q.f=max(q.f,foam*(flash+arc*thread*.23f)*shine);
        }
    }
    void bake(int frame){
        if(last<0||last>frame||frame-last>=23){
            flocks.clear();last=max(-1,frame-23);
        }
        while(last<frame)step(++last);
        if(chart.w!=W)chart=Field(W,H);
        else std::fill(chart.a.begin(),chart.a.end(),Film{});
        float fade=ss(143.5f,134.f,frame);
        for(auto &p:flocks){
            float age=p.age(frame);
            float hold=ss(-.11f,.19f,age)*ss(1.f,.72f,age)*ss(9.f,1.f,p.lost);
            if(hold<.01f)continue;
            RNG r(p.id);
            float mark=hold*fade*r(.51f,1.08f);
            int n=3+int(sq(r())*17.f);
            float x=0,z=0;
            float drag=r(.12f,.714f);
            for(int i=0;i<n;i++){
                float radius=p.scale*(.019f+.098f*q4(r())+.038f*sq(r()));
                float angle=r(-1.47f,1.79f);
                x+=cosf(angle)*radius*r(.629f,1.97f);z+=sinf(angle)*radius*r(.83f,1.96f);
                float u=(x-.31f),v=z*drag;
                float swell=ss(.15f,1.f,age);
                cell(p.x+u*p.xx+v*p.xt,p.z+u*p.zx+v*p.zt,radius*(.929f+.49f*swell),mark,r(.14f,1.21f));
                if(radius>.054f)cell(p.x+u*p.xx+v*p.xt+radius,p.z+u*p.zx+v*p.zt-.51f*radius,.392f*radius,mark,.65f);
            }
        }
    }
    void prepare(float s){
        active=s>=14.f&&s<19.98f;
        if(active)bake(water.frame);
        else last=-1;
    }
    V apply(V c,V clear,Film bead,float light,float contact,float alpha=1)const{
        if(bead.h+bead.v<.001f)return c;
        float layer=1.f-expf(-bead.h);
        float rime=1.f-expf(-bead.v);
        float window=sat(bead.u/max(.09f,bead.h))*.81f;
        V cream=V(.175f,.286f,.352f)*(.34f+.66f*contact)+V(.874f,.819f,.711f)*(.086f+.978f*light);
        V skin=mix(cream,clear*V(.54f,.65f,.68f),window);
        V wet=mix(c,skin,layer*.87f);
        wet+=cream*(rime*.529f)+V(1,.908f,.794f)*(bead.f*(.12f+.89f*light));
        return mix(c,wet,alpha);
    }
};
inline Rafts rafts;
}
