#pragma once
#include "arcade.h"
#include "garden.h"

namespace reef {
using dark::Vertex;
struct SkinFace{V a,b,c,normal;};
struct Seat{V p,n,t,l;bool fixed;float offset;};
// Project each tube to a real triangle on the exposed shoulder of the
// arch. The deposited material and neighbouring shellfish use this same
// excluded area. A fixed axis for every individual survives the edit.
struct Nursery{
    V base,T,N,L;
    float speed;
    vector<SkinFace> patch;
    static constexpr int rows=48,cols=60;
    std::array<vector<int>,rows*cols> index;
    int ix(V x)const{return std::clamp(int(floorf(dot(x-base,T)*200.f))+cols/2,0,cols-1);}
    int iy(V x)const{return std::clamp(int(floorf(dot(x-base,L)*200.f))+rows/2,0,rows-1);}
    explicit Nursery(const Pose&p){
        base=bloom(p);T=bloomAlong(p);N=bloomNormal(p);
        L=un(cross(T,N));
        speed=len(rib(p,focusArch,focusU+.002f)-rib(p,focusArch,focusU-.002f))/.004f;
        patch.reserve(720);
    }
    float region(V v)const{
        V x=v-base;
        return sq(dot(x,T)/.068f)+sq(dot(x,L)/.039f)+sq(dot(x,N)/.031f);
    }
    void keep(const Vertex&a,const Vertex&b,const Vertex&c){
        V v=(a.p+b.p+c.p)/3.f; if(len2(v-base)>sq(.123f))return;
        V normal=un(a.n+b.n+c.n);
        if(dot(normal,N)>.147f){
            index[ix(v)+iy(v)*cols].push_back(int(patch.size()));
            patch.push_back({a.p,b.p,c.p,normal});
        }
    }
    Seat seat(const Pose&p,float u,float v)const{
        float f=focusU+u*.001f/speed;
        auto r=ribSection(p,focusArch,f,-1);
        float a=.5f*PI-asinf(clip(.001f*v/r.a,-.951f,.951f));
        V q=r.p+r.l*(cosf(a)*r.a)+r.n*(sinf(a)*r.b);
        V n=un(r.l*(cosf(a)*r.b)+r.n*(sinf(a)*r.a));
        V sample=q,normal=n;bool found=false;
        float best=.008f;
        int i=ix(q),j=iy(q);
        int span=patch.size()<3072?6:2;
        for(int y=max(0,j-span);y<=min(rows-1,j+span);y++)
        for(int xbin=max(0,i-span);xbin<=min(cols-1,i+span);xbin++)
        for(int which:index[xbin+y*cols]){
            auto&face=patch[which];
            V u0=face.b-face.a,u1=face.c-face.a;
            V side=cross(n,u1);
            float det=dot(u0,side);if(abs(det)<1e-12f)continue;
            float inv=1.f/det;
            V d=q-face.a;
            float x=dot(d,side)*inv;
            if(x<-.0003f||x>1.0003f)continue;
            V r=cross(d,u0);float y=dot(n,r)*inv;
            if(y<-.0003f||x+y>1.0003f)continue;
            float t=dot(u1,r)*inv;
            if(abs(t)<best){best=abs(t);sample=q+n*t;found=true;normal=un(n+.51f*face.normal);}
        }
        V l=axial(L,normal),along=un(cross(normal,l));
        return {sample,normal,along,l,found,best};
    }
};
inline V flow(float time,V p){
    float drift=1.f-2.f*ss(126.48f,127.88f,time);
    float wave=dot(p,V(7.31f,-2.83f,4.14f));
    return un(V(drift*(.973f+.143f*sin(time*.964f+wave)),.09f*sinf(time*1.08f-wave*1.27f),
                -.253f*drift+.149f*sinf(.671f*time-wave*.74f)));
}
inline void pad(Scene&s,V p,V t,V n,float x,float y,float depth,Mat m,int id,int sides=7){
    V u=axial(t,n),v=cross(n,u);
    V top=p+n*depth;
    auto rim=[&](int i){
        float t=TAU*i/sides;
        return p+(u*(x*cosf(t))+v*(y*sinf(t)))*(.861f+.213f*h(id,i%sides,678));
    };
    V a=rim(0);
    for(int i=1;i<=sides;i++){
        V b=rim(i);s.tri(top,a,b,n,un(n+un(a-p)*.381f),un(n+un(b-p)*.381f),m);a=b;
    }
}
inline void seta(Scene&s,V p,V q,V side,float radius,Mat m){
    V u=un(cross(q-p,s.cam.p-p));
    if(len2(u)<.79f)u=side;
    V n=un(cross(u,q-p));
    s.tri(p-u*radius,p+u*radius,q,n,n,n,m);
}
inline void fan(Scene&s,V root,V normal,V flowAxis,V spread,V clr,int id,float length,float stem,float open,
                float clock,bool fine){
    V lateral=un(cross(normal,spread));
    float sway=.51f*sinf(clock+1.12f)+.29f*sinf(clock*2.71f+id)+.2f*cosf(clock*.819f+id);
    float yaw=(h(id,213)-.5f)*.32f;
    float push=(.219f+.075f*sway)*(.736f+.381f*h(id,485));
    float twist=(h(id,72)-.5f)*1.31f;
    float tipSpread=(.173f+.19f*h(id,322))*open;
    auto at=[&](float t){
        float adjust=.34f*t+.66f*t*t;
        float reach=length*t*(1-.073f*t);
        float radius=.215f*stem+length*(tipSpread*(1.14f*t-.27f*t*t)+.061f*sinf(2.47f*t));
        return root+normal*reach+spread*radius+lateral*(length*(yaw*t*t+.021f*sinf(6.4f*t+clock)*t))
                    +flowAxis*(length*push*adjust);
    };
    const int parts=fine?9:3;
    struct Blade{V c,a,b,l,r,unit,side;float width;};
    auto sample=[&](float t){
        V p=at(t),axis=un(at(t+.01f)-at(t-.01f));
        V outside=axial(un(spread+lateral*(twist*t)),axis);
        V side=un(cross(axis,outside));
        float w=(.141f+.343f*powf(max(0.f,sinf(3.07f*t+.051f)),.47f))*(.73f+.47f*h(id,317))*stem;
        w*=1.f-.66f*ss(.83f,1.f,t);
        float d=.434f*w;
        return Blade{p,p+outside*d,p-outside*d,p-side*w,p+side*w,outside,side,w};
    };
    Mat sideInk(clr*1.032f,.126f,code(plume,id),.429f,.344f);
    Mat cream(mix(clr,rgb(246,192,143),.389f)*1.349f,.23f,code(branchlet,id),.36f,.42f);
    Blade a=sample(0);
    for(int k=1;k<=parts;k++){
        float t=k/float(parts);
        Blade b=sample(t);
        V hue=clr*(.743f+.707f*ss(.04f,.487f,t)+.136f*ss(.59f,.981f,t));
        Mat m(hue,.21f,code(plume,id),.415f,.41f);
        s.quad(a.l,a.a,b.a,b.l,-a.side,a.unit,b.unit,-b.side,m);
        s.quad(a.a,a.r,b.r,b.a,a.unit,a.side,b.side,b.unit,m);
        if(fine){
            s.quad(a.l,a.b,b.b,b.l,-a.side,-a.unit,-b.unit,-b.side,sideInk);
            s.quad(a.b,a.r,b.r,b.b,-a.unit,a.side,b.side,-b.unit,sideInk);
            V d=a.side*a.width*.166f,e=b.side*b.width*.166f;
            V p=a.a+a.unit*.000013f,q=b.a+b.unit*.000013f;
            s.quad(p-d,p+d,q+e,q-e,a.unit,a.unit,b.unit,b.unit,cream);
            if(k>=2&&k<parts)for(int sign:{-1,1}){
                float radius=.048f*stem;
                V start=mix(a.b,b.b,.57f)+b.side*(.361f*sign*b.width);
                V v=(b.side*(.436f*sign)-b.unit*.687f+normal*.311f)*(.74f+.48f*h(id,k,sign))*stem;
                seta(s,start,start+v,b.side,radius,sideInk);
            }
        }
        a=b;
    }
}
inline void tube(Scene&s,const Seat&bed,const rib_garden::Plant&plant,bool fine){
    V p=bed.p,n=bed.n;
    int id=plant.id;
    V side=bed.l,along=bed.t;
    float a=plant.phase,clock=.971f*s.s+.114f*plant.u-.0391f*plant.v+.23f*sin(a*3);
    V water=flow(s.s,p);
    V tilt=water-n*dot(n,water);
    float width=.001f*plant.diameter;
    float rise=.001f*plant.stem;
    float open=.874f+.083f*cosf(clock*.63f+a);
    float reach=.001f*plant.crown;
    float lean=.175f+.058f*sinf(.596f*clock+.9f);
    V bend=tilt*lean+side*(.073f*cosf(a))+.052f*along*sinf(a);
    V end=p+n*rise+bend*rise;
    V stem=un(n+1.23f*bend);
    V hue=mix(rgb(166,33,24),rgb(234,93,51),sat(plant.tone));
    V trunk=mix(rgb(174,162,144),rgb(219,203,175),.33f+.57f*h(id,318));
    auto m=Mat(trunk,.317f,code(gillstem,id),.311f,.317f);
    if(fine){
        V hub=p+n*(.057f*width);
        pad(s,hub,along,n,1.56f*width,1.253f*width,.174f*width,
            Mat(rgb(138,118,92),.082f,code(rind,id+28),.76f),id+28);
        pad(s,hub+n*(.117f*width),along,n,.91f*width,.821f*width,.104f*width,
            Mat(rgb(43,39,29),.183f,code(pit,id),.673f),id);
        V mid=p+n*(rise*.476f)+bend*(rise*.219f);
        s.line(p-.000831f*n,mid,width*.651f,width*.469f,Mat(trunk*.74f,.224f,code(gillstem,id),.417f,.21f),6);
        s.line(mid,end,width*.469f,width*.413f,m,6);
        s.line(end-stem*(width*.69f),end+stem*(.031f*width),width*.449f,width*.564f,
               Mat(mix(trunk,rgb(153,52,36),.44f),.31f,code(lip,id),.36f,.272f),7);
    }else{
        s.line(p-n*.001f,end,width*.681f,width*.449f,m,3);
    }
    V root=end-stem*.000134f;
    for(int j=0;j<4;j++){
        float theta=a+(PI*.5f)*j+.28f*(h(id,j,41)-.5f);
        V ray=axial(revolve(along,side,theta),stem);
        V red=mix(hue,rgb(116,30,19),.144f*h(id,j,23));
        float f=j%2?.69f+.223f*h(j,id,943):.872f+.154f*h(j,id,669);
        fan(s,root,stem,tilt,ray,red,id*7+j,reach*f,width,open,clock+.43f*j,fine);
    }
}
inline void meadow(Scene&s,const Nursery&patch){
    if(s.shot<dark::VAULT||!s.visible(patch.base,.158f))return;
    bool fine=s.shot==dark::VAULT;
    if(!fine&&len(s.cam.p-patch.base)>2.61f)return;
    bool shadow=s.shadow;s.shadow=fine;
    int good=0;float worst=0;
    for(auto&flower:rib_garden::plants()){
        auto bed=patch.seat(s.pose,flower.u,flower.v);
        good+=bed.fixed;worst=max(worst,bed.offset);
        tube(s,bed,flower,fine);
    }
    if(getenv("REEF_CHECK"))fprintf(stderr,"garden %d/%zu rooted in %zu facets, %.4f mm maximum radial correction\n",
                good,rib_garden::plants().size(),patch.patch.size(),worst*1000);
    s.shadow=shadow;
}
}
