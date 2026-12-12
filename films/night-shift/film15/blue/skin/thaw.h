#pragma once
namespace cetus {
// Clip the receding mantle in object space. Both camera and shadow see
// real apertures, including at glancing angles. The narrow turned edge
// catches the grazing light of the two deep-water booms.
template<class Sink>inline void peel(Sink&sink,const Pose&p,const Vertex&a,const Vertex&b,
                                      const Vertex&c,Ink ink){
    Vertex incoming[3]={a,b,c},cuts[4],edge[2];
    int count=0,n=0;
    for(int i=0;i<3;i++){
        const Vertex& v=incoming[i],&w=incoming[(i+1)%3];
        if(v.gate>0)cuts[count++]=v;
        if((v.gate>0)==(w.gate>0))continue;
        float t=v.gate/(v.gate-w.gate);
        Vertex k{mix(v.p,w.p,t),un(mix(v.n,w.n,t)),mix(v.q,w.q,t),0};
        edge[n++]=k;cuts[count++]=k;
    }
    for(int i=2;i<count;i++)sink.tri(cuts[0],cuts[i-1],cuts[i],ink,p);
    if constexpr(Sink::cheap)return;
    if(n!=2||count<3||len2(edge[1].p-edge[0].p)<1e-11f)return;
    int side=ink.side();
    float toInside=ink.part()==HIDE?float(side):float(-side);
    auto depth=[&](const Vertex&v){
        float thick=ink.part()==HIDE?.047f:.024f;
        return (thick-.43f*thick*p.loss)*(.71f+.56f*noise(v.q.x*17.f,v.q.y*17.f,611));
    };
    Vertex A=edge[0],B=edge[1],C=B,D=A;
    D.p+=A.n*(toInside*depth(A));C.p+=B.n*(toInside*depth(B));
    V alone=un(cross(B.p-A.p,D.p-A.p));
    A.n=B.n=C.n=D.n=alone;
    A.q.z=0;B.q.z=0;C.q.z=1;D.q.z=1;
    sink.tri(A,B,C,Ink(EDGE,side),p);sink.tri(A,C,D,Ink(EDGE,side),p);
}
}
