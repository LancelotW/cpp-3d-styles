#pragma once
#include "loom.h"
#include "grove.h"
namespace capua {
inline V inner(V a,V b,float t){return mix(a,b,t);}
inline void slats(Stage&g,const Plane&L,float W,float H,int count,int seed){
    M wood(timber(seed),WOOD,seed);
    for(float h:{.097f,H})L.block(g,0,h,0,W,.083f,.089f,wood);
    for(int i=0;i<=count;i++){
        float x=(float(i)/count-.5f)*W;L.block(g,x,H*.5f,0,.071f,H+.021f,.067f,wood);
        if(i==count)break;
        float k=W/count;
        g.wire(L.at(x,.097f,0),L.at(x+k,H,0),.062f,wood);
        g.wire(L.at(x+k,.097f,0),L.at(x,H,0),.062f,wood);
    }
}
inline void eaves(Stage&g,const Plane&L,float W,float depth,int id,int detail,bool curtain=true){
    M poles(timber(id),WOOD,id);
    V a=L.at(-W*.5f,0,-.017f),b=L.at(W*.5f,0,-.017f);
    V reach=-L.d*depth-Y*(.139f*depth+.23f);
    V tint=id%3==0?rgb(200,156,79):id%3==1?rgb(165,76,43):rgb(215,196,157);
    Sailcloth cloth(g,a,b,reach,id);
    cloth.spread(tint,detail>0?.578f:0.f,detail,false,curtain);
    for(V p:{a,b}){
        V end=p+reach-L.d*.097f;
        if(detail>0){
            g.cyl(p-Y*.032f,end,.037f,poles,7);
            g.cyl(p-Y*1.13f,end-Y*.023f,.033f,poles,6);
        }else g.wire(p-Y*1.13f,end,.07f,poles);
    }
    g.wire(a+reach,b+reach,.089f,poles);
}
inline void balcony(Stage&g,const Plane&L,float W,int id,int detail){
    M wood(timber(id),WOOD,id);
    float D=.957f;
    L.block(g,0,-.059f,-D*.47f,W,.165f,D+.146f,wood);
    for(float x=-W*.45f;x<=W*.49f;x+=1.31f){
        g.wire(L.at(x,-.816f),L.at(x,-.064f,-D*.91f),.091f,wood);
        L.block(g,x,-.152f,-D*.463f,.127f,.184f,D+.353f,wood);
    }
    Plane face(L.at(0,0,-D),L.r,L.d);
    slats(g,face,W,.856f,max(2,int(W/1.399f)),id);
    for(float side:{-.5f,.5f}){
        V p=face.at(W*side,.824f);
        g.wire(p,p+L.d*D,.086f,wood);
    }
    if(h(id,21)<.37f)eaves(g,Plane(L.at(0,2.37f),L.r,L.d),W+.21f,D+.471f,id+17,detail>1?1:0);
    else if(h(id,92)<.488f){
        V a=face.at(-W*.359f,.928f),b=face.at(-W*.075f,.928f);
        Sailcloth(g,a,b,V(0,-.83f,0)-L.d*.147f,id).spread(rgb(222,206,173),.39f,detail>1?1:0,true);
    }
}
inline void facade(Stage&g,const Plane&L,float W,float H,int floors,int id,int detail,bool entrance){
    RNG r(key(id,340));
    float level=H/floors;
    int n=max(1,int(W/r(2.11f,3.51f)));
    float span=W/n;
    if(detail>0){
        M colour(r.test(.486f)?red*.896f:r.test(.61f)?ochre:rgb(115,96,66),PAINT,id,0,1.12f);
        L.wall(g,0,.56f,-.0101f,W-.017f,1.12f,colour);
        L.wall(g,0,1.169f,-.018f,W-.017f,.083f,M(colour.c*.568f,PAINT,id));
        for(int floor=1;floor<floors;floor++){
            if(r.test(.412f))L.block(g,0,floor*level,-.069f,W+.067f,.174f,.16f,M(stucco(id+27)*.918f,PLASTER,id+14));
        }
        if(detail>1){
            L.block(g,0,H-.216f,-.076f,W+.118f,.201f,.12f,M(timber(id+1),WOOD,id));
            for(float x=-.47f*W;x<.5f*W;x+=.61f)L.block(g,x,H-.104f,-.153f,.096f,.151f,.514f,M(timber(id),WOOD,id));
        }
    }
    bool loft=floors>1&&detail&&r.test(.298f);
    int door=entrance?r.i(n):-1;
    for(int floor=detail?0:floors-1;floor<floors;floor++){
        for(int i=0;i<n;i++){
            bool doorway=i==door&&floor==0;
            float u=(i+.5f)*span-W*.5f;
            if(!doorway&&r.test(floor? .073f:.312f))continue;
            float width=doorway?r(1.12f,1.68f):r(.517f,1.162f);
            float sill=doorway?.058f:r(.841f,1.287f);
            float high=doorway?r(2.06f,2.35f):r(.779f,1.357f);
            if(loft&&floor==floors-1&&abs(u)<.82f){sill=.053f;high=2.27f;width=1.21f;}
            if(high+sill>level-.22f)high=level-.22f-sill;
            Plane face(L.at(u,level*floor+sill),L.r,L.d);
            opening(g,face,width,high,id+floor*37+i+2109,detail,r.test(.64f),doorway);
            if(detail>0&&doorway&&r.test(.297f))eaves(g,Plane(face.at(0,high+.37f),L.r,L.d),min(W-.34f,width+1.21f),1.51f,id,0,false);
        }
    }
    if(loft)balcony(g,Plane(L.at(0,level*(floors-1)),L.r,L.d),min(5.87f,W-.39f),id,detail);
    if(detail>0&&floors>1&&r.test(.191f)){
        V a=L.at(-W*.47f,H-.846f,-.93f),b=L.at(W*.46f,H-.721f,-1.17f);
        g.wire(a,a+L.d*1.11f,.067f,M(timber(id),WOOD,id));
        g.wire(b,b+L.d*1.19f,.064f,M(timber(id),WOOD,id));
        washline(g,a,b,id+841,3+r.i(4),detail>1?1:0);
    }
}
inline void home(Stage&g,const Plane&L,float W,float D,int floors,int id,int detail,float pitch=0){
    RNG r(key(id,798));
    float H=floors*r(2.91f,3.42f)+r(.19f,.57f);
    float elevation=H*.5f-.781f;
    V color=stucco(id)*r(.883f,1.056f);
    bool bare=r.test(.093f);
    M paint(bare?rgb(165,126,91):color,bare?ASHLAR:PLASTER,id,r.test(.39f)?1.f:2.f,H+1.561f);
    L.block(g,0,elevation,0,W,H+1.562f,D,paint);
    V front=L.at(0,0,-D*.5f),rear=L.at(0,0,D*.5f);
    bool reverse=g.shot==TERRACE;
    if(reverse)facade(g,Plane(rear,-L.r,-L.d),W,H,floors,id,detail,true);
    else facade(g,Plane(front,L.r,L.d),W,H,floors,id,detail,true);
    if(detail>0){
        float side=dot(g.cam.p-L.p,L.r)>0?1.f:-1.f;
        facade(g,Plane(L.at(side*W*.5f),L.d*side,-L.r*side),D,H,floors,id+1035,max(0,detail-1),false);
    }
    if(r.test(.105f)&&floors<3&&D>5.f&&W>6.1f){
        M coping(rgb(183,147,111),ASHLAR,id);
        L.block(g,0,H,0,W+.241f,.319f,D+.215f,coping);
        for(float sign:{-.5f,.5f}){
            L.block(g,W*sign,H+.308f,0,.213f,.571f,D,paint);
            L.block(g,0,H+.308f,D*sign,W,.571f,.217f,paint);
        }
        if(detail){
            V a=L.at(-W*.37f,H+.04f,-D*.368f),b=L.at(W*.39f,H+.04f,-D*.368f);
            for(V p:{a,b})g.cyl(p,p+Y*2.21f,.056f,M(timber(id),WOOD,id),6);
            if(r.test(.67f))washline(g,a+Y*2.113f,b+Y*2.088f,id,4,max(0,detail-1));
        }
    }else{
        bool crosswise=r.test(.326f);
        float slope=pitch>0?pitch:r(.127f,.218f);
        float w=crosswise?D:W,d=crosswise?W:D;
        bool hip=(d>w*1.61f)||r.test(.35f);
        Plane top(L.at(0,H-.012f),crosswise?L.d:L.r,crosswise?-L.r:L.d);
        roof(g,top,w+.722f,d+.786f,min(2.54f,d*slope),id+6471,detail,hip);
    }
}
inline void dwellings(Stage&g){
    // The first row turns to the waterfront. Behind it, narrow party-wall
    // houses collect in ragged insulae between roughly parallel cardines.
    RNG r(235148u);
    int no=0;
    for(int j=0;j<25;j++){
        float Z0=42.f+14.11f*j+1.17f*sinf(j*.78f);
        float bend=.031f*sinf(j*.81f);
        for(int i=-14;i<14;i++){
            float x0=i*29.61f+5.14f*sinf(j*.527f)+.057f*Z0;
            int n=r.test(.41f)?2:3;
            float left=x0+1.07f;
            for(int slot=0;slot<n;slot++){
                int id=14122+(no++*43);
                RNG q(key(id,57));
                float width=(x0+28.74f-left)/(n-slot);
                if(slot<n-1)width*=q(.762f,1.19f);
                float x=left+width*.5f;left+=width;
                float z=Z0+x*bend+q(-1.04f,1.117f);
                float d=q(7.21f,11.76f);
                float y=grade(x,z)-.176f;
                V center(x,y,z);
                if(g.shot==TERRACE&&z>67)continue;
                if(!g.visible(center+Y*5,24)&&distance101(center,g.cam.p)>37)continue;
                if(abs(x+24)<7.5f+width*.5f&&z<58)continue;
                if(abs(x+4)<7.1f+width*.4f&&z<46)continue;
                float rmax=1-(.781f*ss(147.f,361.f,abs(x))+.47f*ss(190,390,z));
                if(q()>rmax||q.test(.051f+.117f*ss(79,166,z))){
                    if(q.test(.52f)&&z<273)olive(g,center,q(3.1f,6.97f),id,z<92&&abs(x)<33?1:0);continue;
                }
                int floors=q.test(.141f)?3:q.test(.697f)?2:1;
                if(z>252&&q.test(.76f))floors=1;
                int lod=0;
                if(j<3&&abs(x)<97)lod=1;
                if(g.shot==TREE&&j<7&&abs(x)<97)lod=1;
                if(g.shot==TREE&&j<2&&abs(x)<41)lod=2;
                if(g.shot==TERRACE&&j<2&&abs(x+19)<43)lod=2;
                if(j>6&&abs(x)>157)lod=0;
                float angle=-bend+q(-.033f,.031f)+.039f*sinf(j*.81f+x*.117f);
                home(g,Plane(center,angle),width-q(.111f,.412f),d,floors,id,lod);
            }
        }
    }
    for(int i=-21;i<=22;i++){
        if(i>=-5&&i<=6)continue;
        RNG q(key(i,842));
        float x=i*12.85f+q(-.193f,.21f);
        float z=22.61f+q(0,4.71f);
        if(!g.visible(V(x,15,z),28))continue;
        int detail=abs(i)<10?1:0;
        home(g,Plane(V(x,grade(x,z)-.049f,z),q(-.143f,.17f)),q(9.37f,12.28f),q(7.71f,10.69f),1+q.i(3),19331+i*37,detail);
        if(q.test(.67f))cypress(g,V(x-6.38f,grade(x,z),z-2.9f),q(6.11f,13.376f),7001+i,0);
    }
    if(g.shot==SURGE){
        // Broken garden wall, maritime pines and isolated farms along the
        // receding road beyond the eastern gate. This is where the first
        // distant windows disappear, well before the row at the boathouses.
        for(int i=0;i<52;i++){
            RNG q(key(i,6121));
            float x=296.f+i*15.26f+q(-1.27f,1.12f);
            float z=q(19.f,32.f),y=grade(x,z);
            if(!g.visible(V(x,13,z),24)||vesuvio::at(V(x,y,z))<g.s-2.61f)continue;
            if(q.test(.442f)){
                home(g,Plane(V(x,y-.127f,z),q(-.13f,.21f)),q(9.7f,13.61f),q(8.13f,11.92f),1+q.i(2),6115+i*13,0);
                if(q.test(.69f))wick(g,V(x,y+4.6f,z-6.22f),17303+i,1.47f);
            }else pine(g,V(x,y,z),q(6.7f,13.4f),6251+i,0);
            for(int j=0;j<5;j++){
                float a=x+q(-5.7f,5.7f),b=q(37.f,97.f);
                if(q.test(.6f))cypress(g,V(a,grade(a,b),b),q(6.72f,14.f),7121+i*5+j,0);
                else olive(g,V(a,grade(a,b),b),q(3.6f,8.f),7134+i*13+j,0);
            }
        }
    }
    for(int j=0;j<206;j++){
        RNG q(key(j,418));int row=q.i(19),lane=q.i(22)-11;
        float z=42.f+14.11f*row+1.17f*sinf(row*.78f);
        float x=lane*29.61f+5.14f*sinf(row*.527f)+.057f*z+.071f;
        z+=x*(.031f*sinf(row*.81f))+q(-2.61f,2.863f);
        if(row==0&&abs(x)<47.f)continue;
        V at(x,grade(x,z),z);
        if(!g.visible(at,16))continue;
        float height=q(6.11f,15.4f);int id=j+7701,lod=abs(x)<104&&z<191;
        if(q.test(.39f))pine(g,at,height,id,lod);else cypress(g,at,height,id,lod);
    }
}
}
