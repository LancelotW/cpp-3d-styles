#include "block.h"
#include "spiralBody.h"
using namespace queuework;
// Sample the actual nacre, including the rolled rim and columella, against
// a slightly oversize solid bounding cylinder for the battered blue cap.
static const vector<V>& chamber(){
    static vector<V> pts;
    if(pts.empty()){
        const auto&mesh=shellwork::surface(5,4);
        for(int i=0;i<mesh.local.size();i++)for(auto&v:mesh.local[i])
            if(v.p.z>-.6f)pts.push_back(v.p*queuework::size[5]);
    }
    return pts;
}
float dist(const ShellPose& cap,const ShellPose& house,V& closest){
    V o=house.to(cap.p),ax=house.to(cap.p+cap.f())-o;
    float r=.503f*cap.D,z0=-.398f*cap.D,z1=.004f*cap.D;
    float best=100;
    for(V v:chamber()){
        V dp=v-o;float z=dot(dp,ax);
        float dz=max(z0-z,z-z1);
        if(dz>best)continue;
        float rr=len2(dp)-z*z,u=sqrtf(max(rr,0.f))-r;
        if(u>best)continue;
        float d=min(max(dz,u),0.f)+sqrtf(sq(max(0.f,dz))+sq(max(0.f,u)));
        if(d<best){best=d;closest=v;}
    }
    return best;
}
int main(int argc,char**argv){
    float a=argc>1?atof(argv[1]):21.5f,b=argc>2?atof(argv[2]):27.21f;
    float closest=100,when=0;int hits=0;
    for(int k=int(a*48);k<int(b*48);k++){
        float t=k/48.f;auto q=block(t);
        auto&cap=q.shells[0];auto&house=q.shells[5];
        V p,cen=house.to(shellCenter(cap));float d=dist(cap,house,p);
        if(d<closest){closest=d;when=t;}
        if(d<0)hits++;
        if(k%6==0||(d<.087f&&k%2==0))printf("t%6.3f  gap%7.3f  near{%5.2f %5.2f %5.2f} cap center{%5.2f %5.2f %5.2f}   heel%.3f\n",t,d,p.x,p.y,p.z,cen.x,cen.y,cen.z,q.crabs[0].p.y-ground(q.crabs[0].p.x,q.crabs[0].p.z));
    }
    printf("closest %.3f at %.4f, %d suspect poses at 48Hz\n",closest,when,hits);
}
