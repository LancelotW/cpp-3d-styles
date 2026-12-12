#pragma once
#include "loom.hpp"
namespace arras {
inline P snake(const P& knots,int sub=5){
    if(knots.size()<3)return knots;
    int n=knots.size();P p{knots.front()};
    for(int i=1;i<n;i++){
        V a=knots[i-1],b=knots[i],m=(b-knots[max(0,i-2)])*(1.f/6),z=(knots[min(n-1,i+1)]-a)*(1.f/6);
        p.c(a+m,b-z,b,sub);
    }return p;
}
struct W {V p;float w;};
inline P reed(const std::vector<W>& stations,bool round=true){
    P l,r;int n=stations.size();
    for(int i=0;i<n;i++){
        V a=stations[i].p;float w=stations[i].w;
        V u=(i==0?V{}:unit(a-stations[i-1].p)),v=(i==n-1?V{}:unit(stations[i+1].p-a));
        V offset=perp(unit(u+v))*w;
        l.push_back(a+offset);r.push_back(a-offset);
    }
    std::reverse(r.begin(),r.end());P p=snake(l,4),q=snake(r,4);
    if(round){auto& s=stations[n-1];V u=unit(s.p-stations[n-2].p)*s.w;
        p.c(l.back()+u,r.front()+u,r.front(),4);
    }
    p.insert(p.end(),q.begin(),q.end());
    if(round){auto& s=stations[0];V u=unit(s.p-stations[1].p)*s.w;
        p.c(r.back()+u,l.front()+u,l.front(),4);}
    return p;
}
// Chain stitch in shallow herringbone, also used for reins and belts.
inline void braid(const Brush& b,const P& path,float w,C first,C second,C edge=ink,bool close=false){
    if(!b.on(path,w)||path.size()<2)return;
    P p=path;if(close&&norm2(p.back()-p.front())>.04f)p.push_back(p.front());
    Length s(p);if(s.total<.5f)return;
    if(present(edge))b.stem(p,edge,w*1.1f,w*1.4f);
    if(w*b.scale<1.1f){b.stem(p,first,w*.81f);return;}
    int n=max(2,int(s.total/w*1.18f+.5f));float step=s.total/n;
    for(int i=0;i<n;i++){
        V a=s.at(i*step),z=s.at((i+1)*step),u=unit(z-a),r=perp(u)*w;
        V mid=lerp(a,z,.33f);
        b.one(a-r*.22f,mid+r*.23f,second,w*.39f,i+47);
        b.one(mid+r*.23f,z-r*.23f,first,w*.46f,i+93);
    }
}
inline void fringe(const Brush& b,V o,float endAngle,float scale,float wave,C c,C q,int count=11){
    if(!b.on(o,scale*44))return;
    auto t=b.sub(o,scale,endAngle);
    for(int i=0;i<count;i++){
        float f=i/float(count-1)-.5f;V root={f*9,0},end={f*18+9*sin(wave+f*.7f),30+wig(53*i)*4};
        P p=P{root}.q(lerp(root,end,.52f)+V{3*sin(wave+pi*.27f),0},end,5);
        t.stem(p,(i%4<2?c:q)*(1+.07f*wig(i*93)),2.8f,9,i*31);
    }
    t.eye({0,-1},6.7f,5.8f,c,ink,1.8f);
    t.one({-6,1},{6,1},gold,3.3f);
}
inline void blossom(const Brush& b,V o,float r,int n,C a,C c,C e,int seed=38){
    if(!b.on(o,r*1.7f))return;
    for(int i=0;i<n;i++){
        V u=polar(i*tau/n-.47f);
        b.lay(leaf(o+u*(r*.2f),o+u*r*(1+.053f*wig(i+seed)),r*(1.65f/n),r*.05f),i%2?a:c,ang(u),r*.148f,e,r*.1f,i+seed,false);
    }
    b.eye(o,r*.24f,r*.22f,gold,e,r*.12f);
}
inline void buckle(const Brush& b,V p,float r,C fill=gold,C edge=ink){
    b.eye(p,r,r*.93f,fill,edge,r*.19f,-.23f);
    b.eye(p+V{-.11f*r,-.15f*r},r*.35f,r*.32f,pale,edge,r*.10f,.6f);
}
inline void zig(const Brush& b,const P& p,C a,C c,float w,float pitch,float lw){
    if(!b.on(p,abs(w)+lw))return;
    Length d(p);int n=max(1,int(d.total/pitch));float step=d.total/n;V last=p.front();
    for(int i=1;i<=n;i++){
        V next=d.at(i*step),mid=(last+next)*.5f+perp(unit(next-last))*w;
        b.stem({last,mid,next},i&1?a:c,lw,lw*3,i);last=next;
    }
}
}
