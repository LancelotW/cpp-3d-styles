#pragma once
#include "shutter.h"
#include "expose.h"
namespace gift {
// Hold the same population of salt scales on both sides of every close cut.
inline void home(Stage&g,const ShellPose&q){
    if(!q.visible||!g.visible(shellCenter(q),q.D*2.27f))return;
    using namespace shellwork;
    Mount m(q);
    int detail=g.w<744?2:g.w<1287?3:4;
    if(!q.id){
        int first=g.faces.size();
        cap(g,m,detail,q.wet);
        displace(g,q,first);
        return;
    }
    M out(rgb(232,204,164),SHELL,q.id,.39f,q.wet,paintShell);out.b=q.D;
    M in(rgb(219,180,150),NACRE,q.id,.23f,q.wet,paintShell);in.b=q.D;
    gastropod(g,m,q.id,detail,out,in);
    deposit(g,m,q.id,detail,q.wet,64.012f);
}
inline void cuttings(Stage&g,coast::StageFloor& floor){
    float t=g.s;
    if(t>70.15f){
        for(int j=0;j<131;j++){
            float a=TAU*j/131.f;
            V d=horizon(a),p=origin+d*(1.147f+.027f*sinf(6*a));
            float q=ss(70.15f,72.5f,t);
            floor.pressure.dimple(p,cross(d,Y),.095f,.68f*q,1.211f);
        }
    }
    if(t>74.f){
        float q=ss(74.32f,75.053f,t);
        floor.pressure.dimple(mark(-1.347f,.019f),across,.165f,.894f*q,2.67f);
        floor.pressure.dimple(mark(-2.211f,.264f),away,.119f,.726f*ss(74.872f,74.954f,t),1.103f);
        float settled=ss(close-.044f,close+.093f,t);
        for(int j=0;j<149;j++){
            float a=TAU*j/149.f;
            V d=horizon(a),p=mark(runout,0)+d*(1.207f+.019f*sinf(11*a));
            float q=settled*(.38f+.56f*noise(d.x*5.3f,d.z*4.11f,248));
            floor.pressure.dimple(p,cross(d,Y),.072f+.021f*sin(4*a),q,1.422f);
        }
    }
    thief::scatter(g,mark(.463f,-1.11f),across,scrape,.582f,21,81524);
    thief::scatter(g,mark(-1.246f,.02f),-across,74.645f,.744f,44,35268);
    thief::scatter(g,mark(-2.241f,.261f),-across,74.909f,.487f,22,16743);
    thief::scatter(g,mark(runout-1.22f,-.013f),-across,close,.864f,54,2194);
    thief::scatter(g,mark(runout-.57f,-1.027f),-away,close,.566f,25,94717);
    thief::scatter(g,mark(runout+1.161f,-.18f),across,knock,.481f,26,128717);
    thief::scatter(g,mark(runout-.234f,-1.185f),-away,rise+.26f,.228f,14,172641);
    if(t>84.f){
        // The low back quadrant of the broken ring catches the beach.
        V contact=mark(-2.396f,-.656f),line=un(across*.31f-away);
        floor.pressure.dimple(contact,line,.089f,.72f*ss(trip::shore-.027f,trip::shore+.092f,t),1.86f);
        thief::scatter(g,contact,line,trip::shore,.328f,11,24117);
    }
}
inline void record(Shot shot,int w,int h){
    float s=shot.s;
    auto b=giftBlock(s);
    Camera cam=shot.lens(w,h,b);
    Stage g(cam,s);
    coast::StageFloor floor;
    float tide=s-25.167f;
    wash::tide.build(tide);wash::foliage.build(s);
    wash::shoreline(g,b);suncoat(s);
    cuttings(g,floor);
    dress(g,floor,b);
    coast::Exposure shutter(cam);Witness look;
    shutter.registerPart(g.faces.size(),0);
    for(int i=0;i<2;i++){play(g,b.crabs[i],&look.pupil[i*2]);shutter.registerPart(g.faces.size(),i+1);}
    for(int j=0;j<2;j++){home(g,b.shells[j]);shutter.registerPart(g.faces.size(),j+6);}
    auto bird=tern(s);strike(g,bird,shutter);
    int samples=2;
    if(auto x=getenv("SHORE_SAMPLES"))samples=std::clamp(atoi(x),1,3);
    if(getenv("SKYTIME"))fprintf(stderr,"%.4f %d faces ",s,int(g.faces.size()));
    Frame frame(w,h);Footing contact;
    gift::develop(g,frame,floor,look,samples,&shutter,&contact);
    Timer watch;
    expose(frame,shot,b,cam,bird,shutter);watch.mark("exposure");
    if(shot.j==1)wash::distantGrove(frame,cam,s+4.26f);
    surfLayer(frame,cam,tide,b);watch.mark("surf");
    coast::finish(frame,cam);watch.mark("optics");
    writeFrame(frame.color);
    if(getenv("SKYTIME"))fprintf(stderr,"\n");
}
}
