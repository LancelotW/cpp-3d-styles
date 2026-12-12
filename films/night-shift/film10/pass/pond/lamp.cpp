// Isolated lens and worklight for modelling. Not part of the film renderer.
#include "pond.hpp"
#include <ctime>
namespace test {
struct Plate {
    struct Sample { Mat mat; V n;float z=1e6f; };
    std::vector<Sample> samples;
    int count=0;
    void add(Scene& s,const Tri& tri){
        ++count;
        if (tri.m.kind==K_LEAF && std::getenv("NOLEAF")) return;
        auto a=s.cam.project(tri.a), b=s.cam.project(tri.b), c=s.cam.project(tri.c);
        if(a.z<=.001f||b.z<=.001f||c.z<=.001f)return;
        int x0=std::max(0,int(floorf(std::min({a.x,b.x,c.x})))),x1=std::min(s.w-1,int(ceilf(std::max({a.x,b.x,c.x}))));
        int y0=std::max(0,int(floorf(std::min({a.y,b.y,c.y})))),y1=std::min(s.h-1,int(ceilf(std::max({a.y,b.y,c.y}))));
        if(x0>x1||y0>y1)return;
        V d=b-a,e=c-a; float det=d.x*e.y-d.y*e.x;
        if(fabsf(det)<.00001f)return;
        float inv=1.f/det;
        for(int y=y0;y<=y1;y++) for(int x=x0;x<=x1;x++){
            float dx=x+.5f-a.x,dy=y+.5f-a.y;
            float u=(dx*e.y-dy*e.x)*inv, v=(d.x*dy-d.y*dx)*inv, w=1.f-u-v;
            if (w<-.0001f||u<-.0001f||v<-.0001f)continue;
            u/=b.z;v/=c.z;w/=a.z;
            Sample& q=samples[y*s.w+x];
            float z=1.f/(u+v+w);
            if(z>=q.z)continue;
            q.mat=tri.m;q.n=norm(tri.na*w+tri.nb*u+tri.nc*v);q.z=z;
        }
    }
    void start(Scene& s){
        samples.resize(s.w*s.h);s.renderData=this;
        s.submit=[](Scene& s,const Tri& t){static_cast<Plate*>(s.renderData)->add(s,t);};
    }
    static float linear(float x) { return std::pow(sat(x*(2.51f*x+.03f)/(x*(2.43f*x+.59f)+.14f)),1/2.2f); }
    void save(Scene& s){
        std::vector<unsigned char> line(3*s.w);
        auto start=clock();
        float gain=std::getenv("GAIN")?atof(std::getenv("GAIN")):1.f;
        bool clay=std::getenv("CLAY"),flat=std::getenv("FLAT"),debugnormal=std::getenv("NORMAL");
        for(int y=0;y<s.h;y++){
            for(int x=0;x<s.w;x++){
                Sample q=samples[y*s.w+x];
                V ray=s.cam.ray(x+.5f,y+.5f), view=-ray;
                V col=V(.025f,.043f,.056f)*(.86f+.08f*y/s.h);
                if (q.z>1e4f) {
                    if(ray.y<0){
                        V g=s.cam.p-ray*(s.cam.p.y/ray.y);
                        float ca=0;
                        for(auto& l:s.contacts){
                            float d=sq((g.x-l.p.x)/l.rx)+sq((g.z-l.p.z)/l.rz);
                            if (d<6.f) ca=std::max(ca,std::exp(-d)*l.darkness);
                        }
                        col=(col+V(.045f,.052f,.062f))*(1-.92f*ca)*(.95f+.12f*rnd(x+y*s.w));
                    }
                } else {
                    V n=dot(q.n,view)>0?q.n:-q.n;
                    Hit hit;hit.p=s.cam.p+ray*(q.z/dot(ray,s.cam.f));hit.depth=q.z;hit.view=view;hit.n=n;hit.pixel=q.z/s.cam.focal;
                    Mat m=q.mat;
                    pond::surface(s,hit,m,n);
                    if (clay) {m.base=V(.25f,.245f,.24f);m.rough=.52f;m.coat=0;m.emit=0;n=hit.n;}
                    float ao=0;
                    constexpr int N=16;
                    float span=std::min(110.f,.008f/hit.pixel);
                    for(int j=0;j<N;j++){
                        float t=(j+1)/float(N),phi=2.4f*j+5.f*rnd(x+y*s.w);
                        int xx=std::clamp(x+int(std::round(span*t*cosf(phi))),0,s.w-1),yy=std::clamp(y+int(std::round(span*t*sinf(phi))),0,s.h-1);
                        auto& v=samples[yy*s.w+xx];if(v.z>1e4f)continue;
                        V r=s.cam.ray(xx+.5f,yy+.5f);
                        V dv=s.cam.p+r*(v.z/dot(r,s.cam.f))-hit.p;
                        ao+=sat(dot(hit.n,norm(dv))-.05f)*sat(1-len(dv)*36);
                    }
                    ao=std::max(.14f,1-ao*2.3f/N)*(.32f+.68f*smooth(0,.009f,hit.p.y));
                    col=V(.23f,.32f,.47f)*m.base*(.65f+.61f*n.y)*ao+m.emit;
                    auto light=[&](V l,V e,float wid){
                        l=norm(l);V h=norm(l+view);float NoL=sat(dot(n,l)),NoH=sat(dot(n,h));
                        float f=.025f+.77f*std::pow(1.f-sat(dot(view,h)),5.f);
                        float k=1/std::max(.002f,sq(m.rough)+wid);
                        col+=e*ao*(m.base*NoL+f*(k*std::pow(NoH,k*3.f)*.43f+m.coat*78.f*std::pow(NoH,420.f)*.09f)*std::sqrt(NoL));
                    };
                    light(V(-.6f,.50f,-1.18f),V(3.5f,3.17f,2.60f),.003f);
                    light(V(1.8f,.62f,-.29f),V(1.6f,1.26f,.89f),.025f);
                    light(V(-.29f,.5f,.52f),V(.44f,.65f,.89f),.07f);
                    if(flat)col=m.base;
                    if(debugnormal)col=n*.5f+V(.5f);
                }
                for(int i=0;i<3;i++)line[3*x+i]=uint8_t(255*linear(col[i]*gain)+.5f);
            }
            fwrite(line.data(),1,line.size(),stdout);
        }
        fprintf(stderr,"    light %.3fs\n",double(clock()-start)/CLOCKS_PER_SEC);
    }
};
}
int main(int argc,char** argv){
    auto arg=[&](int i,float d){return i<argc?float(atof(argv[i])):d;};
    Scene s; s.time=arg(1,58.4f);s.w=arg(2,1440);s.h=round(s.w/2.4);s.shot=s.time>=82?"goodnight":s.time>=74?"pilgrims":s.time>=63?"jump":"visitor";
    s.t=s.time-(s.shot=="jump"?63:s.shot=="visitor"?58:s.shot=="pilgrims"?74:82);
    s.car[1].p=V(1.12f,0,0);s.car[0].p=V(-1.12f,0,-.68f);
    V p=s.time>=74?pond::second(s.time):pond::hero(s.time);
    bool couple=std::getenv("COUPLE");
    if(couple)p=pond::procession::animate(pond::procession::trio(0),2,s.time).p;
    Camera& c=s.cam; c.w=s.w;c.h=s.h;
    c.p=p+V(arg(3,.17f),arg(4,.062f),arg(5,.48f));
    c.f=norm(p+V(arg(7,0),arg(8,.032f),arg(9,0))-c.p);
    c.r=norm(cross(V(0,1,0),c.f));c.u=norm(cross(c.f,c.r));
    c.focal=s.w*arg(6,2.45f);
    test::Plate plate;plate.start(s);auto start=clock();
    if(couple) {
        using namespace pond;
        Life& a=occupants[2];a=procession::animate(procession::trio(0),2,s.time);
        Life& b=occupants[1300];b=procession::hitch(a,1300);
        Sculpt one{s,a,2,2},two{s,b,1300,2};
        body::sculpt(one);limbs::sculpt(one);
        body::sculpt(two);limbs::sculpt(two);
        s.contact(a.p,.072f,.055f,.91f);
    } else pond::build(s);
    fprintf(stderr,"[%s %.3f] %d tris, model + raster %.3fs\n",s.shot.c_str(),s.time,plate.count,double(clock()-start)/CLOCKS_PER_SEC);
    plate.save(s);
}
