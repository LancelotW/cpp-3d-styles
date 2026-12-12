#pragma once
namespace capua {
inline void fallenRock(Stage&g,V p,V radius,float tilt,int seed,V col,bool big){
    // A broad base fractured away from a deposit of tuff. Independent
    // planes of breakage remain legible through the salt crust and scrub.
    int count=big?10:7,steps=big?7:4;
    V u=horizon(tilt),v=horizon(tilt+PI*.5f);
    V split=un(V(h(seed,71)-.5f,.672f,h(seed,7)-.5f));
    M tuff(col,ROCK,seed,7.f);
    auto shape=[](float v){return copysignf(powf(abs(v),.761f),v);};
    float shear=.16f*(h(seed,74)-.39f);
    float shift=.51f*(h(seed,699)-.5f);
    auto vertex=[&](int i,int j){
        float a=TAU*i/count,b=PI*(j/float(steps)-.5f);
        float h=sinf(b),r=cosf(b);
        V n=u*(cosf(a)*r)+v*(sinf(a)*r)+Y*h;
        float drift=fb((n.x+.41f*n.y)*1.84f,(n.z+.77f*n.y)*2.431f,seed);
        V q=u*(shape(cosf(a)*r)+shear*h)+v*(shape(sinf(a)*r)+shift*h)+Y*shape(h);
        q*=.795f+.403f*drift;
        q-=split*max(.0f,dot(q,split)-.829f);
        V normal=un(V(n.x/radius.x,n.y/radius.y,n.z/radius.z));
        return PN{p+q*radius,normal,i/float(count),j/float(steps)};
    };
    auto facet=[&](PN a,PN b,PN c){
        V n=un(cross(b.p-a.p,c.p-a.p));
        if(dot(n,a.n)<0)n=-n;
        a.n=un(a.n+n*.94f);b.n=un(b.n+n*.94f);c.n=un(c.n+n*.94f);
        g.facet(a,b,c,tuff);
    };
    for(int i=0;i<count;i++){
        PN a=vertex(i,0),b=vertex(i+1,0);
        for(int j=1;j<=steps;j++){
            PN c=vertex(i,j),d=vertex(i+1,j);
            if(j>1)facet(a,b,c);if(j<steps)facet(c,b,d);
            a=c;b=d;
        }
    }
    g.foot(p-Y*radius.y*.683f,max(radius.x,radius.z)*.879f,.732f,radius.y*.63f);
}
}
