#include "etch.h"
#include "shutter.h"
#include <cstdlib>

namespace wire {
namespace {
using std::min;
using std::max;
using std::clamp;
using sky::hash;
using sky::n2;
struct Fibre {float grit,body,cloud,dry;};
struct Paper {
    int w=0,h=0;vector<Fibre> p;
    void prepare(int W,int H){
        if(w==W&&h==H)return;
        w=W;h=H;p.resize(w*h);
        double s=designW/w;
        for(int j=0;j<h;++j)for(int i=0;i<w;++i){
            float x=i*s,y=j*s;
            float wide=n2(x*.00291,y*.00329,2),wave=n2(x*.0112,y*.0136,31);
            float brush=n2(.026*x,.090*y+.051*x,43),thin=n2(x*.161+y*.104,y*.28,8);
            float salt=hash(i,j,611),salt2=hash(i,j,400);
            float grit=.51f*salt+.28f*salt2+.23f*thin;
            float body=.31f*brush+.43f*thin+.33f*n2(x*.064,y*.074,93);
            float cloud=wide*.68f+wave*.34f+.12f*brush;
            float dry=hash(i,j,729)*.43f+thin*.44f+.19f*brush+.15f*wave;
            p[j*w+i]={grit,body,cloud,dry};
        }
    }
};
struct Wash {
    float r=0,g=0,b=0,z=0;
    Wash operator+(Wash a)const{return {r+a.r,g+a.g,b+a.b,z+a.z};}
    Wash operator-(Wash a)const{return {r-a.r,g-a.g,b-a.b,z-a.z};}
    Wash operator*(float a)const{return {r*a,g*a,b*a,z*a};}
};
// A second negative holds only light from beyond the plane of focus.
// Normalising its premultiplied weights after diffusion prevents a sleeve
// or a clear, dark shoe bleeding out into the distant, milky harbour.
inline Wash distant(Wash a,float focus){
    float t=std::max(.009f,1.f-a.z*focus);
    float q=t*t*t;
    return {a.r*q,a.g*q,a.b*q,q};
}
struct PaperLevel {
    int w=0,h=0;
    vector<Wash> p;
    PaperLevel(int w,int h):w(w),h(h),p(w*h){}
    void shrink(const PaperLevel&s,float focus=0){
        for(int j=0;j<h;++j)for(int i=0;i<w;++i){
            int x=2*i,x1=min(x+1,s.w-1),y=2*j*s.w,y1=min(2*j+1,s.h-1)*s.w;
            Wash a=s.p[y+x],b=s.p[y+x1],c=s.p[y1+x],d=s.p[y1+x1];
            if(focus>0){a=distant(a,focus);b=distant(b,focus);
                c=distant(c,focus);d=distant(d,focus);}
            p[j*w+i]=(a+b+c+d)*.25f;
        }
    }
    Wash read(float x,float y)const{
        x=clamp(x,0.f,float(w-1));y=clamp(y,0.f,float(h-1));
        int i=int(x),j=int(y),l=min(i+1,w-1),m=min(j+1,h-1);
        x-=i;y-=j;
        Wash a=p[j*w+i],b=p[j*w+l],c=p[m*w+i],d=p[m*w+l];
        return (a+(b-a)*x)*(1-y)+(c+(d-c)*x)*y;
    }
};
static inline double density(double d){
    double u=d*(.000234+.000217/(1.+.0012*d));
    return 1.-1./(1+u*(1+.47*u+.148*u*u));
}
static inline float limit(float x){return min(1.f,max(0.f,x));}
static inline float grey(Wash a){return .269f*a.r+.643f*a.g+.088f*a.b;}
}

vector<U8> Film::print()const{
    int W=f.w,H=f.h;
    static Paper paper;
    paper.prepare(W,H);
    const Camera& cam=f.cam;
    sky::Sky skywash(*this);
    vector<PaperLevel> mips;
    mips.reserve(9);mips.emplace_back(W,H);
    auto& base=mips.front().p;
    vector<Layer> tag(W*H,Layer::Air);
    float inv=1.f/(ss*ss);
    // Pigment is averaged in the negative before the irregular edge is
    // laid down. Distant work loses contrast faster than it loses warmth.
    for(int j=0;j<H;++j)for(int i=0;i<W;++i){
        V ray=zero+dx*((i+.5)*ss)+dy*((j+.5)*ss);
        double length=len(ray);ray=ray/length;
        auto& paperHere=paper.p[j*W+i];
        C above;
        float empty=0;
        float r=0,g=0,b=0,closest=0;
        for(int oy=0;oy<ss;++oy){
            auto row=grain.data()+size_t(j*ss+oy)*w+i*ss;
            for(int ox=0;ox<ss;++ox){
                auto q=row[ox];if(q.layer==Layer::Air){++empty;continue;}
                float coverage=q.opacity*(1.f/31.f);
                if(q.opacity<31)empty+=1.-coverage;
                if(q.z>closest){closest=q.z;tag[j*W+i]=q.layer;}
                if(q.z>.04||q.layer==Layer::Line||q.layer==Layer::Figure||q.layer==Layer::Bird){
                    r+=q.r;g+=q.g;b+=q.b;
                }else{
                    double d=length/max(.0000001f,q.z);
                    double fade=density(max(0.,d-39));
                    double cool=std::min(1.,d*.00033);
                    double warm=(1.-smooth(1100.,7250.,d))*.61+std::abs(ray.y)*.30;
                    double stain=paperHere.cloud*(1.-cool)*3.47;
                    double cr=(223.-38*warm+stain)*coverage, cg=(212.-16*warm+stain)*coverage, cb=(192.+19*warm+stain)*coverage;
                    if(d>2600.){
                        double high=smooth(2600.,11600.,d);
                        C vapour=sky::aerosol(ray);
                        cr=mix(cr,vapour.r*coverage,high);
                        cg=mix(cg,vapour.g*coverage,high);
                        cb=mix(cb,vapour.b*coverage,high);
                        fade=mix(fade,1.,smooth(7300.,13080.,d));
                    }
                    r+=q.r+(cr-q.r)*fade;
                    g+=q.g+(cg-q.g)*fade;
                    b+=q.b+(cb-q.b)*fade;
                }
            }
        }
        if(empty){
            above=skywash.sample(i,j,ray);
            r+=above.r*empty;g+=above.g*empty;b+=above.b*empty;
        }
        base[j*W+i]={r*inv,g*inv,b*inv,closest};
    }
    float mag=float(W/designW);
    double iris=.55*cam.focal*mag*cam.aperture;
    double inverseFocus=1./cam.focus;
    // Tilt the focal plane across the first shoe. Its testing heel, the
    // laces of the steel rope and then the toe each get a moment of clarity.
    V tilt=mix(cam.forward,-Z,.641*smooth(5.43,2.59,f.t));
    double gate=cam.focus*dot(cam.forward,tilt);
    double slopeX=dot(dx,tilt)*ss/gate,slopeY=dot(dy,tilt)*ss/gate;
    double shift=dot(zero,tilt)/gate;
    bool proof=false;
#ifdef REHEARSAL
    proof=std::getenv("FLAT")!=nullptr;
#endif
    vector<PaperLevel> distance;
    // Let the two negatives come into use gradually. A change of a hundredth
    // of a pixel in the stop should never turn blur on across the whole city,
    // or suddenly lose the wash of colour at the outline of the figure.
    const double pupil=iris*inverseFocus;
    const double pull=smooth(.19,.38,pupil);
    const double protect=smooth(.30,.57,pupil);
    const double support=clamp(std::log2(1.+pupil*1.32)+.21,1.,7.);
    bool separate=!proof&&protect>0.;
    distance.reserve(9);
    if(separate)distance.emplace_back(0,0);
    int levels=0;
    if(!proof&&pull>0.){
        levels=int(std::ceil(support));
        for(int k=1;k<=levels;++k){
            const auto&s=mips[k-1];
            mips.emplace_back((s.w+1)/2,(s.h+1)/2);
            mips.back().shrink(s);
            if(separate){
                distance.emplace_back((s.w+1)/2,(s.h+1)/2);
                if(k==1)distance.back().shrink(s,cam.focus);
                else distance.back().shrink(distance[k-1]);
            }
        }
    }
    vector<U8> out(size_t(W)*H*3);
    etch::Crossings pen(*this);
    for(int j=0;j<H;++j)for(int i=0;i<W;++i){
        int idx=j*W+i;
        const Fibre& p=paper.p[idx];
        auto here=base[idx];
        float z=here.z;
        float lum=grey(here);
        auto& left=base[idx-(i!=0)];
        auto& right=base[idx+(i<W-1)];
        auto& above=base[idx-(j!=0)*W];
        auto& below=base[idx+(j<H-1)*W];
        if(!proof){
            double localPlane=shift+slopeX*(i+.5)+slopeY*(j+.5);
            double radius=iris*std::abs(z-localPlane);
            double softness=smooth(.18,2.6,radius);
            if(levels&&radius>.07){
                double level=std::min(support,.5*std::log2(1.+radius*radius*1.6));
                level*=pull*smooth(.07,.14,radius);
                int k=min(levels-1,int(level));double alpha=level-k;
                double x=(i+.5)/(1<<k),y=(j+.5)/(1<<k);
                Wash lo=k==0?here:mips[k].read(x-.5,y-.5);
                Wash hi=mips[k+1].read(x*.5-.5,y*.5-.5);
                here=lo+(hi-lo)*alpha;
                if(separate&&z*cam.focus<.985){
                    Wash a=k==0?distant(base[idx],cam.focus):distance[k].read(x-.5,y-.5);
                    Wash b=distance[k+1].read(x*.5-.5,y*.5-.5);
                    Wash far=a+(b-a)*alpha;
                    if(far.z>1.e-8f){
                        double v=protect*smooth(.985,.54,z*cam.focus);
                        here=here*(1.-v)+far*(v/far.z);
                    }
                }
            }
            float far=min({left.z,right.z,above.z,below.z});
            float edge=z>0?limit(((z-far)/(z+1.e-8f)-.009f)*7.94f):0.;
            if(z<.00046f)edge*=smooth(.000083,.00046,z);
            float g1=grey(left),g2=grey(right),g3=grey(above),g4=grey(below);
            float mean=(g1+g2+g3+g4)*.25f;
            float d=mean-lum;
            float ridge=limit((std::abs(g1-g2)+std::abs(g3-g4)-7.f)*.018f);
            float tooth=limit(.73f+p.dry*.39f+p.cloud*.12f);
            float stroke=(.21f*edge+.045f*ridge)*tooth*(1.-softness)*min(1.f,mag*1.6f);
            float key=(1.-softness)*(.072f*d+stroke*max(11.f,lum-30.f));
            float pool=p.grit*(4.08f+ridge*1.48f)+p.body*(2.18f+ridge*2.09f)+p.cloud*2.87f;
            float lit=limit((lum-85.f)*.00645f);
            float charred=limit((77.f-lum)*.0141f);
            pool*=.54f+.51f*lit+.57f*ridge;
            float glaze=pool-key;
            float toothprint=0.f;
            Layer id=tag[idx];
            if(id==Layer::Island||id==Layer::Steel)
                toothprint=pen.ink(i,j,z,left.z,right.z,above.z,below.z,lum,softness,p.dry,p.cloud+.76*p.body);
            glaze+=toothprint;
            // A trace of ochre or blue can stand a fraction of a pixel
            // proud of the impression on either side of a deep contour.
            float registration=std::clamp(.047f*(g1-g2)+.027f*(g4-g3),-7.4f,7.4f);
            registration*=(1.f-softness)*(.68f+.46f*tooth)*min(1.f,mag*1.39f);
            here.r+=registration*(.8f+.3f*lit)+.12f*toothprint;
            here.g-=.045f*registration;
            here.b-=.77f*registration+.18f*toothprint;
            here.r+=glaze+.85f*lit+.65f*charred;
            here.g+=.943f*glaze+.51f*p.cloud;
            here.b+=.828f*glaze-1.45f*lit+1.94f*charred-1.03f*p.cloud;
        }
        out[3*idx]=channel(here.r);
        out[3*idx+1]=channel(here.g);
        out[3*idx+2]=channel(here.b);
    }
#ifdef REHEARSAL
    if(!proof&&std::getenv("OPEN_GATE")==nullptr)
#endif
        gate::expose(*this,base,tag,out);
    return out;
}
}
