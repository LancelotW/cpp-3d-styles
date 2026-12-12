#pragma once
#include "camera.h"
#include "skin/skin.h"

namespace blue {
// Estimate the displacement of each photographed point during a short
// exposure. A camera translates and rotates, while stock, wing and fluke
// carry separate moving frames. The absolute surface position restores
// the lever arm to small features such as a shell on the edge of a fin.
struct Hold {
    V p,u,v,w;
    static Hold back(const cetus::Pose& pose,float x){
        auto s=pose.stock(x);
        return {s.p,un(s.along),un(s.up),un(s.across)};
    }
    static Hold foil(const cetus::Pose& pose,int side,float x,bool tail){
        auto pt=[&](float t,float q){
            return tail?pose.fluke(side,t,q):pose.fin(side,t,q);
        };
        x=min(.993f,x);
        V chord=un(pt(x,.723f)-pt(x,.195f));
        V along=un(pt(min(.995f,x+.018f),.5f)-pt(max(.0f,x-.018f),.5f));
        V n=un(cross(chord,along));along=un(cross(n,chord));
        return {pt(x,.51f),chord,along,n};
    }
};
struct Travel {
    V origin,move,w;
    Travel()=default;
    Travel(Hold before,Hold after){
        origin=(before.p+after.p)*.5f;
        move=after.p-before.p;
        w=(cross(before.u,after.u)+cross(before.v,after.v)+cross(before.w,after.w))*.5f;
    }
    V delta(V p)const{return move+cross(w,p-origin);}
};
struct Rig {
    static constexpr int body=156,fin=76;
    array<Travel,body+1> torso;
    array<array<Travel,fin+1>,4> foil;
    V root,x,z;
    float calf=1;
    Rig(const cetus::Pose& a,const cetus::Pose& b,const cetus::Pose& now){
        root=now.root;x=now.axis(X)/now.scale;z=now.axis(Z)/now.scale;
        calf=now.mode==cetus::CALF?.893f:1.f;
        for(int i=0;i<=body;i++){
            float q=14.4f*(i/float(body)-.5f);
            torso[i]=Travel(Hold::back(a,q),Hold::back(b,q));
        }
        for(int k=0;k<4;k++)for(int i=0;i<=fin;i++){
            int side=(k&1)?1:-1;
            bool tail=k>=2;float u=i/float(fin);
            foil[k][i]=Travel(Hold::foil(a,side,u,tail),Hold::foil(b,side,u,tail));
        }
    }
    V displacement(const cetus::Hit& hit,V p)const{
        using namespace cetus;
        V q=hit.q;
        Part part=hit.ink.part();
        int side=hit.ink.side();
        if(part==CUFF||part==HEALED)part=static_cast<Part>(hit.ink.id()>>16);
        if(part!=WING&&part!=TAIL&&part!=HIDE&&part!=SADDLE&&part!=KNOB&&part!=SEAM&&part!=LID){
            float u=dot(p-root,x),v=dot(p-root,z);
            q.x=u;side=v<0?-1:1;
            if(abs(v)>1.16f&&u<2.64f){
                part=WING;q.x=(abs(v)-.886f)/(3.96f*calf);
            }else if(u>5.32f&&abs(v)>.204f){
                part=TAIL;q.x=abs(v)/(2.42f*calf);
            }
        }
        if(part==WING||part==TAIL){
            int k=(side>0)+(part==TAIL?2:0);
            float t=sat(q.x)*fin;
            int i=min(fin-1,int(t));
            V a=foil[k][i].delta(p),b=foil[k][i+1].delta(p);
            return mix(a,b,t-i);
        }
        float t=sat(.5f+q.x/14.4f)*body;
        int i=min(body-1,int(t));
        return mix(torso[i].delta(p),torso[i+1].delta(p),t-i);
    }
};
struct Exposure {
    Pic travel;
    int w,h;
    Exposure(Frame& f,const Stage& g):travel(g.w,g.h),w(g.w),h(g.h){
        // Access the atlas before the detailed surface record is released.
        cetus::Plate plate(g,f);
        for(size_t i=0;i<g.whales.size();i++){
            plate.slot=U(i);
            cetus::Coronula<cetus::Plate>(plate,g,g.whales[i]).all();
        }
        plate.flush();
        constexpr float reciprocal[]={121.f,88.f,78.f,69.f,96.f,82.f};
        float half=12/(reciprocal[g.shot]*(frames[g.shot]-1));
        Stage before=stage(g.shot,w,h,g.t-half),after=stage(g.shot,w,h,g.t+half);
        std::vector<Rig> rig;
        for(size_t i=0;i<g.whales.size();i++)
            rig.emplace_back(before.whales[i],after.whales[i],g.whales[i]);
        float limit=std::clamp(w*.0077f,4.f,15.f);
        float sum=0,most=0;
        int active=0;
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            int k=i+j*w;
            const auto& item=plate.record[k];
            if(!item.ink.bits)continue;
            V p=g.cam.p+g.cam.ray(i+.5f,j+.5f)*f.z[k];
            V movement=rig[item.ink.bits>>28].displacement(item,p);
            V v=after.cam.project(p+movement*.5f)-before.cam.project(p-movement*.5f);
            float r=sqrtf(v.x*v.x+v.y*v.y);
            if(r>limit)v*=limit/r;
            v.z=f.z[k];
            travel[k]=v;
            active++;sum+=r;most=max(most,r);
        }
        if(getenv("BLUE_MOVES"))
            fprintf(stderr,"skin %d   shutter 1/%g   travel mean %.2f max %.2f px\n",active,reciprocal[g.shot],sum/max(1,active),most);
    }
    void resolve(Frame& frame){
        constexpr int tile=8;
        int nx=(w+tile-1)/tile,ny=(h+tile-1)/tile;
        Pic tiles(nx,ny);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int k=x+y*w;
            V& a=travel[k];
            if(a.z<=0)continue;
            if(frame.z[k]<a.z-.00013f){a=0;continue;}
            V& m=tiles(x/tile,y/tile);
            if(m.z<=0||m.z>a.z)m=a;
        }
        Pic expanded(nx,ny);
        for(int y=0;y<ny;y++)for(int x=0;x<nx;x++){
            V motion;
            for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
                V q=tiles.at(x+i,y+j);
                if(q.z>0&&(motion.z<=0||q.z<motion.z))motion=q;
            }
            expanded(x,y)=motion;
        }
        Pic& img=frame.color;
        Pic output=img;
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int k=y*w+x;
            bool skin=travel[k].z>0;
            V shift=skin?travel[k]:expanded(x/tile,y/tile);
            if(shift.z<=0)continue;
            float r=sqrtf(shift.x*shift.x+shift.y*shift.y);
            if(r<.227f)continue;
            auto gather=[&](float s){
                float u=clip(x+shift.x*s,0,w-1.001f),v=clip(y+shift.y*s,0,h-1.001f);
                int i=int(u),j=int(v),idx=i+w*j;
                auto at=[&](int k0){
                    if(!skin&&(travel[k0].z<=0||frame.z[k0]>frame.z[k]+.001f))return img[k];
                    return img[k0];
                };
                return mix(mix(at(idx),at(idx+1),u-i),mix(at(idx+w),at(idx+w+1),u-i),v-j);
            };
            int n=std::clamp(int(1.93f+r*1.04f),2,18);
            V exposed;
            for(int sample=0;sample<n;sample++)exposed+=gather((sample+.5f)/n-.5f);
            output[k]=exposed/float(n);
        }
        img=std::move(output);
        travel.reset();
    }
};
}
