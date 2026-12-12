#pragma once
#include "lettering.h"

namespace summer {
namespace trampolino {
// A pair of reinforced-concrete blades, cast against bent poplar forms.
// Four longitudinal stations give the coaming, waist and cantilever haunch.
struct Section {
    float y,rear,nose,gap,face;
    Section operator+(Section q)const{return{y+q.y,rear+q.rear,nose+q.nose,gap+q.gap,face+q.face};}
    Section operator*(float k)const{return{y*k,rear*k,nose*k,gap*k,face*k};}
    V at(float u,float w,float s)const{return {along(rear,nose,u),y,s*along(gap,face,w)};}
};
inline Section station(float u){
    constexpr Section templates[]={
        {.36f,-14.535f,-12.682f,.472f,1.037f},
        {.94f,-14.482f,-12.755f,.469f,1.003f},
        {2.62f,-14.363f,-12.945f,.453f,.935f},
        {4.49f,-14.277f,-13.055f,.434f,.900f},
        {6.04f,-14.260f,-13.045f,.436f,.897f},
        {7.14f,-14.292f,-12.873f,.451f,.919f},
        {7.92f,-14.344f,-12.612f,.469f,.949f},
        {8.56f,-14.399f,-12.184f,.499f,.985f},
        {9.07f,-14.474f,-11.620f,.537f,1.019f},
        {9.415f,-14.553f,-10.982f,.568f,1.053f},
        {9.725f,-14.587f,-10.014f,.590f,1.075f}};
    constexpr int n=10;float v=range(u)*n;int k=std::min(n-1,int(v));float t=v-k,b=1-t;
    return templates[std::max(k-1,0)]*(-.5f*t*b*b)
          +templates[k]*(b*b*(1+2*t)+.5f*t*t*b)
          +templates[k+1]*(t*t*(1+2*b)+.5f*t*b*b)
          +templates[std::min(k+2,n)]*(-.5f*t*t*b);
}
inline float sectionAt(float y){
    float a=0,b=1;for(int i=0;i<17;++i){float q=(a+b)*.5f;if(station(q).y<y)a=q;else b=q;}return .5f*(a+b);
}
inline void blade(int side,bool close){
    float S=side;
    // Both outside faces have a recessed panel and an inlaid vermilion
    // square fillet running out over the water at the head of the pier.
    struct Rail {float u,w; M m;};
    constexpr Rail plane[]={
       {0,.115f,lime},{.028f,.017f,lime},{.12f,.017f,lime},
       {.136f,.13f,cement},{.315f,.13f,warm},{.774f,.13f,warm},
       {.81f,.017f,cement},{.969f,.017f,lime},{1,.125f,lime},
       // Fluted glazing on the narrow elevation facing out over the pool.
       {1,.284f,salt},{1,.331f,crema},{1,.365f,salt},{1,.45f,ice},
       {1,.552f,riviera},{1,.632f,ice},{1,.675f,salt},{1,.722f,crema},
       {1,.87f,salt},{.965f,1,salt},{.84f,1,salt},
       {.832f,.921f,cement},{.791f,.921f,miele},{.79f,.898f,russet},
       {.755f,.898f,ice},{.241f,.898f,riviera},{.232f,.898f,verde},
       {.225f,.921f,ice},{.175f,.921f,miele},{.169f,1,cement},
       {.034f,1,salt},{0,.873f,lime},{0,.115f,lime}
    };
    int n=close?64:35;
    for(int i=0;i<n;++i){
        auto a=station(float(i)/n),b=station(float(i+1)/n);
        for(int j=1;j<int(std::size(plane));j++){
            auto x=plane[j-1],y=plane[j];
            quad(a.at(x.u,x.w,S),a.at(y.u,y.w,S),b.at(y.u,y.w,S),b.at(x.u,x.w,S),
                 y.m*(.995f+.011f*grainS(i/3,j)));
        }
    }
    // Small glazing blocks, with the joints cut across the changing taper.
    for(int i=0;i<38;i++){
        float y=.452f+.239f*i;auto a=station(sectionAt(y)),b=station(sectionAt(y+.006f));
        quad(a.at(.241f,.901f,S),a.at(.75f,.901f,S),b.at(.75f,.901f,S),b.at(.241f,.901f,S),ice*.79f);
    }
    for(float x:{.305f,.361f,.657f,.713f})for(int j=0;j<n;j++){
        Section a=station(float(j)/n),b=station(float(j+1)/n);
        quad(a.at(x,.902f,S),a.at(x+.004f,.902f,S),b.at(x+.004f,.902f,S),b.at(x,.902f,S),verde*.90f);
    }
    // Delft and enamel depth plate, on the cast-in bosses.
    auto s=station(sectionAt(7.763f));
    V p=s.at(.483f,1.03f,S);V O=Z*S;
    lathe(p,O,X,brass,{{0,-.044f},{.546f,-.044f},{.567f,-.017f},{.567f,.003f},
          {.536f,.023f},{.503f,.023f},{.503f,.016f}},close?48:30);
    disc(p+O*.018f,X*.513f,Y*.513f,navy,close?48:30);
    ribbon(p+O*.021f,X*.475f,Y*.475f,0,turnS,.977f,fr,close?48:30);
    capitals(p+O*.025f+Y*.018f,-X*S,Y,"10",.577f,edge,.104f,.156f,close?30:18);
    for(int i=0;i<4;i++){
        float a=(i+.5f)*piS*.5f;V v=p+O*.025f+(X*cosf(a)+Y*sinf(a))*.532f;
        rod(v,v+O*.012f,.012f,shine,6);
    }
}
// The board is a taper in plan AND in elevation. A few millimetres of
// brass between the terrazzo and the plaster cast a long fine highlight.
inline float edgeZ(float x){
    if(x<=-12.25f)return 1.30f;
    float k=range((x+12.25f)/3.05f);return 1.30f-.35f*k*k*(2-k);
}
inline float bottom(float x){
    float u=range((x+14.27f)/5.07f);
    return 9.518f+.303f*u*u*(2-u)+.198f*ease((-14.15f-x)/1.15f);
}
inline void platform(const Workshop& a){
    bool close=a.px({-12,10,0})>114;
    float last=-15.30f;int count=close?36:21;
    constexpr M grip{151,184,166,MATTE};
    constexpr M edgeRubber{42,85,84,PAINT};
    for(int i=0;i<count;i++){
        float x=last,x2=i==0?-15.205f:i==1?-12.25f-(close?1.32f:1.35f):i==2?-12.25f:
                 along(-12.25f,-9.217f,float(i-2)/(count-3));
        last=x2;
        float z1=edgeZ(x),z2=edgeZ(x2),h=bottom(x),h2=bottom(x2);
        // Under-board center and the open throat of the ladder.
        float inset=i?.0f:.405f;
        for(float s:{-1.f,1.f}){
            auto plank=[&](float y,float H,float z,float Z2,float l,float L,float f,float F,M m){
                quad(V{x,y,z*s},V{x2,H,Z2*s},V{x2,L,F*s},V{x,l,f*s},m);
            };
            plank(h,h2,inset,inset,h,h2,z1-.052f,z2-.052f,lime*.929f);
            plank(h,h2,z1-.052f,z2-.052f,h+.045f,h2+.045f,z1,z2,lime);
            plank(h+.045f,h2+.045f,z1,z2,9.901f,9.901f,z1,z2,salt);
            plank(9.901f,9.901f,z1,z2,9.923f,9.923f,z1,z2,cinnabar);
            plank(9.923f,9.923f,z1,z2,9.952f,9.952f,z1,z2,edge);
            plank(9.952f,9.952f,z1,z2,9.985f,9.985f,z1,z2,edgeRubber);
            plank(9.985f,9.985f,z1,z2,10,10,z1-.015f,z2-.015f,china);
            plank(10,10,z1-.015f,z2-.015f,10,10,z1-.079f,z2-.079f,salt);
            plank(10,10,z1-.079f,z2-.079f,10,10,z1-.091f,z2-.091f,brass);
            plank(10,10,z1-.091f,z2-.091f,10,10,inset,inset,grip*(1+.012f*(grainS(i/3,61)-.5f)));
        }
    }
    // Round over the leading inch of the platform. The last horizontal
    // tangent is at -9.217. No raised trim under the children's feet.
    for(int j=0;j<7;++j){
        float p=j*piS/14.f,q=(j+1)*piS/14.f;
        V c{-9.217f,9.983f,0},A=c+(X*sinf(p)+Y*cosf(p))*.017f,B=c+(X*sinf(q)+Y*cosf(q))*.017f;
        strip(A,B,Z*.952f,j<5?edge:china);
    }
    float h=bottom(-9.217f);
    for(auto a2: {std::array<float,2>{h,h+.046f},{h+.046f,9.901f},{9.901f,9.923f},{9.923f,9.954f},{9.954f,9.983f}}){
        float p=a2[0],q=a2[1];
        const M m=p==9.901f?cinnabar:p==9.954f?edgeRubber:edge;
        V A={-9.20f,p,0},B={-9.20f,q,0};
        strip(A,B,Z*.952f,m);
        for(float s:{-1.f,1.f})strip(A+Z*(s*.952f)-X*.0085f,B+Z*(s*.952f)-X*.0085f,X*.0085f,m);
    }
    strip({-9.217f,h,0},{-9.20f,h,0},Z*.952f,edge);
    auto heel=[&](float x,float z,float half){
        float base=bottom(x);
        rect({x,(9.955f+base)*.5f,z},Z*half,Y*((9.955f-base)*.5f),lime);
        rect({x,9.967f,z},Z*half,Y*.012f,edgeRubber);
        rect({x,9.986f,z},Z*half,Y*.007f,edge);
        strip({x,9.993f,z},{x+.007f,10,z},Z*half,china);
    };
    heel(-15.205f,0,.405f);
    for(float s:{-1.f,1.f}){
        heel(-15.30f,s*.8525f,.4475f);
        float z=s*.405f;
        quad({-15.30f,9.993f,z},{-15.205f,9.993f,z},
             {-15.205f,bottom(-15.205f),z},{-15.30f,bottom(-15.30f),z},edge);
    }
    // Flush white datum, brush marks and shoulders of the diving mat.
    rect({-9.267f,10.0004f,0},X*.049f,Z*.87f,edge);
    rect({-9.332f,10.0005f,0},X*.009f,Z*.871f,ottanio);
    for(int j=0;j<5;j++){
        float x=-9.547f-.051f*j;M mat=j==0?ice:grip*.90f;
        for(int s:{-1,1})rect({x,10.0004f,s*.626f},X*.006f,Z*.187f,mat);
    }
    for(int i=0;i<=17;i++){
        float x=-15.08f+i*.333f;
        for(float s:{-1.f,1.f}){
            V p{x,9.942f,edgeZ(x)*s};rod(p,p+Z*(s*.006f),.0104f,aged,6);
        }
    }
    if(close&&a.sees({-12,10,0},4)){
        for(int i=0;i<226;i++){
            float x=-15.185f+i*.02584f;if(x> -9.347f)break;
            float z=edgeZ(x)-.095f;
            if(!a.sees({x,10,0},z))continue;
            rect({x,10.00020f,0},X*.00124f,Z*z,grip*.89f);
            rect({x+.0027f,10.00023f,0},X*.00113f,Z*z,grip*1.07f);
        }
        Tin d(3923);
        for(int i=0;i<2100;i++){
            float x=d.r(-15.18f,-9.32f),z=d.r(-1,1)*(edgeZ(x)-.11f);
            V p{x,10.00032f,z};
            // Advance the full sequence, including marks outside the lens.
            float l=d.r(.0017f,.009f),r=l*d.r(.09f,.45f);M m=grip*d.r(.80f,1.16f);
            if(!a.sees(p,.03f))continue;
            tri(p-Z*l,p+X*r+Z*(l*.32f),p+Z*l,m);
        }
    }
    // Two deep beams follow the changing underside, with flushed brass
    // drain ferrules hollowed into the last two bays.
    for(float s:{-1.f,1.f}){
        for(int i=0;i<22;i++){
            float a0=i/22.f,a1=(i+1)/22.f;
            auto section=[&](float u,float v,float w){
                float x=along(-14.94f,-9.53f,u),d=(1-u)*.178f+.039f;
                return V{x,bottom(x)-v*d+.009f,s*(edgeZ(x)*.63f+w*(.08f-.032f*u))};
            };
            for(float side:{-1.f,1.f})
                quad(section(a0,0,side),section(a0,1,side),section(a1,1,side),section(a1,0,side),lime);
            quad(section(a0,1,-1),section(a0,1,1),section(a1,1,1),section(a1,1,-1),s==1?crema:warm);
        }
    }
}
inline void anchor(V q,V axis,V guide,float size,bool close){
    lathe(q,axis,guide,shine,{{.052f*size,0},{.052f*size,.009f*size},{.044f*size,.015f*size},
          {.034f*size,.018f*size},{.031f*size,.039f*size},{.024f*size,.044f*size}},close?12:8);
    if(!close)return;
    for(int k=0;k<3;k++){
        float a=turnS*k/3+.105f;V v=q+(guide*cosf(a)+cross(axis,guide)*sinf(a))*(.042f*size);
        rod(v+axis*(.013f*size),v+axis*(.020f*size),.0055f*size,aged,6);
    }
}
inline void rails(const Workshop& a){
    // The two side guards are continuous tubes. The central gangway is
    // completely open, from the last rung through to the end of the board.
    bool close=a.px({-15.30f,10,0})>148;
    int n=close?16:9,b=close?11:6;constexpr float r=.024f;
    constexpr M enamel{240,235,211,LACQUER};
    for(float s:{-1.f,1.f}){
        V p{-15.30f,.16f,s*.38f};
        rod(p,{-15.30f,10.77f,s*.38f},r,enamel,n,false);
        anchor(p,Y,X,1.25f,close);
        V O=Z*s;
        bend({-15.30f,10.77f,s*.51f},-O*.13f,Y*.13f,r,enamel,b,n);
        rod({-15.30f,10.90f,s*.51f},{-15.30f,10.90f,s*1.055f},r,enamel,n,false);
        bend({-15.132f,10.90f,s*1.055f},-X*.168f,O*.168f,r,enamel,b,n);
        rod({-15.132f,10.90f,s*1.223f},{-12.158f,10.90f,s*1.223f},r,enamel,n,false);
        bend({-12.158f,10.722f,s*1.223f},Y*.178f,X*.178f,r,enamel,b,n);
        for(float x:{-15.09f,-14.055f,-13.015f,-11.98f}){
            V q{x,10,s*1.223f},e=q+Y*(x> -12.f?.722f:.90f);
            rod(q,e,r,enamel,n,false);anchor(q,Y,X,1,close);
            if(x< -12.f)rod(e-Y*.035f,e-Y*.019f,.026f,shine,n,false);
        }
        rod({-15.132f,10.442f,s*1.223f},{-11.985f,10.442f,s*1.223f},.014f,enamel,n,false);
        bend({-15.132f,10.442f,s*1.055f},-X*.168f,O*.168f,.014f,enamel,b,n);
        rod({-15.30f,10.442f,s*.38f},{-15.30f,10.442f,s*1.055f},.014f,enamel,n,false);
        // Painted warm-red and ochre collars at the front stanchions.
        for(float x:{-15.09f,-11.98f})for(int j=0;j<2;j++){
            float h=10.102f+.041f*j;rod({x,h,1.223f*s},{x,h+.022f,1.223f*s},.0247f,j?miele:cinnabar,n,false);
        }
        // Bent out to the column faces only, never across the ladder.
        for(int k=0;k<7;k++){
            float h=.354f+1.5375f*k;auto sh=station(sectionAt(h));
            if(k==0)sh=station(.001f);
            if(k==6)h=9.458f;
            V q{-15.30f,h,.38f*s},v{sh.rear+.028f,h,(sh.gap+.093f)*s};
            V mid=q+X*.205f;
            rod(q,mid,.026f,shine,n,false);rod(mid,v,.026f,steel,n,false);
            rod(q-Y*.041f,q+Y*.041f,.028f,shine,n,false);
            rod(v-X*.037f,v,.072f,steel,n);
            if(close)rod(q-Y*.042f,q-Y*.034f,.029f,aged,n,false);
        }
    }
    for(int k=1;k<=32;k++){
        float y=.16f+k*.3075f;V p{-15.30f,y,0};
        bool macro=a.sees(p,.48f)&&a.px(p)>191.f;
        int sides=macro?20:9;
        rod(p-Z*.38f,p+Z*.38f,.018f,nickel,sides,false);
        for(float s:{-1.f,1.f}){
            V d=Z*s;
            rod(p+d*.329f,p+d*.375f,.0207f,shine,sides,false);
            rod(p+d*.335f,p+d*.35f,.0212f,aged,sides,false);
            if(k%4==0)rod(p+d*.29f,p+d*.319f,.0183f,corallo,sides,false);
        }
        if(macro){
            // Knurl cut on the top 120 degrees; the smooth lower surface
            // still gives the foot and heel a single clean reflected line.
            for(int i=-4;i<=4;i++){
                V n=Y*cosf(i*.254f)-X*sinf(i*.254f),v=p+n*.01816f;
                strip(v-Z*.273f,v+Z*.273f,cross(Z,n)*.00062f,i%2?steel:nickel*.81f);
            }
            for(int j=-17;j<=17;j++){
                V a=p-X*.006f+Z*(.0146f*j)+Y*.0173f;
                line(a,a+Z*.0045f,.00049f,shine*.83f);
            }
        }
    }
}
} // namespace trampolino
inline void Workshop::tower()const{
    if(c.shot==AZZURRO || !casting({-12.8f,5.42f,0},6.65f))return;
    bool detail=px({-13.75f,5,0})>122;
    if(casting({-13.63f,.53f,0},1.88f)){
        sill({-13.606f,.204f,0},X,Z,1.985f,2.552f,.088f,.218f,lime);
        sill({-13.606f,.27f,0},X,Z,1.943f,2.471f,.057f,.177f,ottanio);
        sill({-13.606f,.347f,0},X,Z,1.914f,2.424f,.098f,.157f,salt);
        for(float s:{-1.f,1.f}){
            sill({-13.606f,.454f,s*.739f},X,Z,1.891f,.732f,.118f,.062f,lime);
            for(float d:{-1.f,1.f}){
                V v={-13.606f+d*.785f,.396f,1.144f*s};
                rod(v,v+Y*.031f,.034f,steel,8);rod(v+Y*.031f,v+Y*.056f,.022f,aged,6);
            }
        }
    }
    for(int side:{-1,1})trampolino::blade(side,detail);
    // Tie the two leaves high up. Seen along the axis, daylight runs
    // through the raised slot under the embossed rising-sun roundel.
    for(float h:{.506f,5.452f,8.155f,9.311f}){
        auto s=trampolino::station(trampolino::sectionAt(h));
        float w=s.nose-s.rear;
        pan({s.rear+w*.415f,h,0},w*.522f,h>8?.348f:.184f,s.gap*2+.229f,lime);
    }
    Front f({-12.526f,8.091f,0},Z);
    rod(f.at(0,0,-.386f),f.at(),.65f,.624f,lime,32);
    rod(f.at(),f.at(0,0,.022f),.565f,ottanio,32);
    ribbon(f.at(0,0,.023f),f.r*.533f,Y*.533f,0,turnS,.953f,brass,32);
    aurora(f.shift(0,-.117f,.024f),.438f,miele,edge);
    trampolino::platform(*this);trampolino::rails(*this);
}
} // namespace summer
