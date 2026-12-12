#pragma once
#include "take.h"
namespace lowtide {
// Re-section a wet flagellum without flattening its diameter into the
// contact plane. The first two tests occur with half a centimetre of sand
// in the entire height of the focal wedge. Keep the tiny curved end round
// even in a reduced proof. A meniscus catches the sun as the tip comes up.
inline void feeler(coenobita::Animal&a,size_t first,float k,float touch){
    if(k<=337.05f||k>=354.33f)return;
    auto&g=a.g;
    const int count=a.lod==3?39:a.lod==2?25:16;
    struct Joint {V p=0;int n=0;
        void get(V v){p+=v;n++;}
        V mean()const{return n?p/float(n):V(0);}
    };
    Joint joints[41];M body[41];
    auto segment=[&](const FilmTri& tri){
        int i=tri.m.seed-a.code;
        return i>0&&i<=count&&!tri.m.paint&&(tri.m.k==CHITIN||tri.m.k==HAIR);
    };
    for(size_t i=first;i<g.faces.size();i++){
        auto&t=g.faces[i];if(!segment(t))continue;
        int index=t.m.seed-a.code;
        body[index]=t.m;
        auto reconstruct=[&](const PN& q){
            bool b=t.m.k==CHITIN?q.v>.5f:q.u>0;
            joints[index-1+int(b)].get(q.p);
        };
        reconstruct(t.a);reconstruct(t.b);reconstruct(t.c);
    }
    for(int i=0;i<=count;i++)if(!joints[i].n)return;
    auto next=std::remove_if(g.faces.begin()+first,g.faces.end(),segment);
    g.faces.erase(next,g.faces.end());
    float lift=ss(337.2f,339.33f,k)*ss(354.23f,349.03f,k);
    float length=len(joints[0].mean()-joints[count].mean());
    auto section=[&](float t){
        float v=mix(.01011f,.00272f,t);
        float ring=.00043f*sq(cosf(4.11f*t*TAU));
        return (v+lift*(.00331f*t+ring))*ss(.0001f,.123f,length);
    };
    auto point=[&](int n){
        float t=float(n)/count;
        V p=joints[n].mean();
        float wave=ss(.073f,.362f,t)*ss(.993f,.617f,t);
        p.y+=lift*(.012f+.043f*touch)*wave;
        p.y=max(ground(p.x,p.z)+.001f+section(t),p.y);
        return p;
    };
    for(int i=0;i<count;i++){
        float t=i/float(count),b=(i+1)/float(count);
        auto m=body[i+1];m.k=CHITIN;
        m.c=mix(m.c,rgb(155,54,11),.411f*t*lift);
        m.rough=.238f+.096f*cosf(3.8f*t);m.wet=.512f;
        V a0=point(i),a1=point(i+1);
        if(len2(a1-a0)>.00000005f)g.cyl(a0,a1,section(t),m,8,section(b),false);
    }
    float gloss=ss(338.06f,339.2f,k)*ss(350.17f,346.33f,k);
    if(gloss>.01f){
        V end=point(count);
        float r=.0091f*gloss;
        V axis=un(end-point(count-1));
        V crossSection=un(cross(axis,Y));
        V v=un(cross(axis,crossSection));
        end.y=max(ground(end.x,end.z)+r*.74f,end.y-.0019f*gloss);
        M wet(rgb(127,55,16),DROP,15173,.185f,.97f);
        wet.e=V(.071f,.052f,.021f);
        g.oval(end,axis*r*1.526f,crossSection*r,v*r,wet,10,6);
    }
}
}
