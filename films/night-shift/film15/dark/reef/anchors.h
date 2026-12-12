#pragma once
#include "../abyss.h"
#include "settling.h"

// The stations of one adult. Units are metres throughout. The head is at
// negative X and the left edge in the broadside camera is the snout.
// Indices start at zero. The observer is initially on the -Z side.
namespace reef {
using cetus::Pose;
using dark::Scene;
using dark::Mat;
using dark::Hit;
using dark::Vertex;
constexpr int cervical=7, thoracic=14, lumbar=11, caudal=21, columns=53;
constexpr float centres[columns]={
 -2.770f,-2.689f,-2.617f,-2.551f,-2.492f,-2.432f,-2.376f,
 -2.305f,-2.179f,-2.035f,-1.876f,-1.706f,-1.529f,-1.340f,-1.142f,
 -.936f,-.718f,-.491f,-.261f,-.025f,.220f,
 .465f,.723f,.988f,1.257f,1.525f,1.793f,2.058f,2.319f,2.570f,2.812f,3.042f,
 3.260f,3.475f,3.687f,3.895f,4.094f,4.288f,4.474f,4.652f,4.822f,4.987f,5.144f,
 5.292f,5.428f,5.558f,5.683f,5.795f,5.895f,5.984f,6.060f,6.123f,6.179f};
constexpr int focusArch=8;
constexpr float focusU=.341f;
inline float progress(const Pose&p){return ss(.55f,1.f,p.loss);}
inline float old(const Pose&p){return ss(112.f,132.f,p.s);}
inline float exposed(const Pose&p){return ss(.28f,.92f,p.loss);}
inline float soil(V p){return dark::bed(p.x,p.z);}
inline float width(float x){
    float tail=ss(2.14f,6.42f,x);
    return (.178f+.042f*ss(-1.97f,.91f,x)-.026f*ss(-2.51f,-2.80f,x))*(1.f-.90f*tail);
}
inline float registerHeight(const Pose&p,float x){
    return (.49f*cetus::profile(x).top)*(1-ss(.28f,4.5f,x))-.190f*progress(p);
}
inline V vertebra(const Pose&p,int i){
    i=std::clamp(i,0,columns-1);
    float x=centres[i],k=progress(p),e=old(p),q=ss(-.271f,1.462f,x),r=ss(-2.19f,-2.81f,x);
    auto section=p.section(x);
    V v=section.at(registerHeight(p,x),0);
    float bend=ss(.25f,4.97f,x);
    v.z+=k*(.114f*bend*sinf((x-.85f)*1.38f)+.011f*(h(i,21)-.5f));
    v.z+=e*(.038f*sinf(2.48f*x)+.145f*bend*sinf(2.f*x)+.149f*bend*(h(i,294)-.5f));
    // As the intervertebral tissue dwindles, the posterior thorax
    // pitches into the soft bottom. The initially free lumbar centra end
    // on their ventral surfaces and the narrower caudals press into silt.
    v.y-=k*.263f*r;
    v.x-=k*mix(.254f*ss(-.22f,1.44f,x),.163f*ss(-.761f,.54f,x),e)*ss(4.23f,2.62f,x);
    if(q>.00001f){
        float radius=width(x);
        V end=v;
        end.y=soil(v)+radius*(.87f+.078f*sinf(4*x)-.19f*e)+.022f*(h(i,622)-.5f);
        float settle=ss(.381f+.053f*h(i,647),.894f+.088f*h(i,549),p.loss);
        v=mix(v,end,settle*q);
    }
    if(e>0.f){
        // Current winnows the light, separated last tail joints. They spread
        // in the lee of the carcass, keying into a low tongue of mud.
        float drift=ss(3.49f,6.11f,x);
        v.z+=e*drift*(.161f*sinf(2.83f*x)+.249f*(h(i,721)-.5f));
        v.x+=e*drift*(.116f*(h(i,514)-.5f)+.111f*drift);
        float lift=(.695f+.126f*gaussian((x+1.137f)/.672f))
                         *(1-ss(-.953f,.458f,x))-.151f*ss(-1.85f,-2.86f,x);
        float settled=width(x)*(.729f+.061f*cosf(5.19f*x));
        float submerge=ss(2.632f,5.853f,x)*(.023f+.386f*h(i,163))+.344f*gaussian((x-4.363f)*4.93f);
        float rest=soil(v)+settled+lift+.023f*(h(i,981)-.5f)-width(x)*submerge;
        v.y=mix(v.y,rest,e);
    }
    return v;
}
inline V ribGuide(float u){
    // Height, half-breadth, and rearward sweep of the costal arch,
    // normalised to the local cross section of the undisturbed animal.
    static constexpr V q[]={{.487f,.107f,.000f},{.567f,.247f,-.031f},
        {.661f,.413f,.017f},{.629f,.571f,.104f},{.500f,.726f,.228f},
        {.298f,.803f,.387f},{.079f,.824f,.513f},{-.148f,.789f,.648f},
        {-.388f,.702f,.780f},{-.586f,.549f,.908f},{-.728f,.351f,1.f}};
    float t=sat(u)*10;int j=min(9,int(t));t-=j;
    V A=q[max(0,j-1)],B=q[j],C=q[j+1],D=q[min(10,j+2)];
    return mix(B,C,sm(t))+(C-A)*(.5f*t*sq(1-t))-(D-B)*(.5f*t*t*(1-t));
}
inline bool tipped(int i,int side){return side<0?(i==9||i==12):(i==4||i==11||i==13);}
inline bool fractured(int i,int side){
    return (i==5&&side>0)||(i==11&&side<0)||(i==3&&side<0)||(i==8&&side>0);
}
inline float breakAt(int i,int side){return .613f+.103f*(h(i+(side<0?129:378),47)-.5f);}
inline bool olderDrop(int i,int side){return (side<0&&i==2)||(side>0&&i==6);}
inline float dropStart(int i,int side){return .671f+.151f*h(i,side,879);}
inline float releasedRib(const Pose&p,int i,int side){
    if(tipped(i,side)){
        if(side<0){
            auto when=settling::nearRib(i);
            return ss(when.release,when.rest,p.s);
        }
        float t=dropStart(i,side);
        return ss(t,t+.091f+.061f*h(i,side,548),p.loss);
    }
    return olderDrop(i,side)?old(p):0.f;
}
inline V ribState(const Pose&p,int i,float u,int side,float down){
    i=std::clamp(i,0,13);
    float x=centres[i+7],a=old(p),k=progress(p),f=side<0?-1.f:1.f;
    float strength=ss(-1.6f,4.f,float(i))*ss(16.1f,10.13f,float(i));
    const auto profile=cetus::profile(x);
    float shape=.718f+.265f*strength+.025f*(h(i,side,5)-.5f);
    V guide=ribGuide(u);
    float lateral=guide.y*profile.width*shape;
    float dy=(guide.x-.49f)*profile.top*shape;
    float sweep=.103f+(.37f+.048f*f)*(i/13.f)+.057f*(h(i,side,113)-.5f);
    float wave=.64f*sinf(9.8f*u+i*2.57f)+.36f*sinf(16.17f*u-1.87f*i);
    float twist=.039f*(h(i,side,57)-.5f)+.041f*wave;
    float drop=down;
    float rock=twist+k*.089f*(h(i,517,side)-.58f)+a*(.212f*(h(i,415,side)-.5f)-.071f);
    if(i==13&&side<0)rock+=a*.567f;
    if(i==11&&side<0)rock+=a*.228f;
    float cs=cosf(rock),sn=sinf(rock);
    // Positive rock folds the free portion inwards.
    float z=lateral*cs+dy*sn;
    float y=dy*cs-lateral*sn;
    float back=sweep*guide.z+.014f*wave*sinf(PI*u)+.013f*twist;
    back+=k*.057f*guide.z*(h(i,side,101)-.5f)+a*.056f*guide.y*sinf(8.f*i);
    auto section=p.section(x);
    V v=vertebra(p,7+i)+section.up*y+section.across*(z*f)+section.along*back;
    if(drop<=0&&tipped(i,side)){
        // As the last band of tissue slips, the free sternal tip gains
        // a purchase in the mud before the long arch drops outwards.
        float early=dropStart(i,side);
        float brace=ss(early-.163f,early-.014f,p.loss)*ss(.52f,1.f,u);
        if(brace>0){
            float rawY=v.y;
            V q=ribGuide(1.f);
            float half=q.y*profile.width*shape;
            float halfY=(q.x-.49f)*profile.top*shape;
            V tip=vertebra(p,7+i)+section.up*(halfY*cs-half*sn)+
                    section.across*((half*cs+halfY*sn)*f)+section.along*sweep;
            v.y=rawY-(tip.y-soil(tip)-.014f)*brace;
        }
    }
    if(drop>0){
        // Roll the arc onto the bedding plane. Preserve both dimensions of
        // its bend instead of compressing the arch to a straight rod.
        V fallen=v;
        float angle=.398f+.403f*h(i,side,441);
        float longward=-dy,abroad=lateral;
        float flip=i==9||i==4||i==2?1.f:-1.f;
        fallen.x=x+flip*(longward*cosf(angle)-abroad*sinf(angle))+.156f*guide.z;
        fallen.z=f*(.522f+.241f*h(i,side,64)+longward*sinf(angle)+abroad*cosf(angle));
        if(i==9){fallen.x+=.153f;fallen.z-=.046f;}
        if(i==12){fallen.x+=.648f;fallen.z-=.732f;}
        fallen.y=soil(fallen)+.0123f+(.034f*sq(sinf(PI*u+.14f*i))+.007f*wave)*ss(.998f,.761f,u);
        v=mix(v,fallen,drop);
    }
    if(fractured(i,side)&&u>breakAt(i,side)){
        float cut=breakAt(i,side),t=sat((u-cut)/(1-cut));
        float release=ss(.611f,.935f,p.loss);
        V loose=v;
        float angle=1.48f*h(i,side,374)-.742f;
        loose.x=x+.26f+(t-.63f)*.891f*sinf(angle)+.085f*sinf(PI*t);
        loose.z=f*(.585f+.178f*h(i,side,847)+(1.f-t)*.892f*cosf(angle));
        loose.y=soil(loose)+.019f+.054f*sq(sinf(PI*t))-.027f*t;
        v=mix(v,loose,release);
    }
    return v;
}
// A loose rib is one rigid curved body. Its local basis is frozen at the
// moment the head parts from the facet. A swing brings that basis to the
// seabed, then a turn in the plane lets the tip slide out from under the
// rack. The endpoint does not jump, and arc length is preserved even for
// the ribs which end up facing back towards the skull.
inline V rotate(V v,V axis,float t){
    float c=cosf(t),s=sinf(t);
    return v*c+cross(axis,v)*s+axis*(dot(axis,v)*(1.f-c));
}
struct Dislodged{
    Pose joint;
    V tip,heel,swing,normal;
    float angle=0,turn=0,contact=0;
    // Cubic offsets, in metres, from a straight sternal-tip slide. Pull
    // clear of the neighbouring shafts before rolling over. The aft tip
    // goes round the end of the first fallen bone as it finds its seat.
    V early=0,late=0;
    float rollLead=0;
    V spin(V v,float t)const{
        float yaw=ss(.041f,1.f,t)+rollLead*4*t*(1-t);
        return rotate(rotate(v,swing,angle*t),normal,turn*yaw);
    }
    V landing(float t)const{
        V p=mix(tip,heel,t)+mix(early,late,t)*(4*t*(1-t));
        p.y=soil(p)+mix(contact,.0121f,t);
        return p;
    }
    void fit(int i,int side){
        if(side<0&&i==9){
            early=V(.291f,0,-.551f);late=V(.539f,0,-.529f);rollLead=.080f;
        }else if(side<0&&i==12){
            early=V(.311f,0,-.100f);late=V(.677f,0,-.334f);rollLead=.230f;
        }
        joint=dark::whale(96.f);
        joint.loss=dropStart(i,side);
        auto resting=dark::whale(106.f);
        auto before=[&](float u){return ribState(joint,i,u,side,0);};
        auto plan=[&](float u){return ribState(resting,i,u,side,1);};
        tip=before(1.f);heel=plan(1.f);contact=tip.y-soil(tip);
        V A=un(before(0.f)-tip),B=before(.51f)-tip;
        B=un(B-A*dot(A,B));
        V C=un(cross(A,B));
        V a=plan(0)-heel,b=plan(.51f)-heel;
        a.y=0;b.y=0;a=un(a);b=un(b-a*dot(b,a));
        float sgn=dot(cross(a,b),Y)<0?-1.f:1.f;
        // Fit the pitch of the resting bone to the relief under its
        // original three-dimensional bend. Constrain the free tip, with
        // the rest of the curve supported or locally lost in sediment.
        float xx=0,yy=0,xy=0,xh=0,yh=0;
        for(int j=0;j<32;j++){
            V v=before(j/32.f)-tip;
            float x=dot(A,v),y=dot(B,v),z=dot(C,v);
            V q=heel+a*x+b*y;
            float bed=soil(q)+.019f+.012f*sq(sinf(PI*j/32.f));
            float h0=bed-heel.y-sgn*z;
            xx+=x*x;yy+=y*y;xy+=x*y;xh+=x*h0;yh+=y*h0;
        }
        float energy=max(1.e-8f,xx*yy-xy*xy);
        float ya=clip((xh*yy-yh*xy)/energy,-.33f,.33f);
        float yb=clip((yh*xx-xh*xy)/energy,-.33f,.33f);
        float horiz=sqrtf(1.f-ya*ya),overlap=-ya*yb/horiz;
        V endA=a*horiz+Y*ya;
        V endB=b*sqrtf(1.f-yb*yb-overlap*overlap)+a*overlap+Y*yb;
        normal=un(cross(endA,endB));
        swing=un(cross(C,normal));
        angle=acosf(clip(dot(C,normal),-1,1));
        V at=rotate(A,swing,angle);
        turn=atan2f(dot(cross(at,endA),normal),dot(at,endA));
    }
};
inline const Dislodged& loose(int id,int sign){
    static const std::array<Dislodged,28> cast=[](){
        std::array<Dislodged,28> rack{};
        for(int side:{-1,1})for(int i=0;i<14;i++)if(tipped(i,side))
            rack[i+(side>0?14:0)].fit(i,side);
        return rack;
    }();
    return cast[id+(sign>0?14:0)];
}
inline V rib(const Pose&p,int i,float u,int side=-1){
    float fall=releasedRib(p,i,side);
    // The second socket parts before the arch gives way. It stays braced
    // on its tip for a beat while the first one is coming down.
    if(side<0&&tipped(i,side)&&fall<=0&&p.loss>=dropStart(i,side))
        return ribState(loose(i,side).joint,i,u,side,0);
    if(fall<=0.f||!tipped(i,side))return ribState(p,i,u,side,fall);
    auto&arc=loose(i,side);
    V v=ribState(arc.joint,i,u,side,0)-arc.tip;
    return arc.landing(fall)+arc.spin(v,fall)-Y*(.0094f*old(p));
}
struct ArchFrame{V p,t,l,n;float w,r;};
inline ArchFrame ribFrame(const Pose&p,int i,float u,int side=-1){
    V v=rib(p,i,u,side);
    V t=un(rib(p,i,u+.0015f,side)-rib(p,i,u-.0015f,side));
    V N=un(cross(X,t))*float(-side);
    if(tipped(i,side)&&releasedRib(p,i,side)>0.f){
        auto&arc=loose(i,side);
        V local=un(ribState(arc.joint,i,u+.0015f,side,0)-ribState(arc.joint,i,u-.0015f,side,0));
        N=arc.spin(un(cross(X,local))*float(-side),releasedRib(p,i,side));
    }
    V L=un(cross(t,N))*float(-side);
    float swirl=.171f*sinf(i*.93f+u*3.37f)+.089f*sinf(i*2.4f+u*9.13f);
    float c=cosf(swirl),s=sinf(swirl);
    float taper=1+.39f*gaussian((u-.018f)*27.1f)+.31f*gaussian((u-.136f)*16.4f)
                       +.17f*ss(.754f,.997f,u)-.169f*ss(.39f,.762f,u);
    float w=(.046f+.0061f*sinf(i*.73f+1.3f)+.008f*ss(.35f,.915f,u))*taper;
    float r=(.035f+.004f*cosf(i*2.04f)+.008f*ss(.49f,.13f,u))*taper;
    if(i<2){w*=.851f;r*=1.11f;}
    if(i==focusArch&&side<0){w*=1.144f;r*=1.075f;}
    if(i>=11){w*=.871f;r*=.836f;}
    return {v,t,L*c-N*s,N*c+L*s,w,r};
}
inline V ribTop(const Pose&p,int i,float u,int side=-1){
    auto F=ribFrame(p,i,u,side);
    return F.p+F.n*F.r;
}
inline V bloom(const Pose&p){return ribTop(p,focusArch,focusU,-1);}
inline V bloomNormal(const Pose&p){return ribFrame(p,focusArch,focusU).n;}
inline V bloomAlong(const Pose&p){return ribFrame(p,focusArch,focusU).t;}
inline V arm(const Pose&p,float u,float chord=.38f,int side=-1){
    V v=p.fin(side,u,chord);
    float decay=ss(.31f,.963f,p.loss),end=old(p);
    v.x+=decay*(.076f*sinf(5.7f*u+1.11f)*u+.111f*u*u*end);
    v.z+=decay*side*(.051f*u+.063f*end*(1.f-u));
    float shelf=.043f+.101f*ss(.513f,.012f,u)+.021f*sinf(4.6f*u+chord)
                 +.023f*(chord-.41f);
    v.y=mix(v.y,soil(v)+shelf,decay);
    return v;
}
}
