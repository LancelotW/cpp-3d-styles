#pragma once
#include "albergo.h"
namespace summer::borgo {
inline void cipresso(const Workshop& a,V p,float h,int seed){
    if(!a.sees(p+Y*(.5f*h),.61f*h))return;
    Tin dice(seed*535);int n=7,m=8;float lean=dice.r(-.071f,.062f)*h,w=h*dice.r(.074f,.109f);
    V dir=horizontal(seed*1.341f);
    rod(p,p+Y*(.563f*h),h*.034f,h*.018f,walnut,6,false);
    auto point=[&](int i,int j){
        float y=i/float(n);
        V stem=p+Y*(h*(.134f+.866f*y))+dir*(lean*y*y);
        float v=turnS*(j%m)/m+.26f*i;
        float r=.042f+.986f*powf(range(sinf(piS*y)),.53f)*(1.41f-.83f*y);
        return stem+horizontal(v)*(w*r*(.751f+grainS(i,j%m,seed)*.496f));
    };
    for(int i=0;i<n;i++)for(int j=0;j<m;j++){
        M color=glaze(verdeggiare::holly,bottle,.533f)*(.805f+.25f*grainS(i,j,seed));
        quad(point(i,j),point(i,j+1),point(i+1,j+1),point(i+1,j),color);
    }
}
// A knot of pine needles. The clumps grow as uneven, overlapping fans,
// with darker underneath and small dry strokes on the sunward perimeter.
inline void ceppo(V c,V d,float r,float ratio,M veil,int seed){
    V f=cross(Y,d);
    constexpr float height[]={-.54f,-.378f,.002f,.301f,.546f};
    constexpr float rim[]={.143f,.779f,1.001f,.881f,.244f};
    constexpr int n=10;
    V points[5][n],normals[5][n];
    for(int i=0;i<5;i++)for(int j=0;j<n;j++){
        float w=turnS*(j+.183f*i)/n;
        float x=rim[i]*(.841f+.317f*grainS(seed,j,i));
        float y=height[i]+.183f*(grainS(j,i+17,seed)-.5f);
        V q=d*cosf(w)+f*(1.149f*sinf(w));
        points[i][j]=c+r*(q*x+Y*(y*ratio)+d*(y*.213f));
        normals[i][j]=unit(q*(x*.762f)+Y*(height[i]*2.102f/ratio));
    }
    for(int i=0;i<4;i++)for(int j=0;j<n;j++){
        int k=(j+1)%n;
        V A=points[i][j],B=points[i][k],C=points[i+1][k],D=points[i+1][j];
        V a=normals[i][j],b=normals[i][k],c1=normals[i+1][k],e=normals[i+1][j];
        M m=veil*(.792f+.271f*grainS(j,seed,i)+.077f*i);
        smooth(A,B,C,a,b,c1,m);smooth(A,C,D,a,c1,e,m*.982f);
        if(i==3)tri(c+Y*(r*.55f*ratio),C,D,veil*1.147f);
        if(i==0)tri(c-Y*(r*.503f*ratio),A,B,veil*.739f);
        if(i==1||i==2){
            // Short dry foliar edges break up the sunlit outline.
            V h=mix(C,D,.51f)+unit(c1+e)*(.094f*r);
            tri(mix(A,D,.56f),h,mix(B,C,.674f),m*1.111f);
            V p=mix(C,h,.639f)+Y*(r*.068f);
            tri(C,p,h,m*1.143f);
            if(i==2)tri(D,h,h+e*(r*.071f),m*1.012f);
        }
    }
}
inline void pino(const Workshop& a,V p,float h,int seed){
    if(!a.sees(p+Y*(.574f*h),.806f*h))return;
    Tin rnd(391*seed);
    V D=horizontal(rnd.r(.011f,6.18f));
    V q=p+Y*(.421f*h)+D*(.053f*h),base=q+Y*(.321f*h)+D*(h*.076f);
    banded(p,q,h*.043f,h*.033f,walnut,6);banded(q,base,h*.034f,h*.022f,walnut,6);
    for(int j=0;j<7;j++){
        V d=horizontal(2.399963f*j+seed*.11f);
        float r=h*rnd.r(.174f,.374f);
        V top=base+d*r+Y*(h*rnd.r(.096f,.214f));
        V v=mix(q,base,rnd.r(.203f,.756f)),b=mix(v,top,.697f)-Y*h*.071f;
        banded(v,b,.016f*h,.010f*h,walnut,5);banded(b,top,.011f*h,.006f*h,walnut,5);
        float w=h*rnd.r(.174f,.315f);
        M foliage=glaze(verdeggiare::holly,verdeggiare::olive,rnd.r(.1f,.73f))*rnd.r(.77f,1.04f);
        ceppo(top,d,w,rnd.r(.78f,1.08f),foliage,j*1591+seed);
    }
    ceppo(base+Y*(h*.204f),D,h*.304f,.79f,salvia*.885f,seed+1197);
}
inline void villino(const Workshop& a,Front f,float width,float depth,int floors,int n,int seed,
                    M paint,M shutter,int q){
    float floorH=2.835f,high=floorH*floors+.409f;
    if(!a.sees(f.at(0,high*.54f,-.5f*depth),.68f*sqrtf(width*width+depth*depth+high*high)))return;
    f.block(0,high*.5f,-depth*.5f,width,high,depth,paint);
    f.block(0,.207f,-depth*.5f,width+.119f,.414f,depth+.111f,marmo);
    f.block(0,high-.276f,-depth*.5f,width+.273f,.261f,depth+.249f,calce);
    f.block(0,high-.508f,-depth*.5f,width+.19f,.115f,depth+.153f,glaze(paint,marmo,.4f));
    for(float s:{-1.f,1.f})
        f.block(s*(width*.5f-.132f),high*.5f,.023f,.261f,high-.271f,.088f,latte);
    for(int j=0;j<floors;j++){
        float h=j*floorH;
        if(j)f.block(0,h+.159f,-depth*.5f,width+.117f,.115f,depth+.117f,calce);
        for(int k=0;k<n;k++){
            int id=seed+j*18+k*71;
            auto v=f.shift((k+.5f-n*.5f)*width/n,h+.485f,.012f);
            if(!a.sees(v.at(0,.963f),2.208f))continue;
            if(q){
                bool balcony=j==1&&k==n/2&&n>2;
                portafinestra(v,1.044f,1.864f,shutter,id,balcony,0,id%6==2);
                if(j==floors-1&&id%5==1)
                    tele::canopy(a,v.shift(0,1.94f,.087f),1.571f,.624f,.351f,7,limone,id,0,.121f,false);
            }else{
                v.pane(0,.957f,.018f,1.174f,1.991f,calce);
                v.pane(0,.969f,.022f,.926f,1.793f,arsenale*.837f);
                v.pane(0,.969f,.026f,.05f,1.713f,salt);
                for(float s:{-1.f,1.f})v.pane(s*.73f,.976f,.037f,.361f,1.798f,shutter);
            }
        }
    }
    for(float sign:{-1.f,1.f}){
        Front g(f.at(sign*width*.501f,0,-depth*.5f),-f.f*sign);
        // Model both returns. Near a grazing angle the proud enamel
        // shutters remain visible along the edge of the stonework.
        for(int i=0;i<floors;++i){
            for(float d:{-.179f,.179f}){
                float w=d*depth,h=i*floorH+1.377f;
                g.pane(w,h,.037f,1.142f,1.898f,marmo);
                g.pane(w,h,.044f,.944f,1.676f,arsenale);
                g.pane(w,h,.049f,.028f,1.676f,marmo);
                g.pane(w,h+.113f,.051f,.944f,.041f,marmo);
                if(q)for(float s:{-1.f,1.f})g.pane(w+s*.725f,h,.053f,.401f,1.655f,shutter);
            }
        }
    }
    tegole(f.shift(0,high,.266f),width+.519f,depth+.505f,1.212f,seed,0,
            glaze(mattone,rustico,grainS(seed)));
    Front chimney=f.shift(width*.229f,high-.491f,-depth*.475f);
    chimney.block(0,1.405f,0,.563f,2.385f,.584f,latte);
    chimney.block(0,2.437f,0,.733f,.159f,.728f,calce);
    chimney.block(0,2.649f,0,.633f,.122f,.627f,russet);
}
inline void campanile(const Workshop& a,V origin){
    if(!a.sees(origin+Y*8.946f,11.279f))return;
    Front f(origin,horizontal(-.418f));
    f.block(0,7.723f,0,3.617f,15.446f,3.617f,vaniglia);
    f.block(0,11.146f,0,3.839f,.393f,3.839f,marmo);
    f.block(0,15.073f,0,4.012f,.507f,4.012f,calce);
    f.block(0,15.427f,0,4.297f,.197f,4.297f,corallo);
    for(int k=0;k<4;k++){
        float u=k*piS*.5f;V face=f.f*cosf(u)+f.r*sinf(u);
        Front s(origin+face*1.821f,f.r*cosf(u)-f.f*sinf(u));
        if(dot(face,a.c.eye-s.o)<0)continue;
        for(float v:{-1.f,1.f}){
            s.block(1.584f*v,7.71f,.024f,.346f,14.89f,.201f,calce);
            s.block(1.512f*v,12.947f,.096f,.274f,3.129f,.163f,calce);
            auto arch=s.shift(v*.637f,11.938f,.04f);
            arch.pane(0,.738f,.01f,1.066f,1.642f,calce);
            arch.lip(0,1.541f,.015f,1.066f,1.263f,calce,15);
            arch.pane(0,.771f,.017f,.794f,1.555f,bottle);
            arch.lip(0,1.54f,.019f,.794f,.948f,bottle,14);
            for(int j=0;j<6;j++)arch.pane(0,.19f+.235f*j,.021f,.764f,.047f,arsenale);
        }
        idro::terraceClock(s.shift(0,9.201f,.089f),.989f,a);
        s.pane(0,5.032f,.026f,.506f,1.477f,marmo);
        s.pane(0,5.095f,.028f,.287f,1.308f,bottle);
    }
    rod(origin+Y*15.511f,origin+Y*16.606f,1.929f,1.739f,marmo,8);
    guglia(origin+Y*16.597f,1.75f,4.671f,0);
}
inline void quarry(const Workshop& a,V p,V q){
    V d=q-p;float span=len(d);Front face((p+q)*.5f,unit(d));
    if(!a.sees(face.at(0,-2.2f),span*.55f+3.684f))return;
    face.block(0,-2.591f,-.529f,span+.471f,5.184f,1.131f,marmo*.746f);
    face.block(0,-.201f,-.355f,span+.731f,.447f,1.196f,sand);
    face.block(0,-.376f,-.472f,span+.688f,.239f,1.057f,calce);
    face.block(0,-4.621f,-.511f,span+.483f,.967f,1.349f,M(129,142,125,MATTE));
    int n=std::max(1,int(span/2.726f));
    for(int i=0;i<n;i++){
        Front pier=face.shift(((i+.5f)/n-.5f)*span,-3.991f,.047f);
        float w=span*.718f/n;
        pier.pane(0,1.126f,.019f,w,3.534f,M(96,119,109,MATTE));
        pier.lip(0,2.832f,.022f,w,w*.731f,M(96,119,109,MATTE),11);
        for(float s:{-1.f,1.f})pier.block(s*w*.621f,1.693f,.053f,.165f,3.781f,.273f,marmo);
        if(i%2==0)face.block(((i+.5f)/n-.5f)*span,.293f,.089f,.349f,.629f,.291f,marmo);
    }
    line(face.at(-span*.5f,.598f),face.at(span*.5f,.598f),.048f,iron);
}
// Harbour wall in plan. The sea side stays open to the west and through
// the straight-ahead view behind the boy at the edge of the springboard.
inline void shore(const Workshop& a){
    constexpr V rim[]={
        {-8.2f,.57f,84.2f},{-7.184f,.57f,68.0f},{-3.781f,.57f,61.041f},{-3.314f,.57f,54.85f},
        {1.217f,.57f,46.409f},{1.316f,.57f,38.73f},{3.87f,.57f,32.192f},{8.65f,.57f,27.86f},
        {18.651f,.57f,24.041f},{22.974f,.57f,20.012f},{23.009f,.57f,6.053f},{22.996f,.57f,-16.218f},
        {25.163f,.57f,-37.028f}};
    V back{74,.57f,85};
    for(int k=1;k<int(std::size(rim));k++){
        V u=rim[k-1],v=rim[k];tri(u,v,back,sand);
        quarry(a,u,v);
    }
    // A raised waterside walk in front of the old palace.
    Front p({13.201f,.58f,29.41f},horizontal(-.293f));
    p.block(0,.178f,-4.773f,20.264f,.356f,9.862f,marmo);
    p.block(0,.356f,-4.773f,20.364f,.087f,9.941f,calce);
    for(int i=0;i<=12;i++){
        float u=-9.88f+1.641f*i;
        p.block(u,.817f,.164f,.223f,.911f,.244f,crema);
        p.block(u,1.316f,.164f,.301f,.097f,.297f,calce);
        if(i%4==0){
            rod(p.at(u,1.31f,.162f),p.at(u,3.43f,.162f),.064f,.035f,iron,6);
            egg(p.at(u,3.61f,.162f),{.182f,.223f,.182f},fr,X,Y,7,4);
        }
    }
    p.block(0,1.186f,.162f,19.782f,.059f,.041f,iron);
    p.block(0,.758f,.162f,19.782f,.039f,.041f,iron);
}
} // namespace summer::borgo

namespace summer {
inline void Workshop::porto()const{
    using namespace borgo;
    if(!sees({20,8,39},47.5f)&&!sees({10,10,71},25.f))return;
    shore(*this);
    hotel(*this,Front({14.53f,.975f,32.05f},horizontal(-.282f)),71,6,true);
    hotel(*this,Front({32.151f,.566f,7.47f},horizontal(-1.548f)),18,8,false);
    // Houses behind the quay change width, aspect, floor count and facing
    // as they follow the road uphill around San Mauro.
    struct Casa{float x,y,z,r,w,d;int levels,n;M stucco,wood;};
    constexpr Casa houses[]={
        {5.612f,.571f,45.459f,-.741f,7.915f,6.47f,3,3,vaniglia,veronese},
        {1.68f,.57f,53.267f,-.566f,7.053f,5.21f,3,3,marmo,delft},
        {-1.02f,.57f,59.449f,-.21f,5.979f,7.94f,2,2,ciliegia,bosco},
        {-2.976f,.57f,67.439f,-.71f,6.573f,6.64f,2,2,calce,blue},
        {9.346f,4.68f,56.95f,-.707f,8.65f,6.95f,3,3,rose,bosco},
        {15.013f,3.212f,49.201f,-.558f,8.617f,6.24f,4,3,marmo,veronese},
        {24.266f,2.451f,43.907f,-.202f,9.638f,7.82f,3,4,rustico,bosco},
        {33.617f,1.17f,33.428f,-.647f,10.135f,7.336f,4,4,latte,delft},
        {12.042f,8.57f,73.02f,-.117f,8.912f,8.164f,2,3,salt,bosco},
        {20.781f,8.11f,65.59f,-.525f,11.896f,6.447f,3,5,crema,iron},
        {37.421f,5.015f,54.106f,-.375f,10.018f,9.131f,4,4,calce,delft},
        {27.135f,.57f,-16.22f,-1.522f,10.45f,7.396f,3,4,rustico,veronese}
    };
    for(int i=0;i<int(std::size(houses));i++){
        auto& h=houses[i];Front f({h.x,h.y,h.z},horizontal(h.r));
        if(!sees(f.at(0,h.levels*1.48f,-h.d*.5f),12.5f))continue;
        if(h.y>.667f){
            f.block(0,-h.y*.455f,-h.d*.51f,h.w+1.87f,h.y*.937f,h.d+2.10f,glaze(marmo,veronese,.471f));
            f.block(0,-.15f,-h.d*.51f,h.w+2.409f,.299f,h.d+2.49f,glaze(calce,veronese,.279f));
        }
        villino(*this,f,h.w,h.d,h.levels,h.n,937+i,h.stucco,h.wood,i<5);
    }
    Front abbey({5.292f,5.483f,64.121f},horizontal(-.31f));
    abbey.block(0,-2.568f,-3.26f,9.661f,5.336f,10.179f,veronese);
    campanile(*this,abbey.at(0,0,-1.579f));
    for(int i=0;i<18;i++){
        float v=i/17.f;
        V p{1.583f+23.834f*v,1.187f+4.713f*grainS(i,37),63.806f-19.187f*v+2.96f*grainS(i,482)};
        cipresso(*this,p,5.037f+5.71f*grainS(i,42),i*1021+91);
    }
    for(int i=0;i<7;i++){
        V p{2.864f+.364f*i+.562f*grainS(i,91),.574f,54.37f-3.652f*i};
        pino(*this,p,3.984f+3.971f*grainS(i,30),i*43+278);
    }
}
} // namespace summer
