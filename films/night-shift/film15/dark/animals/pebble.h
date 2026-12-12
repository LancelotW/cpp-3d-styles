#pragma once
#include <map>
#include "../reef/congregation.h"
#include "limb.h"
namespace animals::ophiura {
// A shell seen edge-on can be taller than a brittle star's central disc.
// Establish a small height field under each resident from the real valves.
// Slopes are limited only in the contact envelope used for the moving arms.
struct Plot{
    int id;
    float x,z,R,bearing,begin;
    int scar=-1;
    float effort=1.f;
};
struct Pebbles {
    static constexpr int N=177;
    float x,z,d,scale;
    vector<float> bed;
    float& at(int i,int j){return bed[i+N*j];}
    float sample(float a,float b)const{
        float u=clip((a-x)*scale,0.f,N-1.001f),v=clip((b-z)*scale,0.f,N-1.001f);
        int i=int(u),j=int(v),n=i+N*j;
        return mix(mix(bed[n],bed[n+1],u-i),mix(bed[n+N],bed[n+N+1],u-i),v-j);
    }
    void tri(V a,V b,V c){
        int l=max(0,int((min(a.x,min(b.x,c.x))-x)*scale)-1);
        int r=min(N-1,int((max(a.x,max(b.x,c.x))-x)*scale)+1);
        int top=max(0,int((min(a.z,min(b.z,c.z))-z)*scale)-1);
        int base=min(N-1,int((max(a.z,max(b.z,c.z))-z)*scale)+1);
        V e=b-a,f=c-a;
        float det=e.x*f.z-e.z*f.x;
        if(abs(det)<1.e-14f||top>base||l>r)return;
        float inv=1/det;
        for(int j=top;j<=base;j++)for(int i=l;i<=r;i++){
            float dx=x+d*i-a.x,dz=z+d*j-a.z;
            float u=(dx*f.z-dz*f.x)*inv,v=(dz*e.x-dx*e.z)*inv;
            float& floor=at(i,j);
            if(u>=0&&v>=0&&u+v<=1.00001f){floor=max(floor,a.y+e.y*u+f.y*v);continue;}
            // Keep narrow projecting lips even when they land between
            // samples. Only their near edge can raise the adjacent cell.
            auto rim=[&](V p,V q){
                V h=q-p;
                float A=x+d*i-p.x,B=z+d*j-p.z;
                float t=sat((A*h.x+B*h.z)/max(1.e-18f,sq(h.x)+sq(h.z)));
                if(sq(A-h.x*t)+sq(B-h.z*t)<sq(.842f*d))floor=max(floor,p.y+h.y*t);
            };
            if(u<0.f)rim(a,c);
            if(v<0.f)rim(a,b);
            if(u+v>1.f)rim(b,c);
        }
    }
    void triangle(const Vertex&a,const Vertex&b,const Vertex&c,const Mat&){tri(a.p,b.p,c.p);}
    void quad(V a,V b,V c,V e,V,V,V,V,const Mat&){tri(a,b,c);tri(a,c,e);}
    Pebbles(const Plot&k,int shot){
        float side=k.R*9.84f;
        x=k.x-side;z=k.z-side;d=side*2/(N-1);scale=1.f/d;
        bed.resize(N*N);
        for(int j=0;j<N;j++)for(int i=0;i<N;i++)at(i,j)=dark::bed(x+d*i,z+d*j);
        for(auto&site:reef::town().list){
            if(abs(site.p.x-k.x)>side+site.radius*1.51f||abs(site.p.z-k.z)>side+site.radius*1.51f)continue;
            if(!reef::emerged(site,shot))continue;
            float now=clip(k.begin,dark::starts[shot],dark::starts[shot]+9.9f);
            auto q=reef::specimen(site,shot,now);
            reef::valves(*this,q.f,q.lod,q.color);
        }
        // A ray cannot fold at a right angle. Its raised sections bridge
        // rough edges while low points pass over the actual sand ripples.
        for(int sign:{-1,1}){
            for(int j=0;j<N;j++)for(int i=0;i<N;i++){
                int a=sign<0?N-1-i:i,b=sign<0?N-1-j:j;
                float v=at(a,b);
                if(i)v=max(v,at(a-sign,b)-.79f*d);
                if(j){
                    v=max(v,at(a,b-sign)-.79f*d);
                    if(i)v=max(v,at(a-sign,b-sign)-1.082f*d);
                    if(i+1<N)v=max(v,at(a+sign,b-sign)-1.082f*d);
                }
                at(a,b)=v;
            }
        }
        auto prev=bed;
        for(int j=1;j<N-1;j++)for(int i=1;i<N-1;i++){
            int h=i+j*N;
            at(i,j)=max(prev[h],.25f*(prev[h-N]+prev[h+N]+prev[h-1]+prev[h+1]));
        }
    }
};
inline const Pebbles& patch(const Plot&k,int shot){
    static std::map<int,Pebbles> field;
    return field.try_emplace(shot*1024+k.id,k,shot).first->second;
}
struct Orbit{
    const Plot& site;
    const Pebbles& deck;
    float sec,turn,beat,R,pace;
    V centre,a,b;
    Orbit(const Plot&site,int shot,float t):site(site),deck(patch(site,shot)),sec(t),R(site.R){
        int id=site.id;
        float lapse=t-site.begin,tick=1.87f+.73f*h(id,722);
        beat=lapse*tick;
        float rest=.04f*sinf(beat*.31f+id);
        float depart=ss(-.64f,.347f,lapse),follow=ss(.753f,1.676f,lapse);
        pace=site.effort*(.698f*depart+.586f*follow);
        turn=site.bearing+rest+.144f*depart-.057f*follow;
        a=horizon(turn);b=cross(a,Y);
        V p=V(site.x,0,site.z)+horizon(site.bearing)*(R*pace)+b*(.114f*R*(depart-follow));
        float level=deck.sample(p.x,p.z);
        for(int i=0;i<7;i++){
            V q=p+horizon(TAU*i/7.f)*(.769f*R);
            level=max(level,deck.sample(q.x,q.z)-.104f*R);
        }
        centre=p+Y*(level+R*(.261f+.029f*sinf(3.117f*beat)));
    }
};
struct Ray {
    static constexpr int n=36;
    V p[n+1];
    float r[n+1],age,scale,parts;
    Ray(const Orbit&v,int index){
        const auto&k=v.site;
        int id=k.id,i=index;
        float t=v.beat,R=v.R;
        float phase=h(id,i,538)*TAU;
        float wobble=h(id,18,i)*2-1;
        float curl=h(i,127,id);
        float hook=(i==k.scar?.581f:1.f)*(.7f+3.73f*sq(curl))*(h(i,63,id)>.53f?1:-1);
        float reach=5.91f+1.926f*h(id,382,i);
        bool regrowing=i==k.scar;
        if(regrowing)reach*=.304f+.242f*h(i,id,516);
        float stride=R*reach/n;
        scale=R;
        age=h(id,46,i);parts=reach*(6.96f+1.684f*age);
        float angle=v.turn+TAU*i/5.f+.053f*wobble;
        V axis=horizon(angle);
        p[0]=v.centre+axis*(.683f*R)-Y*(.027f*R);
        r[0]=R*.228f;
        for(int j=1;j<=n;j++){
            float u=j/float(n),w=(j-.5f)/n;
            float side=i<3?1.f:-1.f;
            float arm=(i==1||i==4)?1.f:(i==0?.332f:-.482f);
            float drive=sin(t*2.116f-.564f-3.491f*w);
            float row=side*arm*(.24f*drive+.283f*(v.pace-.563f));
            float fold=(.561f+.336f*age)*sinf(8.162f*w+phase+.33f*sinf(t*.777f+phase));
            float wave=.34f*sinf(14.05f*w-1.643f*t+phase)*w;
            float turn=angle+.47f*row+ss(.015f,.577f,w)*(row+fold+wave+.531f*wobble)
                       +hook*ss(.603f,1.114f,w);
            float roll=.17f*sinf(t+phase-8.3f*w);
            float raised=.042f+.151f*sq(sinf(PI*u))*sin01(1.614f*t+phase-4.09f*w);
            float sweep=(.431f+.647f*age)*q4(u)*ss(.461f,.964f,sin01(.816f*t+phase));
            float width=(.23f-.112f*u-.091f*sq(u))*(.893f+.181f*age);
            if(regrowing)width*=1.f-.51f*ss(.25f,.718f,u);
            r[j]=R*max(.012f,width);
            float up=r[j]*.821f+R*(raised+sweep+.057f*roll);
            V ray=horizon(turn);
            V old=p[j-1],q=old+ray*stride;
            float rise=v.deck.sample(q.x,q.z)+up;
            float dk=(rise-old.y)/stride;
            q=old+ray*(stride/sqrtf(1.f+dk*dk));
            q.y=v.deck.sample(q.x,q.z)+up;
            q.y=max(q.y,old.y-stride*.778f);
            p[j]=q;
        }
        for(int j=n-1;j>0;j--)p[j].y=max(p[j].y,p[j+1].y-stride*.794f);
        for(int rep=0;rep<2;rep++)for(int j=1;j<n;j++)
            p[j].y=max(p[j].y,.416f*p[j].y+.292f*(p[j-1].y+p[j+1].y));
    }
    V centre(float u)const{
        float q=sat(u)*n;
        int i=min(n-1,int(q));float t=q-i,v=1-t;
        V a=p[max(0,i-1)],b=p[i],c=p[i+1],d=p[min(n,i+2)];
        return mix(b,c,sm(t))+.5f*t*v*((c-a)*v-(d-b)*t);
    }
    float rad(float u)const{
        float q=sat(u)*n;int i=min(n-1,int(q));
        return mix(r[i],r[i+1],q-i);
    }
};
}
