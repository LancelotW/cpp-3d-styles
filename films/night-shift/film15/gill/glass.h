#pragma once
#include "mm.h"

namespace gill {
// A depth peel above the opaque stratum of bone. A ray may pass through a
// gel ridge, the sheath and the animal underneath. Keep a fourth layer for
// the overlapping transparent shells and soft organs of the shrimp.
enum Skin:unsigned {
    EMPTY=0,BONE,CHALK,DIATOM,SILT,CRUST,STEM,SHEATH,SPINE,PINNA,EGGDUCT,
    CILIUM,HAIR,BLOOD,AMBER,BEAD,CHITIN,GUT,STRIPE,GLASS,JOINT,LEG,REDFIBRE,
    ANTENNA,EYE,IRIS,TELSON,BRISTLE,DUST,VENTRAL,PLEOPOD,LAMELLA,CLEARMARGIN,COLLAR,BRANCHIA
};
inline uint32_t tag(Skin skin,float tone,int id){
    return (unsigned)skin|(unsigned(255*sat(tone)+.5f)<<8)|((hash(unsigned(id))&65535u)<<16);
}
inline uint32_t normal(V n,float cover=1.f){
    return unsigned(128+127*n.x)|(unsigned(128+127*n.y)<<8)|(unsigned(128+127*n.z)<<16)|(unsigned(cover*255+.5f)<<24);
}
inline V unpack(uint32_t n){
    return V(float(n&255)-128,float((n>>8)&255)-128,float((n>>16)&255)-128)*(1/127.f);
}
struct Hit {
    float z=infinity;
    uint32_t id=0;
    uint32_t n=0;
    float u=0,v=0;
    Skin skin()const{return Skin(id&255);}
    float tone()const{return ((id>>8)&255)*(1/255.f);}
    float seed()const{return (id>>16)*(1/65535.f);}
    float alpha()const{return float(n>>24)*(1/255.f);}
};
struct Pair{Hit a,b;};
struct Vertex{
    V p,n;
    float u,v;
};
struct Lamp{
    // Orthographic visibility from the wide bank of white LEDs on the ROV.
    V f,r,u,centre,fill;
    float scale,width,feather,entrance;int size;
    vector<float> z;
    void set(const Take& t,const Camera& c){
        float silken=t.shot==BREATHE?ss(119.2f,124.f,t.s)*ss(132.7f,128.2f,t.s):0.f;
        f=unit(-c.r*(.733f+.18f*silken)+Y*(.84f-.424f*silken)-c.f*(.202f-.635f*silken)+Z*(.08f*sinf(.51f*t.s)));
        fill=unit(c.r*.786f+Y*(.374f-.188f*silken)+c.f*.622f);
        r=unit(cross(f,Z));u=cross(f,r);centre=c.look;
        size=t.w>=1350?1776:t.w>=810?1280:896;
        width=std::max(11.f,c.field*1.301f+3);
        entrance=ss(24.f,73.f,c.field);
        scale=size/width;feather=max(.018f,.82f/scale);
        z.assign(size*size,-infinity);
    }
    V map(V p)const{V q=p-centre;return {size*.5f+scale*dot(q,r),size*.5f+scale*dot(q,u),dot(q,f)};}
    bool contains(V p,float rad)const{
        V q=p-centre;
        return fabsf(dot(q,r))<.502f*width+rad&&fabsf(dot(q,u))<.502f*width+rad;
    }
    void put(V pa,float ra,V pb,float rb){
        V a=map(pa),b=map(pb);ra*=scale;rb*=scale;
        float bound=max(ra,rb)+.5f;
        if(bound<.58f)return;
        int l=max(0,(int)floorf(min(a.x,b.x)-bound)),h=min(size-1,(int)ceilf(max(a.x,b.x)+bound));
        int t=max(0,(int)floorf(min(a.y,b.y)-bound)),k=min(size-1,(int)ceilf(max(a.y,b.y)+bound));
        if(l>h||t>k)return;
        V d=b-a;float iv=1.f/max(.00001f,d.x*d.x+d.y*d.y);
        for(int j=t;j<=k;++j){float* row=&z[j*size];
            for(int i=l;i<=h;++i){
                float x=i+.5f-a.x,y=j+.5f-a.y,v=sat((x*d.x+y*d.y)*iv);
                float rr=mix(ra,rb,v),r2=sq(rr)-sq(x-d.x*v)-sq(y-d.y*v);
                if(r2>0)row[i]=max(row[i],a.z+d.z*v+sqrtf(r2)/scale);
            }
        }
    }
    float shadow(V p,float softness=1.f)const{
        V q=map(p);
        if(q.x<18||q.x>=size-18||q.y<18||q.y>=size-18)return 1;
        float test=q.z+feather*1.064f;
        // A shallow relief on a translucent comb is particularly sensitive
        // to instantaneous changes of the nearest occluder. Integrate over
        // fixed, concentric patches of the bank. The depth bias grows with
        // the projected arc. Interpolate visibility rather than light depth.
        float radius=min(13.1f,1.71f+(.043f+.019f*softness+.137f*entrance)*scale);
        float soft=1.0f/(feather*2.81f);
        auto visible=[&](float x,float y,float offset){
            x+=q.x-.5f;y+=q.y-.5f;
            int ix=int(x),iy=int(y);
            auto a=&z[iy*size+ix];
            float ref=test+offset;
            auto weight=[&](float v){return sat(.235f+(v-ref)*soft);};
            float lo=mix(weight(a[0]),weight(a[1]),x-ix);
            float hi=mix(weight(a[size]),weight(a[size+1]),x-ix);
            return mix(lo,hi,y-iy);
        };
        constexpr float v[10][2]={{.095f,-.132f},{-.14f,.021f},{.148f,.217f},{-.21f,-.259f},{.422f,-.14f},{-.37f,.302f},{.11f,-.623f},{.377f,.601f},{-.786f,-.104f},{.836f,-.31f}};
        float sum=0;
        for(int j=0;j<10;++j){
            float bias=(j<3?0.f:j<7?.174f:.499f)*(radius/scale);
            sum+=visible(v[j][0]*radius,v[j][1]*radius,bias);
        }
        if(entrance>0){
            // A longer light path through the water at the handoff.
            // Integrate the broad shoulder of the beam on a second ring.
            float softSum=0;
            for(int j=0;j<10;++j){
                float bias=(j<3?0.f:j<7?.174f:.499f)*(radius/scale);
                softSum+=visible(-v[j][1]*radius*1.126f,v[j][0]*radius*1.126f,bias);
            }
            sum=mix(sum,softSum,.5f*entrance);
        }
        return 1-.10f*sum;
    }
};
struct Disk{
    V p;
    float radius;
    float u;
};
struct Glass {
    Take q;Camera c;Lamp lamp;
    vector<Hit> bed;
    vector<Pair> hits;
    vector<Hit> inner,underneath;
    long long lines=0,triangles=0;
    Glass(const Take& qq,const Camera& cc):q(qq),c(cc),bed(q.w*q.h),hits(q.w*q.h),inner(q.w*q.h),underneath(q.shot==DRIFT?q.w*q.h:0){lamp.set(q,c);}
    float farZ(int k)const{return underneath.empty()?inner[k].z:underneath[k].z;}
    void put(int index,Hit h){
        if(h.skin()==BONE){if(h.z<bed[index].z)bed[index]=h;return;}
        Pair& k=hits[index];
        if(h.z<k.a.z){
            if(h.id==k.a.id){k.a=h;return;}
            std::swap(h,k.a);
        }
        if(h.id==k.a.id||!h.id||h.skin()==CILIUM)return;
        if(h.z<k.b.z){
            if(h.id==k.b.id){k.b=h;return;}
            std::swap(h,k.b);
        }
        if(!h.id||h.id==k.b.id||h.id==k.a.id)return;
        Hit& t=inner[index];
        if(h.z<t.z){
            if(h.id==t.id){t=h;return;}
            std::swap(h,t);
        }
        if(underneath.empty()||!h.id||h.id==t.id||h.id==k.b.id||h.id==k.a.id)return;
        if(h.z<underneath[index].z)underneath[index]=h;
    }
    Vertex vertex(V p,V n,float u,float v)const{return {c.project(p),n,u,v};}
    void tri(Vertex a,Vertex b,Vertex d,uint32_t id){
        // Winding varies at the through-lit frill. Normals will be faced
        // toward the viewer individually in the shading pass.
        if(min(min(a.p.z,b.p.z),d.p.z)<c.nearZ)return;
        Skin s=Skin(id&255);
        if(s==STEM||s==SPINE||s==LAMELLA||s==VENTRAL||s==EYE||s==GUT||s==COLLAR){
            // These are closed, thin, separately shaded volumes. A rear
            // wall of the same volume cannot replace its own front wall.
            auto back=[&](Vertex v){return dot(v.n,c.ray(v.p.x,v.p.y))>.066f;};
            if(back(a)&&back(b)&&back(d))return;
        }
        int x0=max(0,(int)ceilf(min(a.p.x,min(b.p.x,d.p.x))-.5f));
        int y0=max(0,(int)ceilf(min(a.p.y,min(b.p.y,d.p.y))-.5f));
        int x1=min(q.w-1,(int)floorf(max(a.p.x,max(b.p.x,d.p.x))-.5f));
        int y1=min(q.h-1,(int)floorf(max(a.p.y,max(b.p.y,d.p.y))-.5f));
        if(x0>x1||y0>y1)return;
        V u=b.p-a.p,v=d.p-a.p;
        float area=u.x*v.y-v.x*u.y;
        if(fabsf(area)<1.e-8f)return;
        ++triangles;
        float k=1.f/area;
        float ac=1.f/a.p.z,bc=1.f/b.p.z,dc=1.f/d.p.z;
        for(int j=y0;j<=y1;j++){
            float dy=j+.5f-a.p.y;
            for(int i=x0;i<=x1;i++){
                float dx=i+.5f-a.p.x;
                float B=(dx*v.y-dy*v.x)*k,D=(dy*u.x-dx*u.y)*k,A=1-B-D;
                if(min(A,min(B,D))<-.00004f)continue;
                A*=ac;B*=bc;D*=dc;
                float z=1.f/(A+B+D);
                int idx=j*q.w+i;
                if(z>=((id&255)==BONE?bed[idx].z:farZ(idx)))continue;
                V n=unit(a.n*A+b.n*B+d.n*D);
                put(idx,{z,id,normal(n),(A*a.u+B*b.u+D*d.u)*z,(A*a.v+B*b.v+D*d.v)*z});
            }
        }
    }
    void quad(Vertex a,Vertex b,Vertex d,Vertex e,uint32_t id){tri(a,b,d,id);tri(d,e,a,id);}
    void cord(V pa,float ra,V pb,float rb,uint32_t id,float u0=0,float u1=1,bool casts=true){
        if(casts&&max(ra,rb)*lamp.scale>.125f)lamp.put(pa,ra,pb,rb);
        V a=c.project(pa),b=c.project(pb);
        if(min(a.z,b.z)<c.nearZ)return;
        float ar=ra*c.flen/a.z,br=rb*c.flen/b.z,rr=max(ar,br);
        if(rr<.022f)return;
        float bound=rr+.76f;
        int x0=max(0,(int)floorf(min(a.x,b.x)-bound));
        int y0=max(0,(int)floorf(min(a.y,b.y)-bound));
        int x1=min(q.w-1,(int)floorf(max(a.x,b.x)+bound));
        int y1=min(q.h-1,(int)floorf(max(a.y,b.y)+bound));
        if(x0>x1||y0>y1)return;
        ++lines;
        V d=b-a;float iv=1/max(.0000001f,sq(d.x)+sq(d.y)),len=sqrtf(iv);
        V mid=unit(c.eye-.5f*(pa+pb)),tangent=unit(pb-pa);
        V side=unit(c.r*(-d.y*len)-c.u*(d.x*len));
        V outward=unit(flatten(mid,tangent));
        if(mag2(side)<.5f){side=c.r;outward=mid;}
        else if(dot(outward,mid)<.01f)outward=mid;
        float nz=dot(outward,-c.f);
        float iz=1.f/a.z,jz=1.f/b.z;
        float frontmost=min(a.z-ra,b.z-rb);
        // Restrict very oblique boxes to the strip intersecting this row.
        bool trim=(x1-x0)>18&&(y1-y0)>18&&fabsf(d.y)>bound;
        float slope=trim?d.x/d.y:0,limit=bound*sqrtf(1+slope*slope)+1;
        for(int j=y0;j<=y1;++j){
            float dy=j+.5f-a.y;
            int l=x0,h=x1;
            if(trim){float at=a.x+dy*slope;l=max(l,(int)floorf(at-limit));h=min(h,(int)ceilf(at+limit));}
            for(int i=l;i<=h;++i){
                int index=j*q.w+i;
                if((farZ(index))<frontmost)continue;
                float dx=i+.5f-a.x;
                float m=sat((dx*d.x+dy*d.y)*iv);
                float x=dx-d.x*m,y=dy-d.y*m,r=mix(ar,br,m);
                float q2=x*x+y*y;
                if(q2>sq(r+.59f))continue;
                float dist=sqrtf(q2),alpha=sat(r+.53f-dist)*sat(r*1.7f+.19f);
                if(alpha<.01f)continue;
                float z=1/mix(iz,jz,m),v=m*jz*z;
                float k=1/max(.5f,r);
                float radial=clip((d.x*y-d.y*x)*len*k,-1,1);
                float front=sqrtf(max(0.f,1-q2*k*k));
                V n;
                if((m>0&&m<1))n=side*radial+outward*front;
                else n=(c.r*x-c.u*y)*k+mid*front;
                z-=mix(ra,rb,v)*max(0.f,nz)*front;
                if(z<0||(farZ(index))<=z)continue;
                put(index,{z,id,normal(unit(n),alpha),mix(u0,u1,v),radial});
            }
        }
    }
    void point(V p,float r,uint32_t id,bool casts=false){cord(p,r,p,r,id,0,0,casts);}
    void tubes(const Disk* a,int count,uint32_t id,V pole,int slices,float flat=1,bool casts=true){
        // Bishop frame, not Frenet. A limp filament can pass through the
        // inflection of its bend without ever flipping its veins over.
        std::array<Vertex,65> p0{},p1{};slices=min(64,max(4,slices));
        V ax=pole;
        for(int i=0;i<count;++i){
            int j0=max(i-1,0),j1=min(i+1,count-1);
            V tangent=unit(a[j1].p-a[j0].p);
            ax=unit(flatten(ax,tangent));
            if(mag2(ax)<.6f)ax=unit(cross(tangent,fabsf(tangent.x)>.5f?Y:X));
            V az=cross(tangent,ax);
            float slope=(a[j1].radius-a[j0].radius)/max(.0001f,length(a[j1].p-a[j0].p));
            for(int j=0;j<=slices;j++){
                float v=float(j)/slices;
                float ca=cosf(TAU*v),sa=sinf(TAU*v);
                V n=unit(ax*ca+az*(sa/flat)-tangent*slope);
                V pos=a[i].p+(ax*ca+az*(sa*flat))*a[i].radius;
                p1[j]=vertex(pos,n,a[i].u,v);
                if(j&&i)quad(p0[j-1],p0[j],p1[j],p1[j-1],id);
            }
            if(casts&&i){
                int step=(id&255)==LAMELLA?4:(id&255)==SPINE?2:1;
                if(i%step==0||i==count-1){
                    int j=((i-1)/step)*step;
                    float width=(id&255)==LAMELLA?.795f:1.f;
                    lamp.put(a[j].p,a[j].radius*width,a[i].p,a[i].radius*width);
                }
            }
            std::swap(p0,p1);
        }
    }
    void oval(V p,V a,V b,V d,uint32_t id,int slices=14,int rows=9,bool casts=true){
        float aa=mag2(a),bb=mag2(b),dd=mag2(d);float rad=sqrtf(max(aa,max(bb,dd)));
        if(casts)lamp.put(p-a*.63f,sqrtf(min(bb,dd))*.87f,p+a*.63f,sqrtf(min(bb,dd))*.87f);
        if(!c.visible(p,rad))return;
        int n=min(slices,64);
        std::array<Vertex,65> prev{},curr{};
        V an=a/max(aa,1e-8f),bn=b/max(bb,1e-8f),dn=d/max(dd,1e-8f);
        for(int i=0;i<=rows;i++){
            float u=float(i)/rows,t=cosf(PI*u),f=sinf(PI*u);
            for(int j=0;j<=n;j++){
                float v=float(j)/n,s=cosf(TAU*v)*f,z=sinf(TAU*v)*f;
                curr[j]=vertex(p+a*t+b*s+d*z,unit(an*t+bn*s+dn*z),u,v);
                if(i&&j)quad(curr[j-1],curr[j],prev[j],prev[j-1],id);
            }
            swap(prev,curr);
        }
    }
};
} // gill
