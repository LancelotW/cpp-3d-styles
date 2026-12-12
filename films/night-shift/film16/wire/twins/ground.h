#pragma once
#include "atelier.h"
#include "relief.h"
namespace wire::twins {
constexpr V plazaCentre=origin+gridE*44.+gridN*42.;
constexpr Basis site{origin,gridE,Y,gridN};
constexpr double siteLow=-97.,siteHigh=115.,rise=plaza-concourse;
constexpr double fountainU=44.,fountainV=42.;
constexpr double wharf0=-91.91,wharf1=-23.11,loading=-72.683;
constexpr double roadCentre=-65.5,opening=4.1;
inline bool below(double x,double z,double radius=0.){
    return x>wharf0-radius&&x<wharf1+radius&&z<loading+radius;
}
constexpr double towerOffset=(diagonal+span*.5)*.70710678118654752;
inline double fRadiusSq(double u,double v){return sq(u-fountainU)+sq(v-fountainV);}
inline V radial(double a){return gridE*std::cos(a)+gridN*std::sin(a);}
inline V atGround(double u,double v,double h=0.){return G(u,v,-rise+h);}
inline Basis gridAxis(double u,double v,double h=0.,double angle=0){
    return site.off(u,h,v).spun(angle);
}
inline bool onPlaza(double u,double v,double tolerance=.0){
    return min(u,v)>siteLow+tolerance&&max(u,v)<siteHigh-tolerance;
}
inline bool inTower(double u,double v,double clearance=.0){
    for(int j:{-1,1})if(max(abs(u-towerOffset*j),abs(v+towerOffset*j))<hside+clearance)return true;
    return false;
}
inline bool inWing(double u,double v,double clearance=.0){
    auto inside=[&](double a,double b,double x,double y){return u>=a-clearance&&u<=b+clearance&&v>=x-clearance&&v<=y+clearance;};
    return inside(81.66,112.3,-94.72,12.68)||inside(12.93,112.3,-94.72,-81.83)||
           inside(80.38,112.23,47.84,112.41)||inside(12.59,112.23,81.36,112.41)||
           inside(-94.45,-15.19,81.57,112.44);
}
struct Approach{
    double centre,level,width;
    int sign;bool alongEast;
    Basis frame()const{
        V b=alongEast?gridE:gridN,u=alongEast?gridN:gridE;
        V at=origin+u*centre+b*level-Y*rise;
        return {at,u,Y,b*sign};
    }
    bool hole(double u,double v)const{
        double x=(alongEast?v:u)-centre;
        double z=((alongEast?u:v)-level)*sign;
        return z<11.662&&z>-.056&&abs(x)<.5*width+.011;
    }
};
constexpr Approach stairs[]={
  {-6.,siteLow,20.,1,false},{-2.,siteHigh,19.,-1,false},
  {-17.,siteLow,36.,1,true},{31.,siteHigh,24.,-1,true}
};
struct Footprints {
    // Positions on the paving are fixed before we fit the walkers, so that
    // the same approaching couple takes the same path in every batch.
    static constexpr int side=768;
    static constexpr double origin=-102.,scale=3.477;
    std::vector<uint8_t> plan;
    void reserve(V centre,V x,double w,double d){
        if(plan.empty())plan.resize(side*side);
        V p=site.inverted(centre);
        V u=site.from(x);
        double half=.5*std::sqrt(w*w+d*d)+.728;
        int a=std::max(0,int((p.x-origin-half)*scale)),b=std::min(side-1,int((p.x-origin+half)*scale));
        int l=std::max(0,int((p.z-origin-half)*scale)),h=std::min(side-1,int((p.z-origin+half)*scale));
        for(int i=a;i<=b;i++)for(int j=l;j<=h;j++){
            double dx=origin+(i+.5)/scale-p.x,dz=origin+(j+.5)/scale-p.z;
            if(abs(u.x*dx+u.z*dz)<.5*w+.553&&abs(u.z*dx-u.x*dz)<.5*d+.553)
                plan[j*side+i]=1;
        }
    }
    bool occupied(double x,double z)const{
        int i=int((x-origin)*scale),j=int((z-origin)*scale);
        if(i<0||i>=side||j<0||j>=side)return true;
        return !plan.empty()&&plan[j*side+i]!=0;
    }
};
struct Forecourt {
    Studio& s;
    Canvas& c;
    V light,fall;
    double du,dv,scale;
    Relief::Map canopy,bounce;
    Footprints floorPlan;
    bool cast=true,close=false;
    Forecourt(Studio& painter):s(painter),c(s.c),light(site.from(s.sun)),fall(s.sun/s.sun.y){
        du=1./light.x;dv=1./light.z;
        scale=clamp(designW/s.f.w,.755,2.71);
        canopy.reset(G(9.,9.)+V{15.,0.,-57.},349.5,436.13,.1795,s.sun);
        bounce.reset(G(9.,9.),306.06,306.06,.245,V{-.283,.782,.648});
    }
    V contact(V p,double h=.0)const{return p-fall*(p.y-plaza-h);}
    double towers(double u,double v)const{
        double shade=0.;
        for(int sign:{-1,1}){
            double dx=towerOffset*sign-u,dz=-towerOffset*sign-v;
            double near=max(.0,max((dx-hside)*du,(dz-hside)*dv));
            double far=min((dx+hside)*du,(dz+hside)*dv);
            double hit=far-near;
            // The diagonal corner takes a narrow nick out of the long shadows.
            if(hit>-.443&&hit<5.29){
                double v0=dx-near*light.x,v1=dz-near*light.z;
                double cut=max(0.,abs(v0)+abs(v1)-side+cornerCut);
                hit-=cut*1.74;
            }
            shade=max(shade,smooth(-.449,.628,hit));
        }
        return shade;
    }
    double nearShadow(V p)const{
        V v=canopy.uv(p);return canopy.sample(V{v.x,max(v.y,.0),v.z},.113);
    }
    double ambient(V p)const{
        V a=bounce.uv(p);
        double centre=bounce.sample(a,.111);
        double soft=bounce.sample(a+V{.97,0,.471},.111)+bounce.sample(a-V{.494,0,1.063},.111);
        return (centre+soft*.5)*.5;
    }
    void leaf(V a,V b,V m,V n){
        canopy.quad(a,b,m,n);
        if(close)bounce.quad(a,b,m,n);
    }
    double groundShadow(V p)const{
        V d=site.inverted(p);
        return max(towers(d.x,d.z),nearShadow(p)*.622);
    }
    void solid(Basis b,V m,V size){
        V p=b.p(m.x,m.y,m.z);
        if(close&&p.y-plaza-size.y*.5<1.671&&b.v.y>.999)floorPlan.reserve(p,b.u,size.x,size.z);
        V u=b.u*(size.x*.5),v=b.v*(size.y*.5),w=b.w*(size.z*.5);
        leaf(p+v+u+w,p+v+u-w,p+v-u-w,p+v-u+w);
        if(dot(u,s.sun)<0)u=-u;
        if(dot(w,s.sun)<0)w=-w;
        leaf(p+u-v-w,p+u-v+w,p+u+v+w,p+u+v-w);
        leaf(p+w-v-u,p+w-v+u,p+w+v+u,p+w+v-u);
    }
    void box(Basis b,V m,V size,C k,double tint=.75,double rim=.21,bool castShadow=true){
        if(cast){if(castShadow)solid(b,m,size);return;}
        if(!s.seen(b.p(m.x,m.y,m.z),len(size)*.621))return;
        s.block(b,m,size,k,tint,rim);
    }
    void line(V p,V q,double d,C k,bool casts=true){
        if(cast){
            if(casts&&d>.071){
                if(close&&min(p.y,q.y)-plaza<1.571)floorPlan.reserve(p.y<q.y?p:q,gridE,d,d);
                V axis=norm(q-p);
                V n=norm(cross(axis,s.sun))*(.5*d);
                leaf(p-n,p+n,q+n,q-n);
            }
            return;
        }
        c.line(p,q,d,k,.147);
    }
    void beam(V a,V b,double width,double height,C k,double stroke=.24){
        V along=norm(b-a);
        V v=abs(along.y)>.991?gridN:Y;
        V lateral=norm(cross(along,v));
        Basis frame{(a+b)*.5,lateral,along,norm(cross(lateral,along))};
        box(frame,{},{width,len(a-b),height},k,.82,stroke);
    }
    void landings();
    void pod();
    void completed(int id,double u0,double u1,double v0,double v1,double h,bool steel=false);
    void roofs();
    void skeleton();
    void hoarding();
    void sculpture();
    void grounds();
    void terraces();
    void traffic();
    void publicSquare();
};
struct Pavers{
    static C wash(V p,double foot,const void* data){
        const auto& a=*static_cast<const Forecourt*>(data);
        V d=site.inverted(p);
        double u=d.x,v=d.z;
        if(below(u,v))return C(0x56535a,0.);
        if(max(abs(u-9),abs(v-9))>94.27)for(const auto& gap:stairs)
            if(gap.hole(u,v))return C(0x777078,.0);
        double filter=foot*a.scale+.026;
        double r=sqrt(fRadiusSq(u,v));
        int i=int(floor(u/4.572)),j=int(floor(v/4.572));
        double a1=abs(centred(u/4.572))*4.572,a2=abs(centred(v/4.572))*4.572;
        double joint=stroke(min(a1,a2),.048,filter);
        double local=min(abs(centred(u/1.524)),abs(centred(v/1.524)))*1.524;
        double cut=stroke(local,.032,filter);
        double tone=hash(i,j,24)*.749+.251*hash(int(floor(u/1.524)),int(floor(v/1.524)),738);
        double variance=5.163*noise(u*.139,v*.126,35);
        C k=add(mix(C(0xcbb69f),C(0xeed8b0),tone),variance-19.*joint-13.*cut);
        double margin=106.-max(abs(u-9),abs(v-9));
        double guides=min(abs(abs(u)-towerOffset),abs(abs(v)-towerOffset));
        double border=stroke(guides-32.08,.119,filter);
        border=max(border,stroke(guides-33.198,.17,filter));
        double stripe=min(abs(abs(u)-26.125),abs(abs(v)-26.125));
        k=add(k,-23.*border-11.7*stroke(stripe,.27,filter));
        if(r<36.4){
            // From above, four rings cut through the gridded stone like a
            // compass laid down in a drawing. The seams converge on the sphere.
            double ring=max(stroke(r-33.,.131,filter),stroke(r-34.55,.231,filter));
            ring=max(ring,max(stroke(r-15.65,.219,filter),stroke(r-17.12,.129,filter)));
            ring=max(ring,max(stroke(r-22.2,.131,filter),stroke(r-24.31,.179,filter)));
            ring=max(ring,max(stroke(r-26.374,.151,filter),stroke(r-25.026,.108,filter)));
            k=add(k,-34.*ring+8.*stroke(r-33.24,.108,filter));
            if(r<33.){
                double phi=std::atan2(v-fountainV,u-fountainU);
                double wedges=abs(centred(phi*96./tau))*(r*tau/96.);
                double ripple=centred((r-24.182)/2.199)*2.199;
                double notch=stroke(wedges,.032,filter)+stroke(ripple,.047,filter);
                double diamond=bump(centred(phi*24./tau)*4.)*bump((r-32.)/.733);
                k=add(mix(k,C(0xe4c193),.49),-22.07*notch-15.*diamond);
            }
        }
        if(margin<6.036){
            double stripe=stroke(margin-.689,.118,filter)+stroke(margin-4.98,.222,filter);
            k=add(mix(k,C(0x92847e),.284),-26.*stripe);
        }
        double shadow=a.towers(u,v),low=a.nearShadow(p);
        // Low buildings return some of the morning light from the opposite
        // tower. The two much longer shafts of shadow are distinctly bluer.
        double cool=max(shadow,low*.549);
        C shade=add(C(0x717485),.473*(k.r-207.)-5.*joint);
        double reflected=.062*smooth(112.,55.,r);
        k=mix(k,shade,.85*cool-reflected*low);
        double amber=a.ambient(p);
        k=mix(k,mix(C(0x47495c),k,.43),.62*amber);
        return k;
    }
};
} // namespace wire::twins
