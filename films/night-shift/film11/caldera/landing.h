#pragma once
#include "trades.h"
namespace capua {
// Beach gear and maintenance. The empty stands, half-mended nets,
// stopped-up wine and oil jars and loose sheets have no implied owner.
inline V strandPoint(float x,float z){
    return V(x,beach(x,z),z);
}
inline void groundRing(Stage&g,V p,float radius,int turns,int id,V tilt=V(0,.141f,1)){
    RNG r(key(id,31));
    V a=un(tilt);
    M cord(rgb(143,114,72),ROPE,id);
    int count=16*turns;
    V q=p+X*radius;
    for(int n=1;n<=count;n++){
        float u=n/float(count),ang=TAU*u*turns;
        float radius0=radius*(1.f-.359f*u+.11f*sinf(ang*.691f+1.89f*u)+.057f*cosf(3.f*ang));
        V v=p+(X*cosf(ang)+a*sinf(ang)*.869f)*radius0+Y*(.091f*u+.0087f*cosf(4*ang+u*2.49f));
        g.wire(q,v,r(.024f,.038f),cord);q=v;
    }
    g.foot(p,radius*.784f,.559f);
}
inline void transportJar(Stage&g,V p,int id,float size,float angle,bool fallen=false){
    V lean=horizon(angle);
    V d=un((fallen?lean*1.21f+Y*.207f:Y+lean*.083f));
    V u=un(cross(Y,d)),v=cross(u,d);
    float slip0=h(id,914);
    M pot(mix(rgb(176,108,67),rgb(211,155,107),slip0)*(.79f+.157f*h(id,87)),POTTERY,id);
    M soot(rgb(49,31,23),INTERIOR,id);
    struct Ring{float h,r;};
    Ring rings[]={{0,.053f},{.084f,.116f},{.231f,.18f},{.569f,.205f},{.674f,.177f},
                  {.713f,.087f},{.904f,.083f},{.944f,.112f},{.981f,.103f},{.97f,.061f}};
    V base=p+d*(fallen?.021f:-.033f)+Y*(fallen?.117f*size:0);
    for(int j=0;j<9;j++){
        Ring a=rings[j],b=rings[j+1];
        M coat=pot;
        if(j==0||j==7)coat.c*=.693f;
        g.cyl(base+d*(size*a.h),base+d*(size*b.h),a.r*size,coat,8,b.r*size,false);
    }
    V cap=base+d*(.951f*size);
    g.cyl(cap,cap+d*(.043f*size),.073f*size,h(id,93)>.64f?soot:M(rgb(114,77,51),WOOD,id),7);
    for(int sign:{-1,1}){
        V top=base+(d*.885f+v*(.078f*sign))*size;
        V out=top+(v*(.127f*sign)-d*.054f)*size;
        V low=base+(d*.659f+v*(.18f*sign))*size;
        for(auto q:{pair<V,V>{top,out},pair<V,V>{out,low}})g.cyl(q.first,q.second,.026f*size,pot,5);
    }
    g.foot(p+d*(fallen?.319f*size:0),.238f*size,.9f,.238f*size);
}
inline void loomNet(Stage&g,V p,V q,V down,int seed,bool sand,bool heavy=false){
    RNG r(key(seed,274));
    float length=len(q-p),height=len(down);
    int cols=std::clamp(int(length/.129f),9,54),rows=std::clamp(int(height/.15f),5,19);
    float a=h(seed,51)*TAU;
    float wind=gale(g);
    M rope(rgb(148,117,79),ROPE,seed),cork(rgb(178,113,56),WOOD,seed);
    M waste(rgb(71,61,44),ROPE,seed+61);
    V normal=un(cross(q-p,down));
    auto position=[&](float x,float y){
        float sag=4*x*(1.f-x),arc=4*y*(1-y);
        float gathering=.572f+.267f*sinf(3.317f*x+a)+.182f*sinf(7.f*x-a);
        V A=mix(p,q,x)+down*(y*(.673f+.48f*gathering));
        A-=Y*(sag*(.143f+.083f*length)+.31f*y*sq(sinf(x*7.84f+a*.93f)));
        A+=normal*(.216f*arc+.217f*wind*sag*arc+.131f*y*sinf(x*29.f+1.53f*y+a));
        float snarl=sin(x*6.713f-2.47f*g.s+3.14f*y+a);
        A+=normal*(.111f*wind*snarl*arc);
        A.y=max(A.y,sand?beach(A.x,A.z)+.021f:1.805f);
        return A;
    };
    for(int j=0;j<=rows;j++){
        for(int i=0;i<=cols;i++){
            float u=float(i)/cols,v=float(j)/rows;
            V at=position(u,v);
            if(i<cols&&(j==0||j==rows)){
                V next=position((i+1.f)/cols,v);
                g.wire(at,next,j==0?.0237f:.0167f,rope);
                if(j==0&&i%3==1)g.cyl(at,mix(at,next,.786f),.039f,cork,6,.034f);
            }
            if(j==rows)continue;
            if(i==0||i==cols)g.wire(at,position(u,(j+1.f)/rows),.023f,rope);
            if(i==cols)continue;
            V a=position((i+1.f)/cols,v),b=position(u,(j+1.f)/rows),c=position((i+1.f)/cols,(j+1.f)/rows);
            if(j>=rows-3&&r.test(.11f))continue;
            float hue=r(.58f,1.256f);
            M line(r.test(.72f)?rope.c*hue:waste.c,ROPE,seed+i*17);
            float twine=r(.007f,.0147f)*(heavy?1.45f:1.f);
            g.wire(at,c,twine,line);g.wire(a,b,twine,line);
        }
    }
}
inline void rack(Stage&g,Plane p,int seed,bool draped){
    M wood(timber(seed),WOOD,seed);
    M ferrule(rgb(82,68,55),IRON,seed);
    V crossbar=p.at(0,1.097f,.124f);
    for(int i:{-1,1}){
        for(int j:{-1,1}){
            V a=p.at(i*.776f,0,j*.386f),b=p.at(i*.736f,1.317f,-j*.061f);
            beam(g,a,b,.086f,.082f,wood,p.d);g.foot(a,.139f,.91f);
        }
        V top=p.at(i*.741f,1.111f);
        g.cyl(top-p.d*.253f,top+p.d*.261f,.093f,wood,7);
        g.rim(top,p.r,Y,.153f,.023f,ferrule,11);
    }
    g.cyl(crossbar-p.r*.983f,crossbar+p.r*1.07f,.069f,wood,7);
    if(draped)loomNet(g,crossbar-p.r*.939f,crossbar+p.r*.819f,-Y*1.411f-p.d*.148f,seed,false,true);
    for(int i=0;i<2;i++){
        V heel=p.at((i-.37f)*.479f,.007f,-.53f),grip=p.at(i*.837f-.7f,2.81f,.53f);
        V barrel=mix(heel,grip,.307f);
        g.cyl(barrel,grip,.031f,wood,8,.023f);
        V across=p.r*.121f;
        V shoulder=mix(heel,barrel,.77f);
        g.quad(heel-across*.84f,heel+across*.77f,shoulder+across,shoulder-across,wood);
        g.tri(shoulder-across,shoulder+across,barrel,wood);
    }
}
inline void crate(Stage&g,Plane L,float W,float D,float H,int id,bool cover=true){
    M dark(rgb(68,49,33),INTERIOR,id);
    L.block(g,0,H*.464f,0,W-.029f,H*.89f,D-.021f,dark);
    for(int j=0;j<4;j++){
        M m(timber(j+id)*(.84f+.39f*h(j,id)),PLANK,id+j);
        for(float s:{-.5f,.5f}){
            L.block(g,0,(j+.5f)*H/4,s*D,W,.231f*H,.036f,m);
            L.block(g,s*W,(j+.5f)*H/4,0,.031f,.229f*H,D,m);
        }
    }
    M timber0(timber(id+233),WOOD,id);
    for(float a:{-.491f,.491f})for(float b:{-.49f,.49f})
        L.block(g,W*a,H*.5f,D*b,.064f,H+.014f,.061f,timber0);
    if(cover)for(int j=0;j<5;j++)L.block(g,0,H+.01f,D*((j+.5f)*.2f-.5f),W+.038f,.026f,.191f*D,M(timber(j+91)*1.138f,WOOD,j));
    V p=L.at(0,H*.5f,-.5f*D-.032f);
    beam(g,p-L.r*(.444f*W)-Y*(H*.38f),p+L.r*(.441f*W)+Y*(H*.37f),.078f,.035f,timber0,L.d);
    g.foot(L.p,.594f*max(D,W),.869f,.21f);
}
inline void caulking(Stage&g,Plane L,int seed){
    // The ribs of a light boat laid across a pair of trestles. Nothing is
    // implied about contents of any individual excavated chamber.
    M oak(timber(seed)*1.46f,WOOD,seed);
    M dark(timber(seed+1)*.763f,PITCH,seed);
    for(float a:{-.871f,.871f}){
        L.block(g,a,.164f,0,.137f,.371f,1.27f,oak);
        for(float sign:{-1,1}){
            V p=L.at(a,.111f,sign*.36f),q=L.at(a,.68f,sign*.591f);
            beam(g,p,q,.102f,.112f,oak);
            g.foot(p,.22f,.847f);
        }
    }
    auto at=[&](float s,float t){
        float side=s<0?-1:1;
        float bow=q4(s)*(.357f+.078f*side);
        float section=1.f-powf(abs(s),2.44f)*.91f;
        return L.at(s*1.923f,.372f+bow+.511f*t*t,.771f*section*t);
    };
    for(int i=0;i<17;i++){
        float s=(i-8)/8.f;
        V t0=at(s,-1);
        for(int k=1;k<=8;k++){V t1=at(s,k*.25f-1);beam(g,t0,t1,.049f,.048f,oak,L.r);t0=t1;}
        if(i>0){
            float last=s-.125f;
            for(float t:{-1.f,-.784f,-.174f,.0f,.441f,.852f,1.f}){
                beam(g,at(last,t),at(s,t),.057f,.094f,t<-.9f||t>.91f?dark:oak);
            }
        }
    }
}
inline void mooring(Stage&g,V p,float height,int id,bool bands=false){
    RNG r(key(id,68));
    M oak(timber(id),TRUNK,id),rope(rgb(138,105,65),ROPE,id);
    V tip=p+V(r(-.087f,.089f),height,r(-.086f,.149f));
    g.cyl(p-Y*.181f,tip,.099f,oak,8,.086f);
    if(bands)for(int i=0;i<3;i++)g.rim(tip-Y*(.098f+.025f*i),X,Z,.093f,.027f,rope,9);
    g.foot(p,.247f,.831f,.108f);
}
inline void shedContents(Stage&g,const Plane&L,int index){
    RNG r(key(index,134));
    M beam0(timber(index)*1.461f,WOOD,index);
    float floor=1.785f;
    float x=index<0?-1.f:1.f;
    // Wooden toe boards and a ladder are in front of the entrance,
    // the darker piles, jars and an upturned hull sit further inside.
    for(int i=0;i<4;i++){
        V p=L.at(x*(1.83f+.147f*r()),floor,r(.39f,2.611f));
        V q=p+V(r(-.154f,.148f),r(.78f,2.441f),r(.331f,1.406f));
        g.cyl(p,q,.075f,beam0,6,.057f);
    }
    if(index==-6||index==4){
        crate(g,Plane(L.at(.847f,floor,.111f),-.08f),1.091f,.71f,.623f,index+73);
        crate(g,Plane(L.at(.852f,floor+.662f,.099f),-.179f),.81f,.683f,.479f,index+26);
        rack(g,Plane(L.at(-.67f,floor,.341f),.11f),index*94,true);
    }else if(index==-5||index==3||index==6){
        for(int i=0;i<6;i++){
            V p=L.at(-1.243f+i*.518f,floor,r(-.276f,.11f));
            transportJar(g,p,index*60+i,r(.77f,1.179f),r(-PI,PI));
        }
        V a=L.at(-1.837f,4.27f,.19f),b=L.at(1.78f,3.964f,-.16f);
        g.cable(a,b,.337f,.034f,beam0,13);
        loomNet(g,a,b,-Y*1.47f-Z*.307f,index+302,false,true);
        groundRing(g,L.at(-1.636f,floor+.061f,-.27f),.479f,5,index,Z);
    }else if(index==-4||index==1){
        caulking(g,Plane(L.at(.09f,floor,.911f),-.061f),index+830);
        for(int i=0;i<5;i++){
            V p=L.at(1.931f-.021f*i,1.801f,.279f+.095f*i);
            g.cyl(p,p-Y*.021f+V(-.489f,3.317f,.317f),.046f,beam0,8,.031f);
        }
    }else if(index==-3||index==5){
        V a=L.at(-1.78f,4.019f,.387f),b=L.at(1.17f,3.053f,.331f);
        loomNet(g,a,b,-Y*1.94f-Z*.284f,index+101,false);
        V post=L.at(1.16f,1.798f,.37f);
        g.cyl(post,b+Y*.186f,.071f,beam0,6);
        crate(g,Plane(L.at(-1.516f,floor,-.13f),-.14f),1.02f,.636f,.826f,index+99);
    }else if(index==-2){
        rack(g,Plane(L.at(.17f,floor,.24f),-.12f),1092,false);
        groundRing(g,L.at(-1.771f,floor+.061f,-.28f),.44f,5,index,Z);
        transportJar(g,L.at(1.427f,floor,-.029f),9,.816f,.274f);
        transportJar(g,L.at(-1.247f,floor,-.173f),73,.932f,.58f,true);
    }
}
inline void fishingBeach(Stage&g){
    if(g.shot==TERRACE)return;
    struct Foot{float x,z,h;};
    Foot posts[]={{-47.3f,6.9f,.74f},{-45.42f,6.26f,.51f},{-36.2f,8.87f,.8f},
      {-32.23f,3.74f,.761f},{-30.48f,7.78f,1.84f},{-25.73f,8.72f,1.74f},
      {-16.16f,4.13f,.98f},{-11.42f,8.f,.531f},{-6.51f,6.23f,1.318f},
      {3.576f,8.3f,.79f},{7.16f,7.58f,.67f},{13.56f,5.91f,1.317f},
      {15.98f,8.4f,.994f},{28.97f,8.14f,.681f},{35.11f,7.414f,1.82f},
      {41.52f,6.71f,1.71f},{49.16f,8.14f,.576f}};
    M rope(rgb(147,124,83),ROPE,71),wood(timber(2),WOOD,53);
    auto post=[&](int i){auto &f=posts[i];return strandPoint(f.x,f.z)+Y*f.h;};
    for(int i=0;i<int(std::size(posts));i++){
        auto&f=posts[i];
        mooring(g,strandPoint(f.x,f.z),f.h,i,i%3);
        if(i==14||i==4)loomNet(g,post(i)-Y*.096f,post(i+1)-Y*.079f,-Y*1.41f-Z*.31f,158+i,true,true);
        if(i==2||i==8||i==12){
            V a=post(i)-Y*.14f,b=strandPoint(f.x+2.74f,f.z+1.637f);
            g.cable(a,b,.306f,.029f,rope);
            groundRing(g,b+Y*.043f,.341f,6,i);
        }
        if(i%3==0&&i<14)groundRing(g,strandPoint(f.x+.642f,f.z)+Y*.052f,.53f,6,i);
    }
    for(int i=0;i<5;i++){
        V p=strandPoint(-21.867f+.086f*i,6.483f+.241f*i);
        V q=strandPoint(-18.661f+.097f*i,7.112f+.179f*i);
        g.cyl(p+Y*.044f,q+Y*.057f,.084f,wood,7,.093f);
        g.foot(p,.18f,.91f);g.foot(q,.18f,.91f);
    }
    crate(g,Plane(strandPoint(-19.91f,7.09f)+Y*.153f,.18f),1.14f,.614f,.517f,941);
    transportJar(g,strandPoint(-32.67f,8.84f),33,.854f,.76f,true);
    for(int n=0;n<5;n++){
        V p=strandPoint(-17.94f+.412f*n,8.17f+.36f*sin(n*2.12f));
        transportJar(g,p,133+n,.761f+.149f*h(n,2),n*.844f,n==4);
    }
    V p=strandPoint(-12.41f,5.116f),q=strandPoint(-9.11f,5.33f);
    beam(g,p+Y*.043f,q+Y*.093f,.142f,.086f,wood);
    for(int i=0;i<5;i++)g.foot(mix(p,q,i*.25f),.184f,.69f);
    for(int i=0;i<86;i++){
        RNG r(key(i,163));
        float x=r(-73,89),z=r(1.8f,9.84f);
        V p=strandPoint(x,z);
        g.wire(p,p+horizon(r(-.59f,.71f))*r(.178f,1.539f)+Y*r(-.031f,.097f),r(.034f,.098f),M(timber(i),TRUNK,i));
    }
}
}
