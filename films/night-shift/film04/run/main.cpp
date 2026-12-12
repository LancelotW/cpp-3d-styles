#include "sandbox.h"
#include "blur.h"
namespace lowtide {
inline void photograph(Slate cue,int w,int h){
    auto b=blocking(cue.k);
    Camera cam=shoot(cue,w,h,b);
    Stage g(cam,cue.now());
    coast::StageFloor sand;
    float ocean=daylight(g,sand,b,cue);
    coast::Exposure shutter(cam);
    shutter.registerPart(g.faces.size(),0);
    if(cue.shot==SCRAMBLE){
        Leaf(cue.k).build(g);
        shutter.registerPart(g.faces.size(),15);
    }
    crab(g,b.crabs[0],cue);
    shutter.registerPart(g.faces.size(),1);
    auto& q=b.shells[0];
    if(q.visible){
        shellwork::cap(g,shellwork::Mount(q),w>=1300?4:w>=630?3:2,q.wet);
        shutter.registerPart(g.faces.size(),6);
    }
    auto gull=bird(cue.k);
    if(gull.enter){
        for(int j=0;j<2;j++){
            thief::bill(g,gull,j);
            shutter.registerPart(g.faces.size(),12+j);
        }
        if(g.visible(gull.skull.at(4.71f,.19f,0),2.86f)){
            thief::plumage(g,gull);thief::mouth(g,gull);thief::eye(g,gull);
            shutter.registerPart(g.faces.size(),14);
        }
    }
    int samples=2;if(auto x=getenv("SHORE_SAMPLES"))samples=std::clamp(atoi(x),1,3);
    if(getenv("SKYTIME"))fprintf(stderr,"f%.0f %zu triangles ",cue.k,g.faces.size());
    Frame film(w,h);
    Footing contact;
    g.s=ocean;
    coast::develop(g,film,sand,samples,&shutter,&contact);
    Timer watch;
    expose(film,cue,b,cam,gull,shutter);watch.mark("shutter");
    Frame dry=film;
    surfLayer(film,cam,ocean,b);
    coast::passLight(film,dry,cam,contact);watch.mark("water");
    coast::finish(film,cam);watch.mark("optics");
    writeFrame(film.color);
    if(getenv("SKYTIME"))fprintf(stderr,"\n");
}
}
int main(int argc,char**argv){
    using namespace lowtide;
    if(argc!=7){fprintf(stderr,"Usage: ./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
    string name=argv[1];
    int w=atoi(argv[2]),h=atoi(argv[3]),n=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
    if(name!="naked"&&name!="scramble"&&name!="found")return 2;
    Slate cue{name=="naked"?NAKED:name=="scramble"?SCRAMBLE:FOUND,0};
    if(w<8||h<4||n!=cue.count()||first<0||count<0||count>n||first>n-count)return 2;
    for(int i=first;i<first+count;i++){
        cue.k=cue.start()+i;
        photograph(cue,w,h);
    }
    return 0;
}
