#pragma once
#include "plate.h"
#include "thaw.h"
#include "collar.h"
namespace cetus {

struct BedPoint {
    V p,n,along,across;
    V at(float x,float y,float h=0.f)const{return p+along*x+across*y+n*h;}
};

template<class Sink>struct Mass {
    Sink&sink;
    const Stage&g;
    const Pose&p;
    static constexpr bool shadow=Sink::cheap;
    bool baby,macro,close;
    explicit Mass(Sink&sink,const Stage&g,const Pose&p):
        sink(sink),g(g),p(p),baby(p.mode==CALF),macro((p.mode==FALLEN&&p.s<8.f)||(p.mode==BED&&p.s>=79.f&&p.s<87.f)),
        close(!p.live()&&((p.s>=8.f&&p.s<17.f)||p.mode==BED)){}
    bool see(V q,float radius)const{return shadow||g.visible(q,radius*p.scale);}
    float pixels(V q,float metres)const{return g.projected(q)*metres*p.scale;}
    void tri(const Vertex&a,const Vertex&b,const Vertex&c,Ink m){
        if(p.loss>.196f&&min(a.gate,min(b.gate,c.gate))<=0){
            if(max(a.gate,max(b.gate,c.gate))>0)peel(sink,p,a,b,c,m);
            return;
        }
        sink.tri(a,b,c,m,p);
    }
    template<class Get>
    void sheet(int nx,int ny,Get get,Ink ink,bool around=false){
        int stride=ny+1;
        vector<Vertex> vertices((nx+1)*stride);
        for(int i=0;i<=nx;i++)for(int j=0;j<=ny;j++)vertices[i*stride+j]=get(i,j);
        if constexpr(!shadow){
            for(int i=0;i<=nx;i++)for(int j=0;j<=ny;j++){
                int k=i*stride+j;
                int left=j==0?(around?ny-1:0):j-1,right=j==ny?(around?1:ny):j+1;
                V dx=vertices[k+(i<nx)*stride].p-vertices[k-(i>0)*stride].p;
                V dy=vertices[i*stride+right].p-vertices[i*stride+left].p;
                V n=cross(dx,dy);
                if(len2(n)<1e-20f){
                    int a=(i==0?1:i==nx?nx-1:i)*stride;
                    n=cross(dx,vertices[a+right].p-vertices[a+left].p);
                }
                n=un(n);
                V control=vertices[k].n;
                if(len2(control)>1.e-7f){
                    // The unit direction and length encode a continuous handoff
                    // from a small raised fold to its underlying support.
                    if(dot(control,n)<0)control=-control;
                    n=un(n*(1.f-min(len(control),1.f))+control);
                }
                vertices[k].n=n;
            }
        }
        for(int i=0;i<nx;i++)for(int j=0;j<ny;j++){
            int k=i*stride+j;
            Vertex&a=vertices[k],&b=vertices[k+stride],&c=vertices[k+stride+1],&d=vertices[k+1];
            if((i+j)%2){tri(a,b,d,ink);tri(d,b,c,ink);}
            else{tri(a,b,c,ink);tri(a,c,d,ink);}
        }
    }
    void body(int side){
        vector<float> x;
        auto range=[&](float a,float b,int n){
            for(int i=0;i<n;i++)x.push_back(mix(a,b,i/float(n)));
        };
        int rate=shadow?0:close?2:1;
        bool winter=p.mode==BED&&p.s>=87.f;
        range(-7.f,-6.957f,!rate?2:rate==2?12:6);
        range(-6.957f,-6.63f,!rate?3:rate==2?21:11);
        range(-6.63f,-3.63f,!rate?13:rate==2?98:58);
        range(-3.63f,-2.77f,!rate?5:rate==2?81:26);
        range(-2.77f,1.26f,!rate?(winter?34:14):winter?233:rate==2?107:67);
        range(1.26f,5.36f,!rate?14:winter?102:rate==2?76:59);
        range(5.36f,6.489f,!rate?5:18);
        x.push_back(6.489f);
        if constexpr(!shadow){
            // Discard off-camera rings but keep the neighbouring sections
            // needed for central-difference normals. The station lattice
            // and the triangulation therefore stay fixed in the image.
            int first=int(x.size()),last=-1;
            for(int i=0;i<int(x.size());i++){
                auto b=profile(x[i]);
                float rad=max(max(b.top,-b.bottom),b.width)+.237f;
                if(see(p.spine(x[i]),rad)){first=min(first,i);last=max(last,i);}
            }
            if(last<first)return;
            first=max(0,first-3)&~1;
            last=min(int(x.size())-1,last+3);
            x.resize(last+1);x.erase(x.begin(),x.begin()+first);
        }
        int nx=int(x.size())-1;
        int up=shadow?(baby?7:winter?19:12):winter?102:close?69:36;
        int low=shadow?(baby?7:16):close?205:baby?86:138;
        int ny=up+low;
        vector<float> angle(ny+1);
        for(int j=0;j<=ny;j++){
            float f=float(j-up)/(j<up?up:low);
            float curve=f<0?.37f:.55f;
            angle[j]=.5f*PI*(1.f+f*(curve+(1-curve)*abs(f)));
        }
        vector<Section> spine(nx+1);
        vector<Breadth> breadth(nx+1);
        for(int i=0;i<=nx;i++){
            spine[i]=p.stock(x[i]);breadth[i]=profile(x[i]);
        }
        sheet(nx,ny,[&](int i,int j){
            float a=angle[j];
            float margin=1;
            V q=skinLocal(breadth[i],a,side,p.loss,baby,&margin);
            V world=p.hidePoint(q.x,spine[i].at(q.y,q.z));
            return Vertex{world,0,{q.x,a,margin},margin};
        },Ink(HIDE,side));
    }
    void wing(int side){
        if(!see(p.fin(side,.5f),2.72f))return;
        int nx=shadow?(baby?33:macro&&side<0?217:53):
                     macro&&side<0?517:close?205:baby?78:142;
        int ny=shadow?(baby?8:macro&&side<0?40:12):
                     macro&&side<0?106:close?48:baby?24:36;
        float shoulder=ss(.834f,.701f,p.loss);
        float pull=.151f*ss(.247f,.538f,p.loss)*ss(.785f,.612f,p.loss);
        vector<Axilla> bend;
        if(shoulder>0){
            bend.reserve(ny+1);
            for(int j=0;j<=ny;j++){
                bend.emplace_back(p,side,.5f-.5f*cosf(TAU*j/ny),j<=ny/2?1.f:-1.f);
                if constexpr(!shadow){
                    if(p.loss<.098f){
                        auto& b=bend.back();
                        V q=shoulderChart(p,b.line(.0141f));
                        V dx=p.skin(q.x+.028f,q.y,side)-p.skin(q.x-.028f,q.y,side);
                        V dy=p.skin(q.x,q.y+.007f,side)-p.skin(q.x,q.y-.007f,side);
                        V n=un(cross(dx,dy));
                        if(dot(n,b.normal)<0)n=-n;
                        b.normal=un(mix(b.normal,n,ss(.098f,.041f,p.loss)));
                    }
                }
            }
        }
        sheet(nx,ny,[&](int i,int j){
            float v=i/float(nx);
            float t=1.f-sq(1.f-v);
            float a=TAU*j/ny;
            float u=.5f-.5f*cosf(a),face=j<=ny/2?1.f:-1.f;
            V q=p.cover(side,t,u,face);
            V attachment=0;
            if(t<Axilla::span&&shoulder>0){
                q=mix(q,bend[j].line(t),shoulder);
                if constexpr(!shadow){
                    float crease=mix(.916f*ss(.074f,.002f,t),ss(.071f,.017f,t),ss(.098f,.041f,p.loss));
                    attachment=bend[j].normal*(crease*shoulder);
                }
            }
            if(pull>0&&t<.479f){
                float arm=ss(.0f,.124f,t)*ss(.478f,.276f,t);
                float bracket=ss(.0f,.568f,sinf(a))*ss(.024f,.218f,u)*ss(.884f,.619f,u);
                float channels=bell((u-.284f)/.122f)+bell((u-.55f)/.142f);
                float lining=fb(t*29.8f,u*6.37f+.217f*sinf(8*t),1771)-.5f;
                float rough=noise(71.46f*t+.88f*lining,u*17.f,side<0?711:749)-.5f;
                float support=(.117f+.17f*channels+.45f*lining+.153f*rough)*ss(.743f,.487f,p.loss);
                float drape=(.836f+.21f*u-.078f*sinf(a))*(1-bracket);
                q.y+=arm*pull*((support+.171f*ss(.51f,.672f,p.loss))*bracket-drape+.109f*rough);
                q=p.land(q,.052f);
            }
            float gate=p.loss>.37f?foilLimit(t,u,sinf(a),side,false)-p.loss:1.f;
            return Vertex{q,attachment,{t,u,sinf(a)},gate};
        },Ink(WING,side),true);
    }
    void flukes(int side){
        if(!see(p.fluke(side,.5f),2.17f))return;
        int nx=shadow?(baby?26:54):baby?66:p.s>=39.f&&p.s<50.f?215:137;
        int ny=shadow?(baby?8:12):baby?18:40;
        sheet(nx,ny,[&](int i,int j){
            float t=i/float(nx);
            float a=TAU*j/ny;
            float u=.5f-.5f*cosf(a);
            V point=p.cover(side,t,u,j<=ny/2?1.f:-1.f,true);
            float gate=p.loss>.37f?foilLimit(t,u,sinf(a),side,true)-p.loss:1.f;
            return Vertex{point,0,{t,u,sinf(a)},gate};
        },Ink(TAIL,side),true);
    }
    void hump(){
        if(!see(p.bend({2.49f,1.015f,0}),1.42f)||p.loss>.793f)return;
        struct Saddle {V leading,trailing;float wide;};
        static constexpr Saddle crown[]={
            {{1.267f,.854f,0},{3.42f,.48f,0},.184f},
            {{1.507f,.963f,0},{3.21f,.652f,0},.168f},
            {{1.789f,1.006f,0},{2.937f,.784f,0},.138f},
            {{1.988f,1.052f,0},{2.769f,.883f,0},.107f},
            {{2.162f,1.099f,0},{2.648f,.993f,0},.089f},
            {{2.324f,1.174f,0},{2.621f,1.095f,0},.069f},
            {{2.474f,1.242f,0},{2.682f,1.176f,0},.053f},
            {{2.615f,1.303f,0},{2.817f,1.243f,0},.041f},
            {{2.755f,1.346f,0},{2.917f,1.296f,0},.028f},
            {{2.851f,1.366f,0},{2.944f,1.342f,0},.017f},
            {{2.906f,1.368f,0},{2.906f,1.368f,0},0}
        };
        int nx=shadow?20:54,ny=shadow?12:36;
        sheet(nx,ny,[&](int i,int j){
            float v=i/float(nx),a=TAU*j/ny,t=.5f-.5f*cosf(a);
            int m=min(9,int(v*10));
            float s=v*10-m;
            auto&A=crown[max(0,m-1)],&B=crown[m],&C=crown[m+1],&D=crown[min(10,m+2)];
            auto sample=[&](V z,V l,V r,V d){
                return mix(l,r,sm(s))+(r-z)*(.5f*s*sq(1-s))-(d-l)*(.5f*sq(s)*(1-s));
            };
            V f=sample(A.leading,B.leading,C.leading,D.leading);
            V b=sample(A.trailing,B.trailing,C.trailing,D.trailing);
            float thick=mix(B.wide,C.wide,s);
            V h=mix(f,b,t);
            float x=h.x-.013f*bell((v-.523f)/.046f)*t;
            float y=h.y+.039f*bell((v-.306f)/.163f)*sinf(t*PI);
            float z=thick*sinf(a)+.024f*sq(v)-.014f*sinf(PI*v);
            if(baby)y-=.14f*v;
            float gate=1.f;
            if(p.loss>.067f){
                float decay=ss(.171f,.777f,p.loss);
                auto w=profile(x);
                float roof=skinLocal(w,0,1,p.loss,false).y;
                y=roof+(y-w.top)*(1.f-decay);
                z*=1-.97f*decay;
                gate=.716f-.171f*v+.057f*noise(x*8,y*11,388)-p.loss;
            }
            V blend=p.axis(Y)*ss(.366f,.116f,v);
            return Vertex{p.hidePoint(x,p.bend({x,y,z})),blend,{x,y,z},gate};
        },Ink(SADDLE,1),true);
    }
    void mainForm(){
        if(p.loss>.967f)return;
        for(int k:{-1,1}){
            body(k);wing(k);flukes(k);
        }
        hump();
    }
    BedPoint surface(float x,float a,int side){
        V v=p.skin(x,a,side);
        V dx=un(p.skin(x+.0019f,a,side)-p.skin(x-.0019f,a,side));
        V dy=un(p.skin(x,a+.0021f,side)-p.skin(x,a-.0021f,side));
        V n=un(cross(dx,dy))*(-side);
        if(dot(n,v-p.spine(x))<0)n=-n;
        return {v,n,dx,un(cross(n,dx))};
    }
};
}
