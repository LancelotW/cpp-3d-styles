#pragma once
#include "blade.h"
namespace dark {
// The shoulder blade rocks about the humeral cup. Reuse the final blade
// in one local coordinate system throughout the move. Linear interpolation
// of the endpoints would shorten the plate while it turns edge-on.
struct Shoulder {
    V origin,seat,x=X,y=Y,z=Z;
    static V joint(const cetus::Pose& p,int side){
        return reef::arm(p,0,.338f,side)+V(-.044f,.074f,-.037f*side);
    }
    Shoulder(const cetus::Pose&p,int side){
        auto bank=whale(100.f);
        V base=reef::arm(bank,0,.338f,side)-X*.061f;
        V heel=base+V(-.442f,.171f,side*.788f);
        heel.y=reef::soil(heel)+(side>0?.037f:.054f);
        origin=joint(bank,side);seat=joint(p,side);
        bank.loss=.535f;
        V dorsal=bank.section(-2.13f).at(.667f,side*.564f);
        V down=un(heel-origin),upright=un(dorsal-joint(bank,side));
        V axle=un(cross(down,upright));
        float total=acosf(clip(dot(down,upright),-1,1));
        V flat=reef::axial(X+Z*(.21f*side),down);
        V raised=reef::rotate(flat,axle,total),rest=reef::axial(X,upright);
        float roll=atan2f(dot(upright,cross(raised,rest)),dot(raised,rest));
        float left=1.f-ss(.524f,.976f,p.loss);
        float angle=left*total;
        V along=reef::rotate(down,axle,angle);
        auto turn=[&](V v){return reef::rotate(reef::rotate(v,axle,angle),along,left*roll);};
        x=turn(X);y=turn(Y);z=turn(Z);
    }
    V direction(V d)const{return x*d.x+y*d.y+z*d.z;}
    V point(V v)const{return seat+direction(v-origin);}
};
struct ShoulderGate:Scene {
    Scene& target;
    Scene& gate;
    Shoulder current,prior;
    float shutter;
    ShoulderGate(Scene& face,Scene& active,int side,float speed):
        Scene(face.cam,100.f,WINTER,1.f),target(face),gate(active),
        current(active.pose,side),prior(whale(active.s-speed),side),shutter(speed){}
    void triangle(const Vertex& a,const Vertex& b,const Vertex& c,const Mat& m)override{
        V mean=(a.p+b.p+c.p)/3.f;
        gate.velocity=(current.point(mean)-prior.point(mean))/shutter;
        auto world=[&](const Vertex& v){return Vertex{current.point(v.p),current.direction(v.n),v.uv};};
        target.triangle(world(a),world(b),world(c),m);
    }
};
inline void arms(Scene& out,Scene& gate,float shutter){
    for(int side:{-1,1}){
        // The complete plate is inside the contour when the camera
        // starts to resolve it. Only the actual loss of skin reveals it.
        ShoulderGate rig(gate,gate,side,shutter);
        blade(rig,side);
        gate.velocity=0;reef::paddle(out,side);
    }
}
inline void succession(Scene& s,float exposure){
    if(s.shot>WINTER){
        reef::Habitat h(s);
        reef::spine(h);reef::ribs(h);
        for(int side:{-1,1}){blade(h,side);reef::paddle(h,side);}
        reef::head(h);reef::remnants(h);h.inhabitants();
        return;
    }
    if(s.loss<=.361f){reef::build(s);return;}
    // Maintain the original first exposures in each register. While
    // hidden, draw the trabecular core inside its own skin envelope.
    if(s.loss<.769f){
        reef::Underneath coat(s);
        coat.begin(reef::Underneath::RACK,.105f,.284f);reef::ribs(coat);
        coat.begin(reef::Underneath::BACK,.197f,.58f);reef::spine(coat);
        coat.begin(reef::Underneath::BEAK,.329f,.735f);reef::head(coat);reef::remnants(coat);
        coat.begin(reef::Underneath::FLIP,.362f,.728f);arms(coat,s,exposure);
    }else{
        reef::spine(s);reef::ribs(s);arms(s,s,exposure);reef::head(s);reef::remnants(s);
    }
}
}
