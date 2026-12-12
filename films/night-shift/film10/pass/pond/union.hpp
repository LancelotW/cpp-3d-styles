#pragma once
#include "hide.hpp"
namespace pond {
struct Vertex { V p,n; };
// On the macro animal a bare intersection between the root of a limb and
// the hide would catch a hard line of light. Lay the folds along the surface
// of the trunk, preserving the crease when the two surfaces turn away.
struct Creases {
    static constexpr int side=47,depth=side*side*side;
    static constexpr float step=.00385f;
    struct Link {Vertex v; int next;};
    std::vector<int> head;
    std::vector<Link> cells;
    V centre{};
    static int key(int x,int y,int z){return (z*side+y)*side+x;}
    V address(V p)const{return (p-centre)/step+V(side*.5f);}
    void torso(V owner,const std::vector<Vertex>& skin){
        centre=owner;head.assign(depth,-1);cells.reserve(skin.size()/2);
        for(auto pt:skin){
            V b=address(pt.p);int x=int(b.x),y=int(b.y),z=int(b.z);
            if(unsigned(x)>=side||unsigned(y)>=side||unsigned(z)>=side)continue;
            int k=key(x,y,z);cells.push_back({pt,head[k]});head[k]=int(cells.size())-1;
        }
    }
    float lay(Vertex& here,int part)const{
        V p=address(here.p);
        int x=int(p.x),y=int(p.y),z=int(p.z);
        if(x<1||y<1||z<1||x>=side-1||y>=side-1||z>=side-1||head.empty())return 0;
        float closest=step*step;
        V sum{};
        for(int k=z-1;k<=z+1;k++)for(int j=y-1;j<=y+1;j++)for(int i=x-1;i<=x+1;i++) {
            for(int q=head[key(i,j,k)];q>=0;q=cells[q].next){
                const Vertex& v=cells[q].v;
                V diff=v.p-here.p;float d2=dot(diff,diff);
                if(d2>=step*step)continue;
                closest=std::min(closest,d2);
                float weight=sq(1-d2/(step*step));
                sum+=v.n*(weight*weight);
            }
        }
        if(closest>=step*step||dot(sum,sum)<1.e-15f)return 0;
        V other=norm(sum);
        if(part==Brow||part==Gland)if(dot(other,here.n)<0)other=-other;
        float fold=pulse(-.79f,.28f,dot(here.n,other));
        float mixAmount=pulse(step,.00047f,sqrtf(closest))*fold;
        here.n=norm(mix(here.n,other,(part==Brow?.75f:.91f)*mixAmount));
        return mixAmount;
    }
};
}
