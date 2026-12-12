#pragma once
#include "ground.h"
namespace wire::twins {
inline void Forecourt::landings(){
    // Make a genuine cut in the platform. The stairs begin at city grade
    // and climb to the first light, pausing on every tenth riser.
    for(auto& door:stairs){
        Basis a=door.frame();
        auto p=[&](double x,double y,double z=0){return a.p(x,y,z);};
        double w=.5*door.width;
        auto stoneWash=[&](V at,C pigment){
            double shadow=groundShadow(at);
            return mix(pigment,add(C(0x626677),.558*(pigment.r-176.)),.851*shadow);
        };
        auto edge=[&](double x0,double x1){
            double half=(x1-x0)*.5,mid=(x0+x1)*.5;
            if(x1<=x0)return;
            if(cast)return;
            s.rect(a,x0,-.03,x1,rise,-.001,C(0x867269));
            s.rect(a,x0,.0,x1,.223,-.014,C(0x5a5555));
            s.rect(a,x0,rise-.412,x1,rise,-.023,C(0xa49680));
            s.rect(a,x0,rise-.476,x1,rise-.39,-.032,C(0x464658));
            int runs=max(1,int((x1-x0)/4.2));
            for(int j=0;j<runs;j++){
                double u=mix(x0,x1,j/double(runs));
                c.line(p(u,.21,-.023),p(u,rise-.401,-.024),.083,C(0x5a5354),.133);
            }
            box(a,{mid,rise+.209,.262},{2*half,.436,.601},0xaf977f,.81,.51);
            box(a,{mid,rise+.456,.255},{2*half+.031,.094,.641},0xd1b68e,.76,.48);
        };
        if(!door.alongEast&&door.sign==1){
            edge(siteLow-door.centre,wharf0-door.centre);
            edge(wharf1-door.centre,-w-.091);
        }else edge(siteLow-door.centre,-w-.091);
        edge(w+.091,siteHigh-door.centre);
        if(cast)continue;
        int handrails=door.width>32.?7:door.width>21.?5:4;
        V rails[9];
        double depth=0;
        for(int j=0;j<30;j++){
            double next=depth+.31+((j==9||j==19)?1.18:0.);
            double height=rise*(j+1.)/30.,base=rise*j/30.;
            C stone=add(C(0xc7b092),6*hash(j,373));
            for(int k=0;k<handrails;k++){
                double left=mix(-w,w,k/double(handrails)),right=mix(-w,w,(k+1.)/handrails);
                V a0=p(left,height,depth),a1=p(right,height,depth);
                V b0=p(left,height,next),b1=p(right,height,next);
                V mid=p(.5*(left+right),height,(depth+next)*.5);
                c.quad(a0,a1,b1,b0,stoneWash(a0,stone),stoneWash(a1,stone),stoneWash(b1,stone),stoneWash(b0,stone));
                c.quad(p(left,base,depth),p(right,base,depth),a1,a0,stoneWash(mid,0x76676b));
                c.line(a0,a1,.09,stoneWash(mid,0x817064),.141);
                c.line(a0+a.w*.093,a1+a.w*.093,.039,stoneWash(mid,0xf4d4a1),.207);
            }
            for(int k:{-1,1}){
                double x=k*w;
                c.quad(p(x,height,depth),p(x,rise+.316,depth),
                       p(x,rise+.316,next),p(x,height,next),0x8f847b);
                c.quad(p(x,height,depth),p(x+.28*k,height,depth),
                       p(x+.28*k,rise+.433,depth),p(x,rise+.433,depth),0x687078);
            }
            for(int k=0;k<handrails;k++){
                double u=mix(-w+.472,w-.472,k/double(handrails-1));
                V upper=p(u,height+.865,depth+.127);
                if(j)c.line(rails[k],upper,.077,0x584b46,.213);
                if(!j||j==29||j%4==1||j==9||j==19)c.line(p(u,height,depth+.127),upper,.063,C(0x584d4b),.23);
                rails[k]=upper;
                V shade=upper-fall*.853;
                c.line(shade-a.w*.081,shade+a.w*.121,.137,C(0x575360,.54),.11);
            }
            depth=next;
        }
        for(int j:{-1,1}){
            double x=j*(w+.184);
            box(a,{x,.5*rise+.201,5.83},{.443,rise+.428,11.72},C(0xa18b76),.77,.31);
            box(a,{x,rise+.477,5.83},{.524,.147,11.769},C(0xd3bc95),.91,.58);
        }
    }
}
// Architectural skin of the smaller Trade Center offices. Horizontal
// bands of bronze and smoked glass oppose the vertical rhythm of the twins.
struct CustomsWall{
    Basis a;
    double step,storeys,length,height,exposure,pixel;
    int seed;
    static C wash(V p,double foot,const void* context){
        auto& q=*static_cast<const CustomsWall*>(context);
        V r=q.a.inverted(p);
        double x=r.x+q.length*.5;
        double filter=foot*q.pixel;
        int floor=int(std::floor(r.y/q.step));
        double d=r.y-q.step*floor;
        int col=int(std::floor(x/1.524));
        double rib=abs(centred(x/1.524))*1.524;
        double rand=hash(col,floor,q.seed);
        double band0=band(d,.281,2.572,filter);
        double office=hash(col/4,floor,q.seed+119);
        C bronze=mix(C(0x343445),C(0x8b7669),q.exposure);
        C glass=mix(C(0x445161),C(0x8b918f),.46*q.exposure+.209*rand);
        glass=mix(glass,C(0xf4bf7d),smooth(.92,.992,office)*.59);
        double sash=stroke(rib,.092,filter);
        C colour=mix(bronze,glass,band0*(1.-.74*sash));
        colour=add(colour,(rand-.5)*6.);
        colour=add(colour,19.*stroke(d-2.639,.074,filter)-28.*stroke(d-.186,.096,filter));
        return colour;
    }
};
struct RoofPaper{
    const Forecourt& lot;
    C colour;
    int id;
    static C wash(V p,double,const void* data){
        const auto& q=*static_cast<const RoofPaper*>(data);
        V d=site.inverted(p);
        double stain=noise(d.x*.446,d.z*.37,q.id)-.396;
        double value=q.lot.nearShadow(p);
        C body=add(q.colour,stain*8.71);
        C blue=mix(C(0x535263),body,.254);
        return mix(body,blue,.867*value);
    }
};
inline void Forecourt::completed(int id,double u0,double u1,double v0,double v1,double h,bool steel){
    double centre=(u0+u1)*.5,origin=(v0+v1)*.5;
    Basis lot=gridAxis(centre,origin);
    double w=u1-u0,d=v1-v0;
    if(cast){
        solid(lot,{0,h*.5,0},{w,h,d});return;
    }
    if(!window(s.f,lot.p(0,h*.5,0),gridE*(w*.5+.8),Y*(h*.51+.6),gridN*(d*.5+.8)))return;
    int floors=steel?6:id==6?7:8;
    int seed=317*id+int(u1);
    C roof=id==5?C(0x898384):id==6?C(0x9a8e88):C(0xa09584);
    double shadow=towers(centre,origin);
    roof=mix(roof,0x626376,shadow*.198);
    RoofPaper ground{*this,roof,seed};
    c.surface(lot.p(-.5*w,h,-.5*d),lot.p(.5*w,h,-.5*d),lot.p(.5*w,h,.5*d),lot.p(-.5*w,h,.5*d),RoofPaper::wash,&ground);
    for(int j=0;j<4;j++){
        double breadth=j%2?d:w,depth=j%2?w:d;
        Basis a=lot.spun(j*pi*.5).off(0,0,.5*depth);
        double left=-.5*breadth,right=.5*breadth;
        double light=smooth(-.293,.997,dot(a.w,s.sun));
        if(dot(s.eye-a.o,a.w)>0){
            double step=h/floors;
            CustomsWall strip{a,step,double(floors),breadth,h,light,scale,seed+137*j};
            c.surface(a.p(left,0.),a.p(right,0.),a.p(right,h),a.p(left,h),CustomsWall::wash,&strip);
            s.rect(a,left,.14,right,3.161,.085,C(0x3f4353),.067);
            for(double x=left+.695;x<right-.03;x+=4.572){
                double g=min(x+3.966,right);
                s.rect(a,x,0.,g,3.121,.11,C(hash(int(x),seed)<.65?0x454753:0x977e60),.092);
                c.line(a.p(x,.001,.151),a.p(x,3.227,.151),.16,C(0xbd9d75),.12);
            }
            s.rect(a,left,3.193,right,3.713,.137,C(0x393441),.079);
            c.line(a.p(left,3.693,.247),a.p(right,3.693,.247),.109,0x9c8a72);
            int ribs=max(1,int(std::round(breadth/9.144)));
            for(int k=0;k<=ribs;k++){
                double x=mix(left,right,k/double(ribs));
                c.line(a.p(x,3.756,.074),a.p(x,h-.248,.074),.14,C(0x353441),.179);
            }
        }
        // A parapet and coping on outer edges. Omit the shared edge where
        // an L-shaped wing is joined to its long returning wall.
        bool join=(id==5&&abs(v0-81.36)<.1&&j==3)||(id==4&&abs(v1+81.83)<.1&&j==3);
        bool main=(id==4&&abs(u0-81.66)<.1)||(id==5&&abs(u0-80.38)<.1);
        if(main&&j==1){
            if(id==4)left+=12.89;
            if(id==5)right-=31.05;
        }
        if(!join&&right-left>.1){
            box(a,{(left+right)*.5,h+.297,-.174},{right-left,.631,.43},C(0x5e5960),.74,.389,false);
            box(a,{(left+right)*.5,h+.658,-.174},{right-left,.087,.491},C(0x9c8c77),.83,.48,false);
        }
    }
    // Welded lanes, wider longitudinal expansion joints and dull repairs.
    R random(seed,int(v1));
    for(int i=0;i<int(w/.991);i++){
        double x=-.5*w+i*.991;
        C k=i%7==0?C(0x423b42,.67):C(0x6b5d58,.57);
        c.line(lot.p(x,h+.009,-.5*d+.131),lot.p(x,h+.009,.5*d-.116),i%7==0?.133:.052,k,.083);
        for(int r=0;r<int(d*.061);r++){
            double z=random(-.5*d+.34,.5*d-.34);
            c.line(lot.p(x,h+.014,z),lot.p(x+.991,h+.014,z),.127,C(0x574e50,.61),.132);
        }
    }
    for(int i=0;i<int(w*d*.0094);i++){
        double x=random(-.5*w+.677,.5*w-.677),z=random(-.5*d+.617,.5*d-.617);
        s.slab(lot,x-.581,x+.503,z-.373,z+.444,h+.023,mix(roof,C(0x50474b),.31),.085);
    }
}
inline void Forecourt::pod(){
    completed(4,81.66,112.30,-94.72,12.68,23.248,true);
    completed(4,12.93,81.66,-94.72,-81.83,23.248,true);
    completed(5,80.38,112.23,47.84,112.41,31.456);
    completed(5,12.59,80.38,81.36,112.41,31.456);
    completed(6,-94.45,-15.19,81.57,112.44,27.516);
    roofs();
    skeleton();
}
} // namespace wire::twins
