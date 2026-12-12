#include "shutter.h"

namespace thief {
inline void filmFrame(Shot shot,int w,int h){
    float s=shot.seconds;
    auto b=block(s);
    Take take(shot);Camera cam=take.lens(w,h,b);
    Stage g(cam,s);
    coast::StageFloor floor;
    environment(g,b);
    coast::setDress(g,floor,b);
    disturbances(g,floor);
    coast::Exposure shutter(cam);
    shutter.registerPart(g.faces.size(),0);
    for(auto& c:b.crabs)if(c.visible){
        drawHermit(g,c);shutter.registerPart(g.faces.size(),c.id+1);
    }
    for(auto& sh:b.shells)if(sh.visible){
        spiral(g,sh);shutter.registerPart(g.faces.size(),sh.id+6);
    }
    Strike bird(s);
    if(bird.enter){
        for(int j=0;j<2;j++){
            bill(g,bird,j);shutter.registerPart(g.faces.size(),12+j);
        }
        if(g.visible(bird.skull.at(4.71f,.19f,0),2.74f)){
            plumage(g,bird);mouth(g,bird);eye(g,bird);
            shutter.registerPart(g.faces.size(),14);
        }
    }
    int samples=2;if(auto x=getenv("SHORE_SAMPLES"))samples=std::clamp(atoi(x),1,3);
    if(getenv("SKYTIME"))fprintf(stderr,"%.3fs %zu triangles ",s,g.faces.size());
    Frame frame(w,h);
    Footing shade;
    coast::develop(g,frame,floor,samples,&shutter,&shade);
    Timer watch;
    expose(frame,take,b,cam,bird,shutter);watch.mark("exposure");
    surface(frame,cam,s,b,shade);watch.mark("surf");
    coast::finish(frame,cam);watch.mark("optics");
    writeFrame(frame.color);
    if(getenv("SKYTIME"))fprintf(stderr,"\n");
}
}
int main(int argc,char**argv){
    if(argc!=7){fprintf(stderr,"Usage: ./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
    string name=argv[1];int w=atoi(argv[2]),h=atoi(argv[3]),n=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
    if(w<8||h<4||n<1||first<0||count<0||first+count>n)return 2;
    int i=0;while(i<12&&coast::takes[i].name!=name)i++;
    if(!(i==0||i==8||i==9||i==10||i==11))return 2;
    for(int k=0;k<count;k++)thief::filmFrame({i,float(first+k)},w,h);
    return 0;
}
