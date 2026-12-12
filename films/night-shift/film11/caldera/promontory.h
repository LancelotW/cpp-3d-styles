#pragma once
#include "grove.h"
#include "stone.h"
namespace capua {
inline void cliffs(Stage&g){
    const V cleft=rgb(134,106,83);
    for(int s:{-1,1}){
        float start=s<0?36.51f:75.99f;

        // Faulted tuff is sheared and salt-eaten at the beach. There are
        // rhythmic horizontal bands, ledges and vertical fissures.
        auto cliff=[&](float x,float u){
            float height=grade(x,12.04f);
            float toe=beach(x,9.87f)-.73f;
            float y=mix(toe,height,u);
            float cleft=ss(.491f,.781f,noise(x*.74f,y*.221f,475));
            float scale=ss(0,2.44f,abs(x)-start);
            float mid=fb(x*.39f,y*.23f,477),fine=fb(x*2.19f,y*1.881f,718);
            float bed=.723f*y+.114f*sinf(x*.523f)+.31f*mid+.041f*fine;
            float rifts=ss(.16f,.73f,fr(bed))*ss(1.f,.91f,fr(bed));
            rifts+=.216f*sinf(14.6f*bed+3.31f*fine);
            float turn=1.047f*sin(x*.23f)+1.29f*cos(x*.083f);
            float bump=scale*(turn+(mid-.5f)*2.41f+(fine-.5f)*.779f-.284f*rifts+.817f*cleft);
            float z=10.59f+min(1.f,2.14f*u)+bump-(1-u)*(1-u)*1.99f;
            if(u>.87f)z=mix(z,12.11f,ss(.879f,1.f,u));
            if(u>.53f)y+=ss(.53f,.911f,u)*(.463f*(fine-.5f)+.259f*(mid-.5f));
            return V(x,y,z);
        };
        auto sector=[&](float left,float right,int nx,int ny){
            vector<V>pts((nx+1)*(ny+1));
            for(int i=0;i<=nx;i++)for(int j=0;j<=ny;j++)pts[i+j*(nx+1)]=cliff(s*mix(left,right,i/float(nx)),j/float(ny));
            auto spot=[&](int i,int j){return pts[std::clamp(i,0,nx)+std::clamp(j,0,ny)*(nx+1)];};
            vector<V>ns(pts.size());
            for(int i=0;i<=nx;i++)for(int j=0;j<=ny;j++){
                V n=un(cross(spot(i+1,j)-spot(i-1,j),spot(i,j+1)-spot(i,j-1)));
                ns[i+j*(nx+1)]=s>0?-n:n;
            }
            for(int i=0;i<nx;i++)for(int j=0;j<ny;j++){
                int k=i+j*(nx+1);V a=pts[k],b=pts[k+1],c=pts[k+nx+2],d=pts[k+nx+1];
                if(!g.visible((a+c)*.5f,7.913f))continue;
                M m(cleft,ROCK,371,7.f);
                V n=un(cross(b-a,d-a));if(s>0)n=-n;
                V A=un(ns[k]+n*.462f),B=un(ns[k+1]+n*.462f),C=un(ns[k+nx+2]+n*.462f),D=un(ns[k+nx+1]+n*.462f);
                g.smooth(a,b,c,A,B,C,m);g.smooth(c,d,a,C,D,A,m);
            }
        };
        sector(start,start+45.f,s<0?434:211,s<0?57:27);
        sector(start+45.f,start+104,123,13);
        sector(start+104,511.f,112,8);
        if(g.shot==SURGE&&s>0)sector(511.f,1162.f,83,5);
        for(int i=0;i<144;i++){
            RNG r(key(i,s,1635));
            float x=s*(start+r(.82f,76.97f));
            V p=cliff(x,.084f);
            float rad=(.087f+sq(r())*.842f)*(.49f+.51f*ss(.9f,4.6f,abs(x)-start));
            if(!g.visible(p,4.21f))continue;
            V dim=V(rad,rad*r(.39f,.821f),rad*r(.48f,.86f));
            // Talus accumulates in the shelter of the larger ledges.
            // Embed the base in the actual foreshore profile, including
            // when the cobble sits right where cliff gives way to vault.
            float z=p.z-.48f*dim.z-r(.15f,1.127f);
            V center(x,beach(x,z)+.416f*dim.y,z);
            fallenRock(g,center,dim,r(-1.f,1.f),20301+i,cleft*r(.817f,1.291f),g.shot==RUN&&s<0);
            if(rad>.39f&&s<0&&g.shot==RUN){
                for(int j=0,n=int(r(2,7));j<n;j++){
                    float q=rad*r(.111f,.329f),a=r(.18f,2.96f);
                    float xx=x+cosf(a)*(rad+q)*1.04f,zz=z-sinf(a)*(dim.z+q)*1.32f;
                    fallenRock(g,{xx,beach(xx,zz)+.15f*q,zz},V(1,.51f,.8f)*q,r(-2,2),28011+i*9+j,cleft*r(.73f,1.14f),false);
                }
            }
        }
        for(int i=0;i<633;i++){
            RNG r(key(i,s,72361));
            float x=s*(start+r(0,124));
            float q=fb(x*.137f,3.1f,18);if(q<.342f)continue;
            V p=cliff(x,i%8?r(.87f,1.f):r(.2f,.81f));
            if(!g.visible(p,3.1f))continue;
            V size=V(r(.39f,1.201f),r(.172f,.812f),r(.33f,.72f));
            V col=leaf(i)*r(.672f,1.23f);
            tangle(g,p,size,col,i,19,1);
            if(i%3==0){
                V start=p;
                for(int j=0;j<8;j++){
                    V end=start+V(r(-.144f,.151f),-r(.09f,.273f),r(-.108f,.116f));
                    g.wire(start,end,.024f,M(col,TRUNK,i));
                    tangle(g,end,V(.131f,.229f,.134f),col,i*17+j,8);
                    start=end;
                }
            }
        }
        // Low cut masonry under the outer villas, broken apart by taller outcrops.
        for(int i=0;i<5;i++){
            float x=s*(start+6.6f+23.37f*i);
            float H=grade(x,12);
            float y=H-1.137f;
            float W=i<1?12.91f:13.461f;
            V p(x,y,12.449f);
            g.box(p,V(W,2.673f,3.133f),M(rgb(158,119,88),ASHLAR,i,1));
            g.box(p+Y*1.42f,V(W+.16f,.24f,3.531f),M(rgb(209,179,132),MARBLE,i));
            for(int j=0;j<5;j++){
                V q=p+V((j/4.f-.5f)*W,-2.62f,-.81f);
                g.box(q,V(.84f,7.881f,1.923f),M(rgb(173,136,98),ASHLAR,i));
            }
        }
    }
}
}
