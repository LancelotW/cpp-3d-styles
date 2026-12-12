#pragma once
#include "choreography.h"
#include "fittings.h"
#include "polisher_case.h"
#include "running.h"
#include "binnacle.h"

namespace lamplight {
constexpr int champleve=22, vitrail=23;
// A flush, two-tone Hôtel Sole inlay in the threshold border. The thin
// ribs are filed to a different rake from the flanks, so a travelling
// point source brightens the far end of each dart independently.
inline void inlay(Scene&s){
    const Mat lip(0xd69332,.271f,.86f,0,champleve),light(0xebbc63,.224f,.83f,0,champleve);
    const Mat plate(0xbc8035,.31f,.79f,0,champleve),dark(0x785233,.327f,.72f,0,champleve);
    const Mat bed(0x123933,.285f,.21f,0,vitrail),trim(0x332b20,.365f,.63f,0,vitrail);
    auto ring=[&](float r,float thick,float h,Mat m){
        arcBand(s,stamp+Y*h,X,Z,r,thick,0,tau,m,144);
    };
    ring(.1085f,.0136f,.000128f,trim);
    ring(.1072f,.0034f,.000303f,dark);
    ring(.1063f,.0011f,.000536f,light);
    ring(.1031f,.0081f,.00043f,plate);
    ring(.1018f,.0013f,.00069f,lip);
    ring(.09755f,.0023f,.00062f,light);
    ring(.0951f,.0951f,.00013f,bed);
    // Finely ruled medallion centre, carrying the Hotel Sole lake and sun.
    V u=hd(-1.171f),v=crossbar(-1.171f);
    V ctr=stamp+Y*.000403f+u*.004f;
    for(int i=0;i<32;i++){
        float a=i*pi/32,b=(i+1)*pi/32;
        s.tri(ctr,ctr+(v*cosf(a)+u*sinf(a))*.033f,ctr+(v*cosf(b)+u*sinf(b))*.033f,plate);
    }
    for(int i=-6;i<=6;i++){
        float th=pi*i/13;V d=u*cosf(th)+v*sinf(th),r=v*cosf(th)-u*sinf(th);
        float l=i%2?.063f:.082f;
        s.quad(ctr+d*.041f-r*.002f,ctr+d*.041f+r*.002f,ctr+d*l+r*.0013f,ctr+d*l-r*.0013f,lip);
    }
    for(int i=0;i<4;i++){
        V q=ctr-u*(.004f+.011f*i),r=v*(.074f-.0084f*i);
        s.quad(q-r,q+r,q+r-u*.0029f,q-r-u*.0029f,plate);
    }
    // Eight marquise rays, eight shorter lozenges and two sets of
    // engraved hairlines between them. Iron oxide in the knurled rim.
    for(int j=0;j<16;j++){
        bool major=(j&1)==0;
        float angle=-1.171f+j*tau/16;
        V d=hd(angle),e=crossbar(angle);
        auto at=[&](float l,float k,float y){return stamp+d*l+e*k+Y*y;};
        float end=major?.1868f:.1614f;
        float w=major?.0208f:.0127f;
        V base=at(.109f,0,.00026f),tip=at(end,0,.00031f);
        V apex=at(.131f,0,.00103f),b=at(.1197f,0,.00092f);
        for(float side:{-1.f,1.f}){
            V a=at(.1325f,w*side,.00036f);
            V h=at(.146f,.755f*w*side,.00037f);
            s.tri(base,a,b,dark);
            s.tri(b,a,apex,side>0?lip:plate);
            s.tri(apex,a,h,side>0?lip:light);
            s.tri(apex,h,tip,side>0?plate:light);
            V m=at(.124f,.00075f*side,.00112f);
            V n=at(end-.004f,.00013f*side,.00049f);
            s.quad(at(.124f,0,.001115f),m,n,at(end-.004f,0,.00051f),light);
        }
        if(!major){
            V dot=at(.1732f,0,.00034f);
            s.tube(dot,dot+Y*.00045f,.0043f,lip,16);
            s.tube(dot+Y*.00047f,dot+Y*.00059f,.0014f,dark,9);
        }
        for(float side:{-1.f,1.f}){
            V a=at(.118f,.0183f*side,.00040f),b=at(major?.163f:.151f,.0276f*side,.00047f);
            s.quad(a-e*.00085f,a+e*.00085f,b+e*.00045f,b-e*.00045f,side>0?lip:plate);
        }
    }
}
// Interior face of the two sliding leaves. A rubber lip on the right
// door overlaps the gap. Gold and bottle-green filets finish their backs.
inline void returns(Scene& s,float f){
    Mat rubber(0x221d1a,.647f,.08f,0,LEATHER),filet(0xe0ac55,.28f,.811f,0,BRASS);
    Mat reveal(0x573822,.441f,.46f,0,BRASS),jade(0x193a38,.287f,.256f,0,ENAMEL);
    float gap=progress(f-96,46,69)*.865f;
    s.box({gap+.0014f,1.212,9.041},{.0118f,2.421,.009f},rubber);
    for(float side:{-1.f,1.f}){
        float x=side*(gap+.427f);
        auto upright=[&](float off,float w,float h,Mat m,float z=9.0463f){
            s.box({x+side*off,1.216f,z},{w,h,.0016f},m);
        };
        upright(-.413f,.014f,2.419f,reveal);
        upright(-.402f,.0041f,2.419f,filet);
        upright(-.396f,.0017f,2.419f,jade);
        for(float u:{-.345f,.345f}){
            upright(u,.0095f,2.239f,reveal);
            upright(u,.0029f,2.229f,filet,9.0474f);
        }
        for(float y:{.098f,2.332f}){
            s.box({x,y,9.0463},{.699f,.0094f,.0016f},reveal);
            s.box({x,y,9.0474},{.692f,.0029f,.0016f},filet);
        }
        for(int j=0;j<4;j++){
            float d=.187f+.0207f*j,h=2.147f-.0372f*j;
            upright(d,.004f,h,j?reveal:jade);
            upright(d+.0047f,.00231f,h,filet);
            V tip={x+side*d,1.216f-h*.5f,9.0464};
            V r{.0036,0,0},u{0,.015,0};
            s.quad(tip-u,tip+r,tip+u,tip-r,jade);
        }
    }
}
inline void machine(Scene&s,float t,Parts& joins){
    auto g=motion(t);auto& p=g.p;
    int lod=part(beat(t))==landing?1:2;
    using namespace officina;
    Jig rigid(s,p,false,lod),body(s,p,true,lod);
    s.shadow(rigid.o,.494f,.485f,.72f);
    wheels(rigid,p,t);
    for(int h:{-1,1}){mop(rigid,h,p);brushWear(rigid,h);}
    pickup(rigid,g);
    joins.sprung=int(s.faces.size());
    chassis(body);caseWear(body);radiator(body);
    wingedEmblem(body);handle(body);service(body);searchlight(body,g,joins);
}
}
namespace solaire {
inline void addActors(Scene&s,float t,lamplight::Parts& joins){
    if(lamplight::part(lamplight::beat(t))<=lamplight::landing)lamplight::inlay(s);
    if(lamplight::part(lamplight::beat(t))==lamplight::landing)lamplight::returns(s,lamplight::beat(t));
    s.machineStart=int(s.faces.size());
    lamplight::machine(s,t,joins);
    s.machineEnd=int(s.faces.size());
    lamplight::petals(s,t);
}
}
