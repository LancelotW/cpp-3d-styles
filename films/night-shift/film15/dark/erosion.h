#pragma once
#include "plate.h"
#include "reef/arcade.h"
namespace dark {
// A time-lapse exposure integrates the actual trajectories of the tissue
// and the scaffold as well as camera drift. A surface becomes visible by
// unmasking it. Nothing is interpolated between two different body parts.
struct WinterShutter {
    struct Cell {V step;float weight=0;};
    static constexpr int NX=122,NY=29,NZ=92;
    static constexpr float inv=8.2f;
    static constexpr V lower=V(-7.31f,-.55f,-5.49f);
    vector<Cell> shell;
    struct Frame {
        V p,delta,lateral,depth;
        float d;
        V fit(V chart)const{return delta+lateral*chart.y+depth*chart.z;}
    };
    struct Beam {
        int wall=0,end=0,n=0;
        Frame along[52];
        struct Cut{
            V pos,u,v,t,shift,du,dv,dt;
            V velocity(V p)const{
                V d=p-pos;
                return shift+du*dot(d,u)+dv*dot(d,v)+dt*dot(d,t);
            }
        }tips[2];
        V fit(int tag,V p,V chart)const{
            // The split bevel has its position as texture coordinates.
            // Carry those chips around the rotating end plane as well.
            if(tag==end||abs(chart.y)>.154f||abs(chart.z)>.154f)
                return tips[len2(p-along[0].p)>=len2(p-along[n].p)].velocity(p);
            int i=std::clamp(int(chart.x*(n/along[n].d)),0,n-1);
            while(i+1<n&&along[i+1].d<chart.x)i++;
            while(i>0&&along[i].d>chart.x)i--;
            auto& a=along[i];auto& b=along[i+1];
            return mix(a.fit(chart),b.fit(chart),sat((chart.x-a.d)/max(.00001f,b.d-a.d)));
        }
    };
    vector<Beam> bones;
    vector<int> index;
    bool active=false;
    template<class F> inline void visit(V world,F&& tap)const{
        V v=(world-lower)*inv;
        int x=int(v.x),y=int(v.y),z=int(v.z);
        if(unsigned(x)>=NX-1||unsigned(y)>=NY-1||unsigned(z)>=NZ-1)return;
        float tx=v.x-x,ty=v.y-y,tz=v.z-z;
        int k=x+NX*(y+NY*z);
        for(int j=0;j<2;j++)for(int i=0;i<2;i++){
            int offset=k+NX*(i+NY*j);
            float w=(i?ty:1-ty)*(j?tz:1-tz);
            tap(offset,w*(1-tx));tap(offset+1,w*tx);
        }
    }
    void bind(const Gate&s){
        if(s.shot!=WINTER||s.loss<=.081f||getenv("DARK_FIXED"))return;
        active=true;
        const auto& a=s.pose;const auto b=whale(s.s-s.lens.shutter);
        if(s.loss<.978f){
            shell.resize(NX*NY*NZ);
            auto stitch=[&](V p,V q){
                V d=q-p;
                visit(p,[&](int i,float w){auto& c=shell[i];c.step+=d*w;c.weight+=w;});
            };
            for(int side:{-1,1}){
                for(int i=0;i<=168;i++){
                    float x=mix(-6.904f,5.61f,i/168.f);
                    for(int j=0;j<=36;j++){
                        float theta=PI*j/36.f;
                        if(a.margin(x,theta,side)<-.084f)continue;
                        V p=a.skin(x,theta,side);
                        if(p.y>-.37f)stitch(p,b.skin(x,theta,side));
                    }
                }
                if(s.loss>.27f&&s.loss<.845f)
                  for(int j=0;j<2;j++)for(int i=0;i<=43;i++)for(int k=0;k<=10;k++){
                    float u=i/43.f,v=k/10.f;
                    for(float face:{-1.f,1.f})
                        stitch(a.cover(side,u,v,face,j),b.cover(side,u,v,face,j));
                }
            }
        }
        if(s.loss<.224f)return;
        index.assign(reef::stride,-1);bones.reserve(36);
        for(int side:{-1,1})for(int i=0;i<14;i++){
            bool snap=reef::fractured(i,side);
            int first=(side<0?129:378)+i;
            auto piece=[&](int id,int n,float start,float end,float oldStart,float oldEnd){
                index[reef::seedOf(reef::code(reef::arch,id))]=int(bones.size());
                index[reef::seedOf(reef::code(snap?reef::broken:reef::joint,id+120832))]=int(bones.size());
                auto& line=bones.emplace_back();line.n=n;
                line.wall=reef::code(reef::arch,id);line.end=reef::code(snap?reef::broken:reef::joint,id+120832);
                float distance=0;
                for(int j=0;j<=n;j++){
                    float u=j/float(n);
                    auto now=reef::ribSection(a,i,mix(start,end,u),side);
                    auto prev=reef::ribSection(b,i,mix(oldStart,oldEnd,u),side);
                    if(snap&&start==0){
                        float u1=mix(start,end,u),u2=mix(oldStart,oldEnd,u);
                        now.a*=1-.19f*ss(.14f,0.f,min(u1,end-u1))*ss(.754f,.96f,a.loss);
                        prev.a*=1-.19f*ss(.14f,0.f,min(u2,oldEnd-u2))*ss(.754f,.96f,b.loss);
                    }
                    if(j==0||j==n){
                        V t=cross(now.l,now.n);
                        line.tips[j==n]={now.p,now.l,now.n,t,prev.p-now.p,
                            prev.l*(prev.a/now.a)-now.l,prev.n*(prev.b/now.b)-now.n,cross(prev.l,prev.n)-t};
                    }
                    if(j)distance+=len(now.p-line.along[j-1].p);
                    line.along[j]={now.p,prev.p-now.p,prev.l*(prev.a/now.a)-now.l,
                                   prev.n*(prev.b/now.b)-now.n,distance};
                }
            };
            if(!snap){piece(first,49,0,1,0,1);continue;}
            float cut=reef::breakAt(i,side);
            float open=ss(.611f,.935f,a.loss),then=ss(.611f,.935f,b.loss);
            float stop=cut-.0017f-.034f*open,prior=cut-.0017f-.034f*then;
            piece(first,max(4,int(stop*48)+1),0,stop,0,prior);
            piece(first+76,24,cut+.0017f+.011f*open,1,cut+.0017f+.011f*then,1);
        }
    }
    V prior(V p,const Record& data)const{
        if(data.object==WHALE&&!shell.empty()){
            Cell c;
            visit(p,[&](int i,float w){c.step+=shell[i].step*w;c.weight+=shell[i].weight*w;});
            if(c.weight>.003f)return p+c.step/c.weight;
        }
        if(data.object==REEF&&!index.empty()){
            int i=index[reef::seedOf(data.tag)];
            if(i>=0){
                auto& line=bones[i];
                if(line.wall==data.tag||line.end==data.tag)return p+line.fit(data.tag,p,data.uv);
            }
        }
        return p;
    }
};
}
