#define BLOCK_TOUCH_LIBRARY
#include "blockTouch.cpp"
using namespace touch;
int main(){
    Stage g(Camera(448,192,{0,.6f,-2},{0,0,0},1.1f));
    ShellPose unit;unit.id=0;unit.D=unit.scale=1;shellwork::cap(g,shellwork::Mount(unit),3,0);
    Tree check;check.ensure(1,4);
    int bad=0;for(int k=0;k<=864;k++){
        float t=58.f+k/144.f;auto poses=block(t);auto&cap=poses.shells[0],&shell=poses.shells[1];
        auto to=[&](V v){return shell.to(cap.at(unit.to(v)*cap.D))/shell.D;};
        int hits=0;V contact;
        for(auto& q:g.faces)if(q.m.k==PLASTIC){
            Tri a(to(q.a.p),to(q.b.p),to(q.c.p));
            if(check.crosses(a,contact))++hits;
        }
        bad+=hits>0;if(hits)printf("t%.3f %d hits at %.3f %.3f %.3f\n",t,hits,contact.x,contact.y,contact.z);
    }
    printf("Tested 865 detailed cap poses at 144 Hz, %d with intersections.\n",bad);return bad?1:0;
}
