#pragma once
#include "../camera.h"

namespace blue::shoal {
// The startle travels across a school much faster than the animals swim.
// Each animal steers within a short-radius neighbourhood, avoids the moving
// hull, rolls into the turn and falls back into alignment after its burst.
struct Member {
    float length=0,beat=0,phase=0,alarm=0,split=0,bias=0,pace=0;
    int family=0;
};
struct State {
    V p,v;
    float bank=0;
};
struct Capsule {V root,axis;float inv,r;};
struct Barrier {
    vector<Capsule> surfaces;
    void link(V a,V b,float r){
        V d=b-a;surfaces.push_back({a,d,1/max(.0001f,len2(d)),r});
    }
    explicit Barrier(const cetus::Pose& p){
        link(p.spine(-6.28f),p.spine(-4.2f),.771f);
        link(p.spine(-4.07f),p.spine(.23f),1.239f);
        link(p.spine(.21f),p.spine(2.66f),.943f);
        link(p.spine(2.63f),p.spine(5.89f),.498f);
        for(int side:{-1,1}){
            link(p.fin(side,.0f),p.fin(side,.63f),.462f);
            link(p.fin(side,.63f),p.fin(side,.95f),.273f);
            link(p.fluke(side,0),p.fluke(side,.58f),.681f);
            link(p.fluke(side,.58f),p.fluke(side,.99f),.482f);
        }
    }
    V repel(V p,float margin,bool correct=false)const{
        V out;
        for(auto& c:surfaces){
            V w=p-c.root;
            V d=w-c.axis*sat(dot(w,c.axis)*c.inv);
            float q=len2(d);
            if(q<sq(c.r+margin)){
                float r=sqrtf(max(.00001f,q));
                float overlap=c.r+margin-r;
                out+=d*(correct?overlap/r:sq(overlap/margin)/r);
            }
        }
        return out;
    }
};
struct School {
    int shot,steps=0;
    float interval=1.f/12.f;
    static constexpr int buckets=32768;
    vector<int> head,chain;
    vector<State> left,right;
    vector<Member> fish;
    int grid(float x)const{return int(floorf(x*2.515f));}
    int bin(int x,int y,int z)const{return (U(x)*92773u+U(y)*15173u+U(z)*412031u)&(buckets-1);}
    static V flow(int family,V p,float clock){
        if(family==0)return un(V(.813f+.091f*sinf(p.x),.062f*sinf(.81f*p.z+.36f*clock),.273f*cosf(p.x*.681f+.215f*clock)));
        if(family==1)return un(V(-.867f,.117f*cosf(.8f*p.z),-.22f+.077f*sinf(1.184f*p.x)));
        if(family==2)return un(V(-.788f,-.143f,.446f-.187f*sinf(.247f*clock+.73f*p.x)));
        if(family==3)return un(V(.799f,-.164f,.22f*cosf(.71f*p.y+clock*.334f)));
        return un(V(-.82f,.17f*cosf(.443f*p.x+.8f*clock),-.22f));
    }
    void populate(int family,int count){
        RNG rng(7101339U+family*712135U);
        for(int i=0;i<count;i++){
            float t=rng(),r=sqrtf(rng()),theta=TAU*rng(),u=cosf(theta)*r,v=sinf(theta)*r;
            float x=2*t-1,rad=sqrtf(1-x*x);
            float gap=.29f+.71f*ss(.04f,.89f,noise(7.21f*t,family*1.08f,8311));
            float width=rad*(.57f+.844f*gap);
            u*=width;v*=width;
            V p;
            float onset=0,branch=0;
            if(family==0){
                p=V(-1.04f+4.97f*x,-5.19f+.553f*u+.327f*cosf(3.71f*x),1.48f+.842f*v+.83f*sinf(3.811f*x));
                onset=1.62f+x*.85f-.20f*v;
                branch=v+.26f*sinf(.917f*p.x)+.157f*u;
            }else if(family==1){
                p=V(-1.849f+3.06f*x,-7.47f+.382f*u+.429f*x,6.468f+.608f*v-.481f*cosf(4.06f*x));
                onset=2.942f-x*.63f+.081f*v;branch=v+u*.49f-.17f;
            }else if(family==2){
                p=V(4.055f+2.745f*x,-4.851f+.681f*u-.711f*x,-2.208f+.707f*v+.718f*cosf(2.32f*x));
                onset=3.846f+x*.512f-.192f*u;branch=u+.447f*x;
            }else if(family==3){
                p=V(-5.69f+3.24f*x,-23.94f+.883f*u-1.21f*x,-.78f+1.036f*v-.983f*cosf(3.28f*x));
                onset=.573f+x*.579f+.174f*v;branch=u+.312f*x;
            }else{
                p=V(2.64f+5.79f*x,-22.41f+1.014f*u+2.039f*x,1.613f+1.61f*v+.526f*cosf(3.76f*x));
                onset=1.143f+x*1.096f;branch=v-.411f*u;
            }
            float f=rng(),a=rng(),b=rng(),speed=.392f+.221f*f;
            float length=.118f+.034f*a+.038f*b;
            int sign=branch>.042f?1:-1;
            Member item{length,2.04f+1.26f*f,TAU*rng(),onset+rng(-.098f,.102f),float(sign),rng(-1,1),speed,family};
            p-=flow(family,p,-1)*.494f;
            left.push_back({p,flow(family,p,-1)*speed,.2f*item.bias});
            fish.push_back(item);
        }
    }
    explicit School(int shot):shot(shot){
        if(shot==BELOW){
            populate(0,1031);populate(1,461);populate(2,349);
        }else if(shot==WEIGHT){
            populate(3,422);populate(4,497);
        }
        head.resize(buckets);chain.resize(fish.size());right.resize(fish.size());
        if(!fish.empty()){
            advance();
            for(int k=0;k<10;k++)advance();
        }
    }
    float time()const{return (steps-11)*interval;}
    void advance(){
        std::fill(head.begin(),head.end(),-1);
        int n=int(left.size());
        for(int i=0;i<n;i++){
            V p=left[i].p;
            int b=bin(grid(p.x),grid(p.y),grid(p.z));
            chain[i]=head[b];head[b]=i;
        }
        float clock=time(),dt=interval;
        float t=clip(clock*24/(frames[shot]-1),0.f,1.f);
        Stage shotSetup=stage(shot,760,500,t);
        Barrier obstacle(shotSetup.whales[0]);
        V lens=shotSetup.cam.p;
        for(int i=0;i<n;i++){
            const State& a=left[i];const auto& f=fish[i];
            V p=a.p;V forward=un(a.v);
            V separate,flowing,center;
            int bx=grid(p.x),by=grid(p.y),bz=grid(p.z);
            float weighted=0;
            for(int x=bx-1;x<=bx+1;x++)for(int y=by-1;y<=by+1;y++)for(int z=bz-1;z<=bz+1;z++){
                int b=bin(x,y,z);
                for(int j=head[b];j>=0;j=chain[j]){
                    if(i==j)continue;
                    V delta=left[j].p-p;
                    float r=len2(delta);
                    if(r>.164f||r<.00001f)continue;
                    float v=sat(1-r/.164f);
                    if(dot(delta,forward)<-.196f)v*=.16f;
                    weighted+=v;flowing+=left[j].v*v;center+=delta*v;
                    if(r<.038f){
                        float d=sqrtf(r);
                        separate-=delta*(sq(sat(1-d/.195f))*4.13f/d);
                    }
                }
            }
            float since=clock-f.alarm;
            float panic=ss(-.017f,.164f,since)*expf(-1.475f*max(0.f,since-.265f));
            float release=ss(.016f,.598f,since);
            float loose=ss(.813f,3.87f,since);
            V offset=obstacle.repel(p+a.v*.267f,.874f);
            V toLens=p-lens;
            float d2=len2(toLens);
            if(d2<5)offset+=un(toLens)*(3.31f*ss(5,.24f,d2));
            float sway=sinf(.79f*clock+.583f*p.x+.137f*p.z);
            V evade;
            if(f.family==0)evade=V(.216f+.321f*sway,-.11f+.19f*loose,f.split);
            else if(f.family==1)evade=V(-.871f,-.301f+f.bias*.19f,f.split*.724f);
            else if(f.family==2)evade=V(.592f,.2f*f.split,-1.f);
            else if(f.family==3)evade=V(-.745f,.313f+f.split*.553f,-.481f);
            else evade=V(.614f,.697f,f.split*.671f);
            V intent=mix(flow(f.family,p,clock),un(evade),release);
            intent+=V(.168f*sway,.135f*sinf(.613f*p.x+.779f*clock),.137f*cosf(.489f*clock+.683f*p.z));
            float individual=sin(.667f*clock+f.phase+.27f*p.x);
            intent+=V(.125f*f.bias,.098f*individual,.133f*sinf(1.2f*clock+f.phase));
            float total=1/(weighted+.63f);
            V next=intent*(1.025f+.511f*panic)+separate*.804f+center*(1.49f*total)+flowing*(1.06f*total)+offset*1.34f;
            float thrust=f.pace+panic*(1.176f+.284f*f.bias)+release*(.101f+.092f*loose);
            V updated=un(mix(forward,un(next),.371f+.331f*panic));
            float turn=dot(cross(forward,updated),Y);
            V speed=updated*mix(len(a.v),thrust,.473f);
            V q=p+speed*dt;
            q+=obstacle.repel(q,.093f,true)*.687f;
            float bank=clip(1.99f*turn+f.split*(.64f*panic)+.069f*individual,-.992f,.992f);
            right[i]={q,speed,mix(a.bank,bank,.48f)};
        }
        swap(left,right);steps++;
    }
    void seek(float s){while(time()<=s)advance();}
    State sample(int i,float s)const{
        auto& a=right[i];auto& b=left[i];
        float t=sat(1+(s-time())/interval);
        float l=t*(1-t);
        V p=mix(a.p,b.p,sm(t))+((1-t)*a.v-t*b.v)*(l*interval);
        return {p,mix(a.v,b.v,t),mix(a.bank,b.bank,t)};
    }
};
}
