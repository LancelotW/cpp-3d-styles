#pragma once
#include "press.h"
#include "performer/feet.h"

namespace wire::rig {
using std::min;
using std::max;
using std::abs;
inline unsigned bits(unsigned i){
    i=(i^(i>>16))*0x7feb352dU;
    i=(i^(i>>15))*0x846ca68bU;
    return i^(i>>16);
}
inline double random(int i,int k=0){
    return ((bits(unsigned(i)*7981333u+unsigned(k)*118399u+82291u)>>8)+.5)/16777216.;
}
inline double noise(double x,int k=0){
    int i=int(std::floor(x));x-=i;
    return mix(random(i,k),random(i+1,k),x*x*(3.-2.*x));
}
inline C wash(C a,double d){return {a.r+d,a.g+.975*d,a.b+.91*d};}
inline C cold(C a,double d){return mix(a,C(0x273145),d);}

// See the last from the direction of the sun. Each vertical slice keeps
// both limits of the shoe silhouette, including the worn hollow under the
// arch and the rolled outer edge. The same soft cast crosses the twisted
// wire, the blued steel tongue, the fir and the coil of hemp.
struct Cast {
    V axis,up,sun;
    static constexpr int count=769;
    static constexpr double pitch=.00054;
    struct Limit {float lo=10,hi=-10,front=-10;};
    struct Footprint {
        double offset;
        Limit edge[count];
        double shade(double x,double y,double z)const{
            double s=(x-offset)/pitch;
            if(s<0.||s>=count-1)return 0.;
            int i=int(s);s-=i;
            const auto& a=edge[i];
            const auto& b=edge[i+1];
            if(a.hi<a.lo||b.hi<b.lo)return 0.;
            double distance=mix(a.front,b.front,s)-z;
            if(distance<-.0022)return 0.;
            double d=min(y-mix(a.lo,b.lo,s),mix(a.hi,b.hi,s)-y);
            double penumbra=min(.0058,.00145+.015*distance);
            if(d<=-penumbra*3.7)return 0.;
            double shadow=.77*smooth(-penumbra,penumbra,d)
                +.23*smooth(-3.7*penumbra,2.8*penumbra,d);
            return shadow*smooth(-.0022,.0037,distance);
        }
    } print[2];
    double gain;
    double shade(V p)const{
        if(gain<=0)return 0.;
        double x=dot(p,axis),y=dot(p,up);
        return gain*max(print[0].shade(x,y,p.z),print[1].shade(x,y,p.z));
    }
    Cast(const Frame& f):axis(norm(cross(Y,f.sun))),up(cross(f.sun,axis)),sun(f.sun),
        gain(smooth(8.85,7.64,f.t)){
        if(gain<=0)return;
        artist::Beat pose(f.t);
        for(int side:{0,1}){
            auto& plate=print[side];
            artist::Foot foot;
            foot.fit(f,pose,side);
            plate.offset=dot(foot.origin,axis)-pitch*(count-1)*.5;
            auto scribe=[&](V a,V b){
                double x0=(dot(a,axis)-plate.offset)/pitch,x1=(dot(b,axis)-plate.offset)/pitch;
                if(x0>x1){std::swap(x0,x1);std::swap(a,b);}
                int i0=max(0,int(std::ceil(x0))),i1=min(count-1,int(std::floor(x1)));
                if(i0>i1||x0==x1)return;
                double lo=dot(a,up),hi=dot(b,up);
                for(int i=i0;i<=i1;++i){
                    auto& edge=plate.edge[i];
                    double q=(i-x0)/(x1-x0);
                    float h=mix(lo,hi,q);
                    edge.lo=min(edge.lo,h);
                    edge.hi=max(edge.hi,h);
                    edge.front=max(edge.front,float(mix(a.z,b.z,q)));
                }
            };
            // A cosine spacing gives the curving toe and heel their share.
            constexpr int rows=144,cols=16;
            V old[cols+1][2];
            for(int i=0;i<=rows;++i){
                double x=-.1345*std::cos(pi*i/rows);
                artist::Last last(x,foot.sign);
                V prev[2];
                for(int j=0;j<=cols;++j){
                    double u=2.*j/cols-1.;
                    double z=last.zc+u*last.hw;
                    V contact=foot.at(x,last.bottom(z),z);
                    V upper=foot.at(x,mix(last.base+.006,last.ridge,1.-.83*std::pow(u,4)),z);
                    V stroke[2]={contact,upper};
                    for(int k=0;k<2;++k){
                        if(i)scribe(old[j][k],stroke[k]);
                        if(j)scribe(prev[k],stroke[k]);
                        old[j][k]=prev[k]=stroke[k];
                    }
                    if(!j||j==cols)scribe(contact,upper);
                }
            }
            // The dark stocking continues past the throat of the slipper.
            V previous;
            for(int i=0;i<=24;++i){
                double a=tau*i/24.;
                V p=foot.ankle+foot.frame.d*(.045*std::cos(a))+foot.frame.r*(.042*std::sin(a));
                if(i){
                    scribe(previous,p);
                    scribe(previous+.155*Y,p+.155*Y);
                }
                previous=p;
            }
        }
    }
};

// Low-angle light across a wire fixed along X. At the edge of the zinc
// plate the wire casts a broad blue-black stroke into the hollow beside it.
struct Face {
    const Cast& cast;
    V start;
    double dir,z0;
    int layer;
    C paint;
    static inline double sq(double x){return x*x;}
    double eclipse(V q)const{
        V p=q-start;
        double cable=abs(p.y*cast.sun.z-p.z*cast.sun.y);
        return max(smooth(.0117,.0092,cable),cast.shade(q));
    }
    // Split timber. Long cathedrals and knots break the grain.
    static C fir(V P,double px,const void*obj){
        auto& f=*(const Face*)obj;
        V local=P-f.start;
        double x=local.x*f.dir,z=local.z-f.z0;
        int k=f.layer;
        double s=z-.061*noise(x*1.23+4,k)*.28-.0046*noise(x*5.69+z*17.,48+k);
        double dx=x+(k==2?.324:k==1?.78:.598),dz=z-(k==2?.027:.091);
        double distortion=1./(1.+sq(dx*13.)+sq(dz*51.));
        double cut=s+distortion*(.0069+.014*noise(dx*10.2,k))*(dz>=0?1.:-1.)*min(1.,95*abs(dz));
        double slit=noise(cut*769.+x*1.55,k+598)-.5;
        double dark=noise(205.*cut,k+130);
        double wave=noise(73*cut,k+409);
        double rough=1.-smooth(.00031,.0016,px);
        // The late, high-angle view still sees the same board. Integrate
        // the narrowest veins first as the pixel footprint grows.
        double broad=smooth(.018,.004,px),fine=smooth(.0068,.002,px);
        double tan=-22.*(wave-.5)*broad-17.*(dark-.5)*fine+slit*17.*rough;
        tan-=mix(1.4,27.*smooth(.88,.98,dark),fine)+31.*distortion*distortion;
        tan+=12.*smooth(.745,.924,noise(cut*511.2+x,k+381))*rough;
        if(rough>.05)tan+=(random(int(1780*x),int(2860*z))-.5)*11.*rough;
        tan-=17.*(1.-smooth(.0008,.0071,min(abs(z),abs(z-.143))));
        double wet=1.-smooth(.0115,.031,abs(local.z));
        C c=wash(f.paint,tan);
        double shade=f.eclipse(P);
        c=cold(c,.44*shade+.19*wet);
        double edge=1.-smooth(.001,.007,abs(x+.159));
        return mix(f.paint,cold(c,.19*edge),smooth(.033,.006,px));
    }
    // A blued, scored steel tongue. Buffed areas open out to the paper.
    static C metal(V P,double px,const void*obj){
        auto& f=*(const Face*)obj;
        V local=P-f.start;
        double x=local.x*f.dir,z=local.z;
        double d=abs(z);
        double edge=min(min(abs(x+.157),abs(x-.010)),abs(d-.230));
        double polish=exp(-sq((z-.073+.037*x)/.067));
        double cuts=noise(z*511.+x*118.,832);
        double tarnish=noise(x*49.3+noise(z*39.2,12)*1.9,472);
        double roll=noise(z*26.8+x*2.97,802);
        double flash=1.-smooth(.0011,.0044,edge);
        double wet=1.-smooth(.009,.022,d);
        double close=smooth(.00241,.00063,px);
        double scuff=(cuts-.5)*16.+(tarnish-.5)*22.+(roll-.5)*24.;
        if(close>0)scuff+=close*(random(int(2130*x),int(3130*z))-.5)*19.;
        scuff+=flash*(11.+22*roll);
        C c=mix(C(0x64626a),C(0xc6b18c),.17+.63*polish+.19*roll);
        c=wash(c,scuff);
        double stain=1.-smooth(.020,.031,std::sqrt(sq(d-.166)+min(sq(x+.105),sq(x+.041))));
        double shade=f.eclipse(P);
        return mix(C(0x908673),cold(c,.53*shade+.33*wet+.14*stain),smooth(.033,.006,px));
    }
};
}
