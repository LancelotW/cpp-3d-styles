#pragma once
#include "boatwork.h"

namespace littoral {
inline void deckGrain(Texel&t){
    timber(t);
    float u=t.u,v=t.v;
    float silver=fb(u*1.04f,v*5.47f,t.m.seed+35);
    float stripe=fb(u*1.94f,v*53.61f,t.m.seed-74);
    float fibre=noise(u*7.22f,v*314.f+stripe*1.78f,t.m.seed-110);
    float groove=ss(.64f,.887f,stripe*.77f+fibre*.23f);
    float stain=ss(.53f,.76f,silver);
    t.c*=1.026f-.26f*stain-.41f*groove+.19f*(fibre-.5f);
    t.c=mix(t.c,rgb(145,123,96),.291f*ss(.174f,.57f,silver));
    t.rough=.683f-.141f*silver;
    t.n+=V(stripe-.5f,fibre-.5f,silver-.5f)*.053f;
}
inline void claySlip(Texel&t){
    float u=t.u,v=t.v;
    float age=fb(u*6.94f,v*2.21f,t.m.seed+616);
    float ring=.5f+.5f*cosf(799.f*v+age*2.19f);
    float dark=ss(.471f,.83f,age);
    float slip=ss(.029f,.011f,abs(v-.703f))*ss(.46f,.71f,age);
    t.c*=1.f-.31f*dark+.087f*ring*ss(.016f,.002f,t.pixel);
    t.c=mix(t.c,t.c*V(.52f,.363f,.285f),slip*.82f);
    t.rough=.629f-.128f*age;
    t.n+=V(.023f*ring,.071f*(ring-.5f),.021f*age);
}

struct Stores:Boatyard{
    using Boatyard::Boatyard;
    float deckY(float x,float q)const{
        return rail*(.824f+.232f*(q-.443f)+.208f*q*q)-.018f*x*x;
    }
    void apron(){
        if(b.rig!=SQUARE&&b.rig!=LENS)return;
        if(b.rig!=LENS&&b.id!=21&&b.id!=2){
            for(int i=0;i<7;i++){
                float q=.518f+.0671f*i;
                plank({0,deckY(0,q),.5f*L*q},X*(b.beam(q)*1.896f),Y*.071f,Z*(.0335f*L),oak);
            }
            return;
        }
        // Narrow fore-and-aft planks taper into the stem. The seams, oak
        // plugs and bevelled inner coaming all follow the deck camber.
        int n=quality==2?16:10;
        float width=.838f*B/n;
        V dark=rgb(50,36,25);
        int nz=b.rig==LENS?21:9;
        float gap=.0033f;
        for(int i=0;i<n;i++){
            float a=width*(i-.5f*n),d=a+width-gap;
            int id=7101+i*17;
            float var=.786f+.41f*h(i,116);
            M wood(rgb(124,83,50)*var,PLANK,id,0,0,deckGrain);
            auto point=[&](float x,float q){
                float edge=max(.018f,b.beam(q)-.058f);
                x=clip(x,-edge,edge);
                return V(x,deckY(x,q)+.004f*(var-1),.5f*L*q);
            };
            float start=.497f;
            for(int j=0;j<nz;j++){
                float t=mix(start,.994f,j/float(nz)),u=mix(start,.994f,(j+1.f)/nz);
                V A=point(a,t),B=point(d,t),C=point(d,u),D=point(a,u);
                if(B.x-A.x<.0001f)continue;
                g.quadUV(P(A),P(D),P(C),P(B),wood,A.z,A.x,D.z-A.z,B.x-A.x);
                g.quad(P(A),P(D),P(D-Y*.047f),P(A-Y*.047f),M(dark,PLANK,id));
                g.quad(P(B),P(C),P(C-Y*.047f),P(B-Y*.047f),M(dark,PLANK,id+3));
                if(!j)g.quad(P(A),P(B),P(B-Y*.086f),P(A-Y*.086f),oak);
                if(b.rig==LENS&&j%5==1&&B.x-A.x>.082f){
                    V p=mix(A,B,.386f)+Z*(.049f+h(i,j)*.029f);
                    rod(p-Y*.003f,p+Y*.007f,.013f,line,7);
                }
            }
        }
        for(int i=0;i<nz;i++){
            float t=mix(.497f,.994f,i/float(nz)),u=mix(.497f,.994f,(i+1.f)/nz);
            V a={b.beam(t)-.042f,deckY(0,t)-.104f,.5f*L*t};
            V d={b.beam(u)-.042f,deckY(0,u)-.104f,.5f*L*u};
            g.quad(P(a),P(d),P(-d.x,d.y,d.z),P(-a.x,a.y,a.z),M(dark,PLANK,847));
        }
        float y=deckY(0,.499f),z=.25f*L;
        plank({0,y+.036f,z},X*(b.beam(.5f)*1.923f),Y*.142f,Z*.118f,oak);
        if(b.rig!=LENS)return;
        // Woven working lines, one slack loop left over the lip of the
        // hatch. The quoit is weighted by its last turn.
        float q=.665f;
        coil({-.391f,deckY(-.391f,q)+.028f,L*q*.5f},Z,X,.364f,.032f,6);
        float r=.652f;
        coil({.411f,deckY(.411f,r)+.014f,L*r*.5f},Z,X,.28f,.029f,5);
        twine([&](float u){
            float x=-.265f-.32f*sinf(6.7f*u+.21f);
            float z=mix(.648f,.394f,u);
            float y=deckY(x,z)+.027f+.31f*gaussian((z-.50f)*23.f)-.318f*ss(.483f,.409f,z);
            return V(x,y,z*L*.5f);
        },42,.034f,hemp,true);
    }
    void amphora(V p,float size,int seed,bool open){
        if(b.rig!=LENS){
            float r=.194f*size;
            M clay(mix(rgb(147,77,44),rgb(209,137,82),.29f+.52f*h(seed,72)),POTTERY,seed+441);
            rod(p,p+Y*(.61f*size),.047f*size,clay,7,r);
            rod(p+Y*(.61f*size),p+Y*(.798f*size),r,clay,7,r*.42f);
            rod(p+Y*(.798f*size),p+Y*(.962f*size),r*.42f,clay,7,r*.34f);
            rod(p+Y*(.962f*size),p+Y*size,r*.451f,clay,7);
            return;
        }
        // Radius up and over the rolled lip, then down inside the neck.
        static constexpr float profile[][2]={
            {.029f,0},{.053f,.083f},{.127f,.251f},{.181f,.491f},
            {.186f,.585f},{.175f,.652f},{.149f,.69f},{.094f,.729f},
            {.069f,.758f},{.061f,.798f},{.059f,.90f},{.061f,.945f},
            {.077f,.953f},{.079f,.963f},{.076f,.982f},{.066f,.992f},
            {.057f,.994f},{.05f,.985f},{.048f,.962f},{.047f,.841f},{.054f,.741f}
        };
        M clay(mix(rgb(155,77,47),rgb(222,148,88),.29f+.67f*h(seed,72)),POTTERY,seed+441,0,0,claySlip);
        M inside(rgb(71,40,25),POTTERY,seed+187);
        float lean=(h(seed,116)-.5f)*.122f;
        float tilt=(h(seed,261)-.5f)*.151f;
        float spin=(h(seed,481)-.5f)*1.93f;
        V axis=un(V(lean,1,tilt));
        V along=un(X*cosf(spin)+Z*sinf(spin)-axis*(lean*cosf(spin)+tilt*sinf(spin)));
        V across=un(cross(along,axis));
        along=un(cross(axis,across));
        auto set=[&](V q){
            return p+(along*q.x+axis*q.y+across*q.z)*size;
        };
        constexpr int n=19,rows=int(sizeof(profile)/sizeof(profile[0]));
        array<PN,n+1> prev{};
        for(int j=0;j<rows;j++){
            float r=profile[j][0],y=profile[j][1];
            int l=max(0,j-1),u=min(rows-1,j+1);
            float dr=profile[u][0]-profile[l][0],dy=profile[u][1]-profile[l][1];
            PN old,upper;
            for(int i=0;i<=n;i++){
                float a=TAU*i/n,rx=cosf(a),rz=sinf(a);
                V nr=un(D((along*rx+across*rz)*dy-axis*dr));
                float m=r*(1.f+.016f*cosf(2*a+seed)+.008f*cosf(5*a+4*y));
                V point=set({rx*m,y+.0015f*cosf(3.1f*a+seed),rz*m});
                PN now{P(point),nr,i/float(n),y};
                if(i>0&&j>0){
                    M mat=j>=18?inside:clay;
                    g.facet(old,prev[i],now,mat);g.facet(old,now,upper,mat);
                }
                old=prev[i];prev[i]=now;upper=now;
            }
        }
        rod(set({0,.73f,0}),set({0,.746f,0}),.064f*size,inside,13);
        if(!open){
            M cork(rgb(111,77,45),WOOD,seed+957);
            rod(set({0,.91f,0}),set({0,.989f,0}),.047f*size,cork,13,.051f*size);
            rod(set({0,.989f,0}),set({0,.997f,0}),.051f*size,cork,13,.048f*size);
        }
        for(int sign:{-1,1}){
            auto bend=[&](float u){
                float v=1-u;
                V a(.141f,.681f,0),d(.163f,.822f,0),e(.133f,.935f,0),f(.052f,.936f,0);
                V q=a*(v*v*v)+d*(3*v*v*u)+e*(3*v*u*u)+f*(u*u*u);
                q.x*=sign;
                return set(q);
            };
            V a=bend(0);for(int i=1;i<=12;i++){
                V d=bend(i/12.f);
                rod(a,d,.0212f*size,clay,7,.0212f*size,false);
                a=d;
            }
        }
    }
    void store(){
        float y=rail*.451f;
        if(quality<1)return;
        if(b.rig==LENS){
            // Mouths remain just above the coaming. The supporting rack
            // holds the amphorae around their shoulders.
            for(int j=-1;j<=1;j++)for(int i=0;i<2;i++){
                int k=i+2*j+491;
                V p(j*.416f-.176f+.057f*i,y-.014f+.041f*h(k),L*.172f+.399f*i+.05f*h(k,18));
                amphora(p,.844f+.207f*h(k,30),k,j<1&&i==1);
            }
            plank({-.185f,y+.429f,L*.148f},X*1.293f,Y*.105f,Z*.084f,oak);
            for(int i=-1;i<=1;i++){
                V p(i*.405f-.149f,y+.44f,L*.149f);
                cord(p,p+Z*.814f,.029f,.016f,hemp,0,5,true);
            }
        }else{
            for(int j=-1;j<=1;j++)for(int i=0;i<3;i++){
                V p(X*(j*.372f)+Y*y+Z*(L*.179f+.39f*i));
                amphora(p,.747f+.214f*h(j,i,b.id),j+i*7,i==2);
            }
        }
    }
};
}
