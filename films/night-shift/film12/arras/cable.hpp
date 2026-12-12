#pragma once
#include "loom.hpp"

namespace arras {
// Analytic section of a loose three-ply hank. Each ply turns on both
// its own axis and the common axis of the hank. The nearest exposed
// section determines the colour and the shadow on the neighbouring ply.
struct CordMaterial {
    struct Sample {float shade,rake,fuzz,cover;};
    static constexpr int X=464,Y=188;
    Sample sample[X][Y];
    CordMaterial(){
        for(int i=0;i<X;i++)for(int j=0;j<Y;j++){
            float spin=tau*(i+.5f)/X,x=2.28f*((j+.5f)/Y-.5f);
            float top=-4,second=-4,tilt=0,r=0,cap=-3,iv=0;
            for(int v=0;v<3;v++){
                float angle=spin+v*tau/3;
                float y=.439f*sin(angle),d=x-y;
                float R=.578f+.012f*sin(spin*3+2*v)+.012f*sin(spin*4-.76f*v);
                float edge=R-abs(d);cap=max(edge,cap);
                float z=.468f*cos(angle)+sqrt(max(0.f,R*R-d*d));
                if(edge<-.034f)continue;
                if(z>top){
                    second=top;top=z;tilt=d/R;r=angle;iv=v;
                }else second=max(second,z);
            }
            tilt=std::clamp(tilt,-.999f,.999f);
            float round=sqrt(1-tilt*tilt);
            float a=spin*7+4.6f*asinf(tilt)+iv*5.6f;
            float groove=std::pow(.5f+.5f*cos(a),6.f);
            float overlap=clamp(1-(top-second)*3);
            float rim=.24f*round+.14f*top+.12f*(1-sq(x));
            float shade=.626f+rim-.086f*overlap-.1f*sq(x);
            float rake=.201f*tilt+.104f*x;
            float fine=.057f*sin(a)-.102f*groove+.021f+.022f*sin(a*3+2*r)+.032f*cos(a*5-12*tilt)+.024f*cos(a*8+5.5f*tilt);
            sample[i][j]={shade,rake,fine,cap};
        }
    }
};
inline const CordMaterial cordShade;
// A fixed material coordinate for the running line. The spun texture
// must stay attached to the same inch of rope even when its diameter
// changes, a paw depresses it, or a different span fills the frame.
struct Register {
    float first=0,step=0,pitch=0;
};
struct Nearest {
    float distance=1e8f,along=0,n=0,lit=0;
};
// Reuse one scratch surface. Reset every touched site before starting
// the next length. This also makes successive random access shots equal
// to the same shots made as individual exposures.
struct Scratch {
    std::vector<Nearest> map;
    std::vector<int> hit;
    void prepare(size_t n,size_t capacity){
        for(auto i:hit)map[i].distance=1e8f;
        hit.clear();
        if(map.capacity()<n)map.reserve(max(n,capacity));
        if(map.size()<n)map.resize(n);
        if(hit.capacity()==0)hit.reserve(92013);
    }
};
inline void floatingCord(const Brush& b,const P& p,float width,C c,float air,unsigned key,float spin,float taper,Register fed){
    Frame& f=*b.F;float s=b.scale,d=width*s;
    float total=0,room=3+.62f*d+air*(9.7f*s)+4.21f*s;
    V projected{(8.12f*air+.82f)*s,(15.4f*air+1.21f)*s};
    float x0=1e8f,x1=-x0,y0=x0,y1=x1;
    for(V v:p){V q=b.tr(v);x0=min(x0,q.x);x1=max(x1,q.x);y0=min(y0,q.y);y1=max(y1,q.y);}
    int l=max(-int(projected.x)-1,int(x0-room)),r=min(f.W-1,int(x1+room));
    int t=max(-int(projected.y)-1,int(y0-room)),bt=min(f.H-1,int(y1+room));
    if(l>r||t>bt)return;int w=r-l+1,h=bt-t+1;
    static thread_local Scratch sheet;
    sheet.prepare(size_t(w)*h,size_t(f.W+47)*(f.H+83));
    auto& map=sheet.map;auto& hit=sheet.hit;
    auto a=b.tr(p[0]);
    for(int j=1;j<(int)p.size();j++){
        V z=b.tr(p[j]);float len1=len(z-a);
        if(len1<.008f)continue;
        V u=(z-a)/len1,side=perp(u);float sun=-.59f*side.x-.803f*side.y;
        int lx=max(l,int(min(a.x,z.x)-room)),rx=min(r,int(max(a.x,z.x)+room));
        int ly=max(t,int(min(a.y,z.y)-room)),ry=min(bt,int(max(a.y,z.y)+room));
        float wing=room/max(.001f,abs(u.y)),yaw=u.x/(u.y==0?.001f:u.y);
        float dist0=fed.step>0?fed.step*(j-1)*s:total;
        float feed=fed.step>0?fed.step*s/len1:1.f;
        for(int y=ly;y<=ry;y++){
            float dy=y+.5f-a.y;
            int x=lx,end=rx;
            if(abs(u.y)>.025f){float centre=a.x+yaw*dy;x=max(x,int(centre-wing));end=min(end,int(centre+wing));}
            if(x>end)continue;
            int index=(y-t)*w+x-l;V v{x+.5f-a.x,dy};
            float dx=dot(v,u),q=dot(v,side);
            for(;x<=end;x++,dx+=u.x,q+=side.x,index++){
                float k=min(len1,max(0.f,dx)),rr=sq(dx-k)+sq(q);if(rr>sq(room))continue;
                auto& row=map[index];if(rr>=row.distance)continue;
                if(row.distance>9e7f)hit.push_back(index);
                row={rr,dist0+feed*k,q,sun};
            }
        }
        total+=len1;a=z;
    }
    if(total<.67f)return;
    if(fed.step>0)total=fed.step*float(p.size()-1)*s;
    float inv=1/total,tail=1-taper;
    if(air>0){
        int offx=int(projected.x+.5f),offy=int(projected.y+.5f);
        float soft=(1.4f+7.5f*air)*s;
        for(int index:hit){
            auto p=map[index];int y=index/w,x=index-y*w+l+offx;y+=t+offy;
            if(unsigned(x)>=unsigned(f.W)||unsigned(y)>=unsigned(f.H))continue;
            float m=1-ease(tail,1.0001f,p.along*inv)*.855f;
            float v=(sqrt(p.distance)-.39f*d*m)/max(.31f,soft);
            float alpha=.318f*clamp(d*.13f)/(1+air*.57f);
            f.pix[x+y*f.W]*=1-alpha*m*b.alpha*(1-ease(-.78f,1.34f,v));
        }
    }
    const float pitch=(fed.pitch>0?fed.pitch:width)*3.23f;
    const float orient=rnd(key+47)+spin/tau+fed.first/pitch,frequency=1/(pitch*s);
    float fine=clamp(d*.14f-.29f);
    for(int index:hit){
        auto p=map[index];
        if(p.distance>sq(.589f*d+1))continue;
        int y=index/w,x=index-y*w+l;y+=t;
        if(unsigned(x)>=unsigned(f.W)||unsigned(y)>=unsigned(f.H))continue;
        float m=1-ease(tail,1.0001f,p.along*inv)*.855f;
        float material=fed.first+p.along/s;
        float slub=1.f+.023f*noise(key+72,material*.0142f)+.016f*noise(key+131,material*.075f);
        float r=.5f*d*m*slub,dist=sqrt(p.distance);
        if(dist>1.095f*r+.63f)continue;
        float spin=fract(p.along*frequency+orient),cross=.5f+copysignf(dist,p.n)/(2.28f*r);
        auto c0=cordShade.sample[int(spin*(CordMaterial::X-.001f))][int(clamp(cross)*(CordMaterial::Y-.001f))];
        float alpha=clamp(c0.cover*r+.46f)*b.alpha;
        float rough=.042f*wig(key+int(material*1.27f)+unsigned(627*int(p.n*1.75f/s)));
        rough+=.021f*noise(key+339,material*.089f);
        float shine=(c0.shade-1+c0.rake*p.lit)*(fine*.22f+.78f)+(c0.fuzz+rough)*fine;
        C col=c+shine*(c+C{20,16,12,0});
        auto& out=f.pix[x+y*f.W];out=mix(out,col,alpha);
    }
}
}
