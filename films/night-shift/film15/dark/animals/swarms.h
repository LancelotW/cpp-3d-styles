#pragma once
#include "amphipod.h"
#include "shedding.h"
namespace animals::amphipods {
// The visible winter atlas uses alternating diagonals. A mouth on one of
// those triangles has to go with it as the surrounding membrane recedes.
struct Patch{
    V site[3];
    float weight[3];
    static float angle(int j){
        float f=(j-102.f)/(j<102?102.f:205.f);
        float c=f<0?.37f:.55f;
        return PI*.5f*(1.f+f*(c+(1-c)*abs(f)));
    }
    Patch(float x,float a){
        bool caudal=x>=1.26f;
        float top=caudal?1.26f:-2.77f,end=caudal?5.36f:1.26f;
        int m=caudal?102:233;
        float j0=a/(PI*.5f)-1.f,c=j0<0?.37f:.55f;
        float w=.5f*(sqrtf(c*c+4.f*(1-c)*abs(j0))-c)/(1.f-c);
        int j=std::clamp(int(floorf(102.f+(j0<0?-102.f:205.f)*w)),0,306);
        int i=std::clamp(int((x-top)*m/(end-top)),0,m-1);
        float x0=mix(top,end,float(i)/m),x1=mix(top,end,float(i+1)/m);
        float y0=angle(j),y1=angle(j+1);
        float u=sat((x-x0)/(x1-x0)),v=sat((a-y0)/(y1-y0));
        auto knot=[&](int r,int h,int k,float t){
            site[r]=V(h?x1:x0,k?y1:y0,0);weight[r]=t;
        };
        if((i+j+(caudal?1:0))&1){
            if(u+v>1.f){knot(0,0,1,1-u);knot(1,1,0,1-v);knot(2,1,1,u+v-1);}
            else{knot(0,0,0,1-u-v);knot(1,1,0,u);knot(2,0,1,v);}
        }else{
            if(u>v){knot(0,0,0,1-u);knot(1,1,0,u-v);knot(2,1,1,v);}
            else{knot(0,0,0,1-v);knot(1,1,1,u);knot(2,0,1,v-u);}
        }
    }
    float gate(const cetus::Pose&pose)const{
        float total=0;
        for(int i=0;i<3;i++)total+=pose.margin(site[i].x,site[i].y,-1)*weight[i];
        return total;
    }
    Axes wall(const cetus::Pose&pose)const{
        V p[3],at;float a=0;
        for(int i=0;i<3;i++){
            p[i]=pose.skin(site[i].x,site[i].y);
            at+=p[i]*weight[i];a+=site[i].y*weight[i];
        }
        V radial=V(0,cosf(a),-sinf(a));
        V n=un(cross(p[1]-p[0],p[2]-p[0]));
        if(dot(n,radial)<0)n=-n;
        n=un(.741f*n+.259f*radial);
        V v=un(cross(X,n)),u=un(cross(n,v));
        return {at,u,n,v};
    }
};
struct Group{
    float x,a,w,h,arrival,spread;
    int number;
    bool fold=false;
};
struct Banquet{
    int id;
    float x,a,L,arrive,leave,phase,tempo,turn,seek,cling;
    float nip,aim,slant;
    bool hidden,burial;
    V drift,exit;
    Axes bridge;
    Banquet(int id,const Group&g,RNG&r):id(id){
        x=clip(g.x+g.w*(r()+r()+r()-1.5f),-2.644f,2.124f);
        a=clip(g.a+g.h*(r()+r()+r()-1.5f),.603f,2.226f);
        L=.0067f+.0213f*sq(r());
        if(r.test(.083f))L=r(.027f,.0437f);
        phase=r(0,TAU);tempo=r(3.21f,6.21f);
        turn=r(-PI,PI);seek=r(.004f,.0218f);cling=r(.142f,.246f);
        nip=r(.027f,.142f);
        aim=r(.364f,1.273f);slant=r(-.83f,.739f);
        float speed=r(.714f,1.541f);
        float entry=r.test(.849f)?1:-1,direction=x<-.3f?-1:1;
        if(r.test(.214f))direction=-direction;
        drift=V(entry*r(.43f,1.132f),r(.211f,.861f),-r(.06f,.306f))*speed;
        exit=V(direction*r(.489f,1.317f),r(.316f,1.173f),-r(.106f,.292f))*speed;
        hidden=r.test(g.fold?.863f:.438f);burial=r.test(g.fold?.91f:.557f);
        if(g.fold)nip*=.547f;
        float last=.045f+.084f*r();
        float lo=88.5f,hi=98.93f;
        Patch spot(x,a);
        for(int i=0;i<12;i++){
            float u=.5f*(lo+hi);
            if(spot.gate(dark::whale(u))>last)lo=u;else hi=u;
        }
        leave=lo-r(.091f,1.182f);
        if(x>1.13f)leave=min(leave,94.351f+r(-.549f,.96f));
        if(a>1.97f)leave=min(leave,93.3f+r(-.82f,.87f));
        arrive=min(leave-r(.759f,1.827f),g.arrival+g.spread*(r()+r()-.8f));
        leave=min(leave,arrive+r(1.134f,4.71f));
        bridge=terrain(dark::whale(leave),leave);
    }
    Patch address(float t)const{
        float k=phase+tempo*(t-87.f);
        float dx=seek*(.821f*sinf(.516f*k)+.197f*sinf(1.623f*k));
        float da=seek*(.583f*sinf(.729f*k+.71f)+.289f*cosf(1.497f*k));
        return Patch(x+dx,a+da);
    }
    Axes terrain(const cetus::Pose&p,float t)const{return address(t).wall(p);}
    bool awake(float t)const{
        return t>arrive-(hidden?.419f:8.21f)&&t<leave+(burial?.423f:8.87f);
    }
    V point(const cetus::Pose&pose,float t,V&up,V&rest)const{
        float entry=arrive-t,retreat=t-leave;
        auto b=retreat>0&&!burial?bridge:terrain(pose,t);
        float u=phase+(t-87.f)*tempo;
        float spike=q8(sin01(.828f*u))*arc(t,arrive+.014f,arrive+.391f,leave-.35f,leave-.014f);
        float distance=cling*L+.033f*L*sinf(u*2.78f);
        float angle=turn+.623f*sinf(u*.618f)+.382f*cosf(.939f*u)+.148f*sinf(u*2.813f);
        rest=un(b.a*cosf(angle)+b.c*sinf(angle)+b.b*(.123f+.031f*sinf(u*3.f)+.487f*spike));
        V radial(0,cosf(a),-sinf(a));
        V p=b.p+b.b*distance+radial*(nip*spike);
        up=b.b;
        if(entry>0||retreat>0){
            bool incoming=entry>0;
            float f=max(entry,retreat);
            if(incoming?hidden:burial){
                p-=b.b*(L*.917f*ss(.031f,.328f,f));
            }else{
                V course=incoming?drift:exit;
                float time=f*f/(f+.184f);
                float start=ss(.023f,.717f,f);
                float chord=.472f+.174f*sin01(phase+time*2.16f);
                float cast=ss(0,1.443f,f);
                V air=V(.061f*sinf(u*1.76f),.121f*sinf(u*.877f),.062f*cosf(u*1.612f));
                p+=course*time;
                p+=air*(.27f+.81f*cast)*start;
                p+=V(slant*.279f,.11f,-chord)*ss(.031f,1.268f,f);
                p-=Z*(.177f*ss(.04f,.336f,f));
                p.z=max(-2.961f,p.z);
                up=un(mix(up,Y,.69f*ss(.121f,.73f,f)));
                if(f<.98f&&pose.loss<.451f&&p.z> -1.331f){
                    float d=pose.distance(p);
                    p+=b.b*max(0.f,.172f*L-d)*ss(.07f,.18f,f);
                }
            }
        }
        return p;
    }
    Amphipod sample(const cetus::Pose&p,const cetus::Pose&prior,float t)const{
        V up,idle,a,b;
        V now=point(p,t,up,idle),old=point(prior,t-.012f,a,b);
        V v=(now-old)/.012f;
        float k=phase+(t-87.f)*tempo;
        float g=ss(.019f,.181f,max(hidden?-1.f:arrive-t,burial?-1.f:t-leave));
        V tail=un(mix(idle,-un(v),g));
        if(abs(dot(tail,up))>.883f)up=un(up+ortho(tail)*.91f);
        V wide=un(cross(tail,up));
        float roll=(.182f+.431f*g)*sinf(k*1.472f+phase);
        up=un(up*cosf(roll)+wide*sinf(roll));
        float curl=.179f+.194f*sin01(1.976f*k)-.117f*g+.328f*q8(sin01(1.621f*k));
        return {id,L,t,curl,.327f+.673f*g,now,tail,up,v};
    }
};
inline const vector<Banquet>& colony(){
    static const vector<Banquet> field=[](){
        constexpr Group choir[]={
            {-1.578f,1.372f,.293f,.163f,87.341f,1.77f,54},
            {-.788f,1.38f,.359f,.159f,88.387f,1.464f,89},
            {-.991f,1.056f,.27f,.167f,89.773f,1.171f,49},
            {-.216f,1.379f,.218f,.145f,89.21f,2.152f,59},
            {.649f,1.451f,.312f,.291f,90.081f,1.583f,54},
            {-1.852f,1.742f,.297f,.343f,90.217f,1.745f,41},
            {-2.338f,1.21f,.247f,.113f,91.802f,2.617f,39},
            {.164f,.904f,.307f,.251f,90.274f,1.638f,43},
            {1.446f,1.178f,.496f,.321f,90.773f,1.561f,37},
            {-1.156f,1.766f,.411f,.176f,88.643f,1.473f,36},
            {-1.566f,1.228f,.118f,.068f,87.919f,1.142f,81,true},
            {-.963f,1.317f,.139f,.072f,89.245f,.814f,86,true},
            {-.174f,1.528f,.167f,.085f,89.442f,1.07f,73,true},
            {.484f,1.263f,.18f,.067f,90.287f,.814f,55,true}
        };
        vector<Banquet> result;result.reserve(740);
        for(int j=0;j<int(std::size(choir));j++){
            auto&g=choir[j];
            for(int i=0;i<g.number;i++){
                RNG r(key(i,j,313));
                Banquet candidate(32+int(result.size()),g,r);
                bool free=true;
                for(auto& b:result)if(sq(b.x-candidate.x)+sq(b.a-candidate.a)<sq(.436f*(b.L+candidate.L))){
                    free=false;break;
                }
                if(free)result.push_back(candidate);
            }
        }
        return result;
    }();
    return field;
}
inline void yield(Amphipod&k,const trawl::Cast&cast,const vector<sleeve::Eel>&eels){
    V& p=k.centre;
    auto detour=[&](V q,float wall){
        V d=p-q;float r2=len2(d);
        if(r2>=sq(wall+.021f)||r2<1.e-13f)return;
        float r=sqrtf(r2);
        float d0=max(0.f,wall+.014f-r);
        float offset=d0*(1.f-.0114f/(d0+.0114f));
        p+=d*(offset/r);
    };
    for(auto&f:cast.company){
        if(len2(f.ring[28].f.p-p)>sq(f.L*.67f+.07f))continue;
        for(int i=0;i<=f.count;i+=2){
            V q=f.ring[i].f.p;
            if(len2(p-q)>sq(f.L*.148f+.072f))continue;
            auto size=f.size(i/float(f.count));
            detour(q,f.L*max({size.x,size.y,size.z})+.343f*k.L);
        }
    }
    for(const auto&e:eels){
        if(p.z<e.low.z-.067f||p.z>e.high.z+.067f||p.y<e.low.y-.067f||p.y>e.high.y+.067f||
           p.x<e.low.x-.067f||p.x>e.high.x+.067f)continue;
        for(int j=0;j<=sleeve::nodes;j+=2)detour(e.p[j],e.r[j]+.386f*k.L);
    }
}
inline void feast(Scene&s,const trawl::Cast&cast,const vector<sleeve::Eel>&eels){
    auto old=s.velocity;bool shadow=s.shadow;
    auto past=dark::whale(s.s-.012f);
    for(auto& site:colony()){
        float t=s.s;
        if(!site.awake(t))continue;
        Amphipod k=site.sample(s.pose,past,t);
        if(!s.visible(k.centre,k.L+.082f))continue;
        if(k.L*detail(s,k.centre)<.841f)continue;
        yield(k,cast,eels);
        Hopper(s,k).draw();
    }
    s.velocity=old;s.shadow=shadow;
}
}
