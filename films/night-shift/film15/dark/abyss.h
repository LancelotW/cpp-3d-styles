#pragma once
#include "../blue/api.h"

// WHALE FALL • shared deep-water construction kit. All dimensions in metres.
// Fin side -1 comes towards the observer. +Y up. +X points from head to tail.
namespace dark {
enum Shot:int {TOUCH,SCENT,MOUTH,PULSE,WINTER,VAULT,PARISH,CITY};
constexpr const char* shots[]={"touch","scent","mouth","pulse","winter","vault","parish","city"};
constexpr float starts[]={50,61,70,79,87,100,141,151};
constexpr int lengths[]={264,216,216,192,312,240,240,240};
inline float bed(float x,float z){
    // Smooth bathymetric surface. Fine relief, occasional grit, on top in bottom.h.
    float a=(x+.424f*z),b=(z-.424f*x);
    float ripple=sinf(13.8f*b+3.6f*fb(.64f*a,.8f*b,182)-.61f*x);
    return (.022f*x+.055f*z)*(.65f+.35f*ss(3.f,9.f,abs(z)))+
       .16f*(fb(.23f*a,.34f*b,637)-.5f)+.082f*(fb(.84f*a,.96f*b,77)-.5f)
       +.023f*(fb(3.4f*a,4.3f*b,8)-.5f)+.012f*ripple*(noise(a*.52f,b*.61f,84)+.16f);
}
inline V ground(float x,float z){return V(x,bed(x,z),z);}
inline V normal(float x,float z,float epsilon=.003f){
    return un(V(bed(x-epsilon,z)-bed(x+epsilon,z),2*epsilon,bed(x,z-epsilon)-bed(x,z+epsilon)));
}
inline float loss(float s){return .065f*ss(60.f,88.f,s)+.935f*ss(87.2f,100.f,s);}
inline cetus::Pose whale(float s){
    cetus::Pose p;p.mode=cetus::BED;p.floor=&bed;p.s=s;p.loss=loss(s);
    const float fall=max(0.f,54.6f-s), dr=ss(57.25f,54.6f,s);
    const float gap=.317f+bed(-1.7f,0);
    const float drop=gap*expf(-max(0.f,s-54.6f)*.986f/gap)+fall*(.986f+.039f*fall);
    p.root=V(-.119f*fall+.052f*dr,.97f+drop,.062f*fall+.108f*dr);
    p.nearLift=-.085f*ss(53.5f,56.13f,s);
    p.pitch=-.018f+.073f*ss(56.2f,49.f,s);p.roll=-.095f+.177f*ss(56.3f,49.f,s);
    p.yaw=-.048f*ss(56.5f,49.6f,s);
    return p;
}
struct Mat{
    V base;         // linear albedo, rgb(202,185,174) for pale bone
    float sheen;    // .1 chalk, .5 skin, 1 wet eye
    int tag;        // actor-specific integer, preserved verbatim
    float rough;    // lobe width, 0..1
    float trans;    // thin tissue backlight, 0..1
    Mat(V base=V(.2f),float sheen=.35f,int tag=0,float rough=.42f,float trans=0):
        base(base),sheen(sheen),tag(tag),rough(rough),trans(trans){}
};
struct Hit{
    V p,n,view,uv;  // world point, normal, toward camera, interpolated custom V
    float z,pixel;  // forward depth and footprint z / focalLength (metres)
    int tag;
};
struct Vertex{V p,n,uv;};
enum Part:int{WHALE,FLOOR,REEF,ANIMAL};
struct Pulse{V p,v;float age,radius,strength;U key;};
struct Scene:Stage{
    cetus::Pose pose;float loss;
    int object=ANIMAL;bool shadow=true;
    V velocity=0; // per group shutter velocity in world m/s; reset to 0 after moving actors
    vector<Pulse> bursts;
    Scene(const Camera& c,float seconds,int id,float t):Stage(c,seconds,id,t),pose(whale(seconds)),loss(pose.loss){whales.push_back(pose);}
    // Cull only very small, distant detail. Keep the cast shadows of large foreground actors.
    virtual void triangle(const Vertex&,const Vertex&,const Vertex&,const Mat&){}
    void tri(V a,V b,V c,V na,V nb,V nc,V ua,V ub,V uc,const Mat& m){
        triangle({a,na,ua},{b,nb,ub},{c,nc,uc},m);
    }
    void tri(V a,V b,V c,V na,V nb,V nc,const Mat& m){tri(a,b,c,na,nb,nc,a,b,c,m);}
    void tri(V a,V b,V c,const Mat& m){V n=un(cross(b-a,c-a));tri(a,b,c,n,n,n,m);}
    void quad(V a,V b,V c,V d,V na,V nb,V nc,V nd,V ua,V ub,V uc,V ud,const Mat& m){
        tri(a,b,c,na,nb,nc,ua,ub,uc,m);tri(a,c,d,na,nc,nd,ua,uc,ud,m);
    }
    void quad(V a,V b,V c,V d,V na,V nb,V nc,V nd,const Mat& m){quad(a,b,c,d,na,nb,nc,nd,a,b,c,d,m);}
    void quad(V a,V b,V c,V d,const Mat& m){tri(a,b,c,m);tri(a,c,d,m);}
    // Puffs at contacts. Pass the ORIGINAL launch position, velocity in m/s,
    // seed fixed per event, age in seconds, radius at launch and relative density.
    void puff(V p,V v,float age,float radius,float strength,U seed){
        if(age>=0&&age<6.f)bursts.push_back({p,v,age,radius,strength,seed});
    }
    // Signed scalar azimuth measured in the tangent plane. Ball axes are semiaxes.
    void ball(V p,V a,V b,V c,const Mat& m,int sides=8,int belts=5){
        auto get=[&](int i,int j)->Vertex{
            float t=float(j)/belts*PI-.5f*PI,u=TAU*(i%sides)/sides;
            V l(cosf(u)*cosf(t),sinf(t),sinf(u)*cosf(t));
            V n=un(a*(l.x/max(1e-18f,len2(a)))+b*(l.y/max(1e-18f,len2(b)))+c*(l.z/max(1e-18f,len2(c))));
            return {p+a*l.x+b*l.y+c*l.z,n,l};
        };
        for(int j=0;j<belts;j++){
            auto l=get(0,j),upper=get(0,j+1);
            for(int i=1;i<=sides;i++){
                auto upperR=get(i,j+1),r=get(i,j);
                if(j+1<belts)triangle(l,upper,upperR,m);
                if(j)triangle(l,upperR,r,m);
                l=r;upper=upperR;
            }
        }
    }
    void ball(V p,float r,const Mat& m,int sides=8,int belts=5){ball(p,X*r,Y*r,Z*r,m,sides,belts);}
    void line(V a,V b,float ra,float rb,const Mat& m,int sides=6){
        V t=un(b-a),x=ortho(t),y=cross(t,x),n=x;
        for(int i=1;i<=sides;i++){
            float u=TAU*(i%sides)/sides;
            V k=x*cosf(u)+y*sinf(u);
            quad(a+n*ra,a+k*ra,b+k*rb,b+n*rb,n,k,k,n,m);n=k;
        }
    }
};
}
