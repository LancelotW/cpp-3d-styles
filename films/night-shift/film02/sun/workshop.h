#pragma once
#include "choreography.h"
#include "../tessera/atelier.cpp"
#include "autumn_gale.h"
#include "autumn_park.h"
#include "autumn_riders.h"

namespace lamplight {
inline const tessera::Workshop& pattern(){static const tessera::Workshop w;return w;}
inline Piece fromPalace(const tessera::Found& a){
    return {tessera::floorAt(a.centre.u,a.centre.v,a.h),a.bearing,a.size,a.tilt,a.bank,a.curl,a.paint,a.seed,a.type,a.h};
}
inline Piece centre(){
    // The maker uses a fresh scarlet specimen in the middle of the hall.
    // The one with three small bites belongs to the edge of the carpet.
    static const Piece red=[]{
        for(const auto& k:pattern().leaves)if(k.kind==1&&k.centre.size()<.02f){
            auto w=fromPalace(k);w.p.y=.002f;w.floor=.0007f;return w;
        }
        return Piece{rose,-.5f*pi,.121f,.038f,0,.151f,0xf02008,11234};
    }();return red;
}
inline Piece brocade(int id){
    int i=id/10,j=id%10;
    if(j==0)return spoke(i);
    float theta=spokeAngle(i),a=theta+pi/8;
    Rand r(47173+id*751);
    auto make=[&](float radius,float az,float bearing,float size,int pigment,int species,float z){
        return Piece{rose+hd(az)*radius+Y*z,bearing+r(-.024f,.024f),size,r(.01f,.067f),
              r(-.056f,.063f),r(.145f,.281f),october::tint(pigment,r(.951f,1.035f)),17481+119*id,species,z};
    };
    if(j==1||j==2){
        float s=j==1?-1:1;
        return make(.261f,theta+.131f*s,theta+.511f*s,.066f,j==1?0xe16b0a:0xffc94f,3,.00231f);
    }
    if(j==3)return make(.311f,theta,theta,.055f,0xcb260b,0,.0087f);
    if(j==4)return make(.177f,a,a,.056f,0xd33913,1,.0008f);
    if(j==5)return make(.239f,a,a,.074f,0xf7850c,3,.00212f);
    if(j==6)return make(.312f,a,a,.061f,i%2?0xffdf94:0xffce65,1,.0047f);
    float k=j-8;
    float q=theta+k*.163f;
    return make(.362f+.026f*cosf(q*8),q,q+k*.423f,.0605f,
          j==8?0xffedac:(j==9?0xeb8815:0xf59c11),3,.0012f);
}
// The last two knife strokes use actual elements of the adjoining
// laurel tassel. We select from the common stitch chart, never resample it.
struct BorderMarks{
    Piece willow,maple;
    BorderMarks(){
        V pos=tessera::floorAt(2*tessera::repeat,-tessera::fringe);
        float p=10,q=10;
        for(const auto& k:pattern().leaves){
            Piece w=fromPalace(k);
            float d=length(w.p-pos);
            if(k.type==0&&d<p){p=d;maple=w;}
            d=length(w.p-(pos+Z*.169f+X*.006f));
            if(k.type==3&&d<q){q=d;willow=w;}
        }
    }
};
inline const BorderMarks& marks(){static const BorderMarks b;return b;}
constexpr Action later[]={{13,20},{52,61},{91,99},{109,116}};
constexpr int lastPetal=5,octave=56;
inline V orientAt(int i){
    if(i==0)return rose+X*.731f;
    if(i==1)return rose+hd(spokeAngle(octave/10)+pi/8)*.849f;
    return {-1.948,0,marks().maple.p.z+.088f};
}
inline Piece nightLeaf(int i,float f){
    Piece w=i==0?spoke(lastPetal):i==1?brocade(octave):i==2?marks().willow:marks().maple;
    Action a=later[i];float h=progress(f,a.hit,a.release),ring=kick(f,a.release-.4,2.264,.133);
    V v=norm(flat(pointed(w)-orientAt(i)));
    float shift[]={.083f,.071f,.046f,.042f},angle[]={-.306f,.385f,.217f,-.247f};
    w.p-=v*(shift[i]*(1-h)-.0023f*ring);
    if(i==3)w.p.z-=.0065f*(1-h);
    w.yaw+=angle[i]*(1-h)+.047f*ring;
    w.tilt+=.102f*sinf(h*pi)+.067f*ring;
    w.roll+=.047f*sinf(h*pi)-.028f*ring;
    return w;
}
inline Gesture lateShift(float f){
    int i=f<40?0:f<80?1:f<104?2:3;
    Gesture a;auto& p=a.p;V home=orientAt(i);auto ev=later[i];
    float entry=i==0?.078f*(1-progress(f,-2,6)):i==1?.079f*(1-progress(f,39,45)):0;
    auto yaw=[&](int j){return direction(mix(pointed(nightLeaf(j,-1)),pointed(nightLeaf(j,120)),.5f)-orientAt(j));};
    float done=progress(f,ev.release+7,ev.release+19);
    double head=i<2?yaw(i):lerp(yaw(2),yaw(3),progress(f,99.7f,106.6f));
    float exit=i<2?.139f*done:0;
    V o=home-hd(head)*(entry+exit);
    p.x=o.x;p.z=o.z;p.yaw=head+(i<2?-.250f*done:0)+(i>1?.038f*(1-progress(f,99.9f,106.6f)):0);
    p.light=1;p.spin=.363;p.reach=.024f;
    p.turret=i<2?.16f*(1-progress(f,ev.hit-14,ev.hit-1))-.443f*progress(f,ev.release+3,ev.release+14):
        (yaw(3)-yaw(2))*(progress(f,97,103)-progress(f,99.7f,106.6f))-.084f;
    a.tilt=.656f-.026f*bump(f,ev.hit-3,2.89)-.106f*done;
    float pressure=pulse(f,ev.hit,ev.release);
    auto w=nightLeaf(i,f);
    a.stroke(w,progress(f,ev.hit-6.8f,ev.hit)-progress(f,ev.release+.3f,ev.release+4.5f),pressure,i);
    p.heave=-.0022f*pressure+.0023f*kick(f,ev.release,3.6,.108);
    p.pitch=-.0078f*pressure+.0114f*kick(f,ev.release,3.7,.112);
    p.roll=i>1?.017f*bump(f,102.9f,3.91f)-.008f*kick(f,106.9,3.31,.107):.012f*done;
    return a;
}
inline void setDown(Scene& s,const Piece& w,int lod,bool detailed=false){
    auto b=w.blade(s,lod);
    if(detailed&&w.type==0&&lod==3)tessera::Specimen{b}.draw();
    else if(lod==3&&(w.type==1||w.type==3)&&(w.size>.073f||detailed))Lamina{b}.draw();
    else b.draw();
}
template<typename F>inline void moving(Scene& s,float f,F leaf,bool detailed=false){
    constexpr float time=.00416666667f;
    auto w=leaf(f),next=leaf(f+24*time);
    size_t j=s.faces.size();
    setDown(s,w,3,detailed);
    if(length(w.p-next.p)+abs(w.yaw-next.yaw)+abs(w.tilt-next.tilt)+abs(w.roll-next.roll)<.000001f)return;
    auto b=w.blade(s,3),e=next.blade(s,3);
    for(;j<s.faces.size();++j){
        const auto& t=s.faces[j];V v=(t.a+t.b+t.c)/3-b.origin;
        V delta=e.origin-b.origin+(e.along-b.along)*dot(v,b.along)
                  +(e.across-b.across)*dot(v,b.across)+(e.normal-b.normal)*dot(v,b.normal);
        s.drifts.push_back({int(j),int(j+1),delta/time});
    }
}
inline void disorder(Scene& s,int shot){
    // Exactly the settled squall from before his departure, held for the
    // turn back into the hall. He has cleared a little working space by
    // the time we cut down to his first three strokes.
    const auto m=automatic64::pose(74.9);
    for(const auto& p:october::storm::flecks()){
        auto g=october::storm::travel(p,74.9f,m);
        float r=length(g.p-rose);
        if(shot!=landing){
            if(r>1.582f||r<(shot==trial?.464f:shot==copper?.595f:.864f))continue;
            if(shot==trial&&abs(g.p.z-rose.z)<.443f&&g.p.x<0)continue;
            if(shot>trial&&g.p.x>0&&abs(g.p.z-rose.z)<.56f)continue;
        }
        Piece k{g.p,g.yaw,p.radius,g.pitch,g.roll,g.curl,p.pigment,p.seed,p.species,.001f};
        setDown(s,k,shot==landing?0:r<.834f?2:1);
    }
    if(shot==landing){
        october::storm::closePass(s,74.9f);
        october::hitchhikers::shed(s,74.9f);
        october::park(s,74.9f);
    }
}
inline void petals(Scene&s,float t){
    float f=beat(t);int k=part(f);
    if(k==car||k==landing){
        moving(s,f,passenger,true);
        if(k==landing)disorder(s,k);
        return;
    }
    if(k<midnight){
        disorder(s,k);
        if(k==trial){
            for(int i=0;i<3;i++)moving(s,f-168,[&](float at){return trialLeaf(i,at);});
        }else if(k==copper){
            for(int i=0;i<8;i++)if(i!=lastPetal)setDown(s,spoke(i),3);
            moving(s,f-240,[&](float at){return nightLeaf(0,at);});
        }else{
            for(int i=0;i<80;i++)if(i!=octave)setDown(s,brocade(i),3);
            moving(s,f-240,[&](float at){return nightLeaf(1,at);});
        }
        setDown(s,centre(),3,true);
        return;
    }
    V c=orientAt(2);
    for(const auto& a:pattern().leaves){
        Piece w=fromPalace(a);
        if(w.seed==marks().willow.seed||w.seed==marks().maple.seed)continue;
        if(abs(w.p.z-c.z)>1.314f||w.p.x>-.126f)continue;
        float near=length(w.p-(c+X*.541f));
        setDown(s,w,near<.681f?3:near<.851f?2:1,near<.327f);
    }
    for(int i=2;i<=3;i++)moving(s,f-240,[&](float u){return nightLeaf(i,u);},true);
}
}
