#pragma once
#include "bivalve.h"
#include "nursery.h"
namespace reef {
// All residents begin on a barycentric point of the actual weathered
// mesh. The direction of the light never determines where one attaches.
// x follows a tangent in the prevailing current, z sits across it, n
// points into the water. One colony can include several generations.
struct Berth{
    V p,n,x,z;
    int id,quality;
    float age,food,variety,scale;
    V onto(float a,float b,float c=0)const{return p+x*a+z*b+n*c;}
    Berth near(float u,float v,float down,int key)const{
        auto a=*this;a.p=onto(u,v,-down);a.id=key;return a;
    }
};
inline Mat chalkCap(V color,int id){return Mat(color,.137f,code(mat,id),.61f,.179f);}
inline void shield(Scene&s,const Berth&a,float radius,int id){
    V o=a.p,n=a.n;
    float f=.507f+.351f*h(id,648),hgt=.283f+.37f*h(id,713);
    float spin=h(id,156)*TAU;
    V X0=revolve(a.x,a.z,spin),Z0=revolve(a.z,-a.x,spin);
    V peak=o+n*(hgt*radius)-X0*(.439f*radius)-Z0*(radius*.117f);
    V colour=mix(rgb(105,87,64),rgb(199,186,162),.086f+.915f*h(id,18));
    int count=a.quality>=3?13:a.quality==2?8:6;
    Mat m(colour,.341f,code(limpet,id),.394f,.138f);
    Mat edge(mix(colour,rgb(238,218,175),.194f),.232f,code(lip,id),.461f);
    Vertex prev0,prev1,top{peak,n,V(0)};
    for(int i=0;i<=count;i++){
        int k=i%count;
        float u=TAU*k/count,x=cosf(u),y=sinf(u);
        float wear=.917f+.139f*h(id,k,73);
        V radial=X0*x+Z0*(y*f);
        V d=un(X0*(x+.137f)+Z0*(y/f));
        V q=o+radial*(radius*wear)-n*(radius*.063f);
        V c=mix(q,peak,.28f)+n*(radius*.083f);
        V B=un(n*.573f+d*.732f),D=un(n*.717f+d*.481f);
        Vertex l{q,B,V(x,y,1.f)},b{c,D,V(.71f*x,.71f*y,.74f)};
        if(i){
            if(a.quality>=2){smoothPatch(s,prev0,l,b,prev1,edge);s.triangle(prev1,b,top,m);}
            else s.triangle(prev0,l,top,m);
        }
        prev0=l;prev1=b;
    }
}
// A pair seated nearly end-on in a crevice. Much smaller and darker
// than the bivalves in the enriched mud.
inline void wedge(Scene&s,const Berth&a,RNG&r,int id){
    float f=r(.0023f,.0053f)*a.scale;
    float b=r(0,TAU);
    V T=revolve(a.x,a.z,b),side=un(cross(T,a.n));
    V axis=un(a.n*r(.319f,.923f)+T);
    V W=un(cross(axis,side));
    V centre=a.p+axis*(f*.56f)+a.n*(f*.117f);
    Valve spec{centre,axis,side,W,f,r(.331f,.558f),r(.212f,.387f),r(.003f,.021f),id,false,false,true};
    V tint=mix(rgb(68,54,37),rgb(180,155,114),.77f*r());
    if(r.test(.196f))tint=mix(tint,rgb(174,185,173),.673f);
    valves(s,spec,a.quality>=3?2:a.quality>=2?1:0,tint);
}
inline void cloak(Scene&s,const Berth&a,RNG&r){
    // Irregular limpet clusters spreading across the sides of the shafts.
    // The foot sits below the rim so that shell and bone meet even on a
    // smooth convexity.
    int count=1+(r.test(.481f)?r.i(4):0);
    float bearing=r(0,TAU),radius=r(.00241f,.0073f);
    for(int i=0;i<count;i++){
        float t=i*2.31f+bearing;
        float W=i?radius*(.71f+.441f*i):0;
        float size=radius*(i?r(.39f,.87f):1.f);
        int id=a.id+i*337;
        Berth b=a.near(W*cosf(t),W*sinf(t),i?W*W*7.6f:.00011f,id);
        if(i==0||r.test(.427f))shield(s,b,size,id);
        else wedge(s,b,r,id);
    }
}
inline void hair(Scene&s,V a,V b,V c,V side,float thick,Mat ink,float tip=.037f){
    // Feather the far end and give the middle a second facet for grazing
    // light. Contact is continuously attached at the proximal control point.
    V t=un(c-a),d=axial(side,t);
    V e=un(cross(d,t));
    V q=un(e+d*.361f),w=un(e-d*.361f);
    V u=d*thick,v=u*.817f;
    s.quad(a-u,a+u,b+v,b-v,w,q,q,w,ink);
    V h=u*tip;
    s.quad(b-v,b+v,c+h,c-h,w,q,q,w,ink);
}
inline void curd(Scene&s,const Berth&a,RNG&r){
    // Tufted flocculent mats form creamy, occasionally ochre or faintly
    // pink lobes. Their upper surfaces billow a little in flowing water.
    int id=a.id;
    float hue=r(),tone=r(),phase=TAU*r();
    V milk=mix(rgb(158,154,128),rgb(235,224,189),tone);
    V tint=mix(milk,rgb(208,171,90),ss(.67f,.93f,hue)*.741f);
    if(hue<.17f)tint=mix(milk,rgb(194,128,100),.54f);
    float length=r(.0051f,.0161f)*a.scale;
    float wide=length*r(.377f,.813f);
    float depth=wide*r(.151f,.436f);
    int sides=a.quality>=3?11:a.quality>=2?8:6;
    V l=revolve(a.x,a.z,phase),k=revolve(a.z,-a.x,phase);
    V centre=a.p+a.n*depth;
    V drift=flow(s.s,a.p);
    V breeze=drift-a.n*dot(drift,a.n);
    float wave=sinf(1.16f*s.s+phase+dot(a.p,V(6.47f,.137f,-2.14f)));
    centre+=breeze*(depth*(.16f+.127f*wave));
    Mat m=chalkCap(tint,id),hem=chalkCap(tint*.754f,id+1);
    Vertex last,second,hub{centre,a.n,V(0)};
    for(int j=0;j<=sides;j++){
        int index=j%sides;
        float u=TAU*index/sides,x=cosf(u),y=sinf(u);
        float f=.824f+.344f*h(id,index,77)+.154f*cosf(3*u+phase)+.067f*sinf(4*u-phase);
        V d=un(l*x+k*y);
        float c=f*length*x,b=f*wide*y;
        float clamp=.000157f+std::min(.0031f,(c*c+b*b)*7.24f);
        V p=a.p+l*c+k*b-a.n*clamp;
        V fold=mix(p,centre,.316f)+a.n*(depth*(.221f+.23f*h(index,id,163)));
        Vertex out{p,un(a.n*.41f+d*.873f),V(x,y,1.f)};
        Vertex under{fold,un(a.n+d*.54f),V(x*.657f,y*.657f,.657f)};
        if(j){
            if(a.quality>1){
                smoothPatch(s,last,out,under,second,hem);
                s.triangle(second,under,hub,m);
            }else s.triangle(last,out,hub,m);
        }
        last=out;second=under;
    }
    if(a.quality<1||!r.test(.683f))return;
    int stalk=a.quality>=3?6+r.i(9):a.quality==2?3+r.i(6):2+r.i(3);
    Mat threads=Mat(mix(tint,rgb(234,222,203),.33f),.207f,code(fibre,id),.52f,.51f);
    for(int i=0;i<stalk;i++){
        float u=r(-.73f,.73f),v=r(-.46f,.46f);
        V offset=l*(length*u)+k*(wide*v);
        V p=a.p+offset-a.n*(.00021f+7.f*len2(offset));
        float rise=depth+r(.0014f,.0071f),reach=r(.0028f,.0147f);
        float splay=r(-.451f,.481f);
        V advect=breeze*reach+r(-.006f,.0046f)*a.z;
        V q=p+a.n*rise+advect*(.661f+.188f*wave)+a.z*(splay*reach);
        V b=mix(p,q,.417f)+a.n*(rise*.287f)-advect*.164f;
        hair(s,p,b,q,revolve(l,k,r(0,TAU)),r(.00017f,.00051f),threads);
    }
}
// Small attached worms and tubeworms. Some of the older tubes are bare.
// A living mouth has a darker centre, a frilled flange and one or two
// sets of fine pink or pale palps on the upstream side.
inline void reed(Scene&s,const Berth&a,RNG&r,V drift,V pigment,float width,float length,int id){
    float theta=r(0,TAU);
    V T=revolve(a.x,a.z,theta),L=un(cross(a.n,T));
    float k=.611f+.283f*dot(drift,T),reach=length*r(.36f,.871f);
    float phase=dot(a.p,V(5.163f,-5.431f,2.361f))+.17f*theta+.653f*s.s;
    V axis=un(a.n*r(.69f,1.41f)+T*r(.03f,.646f)+drift*.119f);
    V base=a.p-a.n*(width*1.09f);
    V end=a.p+axis*length+T*(.083f*length);
    V mid=mix(base,end,.498f)+T*(.203f*length)-L*(.143f*length);
    float r1=width*r(.63f,.928f);
    Mat wall(pigment,.22f,code(paleTube,id),.451f,.257f);
    Mat older(pigment*.64f,.19f,code(paleTube,id+5),.513f,.11f);
    Mat lip0(mix(pigment,rgb(247,233,204),.72f),.33f,code(lip,id),.369f,.264f);
    int sides=a.quality>=3?7:a.quality>=2?5:3;
    // Parallel transport around the elbow, so the sheaths do not part.
    V t=un(end-mid),U=axial(L,t),V0=un(cross(t,U));
    V prev;
    for(int i=0;i<=sides;i++){
        float ang=TAU*(i%sides)/sides;
        V n=revolve(U,V0,ang);
        if(i){
            if(a.quality>=2){
                int steps=a.quality>=3?6:3;
                V corner0=base+prev*width,corner1=base+n*width;
                for(int j=1;j<=steps;j++){
                    float f=j/float(steps);
                    float r0=mix(width,r1,ss(.01f,.72f,f));
                    r0*=1.f+.069f*sin(3.f*PI*f);
                    V centre=mix(mix(base,mid,f),mix(mid,end,f),f);
                    V q0=centre+prev*r0,q1=centre+n*r0;
                    s.quad(corner0,corner1,q1,q0,prev,n,n,prev,j==1?older:wall);
                    corner0=q0;corner1=q1;
                }
                V a1=end+n*r1*1.213f+t*width*.496f;
                V b1=end+prev*r1*1.213f+t*width*.496f;
                s.quad(end+prev*r1,end+n*r1,a1,b1,prev,n,n,prev,lip0);
                V throat=end+t*(width*.146f);
                s.tri(a1,b1,throat,t,t,t,Mat(rgb(84,59,48),.117f,code(pit,id),.791f));
            }else s.quad(base+prev*width,base+n*width,end+n*r1,end+prev*r1,prev,n,n,prev,wall);
        }
        prev=n;
    }
    if(!r.test(.63f)||!a.quality)return;
    int count=a.quality>=3?7+r.i(11):a.quality==2?4+r.i(7):3+r.i(4);
    float open=.343f+.181f*cosf(phase*1.47f+id*.0023f);
    V red=mix(rgb(185,84,57),rgb(227,196,146),r());
    V ivory=mix(rgb(156,123,82),rgb(232,211,181),r(.243f,.981f));
    Mat current(r.test(.271f)?red:ivory,.247f,code(bristle,id),.396f,.591f);
    for(int j=0;j<count;j++){
        float angle=TAU*j/count+.291f*sinf(3.f*theta);
        V ray=revolve(U,V0,angle);
        V lateral=un(cross(t,ray));
        float bend=(.77f+.18f*cosf(phase+angle))*reach;
        V p=end+ray*(width*.416f);
        V arm=t*(r(.47f,1.f)*reach)+ray*(open*bend)+drift*(bend*k);
        V q=p+arm;
        V bow=ray*reach*(.19f+.176f*cosf(2.14f*phase+angle))+
            t*(.116f*reach)-drift*(.167f*reach);
        V b=mix(p,q,.54f)+bow;
        float h1=width*r(.117f,.284f);
        hair(s,p,b,q,lateral,h1,current);
        if(a.quality>=3&&r.test(.711f)){
            for(int off:{-1,1})for(int l=0;l<4;l++){
                float f=.196f+l*.183f;
                V start=mix(p,q,f)+bow*(1.f-abs(2*f-1.f));
                V c=start+(lateral*float(off)*.921f+t*.693f)*(width*(.667f+.448f*h(l,j,id)));
                seta(s,start,c,ray,h1*.243f,current);
            }
        }
    }
}
inline void meadowEdge(Scene&s,const Berth&a,RNG&r){
    int n=a.quality>1?1+r.i(4):1+r.i(2);
    V drift=flow(s.s,a.p);
    V wall=mix(rgb(129,100,62),rgb(215,198,159),r(.229f,1.f));
    float width0=r(.000697f,.00204f);
    float length0=r(.0051f,.027f);
    for(int j=0;j<n;j++){
        int id=a.id+27*j;
        float u=j*2.399963f,f=sqrtf(float(j))*.00243f;
        Berth b=a.near(cosf(u)*f,sinf(u)*f,.00013f+f*f*9.f,id);
        reed(s,b,r,drift,wall,width0*r(.693f,1.06f),length0*r(.486f,1.13f),id);
    }
}
inline void youngTube(Scene&s,const Berth&a,RNG&r){
    // Outliers of the same vermilion garden are uncommon. The matched
    // 219 large adults occupy a protected measured area on arch #8.
    int count=1+r.i(5);
    for(int j=0;j<count;j++){
        float angle=TAU*r(),d=j?.0012f+r()*.0036f:0.f;
        V p=a.p+a.x*(d*cosf(angle))+a.z*(d*sinf(angle))-a.n*(.00008f+8.5f*d*d);
        Seat mark{p,a.n,a.x,a.z,true,0.f};
        rib_garden::Plant recruit{r(-2,2),r(-2,2),r(1.44f,3.99f),r(.461f,.812f),r(2.511f,6.711f),angle,r(.019f,.867f),a.id+j};
        tube(s,mark,recruit,false);
    }
}
}
