#pragma once
#include "brush.hpp"

namespace wire::gull {
struct Plumage {
    const Brush& b;
    const Actor& a;
    explicit Plumage(const Brush& B):b(B),a(b.a){}

    // A single unbroken skin, from the tips of the undertail coverts to
    // the culmen. The last rings rotate in the frame of the skull. The
    // transition along the neck is long enough to take a checking glance.
    static constexpr Band hull[]{
        {-231,-8.6,-9.6,2},{-223,-5,-15.5,22},{-208,1,-23.5,34},
        {-185,12.5,-30,43},{-153,27,-42,52},{-116,40,-55,61},
        {-68,49,-69.1,67},{-18,55.6,-78.4,71},{22,59,-81.8,73.5},
        {48,59,-78.3,71.3},{75,57.4,-69.6,66.2},{98,57.8,-55.9,58.9},
        {119,61.2,-37,51.5},{137,68.3,-26.1,47},{155,77.3,-20.2,45.8},
        {173,83.3,-16,45.5},{190,84.7,-13.4,44.7},{204,81.9,-9.7,41.5},
        {215,76,-3.1,36.8},{223,67.7,3.2,29.8},{231,56.6,11.7,23.3},
        {238,46.5,18.5,15.1},{244,38.7,24.8,9},{247.5,33.6,28.5,2.1},
        {248,31,31,0}
    };
    V skin(double u,double cs,double sn)const{
        V h=loft(hull,u);
        double y=mix(h.y,h.x,.5+.5*cs),z=h.z*sn*(1-.034*cs);
        if(a.call>0)y-=7.8*a.call*bell(u,153.,46.)*smooth(-.11,-.95,cs);
        double neck=smooth(81,168,u);
        V q=mm(a.spine,u,y,z);if(neck<=0)return q;
        V r=mm(a.skull,u-184,y-32,z);
        return neck>=1?r:mix(q,r,neck);
    }
    V at(double u,double v)const{return skin(u,std::cos(v),std::sin(v));}
    // Local cheek coordinates, also used by the orbital skin and gape.
    V cheek(double x,double y,int s,double outset=.0)const{
        V h=loft(hull,x+184);
        double ct=clamp11((y+32-h.y)*2/std::max(h.x-h.y,.01)-1);
        return mm(a.skull,x,y,s*(outset+h.z*std::sqrt(std::max(0.,1-ct*ct))*(1-.034*ct)));
    }
    V normal(double u,double v)const{
        V du=at(u+1.3,v)-at(u-1.3,v);
        V dv=at(u,v+.032)-at(u,v-.032);
        return norm(cross(dv,du));
    }
    C wash(double u,double v,V n)const{
        double cs=std::cos(v);
        double edge=.10+.32*smooth(-74,100,u)+.03*std::sin(u*.149)+.013*std::sin(u*.55);
        double grey=pulse(-208,-148,62,127,u)*smooth(edge-.115,edge+.115,cs);
        double under=pulse(-172,-79,65,111,u)*pulse(-.91,-.54,-.14,.16,cs);
        double cheek=bell(u,186,20)*bell(cs,-.22,.44);
        double crown=bell(u,205,20)*bell(cs,.42,.15);
        double brow=bell(u,201,16)*bell(cs,.15,.177);
        double light=dot(b.sun,n);
        C q=b.down(n,grey,.26*under+.06*cheek+.17*brow,.16);
        double hb=smooth(-.29,.27,light);
        q=shade(q,2.8*std::sin(.057*u+cs*4+.3)+2.7*std::sin(3.6*v-u*.037)
                +3*std::sin(6*v+.061*u)-3*std::sin(2.47*v)+7.4*crown*hb);
        q=mix(q,C(0xD3B690),.14*cheek*smooth(-.2,.8,light));
        double chin=bell(u,148.,35)*bell(cs,-.64,.32);
        double crownGrey=bell(u,184.,38.)*bell(cs,.43,.21);
        q=mix(q,C(0x657891),.14*chin+.067*crownGrey+.05*cheek);
        q=mix(q,C(0xFFEAC7),.19*bell(u,165,54)*smooth(.6,.94,cs));
        return fix(q);
    }
    void volume()const{
        int n=b.k<45?10:b.k<125?16:b.k<410?28:48;
        int m=b.k<65?1:b.k<410?2:3;
        Point col[2][49];int m0=0;
        for(int i=0;i<int(std::size(hull))-1;++i){
            double x0=hull[i].x,x1=hull[i+1].x;
            int count=std::min(m,1+int((x1-x0)*.104));
            for(int j=(i==0?0:1);j<=count;++j){
                double u=mix(x0,x1,j/double(count));
                Point* l=col[m0%2];Point* prev=col[1-m0%2];
                for(int k=0;k<=n;++k){
                    double v=tau*k/n;
                    V p=at(u,v),d=normal(u,v);
                    l[k]={p,b.cast(wash(u,v,d),p,d)};
                    if(k&&m0)b.tile(prev[k-1],prev[k],l[k],l[k-1]);
                }
                ++m0;
            }
        }
    }

    // The submerged rows of down catch light at the ends. Ink accents on
    // the cheek and throat follow a different grain from the bent mantle.
    void burr()const{
        if(b.k<51)return;
        for(int s:{-1,1}){
            auto make=[&](int id,int count,double x0,double x1,double a0,double a1,double extent,double thick,
                         double amount,unsigned col,double slant){
                for(int i=0;i<count;++i){
                    int seed=id*931+i*63+(s>0?114823:61337);
                    double fade=smooth(.0,.35, b.film+.225-hash(seed+78)*.7);
                    if(fade<.006)continue;
                    double x=mix(x0,x1,hash(seed+1)),r=mix(a0,a1,hash(seed+2));
                    double d=extent*(.46+.87*hash(seed+3));
                    V p=at(x,s*r);
                    double ndv=dot(normal(x,s*r),b.facing(p));
                    if(ndv<.018)continue;
                    double v=s*(slant+.06*dice(seed+4))*(d/11.);
                    double u=.06*dice(seed+5);
                    double z=thick*(.59+.69*hash(seed+6));
                    double frac=amount*mix(.25,1.,hash(seed+7))*fade;
                    C c=hash(seed+8)<.36?C(ivory,frac*1.25):C(col,frac*(1+.4*(1-ndv)));
                    auto draw=[&](double f){return at(x-d*f,s*r+v*f+s*u*f*(1-f));};
                    b.pen(draw,d>11?4:3,z,c,.31,.51,.03);
                    if(hash(seed+9)<.21&&b.k>155){
                        V q=draw(.37);
                        b.nib(q,at(x-d*.89,s*r+.85*v+.031*s),.36*z,.09*z,c.alpha(.65),.325);
                    }
                }
            };
            make(4,149,150,227,.42,1.48,8,.64,.35,0x665846,-.085);
            make(8,134,132,222,1.56,2.86,12.8,.76,.40,lineBlue,.079);
            make(12,120,55,152,.27,1.95,21,.78,.35,lineBlue,-.078);
            make(13,210,-158,127,1.70,3.11,26,.91,.48,lineBlue,.083);
            make(17,77,-157,67,.26,1.38,27.8,1.12,.48,lineBlue,.078);
            make(37,28,-205,-135,1.55,2.87,16.4,.95,.46,lineBlue,.071);
        }
    }
    void contour()const{
        if(b.k<94)return;
        // Find the two tangencies of each ring rather than tracing the
        // profile in a fixed plane. Let the barely free vane tips break it.
        for(int sign:{-1,1}){
            V last{},lastN{};
            int n=138;double first=-212;
            for(int i=0;i<=n;++i){
                double x=mix(first,238.,i/double(n)),lo=0,hi=pi;
                auto vdot=[&](double v){return dot(normal(x,v),b.facing(at(x,v)));};

                // Solve in the azimuth around the axis, including when
                // our eye falls below the plane of the back.
                V wn=norm(b.eye-at(x,0));
                const Basis&frame=x>=132?a.skull:a.spine;
                double mid=std::atan2(dot(wn,frame.r),dot(wn,frame.u));
                lo=mid;hi=mid+sign*pi;
                double start=vdot(lo),finish=vdot(hi);
                if(start*finish>=0){last={};continue;}
                for(int j=0;j<8;++j){
                    double m=(lo+hi)*.5;
                    if(vdot(m)*start>0)lo=m;else hi=m;
                }
                double theta=mix(lo,hi,.5);
                V nrm=normal(x,theta),p=at(x,theta);
                int seed=i+193*(sign>0?1:2);
                double light=dot(nrm,b.sun);
                if(len2(last)>0 && len(p-last)<.012){
                    double v=(.58+.31*hash(seed)+.13*std::sin(.15*x))*(1-.54*smooth(-.28,.45,light));
                    b.nib(last,p,v,v*1.13,C(lineDark,b.fine*.71),.20);
                    if(hash(seed+74)>.37&&x<190){
                        double w=(.63+hash(seed+8)*.84)*b.close;
                        V end=last+(last-p)*(.55+hash(seed+7)) +lastN*(.00186*hash(seed+11));
                        b.nib(p,end,w,.04,C(light>.03?ivory:lineBlue,b.film*.65),.25);
                    }
                }
                last=p;lastN=nrm;
            }
        }
    }
};
}
