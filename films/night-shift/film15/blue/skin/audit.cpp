// A low-resolution random-access check of the animal alone. The camera
// and pose functions come from the two units that actually light it.
#include "../camera.h"
#include "../../dark/camera.h"
#include "skin.h"
#include <bit>
#include <stdexcept>

namespace {
struct Point {
    const char* shot;
    int index;
    Stage camera(int w) const {
        int h=w*25/38;
        int blueId=blue::shotID(shot);
        if(blueId>=0)return blue::stage(blueId,w,h,index/float(blue::frames[blueId]-1));
        for(int i=0;i<=dark::WINTER;i++)if(string(shot)==dark::shots[i]){
            float t=index/float(dark::lengths[i]-1);
            float s=dark::starts[i]+index/24.f;
            Stage g(dark::dive(i,w,h,t).c,s,i,t);
            g.whales.push_back(dark::whale(s));
            return g;
        }
        throw std::runtime_error("Unknown camera");
    }
};

struct Check {
    uint64_t crc=1469598103934665603ull;
    int errors=0;
    void feed(float a){
        if(!std::isfinite(a))errors++;
        crc=(crc^std::bit_cast<uint32_t>(a))*1099511628211ull;
    }
    void feed(V v){feed(v.x);feed(v.y);feed(v.z);}
    uint64_t operator()(Point label,int w){
        auto g=label.camera(w);
        Frame f(g.w,g.h);
        cetus::Plate plate(g,f);
        for(U a=0;a<g.whales.size();a++){
            plate.slot=a;
            cetus::Coronula<cetus::Plate>(plate,g,g.whales[a]).all();
        }
        plate.flush();
        int visible=0,holes=0,badNormal=0,badRange=0;
        float peakColor=0,minCos=1;
        for(int y=0;y<g.h;y++)for(int x=0;x<g.w;x++){
            auto hit=plate.record(x,y);
            float d=f.z(x,y);feed(d);
            crc=(crc^hit.ink.bits)*1099511628211ull;
            if(!hit.ink.bits){
                if(x>0&&y>0&&x+1<g.w&&y+1<g.h&&
                   f.z(x-1,y)<FAR&&f.z(x+1,y)<FAR&&f.z(x,y-1)<FAR&&f.z(x,y+1)<FAR&&
                   f.z(x-1,y-1)<FAR&&f.z(x+1,y-1)<FAR&&f.z(x-1,y+1)<FAR&&f.z(x+1,y+1)<FAR){
                    holes++;
                    if(g.whales[0].loss<.1f&&holes<5&&getenv("SKIN_EDGES")){
                        fprintf(stderr,"gap %.2fs (%d,%d) ",g.s,x,y);
                        for(int k=-1;k<=1;k++)for(int i=-1;i<=1;i++){
                            auto a=plate.record(x+i,y+k);
                            if(!a.ink.bits)fprintf(stderr,"  . ");
                            else fprintf(stderr," %d:%+.3f,%+.4f",int(a.ink.part()),a.q.x,a.q.y);
                        }
                        fputc(10,stderr);
                    }
                }
                continue;
            }
            visible++;
            V n=f.n(x,y),c=f.color(x,y);float s=f.sheen(x,y);
            feed(n);feed(c);feed(s);feed(hit.q);
            if((hit.ink.bits>>28)>=g.whales.size())errors++;
            if(d<.015f||d>=FAR||s<0||s>1.1f||min(c.x,min(c.y,c.z))<0||peak(c)>1.3f)badRange++;
            peakColor=max(peakColor,peak(c));
            float mu=-dot(g.cam.ray(x+.5f,y+.5f),n);
            if(abs(len2(n)-1)>.02f||mu<-.001f)badNormal++;
            minCos=min(minCos,mu);
        }
        vector<ShadowTri> mesh;
        whaleShadow(g,mesh);
        for(const auto&t:mesh){feed(t.a);feed(t.b);feed(t.c);feed(t.albedo);}
        errors+=badNormal+badRange;
        fprintf(stderr,"%8s %3d  z %7d  shadow %5zu  peak %.3f  cos %.3f  holes %3d  normal %d  range %d  %016llx\n",
            label.shot,label.index,visible,mesh.size(),peakColor,minCos,holes,badNormal,badRange,(unsigned long long)crc);
        if(errors)throw std::runtime_error("Invalid G-buffer data");
        if(mesh.empty())throw std::runtime_error("No shadow geometry");
        return crc;
    }
};
}
int main(int argc,char**argv)try{
    int w=argc>1?atoi(argv[1]):380;
    Point set[]={{"markings",0},{"still",214},{"below",90},{"weight",151},{"veil",141},
                 {"breath",136},{"breath",370},{"breath",407},{"touch",111},{"scent",89},
                 {"mouth",138},{"pulse",62},{"winter",105},{"winter",148},{"winter",188},{"winter",231}};
    if(w<=0)return 2;
    if(argc>3){Check()({argv[2],atoi(argv[3])},w);return 0;}
    for(bool mother:{false,true}){
        const auto& c=cetus::colony(mother);
        vector<unsigned char> ids(65536,0);
        int small=0,large=0,scar=0;
        for(const auto& b:c.shells){
            if(b.id<=0||b.id>65535||ids[b.id])throw std::runtime_error("Unstable colony ID");
            ids[b.id]=1;
            if(b.vacant)scar++;else if(b.radius<.006f)small++;else large++;
        }
        fprintf(stderr,"%s  %zu sites  %d larger shells  %d small shells  %d scars\n",
                mother?"mother":"old whale",c.shells.size(),large,small,scar);
    }
    uint64_t start=Check()(set[0],w);
    for(size_t i=1;i<sizeof(set)/sizeof(set[0]);i++)Check()(set[i],w);
    if(start!=Check()(set[0],w))throw std::runtime_error("Random access disagreement");
    return 0;
}catch(std::exception& e){
    fprintf(stderr,"%s\n",e.what());return 1;
}
