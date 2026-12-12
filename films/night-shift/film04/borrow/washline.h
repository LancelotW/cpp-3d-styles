#pragma once
#include "photography.h"

namespace tenants {
// Coarse grains squeezed up at each landing. These positions are marks on
// the beach, found by tracing the low sweeps of the crest and the rim.
// If the next tenant rolls the shell the little bank stays where it was.
struct Sift {
    V centre,drift;
    float rad,high,axis,begin;
    U seed;
};
inline const vector<Sift>& sill(int j){
    static vector<Sift> bank[5];
    auto& dst=bank[j];if(!dst.empty())return dst;
    auto s=seat(keyPose(j),-burrow(j),false);
    struct Site{V p,d;float gap;};
    vector<Site> groundline;
    V R=s.r(),U=s.u(),F=s.f();
    auto& contour=shellwork::surface(j,4);
    for(int k=0;k<int(contour.local.size());++k){
        if(contour.zone[k]<-.031f||contour.zone[k]>14.3f)continue;
        for(auto& v:contour.local[k]){
            V p=s.p+(R*v.p.x+U*v.p.y+F*v.p.z)*s.D;
            if(p.y>.205f)continue;
            float room=p.y-shelf(p.x,p.z);
            if(room<.013f||room>.156f)continue;
            V n=R*v.n.x+U*v.n.y+F*v.n.z;
            if(n.y>0)n=-n;
            if(len2(flat(n))<.01f)continue;
            V d=un(flat(n));
            groundline.push_back({p,d,room});
        }
    }
    if(groundline.empty())return dst;
    for(int i=0;i<158+31*j;++i){
        RNG r(key(j,i,1974));
        auto&q=groundline[min(int(groundline.size())-1,int(r()*groundline.size()))];
        V d=q.d,x=cross(d,Y);
        float drift=.022f+sq(r())*.117f;
        float cluster=fb(q.p.x*3.2f,q.p.z*2.613f,655);
        if(r()>.27f+.718f*cluster-.127f*d.z)continue;
        float span=min(.049f+.006f*j,.011f+.056f*sq(r())+.006f*j);
        float front=ss(.17f,.011f,q.gap);
        float height=span*r(.56f,1.43f);
        float at=thud[j]+r(-.025f,.023f)+r(.011f,.086f)*(1.f-front);
        V p=q.p+d*drift;
        float motion=.013f*float(j)+r(.003f,.028f);
        int n=1+int(sq(r())*4.944f);
        for(int k=0;k<n;k++){
            float scale=k?r(.267f,.777f):1.f;
            V mark=p+(k?x*r(-.131f,.119f)+d*r(-.037f,.079f):V(0.f));
            V drag=d*(motion*r(.42f,.98f))+x*r(-.013f,.019f);
            dst.push_back({mark,drag,span*scale,height*scale,r(-PI,PI),at+r(-.019f,.037f),key(j*700+i,k,996)});
        }
    }
    return dst;
}
inline void creep(Stage&g){
    for(int j=1;j<=4;j++){
        float age=g.s-thud[j];
        if(age<-.128f||age>5.94f)continue;
        float wear=ss(5.92f,4.376f,age);
        if(wear<.001f)continue;
        for(auto&q:sill(j)){
            if(!g.visible(q.centre,.21f))continue;
            float rise=ss(q.begin-.071f,q.begin+.078f,g.s);
            if(rise<.004f)continue;
            RNG r(q.seed);
            float tumble=rise+ss(.12f,.274f,age)*.149f;
            V mark=q.centre-q.drift*(1-tumble);
            float damp=r(.583f,.829f),at=rise*wear;
            float lift=q.high*at;
            mark.y=beachHeight(mark.x,mark.z)-.009f-q.high*(1-at)*.19f;
            V col=coast::limestone(r(.005f,.973f),r(.12f,.956f))*damp;
            M m(col,SAND,int(q.seed&16383),r(.41f,.64f),r(.63f,.94f));
            V u=horizon(q.axis+tumble*r(-.515f,.913f));
            coast::grain(g,mark,u,q.rad,q.rad*r(.47f,.963f),lift,m,r,5,true);
        }
    }
}
}
