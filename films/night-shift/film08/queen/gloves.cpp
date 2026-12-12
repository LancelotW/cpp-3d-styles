// The exact five sewn fingers, bracelet and crinkling wrapper from the
// macro camera. The palm keeps the original pleat contact solver. Only
// the long sleeve is cut back, on a closed pattern row just past the
// bracelet, so it can be sewn to the bent arm in the royal box.
#include "bridge.h"
#define main originalMacroCamera
#include "../spotlight/unit.cpp"
#undef main

namespace loge {
namespace {
using Point=stage::V;
struct Import {
    const Mount& box;
    const Mount& hand;
    float scale;
    bool far;
    Point local(::V p)const{return hand.p(Point(-p.x,-p.y,-p.z)*scale);}
    Point world(::V p)const{return box.p(local(p));}
    Point normal(::V n)const{return stage::unit(box.dir(hand.dir(Point(-n.x,-n.y,-n.z))));}
    Point pigment(::V c)const{
        return Point(sqrtf(max(.0f,c.x)),sqrtf(max(.0f,c.y)),sqrtf(max(.0f,c.z)))*255.f;
    }
    void draw(const Surface& m,Wrist* wrist=nullptr)const{
        const bool cuff=(m.mat==GLOVE&&m.nx==100&&m.ny==199);
        const bool foil=m.mat==FOIL;
        int last=cuff?36:m.ny;
        if(cuff&&wrist){
            Point c{},from{};
            for(int i=0;i<100;i+=4){
                auto tip=local(m.v[i+101*last].p);
                wrist->hem[i/4]=tip;c+=tip;
                from+=local(m.v[i+101*(last-7)].p);
            }
            wrist->hem[25]=wrist->hem[0];
            wrist->centre=c/25.f;
            wrist->axis=stage::unit(c-from);
            wrist->across=stage::unit(wrist->hem[0]-wrist->centre);
        }
        auto emit=[&](int i,int j,int k){
            const Vertex &a=m.v[i],&b=m.v[j],&c=m.v[k];
            const ::V colour=(a.color+b.color+c.color)/3;
            const float ao=(a.ao+b.ao+c.ao)/3;
            auto paint=pigment(colour)*(.43f+.57f*ao);
            stage::Mat mat=stage::SILK;
            if(foil){
                const ::V uv=(a.rest+b.rest+c.rest)/3;
                // The tiniest stamped rules are a tenth of a millimetre.
                // Integrate the actual print over the triangle so those rules
                // glint consistently as the paper turns under the house light.
                float gilt=::foil::gilt(uv.x,uv.y);
                if(!far) {
                    auto ink=[&](const ::V& rest){
                        ::V p=mix(uv,rest,.66f);
                        return ::foil::gilt(p.x,p.y);
                    };
                    float edges=(ink(a.rest)+ink(b.rest)+ink(c.rest))*.3333333f;
                    gilt=sqrtf(.22f*gilt+.78f*edges);
                }
                float chip=.5f+.5f*sinf(38.4f*uv.y+72.f*uv.x+2.73f*sinf(22.6f*uv.y));
                Point green=stage::mix(Point(1,99,63),Point(3,210,129),.16f+.76f*chip);
                paint=stage::mix(green,Point(241,179,64),gilt);
                mat=gilt>.53f?stage::BRASS:stage::GLASS;
            }else if(m.mat==TOFFEE){mat=stage::VARNISH;paint=Point(86,135,45);}
            else if(m.mat==PEARL){mat=stage::IVORY;paint=paint*1.08f;}
            else if(m.mat==BRASS)mat=stage::BRASS;
            else if(m.mat==GLOVE)paint=stage::mix(paint,Point(237,229,212),.24f);
            stage::smooth(world(a.p),world(b.p),world(c.p),normal(a.n),normal(b.n),normal(c.n),stage::M{paint,mat});
        };
        if(!m.index.empty()){
            for(auto& t:m.index)emit(t[0],t[1],t[2]);
            return;
        }
        int du=cuff?4:foil?(far?6:1):m.nx>50?(far?5:3):far?3:2;
        int dv=foil?(far?6:2):m.ny>60?(far?6:3):far?2:1;
        for(int y=0;y<last;y+=dv)for(int x=0;x<m.nx;x+=du){
            int a=y*(m.nx+1)+x,b=a+std::min(du,m.nx-x),c=a+std::min(dv,last-y)*(m.nx+1),d=c+b-a;
            emit(a,b,c);emit(b,c,d);
        }
    }
};
}
Gloves playHands(const Mount& box,const Mount& instrument,float frame,Clip clip){
    World w;
    const bool far=clip==Clip::Chance;
    w.W=780;w.H=468;w.N=clip==Clip::Solo?144:96;
    w.who=clip==Clip::Who; w.solo=clip==Clip::Solo; w.chance=far;
    Take act=takeAt(w,frame);
    int first=w.meshes.size();
    ::foil::paper(w,act.candy);w.apply(first,act.root);
    first=w.meshes.size();::foil::sweet(w,act.candy);w.apply(first,act.root);
    w.group=1;w.hand(act.l);
    w.group=2;w.hand(act.r);
    Import transfer{box,instrument,far?.001295f:.001186f,far};
    Gloves out{};
    out.jewel=transfer.local(act.root.op(act.candy.sweetCentre));
    out.nip[0]=transfer.local(act.root.op(act.candy.R));
    out.nip[1]=transfer.local(act.root.op(act.candy.L));
    for(const auto& mesh:w.meshes)
        transfer.draw(mesh,mesh.group?&out.arm[2-mesh.group]:nullptr);
    return out;
}
}
