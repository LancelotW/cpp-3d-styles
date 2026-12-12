#pragma once
#include "pose.h"

namespace father {
constexpr M pearl{246,240,222,IVORY},linen{227,211,175,LINEN},ivory{238,230,207,LINEN};
constexpr M cloth{224,212,186,LINEN},piping{248,241,224,LINEN},stitch{170,145,110,WOOL},shade{145,119,90,LINEN};
constexpr M silk{31,51,75,SILK},jet{35,26,27,LACQUER},brass{188,125,51,BRASS};
constexpr M flesh{201,131,92,SKIN},rouge{185,78,60,SKIN},sienna{151,78,51,SKIN},honey{233,169,121,SKIN};
constexpr M umber{53,31,24,HAIR},coffee{37,23,19,HAIR},chestnut{102,64,43,HAIR};
inline M fade(M a,M b,float u){return M(mix(a.rgb,b.rgb,clamp(u)),a.kind);}
// Sectional templates are traced along a carved contour. A slope-limited
// cubic at each knot avoids a machine-turned edge on the jaw and collar.
template<class S> inline S interp(const S* knots,int n,float f) {
    if(f<=0)return knots[0];if(f>=1)return knots[n-1];
    float p=f*(n-1);int x=min(n-2,int(p));float t=p-x,u=1-t;
    return knots[x]*((1+2*t)*u*u+.5f*t*t*u)+knots[x+1]*((1+2*u)*t*t+.5f*t*u*u)
            +knots[max(0,x-1)]*(-.5f*t*u*u)+knots[min(n-1,x+2)]*(-.5f*t*t*u);
}
struct Knot{
    V p;float a,b;
    Knot(V p={},float a=0,float b=-1):p(p),a(a),b(b<0?a:b){}
    Knot operator+(const Knot& r)const{return{p+r.p,a+r.a,b+r.b};}
    Knot operator*(float s)const{Knot q;q.p=p*s;q.a=a*s;q.b=b*s;return q;}
};
struct Slice{
    V p,u,v;
    V at(float a)const{return p+u*cosf(a)+v*sinf(a);}
    Slice operator+(const Slice&q)const{return{p+q.p,u+q.u,v+q.v};}
    Slice operator*(float a)const{return{p*a,u*a,v*a};}
};
struct Tubing {
    std::vector<Slice> strips;
    Slice at(float t)const{return interp(strips.data(),int(strips.size()),clamp(t));}
    V point(float t,float a)const{return at(t).at(a);}
};
struct Maker {
    const Frame f;
    int lod;
    Maker(const Frame& pose,int detail):f(pose),lod(detail){}
    explicit Maker(const Cue& c):f(pose(c)){
        // Keep a stable count through each cut. The eyes, the edges of the
        // towel and both shoes change detail only at the edit.
        switch(c.shot){
            case ROSSO: case ORO: case AZZURRO: case DRY: case ARITHMETIC: case PATENT2:case RUNG:case COMPANY:case COURAGE:case KNOCK:case FINGERS:case AIR:case TUCK:lod=3;break;
            case COSTUME:case EXCHANGE:case GIGGLES:case MATCH:case FAMILY:case COUNT:case TANDEM:case FOAM:case TWO:
            case READY:case RUN:case GAIT:case BAND: lod=2;break;
            case PLAN:case RULES:case ARRIVAL:lod=1;break;
            default:lod=0;break;
        }
    }
    M water(M m)const{
        if(f.wet&&m.kind==SKIN){m.kind=WETSKIN;m.rgb=m.rgb*V(.985f,.979f,.981f);}
        return m;
    }
    void smooth(V a,V b,V c,V n,V m,V p,M dye)const{
        auto& d=f.space;stage::smooth(d(a),d(b),d(c),d.orient(n),d.orient(m),d.orient(p),water(dye));
    }
    void tri(V a,V b,V c,M dye)const{stage::tri(f.space(a),f.space(b),f.space(c),water(dye));}
    void quad(V a,V b,V c,V d,M dye)const{stage::quad(f.space(a),f.space(b),f.space(c),f.space(d),water(dye));}
    void line(V a,V b,float r,M dye)const{stage::line(f.space(a),f.space(b),r,water(dye));}
    void rod(V a,V b,float r,float s,M dye,int n=8,bool cap=true)const{stage::rod(f.space(a),f.space(b),r,s,water(dye),n,cap);}
    void rod(V a,V b,float r,M dye,int n=8,bool cap=true)const{stage::rod(f.space(a),f.space(b),r,water(dye),n,cap);}
    void egg(V p,V size,M dye,V x,V y,int n,int rings)const{
        stage::egg(f.space(p),size,water(dye),f.space.orient(x),f.space.orient(y),n,rings);
    }
    int res(int n,int lo=3)const{return max(lo,int(.5f+n*(lod==3?1.f:lod==2?.65f:lod==1?.43f:.25f)));}
    int trim(int n)const{return int(n*(lod==3?1.f:lod==2?.41f:lod==1?.18f:.032f)+.5f);}
    // Two independently controlled resolutions and a continuous normal
    // field over a nonuniform grid of world-space carving samples.
    template<class F,class Paint>
    void surface(int nu,int nv,F point,Paint paint,float facet=0.f,bool loop=false,bool inv=false)const{
        int pitch=nu+1;
        std::vector<V> pos(pitch*(nv+1)),norm(pos.size());
        auto id=[&](int i,int j){return i+j*pitch;};
        for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++)
            pos[id(i,j)]=point(i/float(nu),j/float(nv));
        for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
            V du=pos[id(i==nu?(loop?1:nu):i+1,j)]-pos[id(!i?(loop?nu-1:0):i-1,j)];
            V dv=pos[id(i,min(nv,j+1))]-pos[id(i,max(0,j-1))];
            V n=unit(cross(du,dv));
            norm[id(i,j)]=inv?-n:n;
        }
        auto emit=[&](int a,int b,int c,M m){
            V n=unit(cross(pos[b]-pos[a],pos[c]-pos[a]));
            if(dot(n,n)<.2f)return;
            if(inv)n=-n;
            auto at=[&](int k){
                if(dot(norm[k],norm[k])<.50f)return n;
                return facet>0?unit(mix(norm[k],n,facet)):norm[k];
            };
            smooth(pos[a],pos[b],pos[c],at(a),at(b),at(c),m);
        };
        for(int j=0;j<nv;j++)for(int i=0;i<nu;i++){
            int a=id(i,j),b=a+1,c=b+pitch,d=a+pitch;
            M m=paint((i+.5f)/nu,(j+.5f)/nv,i,j);
            if((j+i)%2){emit(a,b,d,m);emit(b,c,d,m);}
            else{emit(a,b,c,m);emit(a,c,d,m);}
        }
    }
    template<class F>
    void patch(int n,int m,F fn,M material,float facet=.07f,bool loop=false,bool inv=false,float patina=0)const {
        surface(n,m,fn,[&](float,float,int i,int j){return material*(1+patina*(noise(i,j,n+m)-.5f));},facet,loop,inv);
    }
    Tubing tube(std::initializer_list<Knot> path,V guide,M m,int sides=12,int sub=2,float ripple=.008f,float facet=.09f,float twist=0)const{
        const Knot* k=path.begin();int n=int(path.size());
        int samples=(n-1)*(lod<2?1:lod<3?max(1,sub-1):sub);
        int nc=res(sides,5);
        Tubing out;out.strips.reserve(samples+1);
        V axis=guide,prev;
        for(int i=0;i<=samples;i++){
            float t=float(i)/samples;
            auto p=interp(k,n,t);
            V dir=unit(interp(k,n,t+.0125f).p-interp(k,n,t-.0125f).p);
            if(dot(dir,dir)<.4f)dir=i?prev:unit(k[n-1].p-k[0].p);
            if(dot(dir,dir)<.4f)dir=Y;
            if(i&&dot(prev,dir)>-.97f)axis-=(prev+dir)*(dot(axis,dir)/(1+dot(prev,dir)));
            axis=normalTo(axis,dir);prev=dir;
            V a=twist!=0?spin(axis,dir,t*twist):axis;
            out.strips.push_back({p.p,a*max(.000015f,p.a),cross(dir,a)*max(.000015f,p.b)});
        }
        patch(nc,samples,[&](float a,float b){
            float k=tau*a;auto& ring=out.strips[int(b*samples+.5f)];
            float w=1.f+ripple*(.51f*sinf(3*k+2*b)+.36f*sinf(5*k-b)+.27f*cosf(8*k+4*b));
            return ring.p+(ring.u*cosf(k)+ring.v*sinf(k))*w;
        },m,facet,true,false,.038f);
        return out;
    }
    void cord(V a,V b,V c,V d,float ra,float rb,M col,int n=7,bool silhouette=false)const{
        n=res(n,2);V last=a;
        for(int i=1;i<=n;i++){
            float end=i/float(n),beg=(i-1.f)/n;
            V p=bez(a,b,c,d,end);
            if(silhouette&&lod>=2&&ra>.0007f)
                rod(last,p,lerp(ra,rb,beg)*1.04f,max(.000035f,lerp(ra,rb,end)),col,5,false);
            else line(last,p,lerp(ra,rb,(beg+end)*.5f),col);
            last=p;
        }
    }
    template<class F>void seam(F fn,int n,float r,M c,bool stitch=false)const{
        n=res(n,4);
        V last=fn(0.f);
        for(int j=1;j<=n;j++){
            float u=j/float(n);
            V p=fn(u);
            if(!stitch||!(j&1))line(last,p,r,c);
            last=p;
        }
    }
    void stud(V p,V right,V up,V size,M mat,int n=12,int rings=7)const {
        egg(p,size,mat,unit(right),normalTo(up,unit(right)),res(n,5),res(rings,4));
    }
    void visage()const;
    void eyes(int side)const;
    void ears(int side)const;
    void hair()const;
    void cap()const;
    void moustache()const;
    void sweat()const;
    void torso()const;
    void bareFoot(int side)const;
    void bareLeg(int side)const;
    void bareArm(int side)const;
    void trousers()const;
    void shoe(int side)const;
    void jacket()const;
    void finery()const;
    void arm(int side)const;
    void hand(int side)const;
    void towel()const;
    void all()const;
};
} // namespace father
