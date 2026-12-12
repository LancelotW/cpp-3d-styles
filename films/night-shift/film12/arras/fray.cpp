#include "linen.hpp"
#include "light.hpp"
#include "camera.hpp"
#include "free.hpp"
#include "worn.hpp"
#include "../dog/dog.hpp"

namespace arras {
Movement picture(Frame& f,Cloth& linen,int frame,float margin=0){
    float t=frame/24.f;
    Movement m(f,t);m.lens.o+=V{margin,margin};Brush world(f,m.lens);
    linen.ground(f,m.lens);
    flaxEnds(world);
    upper(world,m);
    troop(world,m,0);troop(world,m,1);
    lowerearth(world,m);
    StitchedDog(m).paint(world,m);
    troop(world,m,2);
    theBall(world,m);catchLoops(world,m);light(f,m);
    return m;
}
}
int main(int argc,char** argv){
    if(argc!=7||strcmp(argv[1],"fray")){fprintf(stderr,"usage: ./render fray WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
    int w=atoi(argv[2]),h=atoi(argv[3]),n=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
    if(w<1||h<1||n<=0||first<0||count<0||first+count>n)return 2;
    arras::Cloth linen;
    arras::Camera gate(w,h);
    for(int i=0;i<count;i++){
        auto m=arras::picture(gate.working,linen,first+i,gate.margin);
        gate.resolve(m);gate.negative.write();
    }
    return fflush(stdout)==0?0:3;
}
