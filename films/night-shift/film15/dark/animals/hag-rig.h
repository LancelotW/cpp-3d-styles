#pragma once
#include "hag-basin.h"
namespace animals::sleeve {
constexpr int nodes=52;
enum Part{MANTLE=100,CAUDAL=154,TENDRIL=155,ORAL=156,SAC=157};
// Cross-section in radii. The flattened sensory head gives way to a round
// trunk, then to the laterally compressed caudal paddle.
inline float breadth(float u){
    return (.242f+.337f*ss(0,.021f,u)+.191f*ss(.006f,.094f,u)+.23f*ss(.067f,.303f,u))
          *(1-.159f*ss(.521f,.815f,u)-.574f*ss(.748f,.974f,u)-.261f*ss(.916f,1.f,u));
}
inline float tailRound(float u){return sqrtf(sat(1.f-sq(max(0.f,(u-.928f)/.072f))));}
inline float depth(float u){
    return (.123f+.255f*ss(0,.016f,u)+.354f*ss(.011f,.09f,u)+.273f*ss(.065f,.232f,u))
          *(1-.07f*ss(.517f,.773f,u)-.371f*ss(.741f,.939f,u))*tailRound(u);
}
struct Eel {
    int id=0;
    float L,R,seed,phase,t,speed;
    V pigment;
    V p[nodes+1],rest[nodes+1],drift[nodes+1];
    float r[nodes+1],silt[nodes+1]{};
    V low,high,velocity;
    Eel(int i,float length,float mass,float seconds,V color):id(i),L(length),R(length*mass),t(seconds),pigment(color){
        seed=h(779,i)*TAU;speed=3.94f+2.87f*h(i,61);
        phase=speed*t+seed+.403f*sinf((1.45f+.51f*h(i,27))*t+seed);
        for(int j=0;j<=nodes;j++){
            float u=j/float(nodes);
            r[j]=R*max(breadth(u),depth(u))*.963f;
        }
    }
    V pos(float f)const{
        float x=f*nodes;
        if(x<0)return p[0]+(p[1]-p[0])*x;
        if(x>=nodes)return p[nodes]+(p[nodes]-p[nodes-1])*(x-nodes);
        int i=int(x);
        V a=p[max(0,i-1)],b=p[i],c=p[i+1],d=p[min(i+2,nodes)];
        float u=x-i,v=1-u;
        return mix(b,c,sm(u))+.5f*u*v*((c-a)*v-(d-b)*u);
    }
    void bounds(){
        low=high=p[0];
        for(V q:p)for(int i=0;i<3;i++){
            low[i]=min(low[i],q[i]);high[i]=max(high[i],q[i]);
        }
    }
};
// Marked distance along a polyline, not a moving set of control points.
// The skin and the lines of mucous sacs keep their spacing in turns.
struct Backbone {
    const Basin& g;
    Eel& e;
    int j=0;
    float d=0;
    V last=0,before=0;
    Backbone(const Basin&g,Eel&e):g(g),e(e){}
    bool add(V q){
        V p=g.raised(q);
        if(!j){e.p[0]=last=p;j=1;return true;}
        float distance=len(p-last);
        float dx=e.L/nodes;
        while(j<=nodes&&j*dx<=d+distance){
            e.p[j]=mix(last,p,sat((j*dx-d)/max(distance,.000001f)));++j;
        }
        d+=distance;before=last;last=p;
        return j<=nodes;
    }
    void close(){
        V dir=un(last-before);if(len2(dir)<.1f)dir=Z;
        while(j<=nodes){e.p[j]=e.p[j-1]+dir*(e.L/nodes);++j;}
        if(e.id!=9)for(int pass=0;pass<3;pass++){
            V old[nodes+1];std::copy_n(e.p,nodes+1,old);
            for(int i=1;i<nodes;i++){
                V bend=old[i-1]+old[i+1]-2.f*old[i];
                e.p[i]+=bend*(.102f+.148f*ss(.133f,.611f,len(bend)*nodes/e.L));
            }
        }
        for(int i=0;i<=nodes;i++)e.rest[i]=e.p[i]=g.clamp(e.p[i],e.r[i]);
        e.bounds();
    }
};
template<size_t N> inline V centerAt(const dark::Mark(&keys)[N],float t){
    if(t<keys[0].s)return keys[0].p+(keys[1].p-keys[0].p)*((t-keys[0].s)/(keys[1].s-keys[0].s));
    if(t>keys[N-1].s)return keys[N-1].p+(keys[N-1].p-keys[N-2].p)*((t-keys[N-1].s)/(keys[N-1].s-keys[N-2].s));
    return dark::track(keys,t);
}
// Sideways, anguilliform waves sent down the measured length of a freely
// swimming animal. Even the tail left behind a turn has its own movement.
template<size_t N> inline void swim(const Basin&g,Eel&e,const dark::Mark(&keys)[N],float effort=1.f){
    Backbone draw(g,e);float baseDistance=0;
    float pitch=.018f+.032f*h(e.id,44),wave=TAU*(1.05f+.47f*h(e.id,12));
    V last=centerAt(keys,e.t);
    for(int j=0;j<365;j++){
        float time=e.t-j*.049f;
        V raw=centerAt(keys,time);
        V delta=centerAt(keys,time-.322f)-centerAt(keys,time+.322f);
        V right=un(V(delta.z,0,-delta.x));
        baseDistance+=len(raw-last);last=raw;
        float q=baseDistance/e.L;
        float amp=e.L*(.011f+.028f*ss(.084f,.57f,q)+.031f*ss(.517f,.933f,q))*(.48f+.52f*ss(.023f,.111f,len(delta)));
        float arg=e.phase-wave*q+.271f*sinf(e.phase*.438f-q*5.31f);
        float wriggle=sinf(arg)+.148f*sinf(arg*2.03f+.456f);
        float seek=.019f*ss(.24f,.024f,q)*sinf(e.t*2.015f+e.seed);
        V p=raw+right*(amp*effort*wriggle+seek);
        p.y+=e.L*pitch*(.34f+.42f*q)*sinf(arg+.492f);
        constexpr float level[]={.48f,.493f,.704f,.793f,.41f,.781f,.636f,.764f,.543f};
        float clearance=e.id>=10&&e.id<=18?level[e.id-10]:1.f;
        p.y=p.y*clearance*(1.f-.294f*ss(.184f,.547f,q))-.0049f;
        if(!draw.add(p))break;
    }
    draw.close();
    V a=g.world(g.raised(centerAt(keys,e.t-.045f)));
    V b=g.world(g.raised(centerAt(keys,e.t+.045f)));
    e.velocity=(b-a)/.09f;
}
// An anchored animal's head holds the underside of the fin, while the
// length behind it alternately bunches up and loosens its grip.
inline void grip(const Basin&g,Eel&e,V point,float heading,float turn,float depth,float pull,float lift=1.f){
    Backbone draw(g,e);
    float kick=.53f+.47f*sq(sinf(e.t*1.11f+e.seed));
    point.z+=pull*sinf(.813f*e.t+e.seed)+.008f*sinf(1.91f*e.t+.31f*e.seed);
    point.x+=.009f*sinf(e.t*1.036f-e.seed);
    point.y+=.006f*sinf(e.t*1.744f+e.seed);
    if(e.id==7)point.y+=.034f*sinf(e.t*.875f-1.351f);
    if(e.id==0||e.id==6||e.id==8){
        float space=g.roof(point)-g.bed(point);
        if(space<.28f)point.y=max(.014f,space-e.R*.379f-.0021f*(1+cosf(.76f*e.phase)));
    }else point.y*=.763f;
    float h0=point.y;
    draw.add(point);
    for(int j=1;j<=193;j++){
        float f=j/157.f;
        float arg=e.phase-(1.211f+.137f*h(e.id,61))*TAU*f;
        float theta=heading+turn*f+(.34f+f*depth)*sinf(arg)*kick+.337f*sinf(e.t*.924f-.35f*e.seed-f*2.127f);
        point+=V(sinf(theta),0,cosf(theta))*(e.L/157.f);
        float shelf=e.R*(.753f+lift*(.117f+.518f*sin01(arg+e.seed))*ss(.152f,.571f,f));
        point.y=mix(h0,shelf,ss(.013f,.476f,f));
        point.y+=.014f*lift*sinf(.838f*arg-.35f*e.seed)*ss(.051f,.352f,f);
        point.y+=lift*.012f*ss(.49f,.84f,f)*sinf(arg*1.449f-.29f);
        if(!draw.add(point))break;
    }
    draw.close();
    e.velocity=.043f*(g.Xaxis*cosf(e.phase)+Y*.31f*sinf(e.phase));
}
// An open overhand knot. A pair of crossing turns pass above and below
// the working end. The loop narrows and migrates towards the mouth.
inline void purchase(const Basin&g,Eel&e){
    Backbone draw(g,e);
    float t=e.t,drawn=ss(.65f,5.43f,t),release=ss(5.76f,7.71f,t);
    float press=.93f*drawn-.68f*release;
    float yaw=.179f+.344f*sinf(t*.761f+.71f);
    float roll=.293f*sinf(.877f*t-.773f);
    V center(.204f+.021f*sinf(.886f*t-.848f),.029f+.008f*press,.107f-.046f*press+.008f*cosf(e.phase*.39f));
    auto knot=[&](float a){
        float w=3.f*a-.171f+.131f*sinf(.824f*t);
        float big=.0463f-.0041f*press+.0015f*sinf(e.phase*.62f-a*1.46f);
        float small=.0206f+.0024f*sinf(.832f*a+.592f*t);
        float r=big+small*cosf(w);
        float x=r*cosf(2*a),z=-r*sinf(2*a),y=small*sinf(w);
        float u=z*cosf(roll)-y*sinf(roll);
        return center+V(x*cosf(yaw)-u*sinf(yaw),y*cosf(roll)+z*sinf(roll),x*sinf(yaw)+u*cosf(yaw));
    };
    float first=1.079f+.171f*press,last=5.201f-.117f*press;
    V p=knot(first),q=knot(last);
    V head(.223f-.023f*drawn,.057f,-.061f-.017f*drawn);
    V front=un(knot(first+.018f)-p),rear=un(q-knot(last-.018f));
    for(int i=0;i<=31;i++){
        V a=curve(head,head+V(-.012f,.004f,.052f),p-front*.037f,p,i/31.f);
        if(!draw.add(a))break;
    }
    for(int i=1;i<=147;i++)if(!draw.add(knot(mix(first,last,i/147.f))))break;
    V tail=q;
    for(int i=1;i<=85&&draw.j<=nodes;i++){
        float u=i/85.f;
        V sweep=V(.75f*sinf(e.phase-u*6.57f)+.5f,.163f*sinf(1.247f*e.phase+u*3.84f)-.156f,1.f);
        tail+=un(mix(rear,sweep,ss(.008f,.23f,u)))*.003f;
        draw.add(tail);
    }
    draw.close();e.velocity=g.Zaxis*(-.032f*cosf(.813f*t));
}
}
