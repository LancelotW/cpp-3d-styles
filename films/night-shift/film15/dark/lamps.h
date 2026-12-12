#pragma once
#include "plate.h"
#include "bottom.h"
#include "reef/reef.h"
#include "animals/animals.h"
namespace dark {
// The sub's two separately piloted banks are on articulated booms. Their
// spread, angle of incidence, colour, adaptation and path through the water
// all remain independent. There is no solar or overhead environment here.
constexpr V absorption(.134f,.068f,.061f);
inline V transport(float d){
    // The first difference at this spacing approximates the red channel
    // to 1 part in 450,000. No differential cutoffs between channels.
    static constexpr int taps=2048;
    static const auto attenuation=[](){
        std::array<V,taps+1> table;
        for(int i=0;i<=taps;i++)table[i]=exp3(absorption*(-i/38.f));
        return table;
    }();
    if(d>=taps/38.f)return exp3(absorption*(-d));
    float q=d*38.f;int n=int(q);
    return mix(attenuation[n],attenuation[n+1],q-n);
}
inline void deploy(Gate& s){
    const Camera& c=s.cam;
    float d=s.lens.lit,t=s.t,b=s.s;
    float size=clip(d*.46f,.104f,2.61f);
    float swing=.084f*sinf(.491f*b-.41f)+.034f*sinf(.951f*b);
    float lift=.073f*sinf(.583f*b+1.614f);
    V P=c.p,F=c.f,R=c.r,U=c.u;
    V at=P+F*d;
    V l=P+size*(-R*1.04f+U*.91f-F*.181f);
    V r=P+size*(R*1.15f+U*.31f-F*.2f);
    V left=at+(R*(swing-.175f)+U*(.026f+lift))*d;
    V right=at+(R*(.236f+swing*.56f)-U*(.058f-lift*.39f))*d;
    float key=1.74f,fill=.634f,wide=.775f,width=.984f;
    float spread=.082f,compact=0;
    float blue=.12f;
    if(s.shot==TOUCH){
        float enter=ss(50.57f,54.86f,b),settle=ss(54.46f,58.86f,b);
        left=V(-3.66f+swing*5.21f+settle*1.12f,.271f+1.43f*enter-.91f*settle+lift*5,-1.386f);
        right=V(.907f+.78f*swing,1.12f+lift*4.6f,-.994f);
        l+=U*.91f+F*.72f;r+=U*.458f+F*.917f;
        // She enters from outside the banks. The first positions rake
        // the silt, then follow the shoulder as it comes down.
        float rake=ss(50.6f,53.357f,b);
        left=mix(V(-3.04f,.01f,-4.354f),left,rake);
        right=mix(V(.143f,.21f,-3.08f),right,ss(50.814f,53.94f,b));
        key=2.416f;fill=1.011f;wide=.461f+.154f*rake;width=.537f+.184f*rake;
        float fall=ss(56.428f,60.769f,b);
        l+=R*(-.42f*fall)+U*(.479f*fall);
        r+=U*(.461f*fall)+R*(.436f*fall);
        left+=V(.368f,.557f,-.589f)*fall;
        right+=V(-.329f,-.164f,.541f)*fall;
        key*=1-.074f*fall;fill*=1-.125f*fall;
        blue=.411f;
    }else if(s.shot==SCENT){
        float enter=ss(61.39f,65.46f,b);
        V mark=snout(b)-swimDir(b)*.286f;
        left=mark+d*(-R*(.173f+.94f*(1-enter))+U*(.104f+.312f*(1-enter)+lift));
        right=mark+d*(R*(.38f-.31f*enter)+U*.073f);
        key=2.34f;fill=.623f*ss(61.81f,65.88f,b);wide=.61f;width=.711f;
        blue=.19f;
    }else if(s.shot==MOUTH){
        key=1.862f;fill=.627f;wide=.943f;width=1.13f;
        l+=U*(size*.32f);r+=U*(size*.19f);
        // The upper bank grazes the second visitor before the near one
        // eclipses it. A separate operator lets that light fall back
        // without tracking the diving head with both sets of lamps.
        float lift=ss(70.648f,73.184f,b)*ss(76.064f,74.418f,b);
        float skim=ss(71.172f,73.934f,b)*ss(75.976f,75.18f,b);
        V glance=animals::cow::visitor(b)+X*.476f+Y*.176f;
        r+=lift*(U*.71f+R*.26f-F*.148f);
        right=mix(right,glance,lift);
        float range=len(right-r);
        fill=mix(fill,.163f*sq(range/d)*expf(.051f*(range-d)),skim);
        width=mix(width,.391f,lift);
        key*=1+.096f*lift;
    }else if(s.shot==PULSE){
        float q=ss(.141f,.698f,t)*ss(1.124f,.822f,t);
        l=P+size*(-R*(1.656f-.224f*q)+U*(.491f+.147f*lift)+F*(.971f+.176f*q));
        r=P+size*(R*(1.317f+.121f*q)+U*.582f+F*.447f);
        left=at+R*((.066f+swing*.188f)*d)+U*((-.036f+.029f*q)*d);
        right=at-R*(.095f*d)+U*(.046f*d);
        key=1.715f;fill=.551f;wide=.601f;width=.729f;blue=.197f;
    }else if(s.shot==WINTER){
        float wave=.5f+.5f*sinf(t*TAU*2.48f+.512f);
        float arc=.52f+.48f*sinf(t*TAU*4.41f+1.771f);
        l+=(-R*.56f+U*(.25f+.241f*wave)+F*.513f)*size;
        r+=(R*.45f+U*(.24f+.426f*arc)+F*.194f)*size;
        // The starboard bank rises as the last grenadiers cross its path.
        float passage=ss(92.043f,93.653f,b)*ss(96.327f,94.641f,b);
        r+=(U*.623f-F*.356f-R*.077f)*passage;
        left=at+(R*mix(-.51f,.183f,arc)+U*(.084f+lift))*d;
        right=at+(R*mix(.36f,-.164f,wave)+U*(.068f-lift))*d;
        key=(.784f+1.661f*wave)*(1-.265f*s.loss);
        fill=(1.662f-1.313f*wave)*(1-.348f*s.loss);
        wide=.716f;width=.858f;
    }else if(s.shot==VAULT){
        float q=ss(103.9f,106.f,b)*ss(109.3f,107.19f,b);
        l+=size*(R*.461f-U*.213f)*q;r+=size*(-R*.529f+U*.21f)*q;
        // Both outriggers fold close to the port as the housing
        // passes between the two arches. Keep both luminous apertures
        // clear of the surfaces all the way around the crown.
        compact=ss(104.634f,105.822f,b)*ss(108.724f,106.844f,b);
        l=mix(l,P+un(l-P)*.081f,compact);
        r=mix(r,P+un(r-P)*.079f,compact);
        key=1.423f;fill=.457f;wide=.964f;width=1.03f;
    }else if(s.shot==PARISH){
        // A slim pair of lamps on the survey head can slip through
        // the vaulted gallery. Unfurl only after the last low rib.
        float narrow=ss(141.682f,143.846f,b)*ss(149.51f,146.94f,b);
        compact=.71f+.29f*narrow;
        float arm=mix(.207f,.084f,narrow)+.079f*ss(149.f,151.f,b);
        l=P+un(-R*.721f+U*.826f+F*.187f)*arm;
        r=P+un(R*.876f+U*.34f-F*.435f)*(arm*(.557f+.38f*ss(141.f,142.216f,b)));
        key=1.274f;fill=.396f;wide=1.02f;width=1.17f;
        float floor=ss(141.901f,143.475f,b)*ss(144.891f,143.774f,b);
        left+=floor*.059f*U;
        key*=1.f-.119f*floor;fill*=1.f-.074f*floor;
    }else {
        l+=(-R*.31f+F*.447f)*size;r+=U*(size*.12f);
        float f=ss(.02f,.537f,t),a=ss(.726f,.995f,t);
        left=mix(left,V(-2.312f,.641f,-.454f)+R*swing*4.41f,f);
        right=mix(right,V(1.352f,.22f,-.46f),f);
        left=mix(left,V(-1.746f,.15f,-2.49f),a);
        right=mix(right,V(-.132f,.161f,-3.18f),a);
        key=1.436f;fill=.793f;wide=1.062f;width=1.02f;
        // A final sweep of the white bank falls on the buried phalanges.
        // The head and spine pass beyond its outer collar.
        V wing=reef::arm(s.pose,.576f)-R*.087f+U*.14f;
        l+=a*(R*2.932f-U*.23f);
        left=mix(left,wing,a*.839f);
        right=mix(right,reef::arm(s.pose,.85f),a*.764f);
        wide-=a*.726f;width-=a*.542f;
        key*=1+.054f*a;fill*=1-.273f*a;
        blue=.241f;
    }
    const int resolution=std::clamp(int(s.w*.881f),480,1728);
    float power=(d*d)*expf(.118f*d);
    V balance(expf(.061f*d),1.f,.985f);
    V white=balance*mix(V(1.072f,1.04f,.996f),V(.61f,.96f,1.084f),blue);
    V cold=balance*V(.576f,.909f,1.068f);
    float keyRadius=mix(min(.152f,d*.054f),.022f,compact);
    float fillRadius=mix(min(.234f,d*.088f),.026f,compact);
    s.lights[0].place(resolution,l,left,white,key*power,wide,keyRadius,d*spread);
    s.lights[1].place(int(.747f*resolution),r,right,cold,fill*power,width,fillRadius,d*spread*1.42f);
}
inline float schlick(float c){return q4(c)*c;}
inline float saturateLight(float x){return x/(1+.016f*x);}
inline V enlighten(const Gate& s,const Hit& hit,Mat m,V n,int object,float ao,U seed){
    float travel=len(s.cam.p-hit.p);
    float limit=s.lens.lit*3.6f+4.6f;
    if(object==FLOOR)limit=min(limit,bottom::transect(s.shot)-.91f);
    if(travel>=limit)return 0;
    float remote=ss(limit,limit*(object==FLOOR?.794f:.942f),travel);
    if(object==FLOOR)bottom::surface(s,hit,m,n);
    if(object==REEF)reef::surface(s,hit,m,n);
    if(object==ANIMAL)animals::surface(s,hit,m,n);
    V w=hit.view;
    if(dot(n,w)<0)n=un(n-w*dot(n,w));
    float nv=max(.024f,dot(n,w));
    V total=0;
    for(auto& a:s.lights){
        V h=hit.p-a.p;
        float z=dot(h,a.f);
        if(z<=0)continue;
        float inv=1.f/z,u=dot(h,a.r)*inv,v=dot(h,a.u)*inv;
        float beam=a.beam(u,v);if(beam<=.0001f)continue;
        float dd=len2(h),d=sqrtf(max(1.e-8f,dd));
        V l=-h/d;
        float nl=dot(n,l);
        float visible=nl<=-.19f?0.f:a.obstruction(u,v,z,abs(nl),object,hit.n,seed);
        float lux=saturateLight(a.power*beam/(dd+a.falloff));
        V ink=a.color*transport(d+travel)*lux;
        float cosine=max(0.f,nl);
        float wrapped=sat((nl+.19f)*.84f);
        float diffuse=mix(cosine,wrapped,.513f);
        float transmission=m.trans*(.25f+.65f*sat(-nl))*sat(.327f-dot(l,w));
        float scatter=.042f*(.58f+.42f*sat(n.y));
        V term=m.base*((diffuse*visible+scatter+transmission)*ao);
        if(nl>0&&m.sheen>.001f){
            V half=un(w+l);
            float nh=sat(dot(n,half)),vh=sat(dot(w,half));
            float f0=(.009f+.022f*m.sheen)*m.sheen;
            float fresnel=f0+(.95f-f0)*schlick(1-vh);
            float rough=clip(m.rough,.066f,1.f);
            float r=max(.005f,q4(rough)+.37f*sq(a.opening/d));
            float D=r/sq(1+(r-1)*nh*nh);
            float k=.222f*sq(1+rough);
            float G=nl/((nv*(1-k)+k)*(nl*(1-k)+k));
            term+=V(.25f*fresnel*D*G*visible*ao);
        }
        total+=ink*term;
    }
    return total*remote;
}
}
