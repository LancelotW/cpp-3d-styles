#pragma once
#include "honey.h"
// Include after the beach unit's mineral and grain primitives. The same
// fragments sit at either side of the cut into the first inspection.
namespace honey {
struct Septum {V p,out;float contact,lift,span,depth,angle,at;U seed;};
inline const vector<Septum>& chips(){
    static const auto grains=[](){
        vector<Septum> pebbles;
        const ShellPose q=rest();
        const V R=q.r(),N=q.u(),F=q.f();
        // Trace the two low contours on the real shell. Of the points just
        // above the sand, keep the ones facing an open side of the pressure
        // print. A porous little crest sits around the advancing edge.
        struct Sample {V p,n;float gap;};
        vector<Sample> sites;
        for(int j=0;j<512;j++){
            float a=j*(7.68f/512);
            shellwork::Ring ring(5,a),next(5,a+.0031f);
            for(int i=0;i<288;i++){
                float u=i*(TAU/288.f);
                V d=ring.point(u);
                V p=q.p+(R*d.x+N*d.y+F*d.z)*6.7f;
                if(p.y>.267f)continue;
                float groundY=ground(p.x,p.z)+dent(p.x,p.z);
                float gap=p.y-groundY;
                if(gap<.012f||gap>.223f)continue;
                auto normal=un(cross(ring.point(u+.0031f)-d,next.point(u)-d));
                V n=R*normal.x+N*normal.y+F*normal.z;
                if(n.y>.0f)n=-n;
                n=un(V(n.x,0,n.z));
                if(len2(n)>.89f)sites.push_back({p,n,gap});
            }
        }
        if(sites.empty())return pebbles;
        // As the body ploughs forward damp grains travel in small rafts.
        for(int i=0;i<576;i++){
            RNG r(key(i,7913));
            auto a=sites[min(int(sites.size()-1),int(r()*sites.size()))];
            V p=a.p,n=a.n;
            float toward=sat(.62f-.73f*n.z+.21f*n.x);
            float clump=fb(p.x*1.41f,p.z*2.375f,163);
            if(r()>.95f*toward+.81f*clump-.37f)continue;
            float braced=ss(.257f,.034f,a.gap);
            int group=1+int(sq(r())*4.62f);
            float h=min(.098f,.015f+.089f*sq(r())+.029f*braced);
            for(int k=0;k<group;k++){
                float span=h*(k?r(.32f,.79f):1.f);
                float stretch=k?r(-.061f,.14f):r(-.039f,.034f);
                V mark=p+n*(.22f*span+stretch)+cross(n,Y)*(k?r(-.071f,.084f):.0f);
                float curl=ground(mark.x,mark.z)+dent(mark.x,mark.z);
                mark.y=curl-.009f;
                float available=a.gap+stretch*.39f;
                float tall=min(.153f,min(available+.016f,span*r(.583f,1.62f)));
                if(tall<.012f)continue;
                float start=mark.x<9.1f?18.12f:17.49f+.97f*ss(2.17f,-.37f,mark.z)*.36f;
                pebbles.push_back({mark,n,curl,tall,span,span*r(.52f,.93f),r()*TAU,
                                   start+r(-.063f,.117f),key(i,k,37162)});
            }
        }
        return pebbles;
    }();
    return grains;
}
inline void berm(Stage&g,float strength=1.f){
    if(g.s<=17.32f||strength<.005f)return;
    for(auto &chip:chips()){
        float phase=ss(chip.at-.057f,chip.at+.176f,g.s);
        if(phase<.01f)continue;
        float k=phase*strength;
        V p=chip.p-chip.out*((1-phase)*.111f);
        p.y=ground(p.x,p.z)+dent(p.x,p.z,g.s)-.011f-(1-k)*chip.lift*.27f;
        if(!g.visible(p,.23f))continue;
        RNG r(chip.seed);
        M m(coast::limestone(r(.013f,1.f),r(.18f,1.f))*(.593f+.241f*r()),SAND,int(chip.seed&16383),.48f,.901f);
        float settle=.67f+.33f*k;
        coast::grain(g,p,horizon(chip.angle+.43f*(1-phase)),chip.span*settle,chip.depth*settle,chip.lift*k,m,r,5,true);
    }
}
}
