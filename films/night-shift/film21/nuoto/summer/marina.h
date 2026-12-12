#pragma once
#include "riviera.h"

namespace summer::marina {
// Traditional lateen, broad in the beam, with a raking stem and a slender
// fork to support the yard. The canvas bellies away from all three ropes.
struct Barca {
    const Workshop& a;
    V p,d,w,y;
    float size;
    int seed;
    Barca(const Workshop& a,V q,float angle,float scale,int s,float speed):a(a),size(scale),seed(s){
        float h=.065f*sinf(a.t*1.27f+s)+.028f*cosf(a.t*1.91f-s*.55f);
        d=horizontal(angle+.027f*sinf(.34f*a.t+s));
        V across=cross(Y,d);
        w=across*cosf(h)-Y*sinf(h);y=Y*cosf(h)+across*sinf(h);
        p=q+d*(a.t*speed)+Y*(.079f*sinf(.937f*a.t+s));
    }
    V at(float x,float height,float z=0)const{return p+(d*x+y*height+w*z)*size;}
    void sail(V A,V B,V C,M colour,int mode)const{
        int n=10,m=4;
        float breath=.756f+.129f*sinf(a.t*1.991f+seed);
        auto point=[&](float u,float v){
            V front=mix(A,B,u),rear=mix(C,B,u);
            float b=breath*size*sinf(piS*v)*(.76f+.74f*sinf(piS*u))*(1-u);
            return mix(front,rear,v)+w*b+y*(.053f*b*sinf(u*9.74f+a.t));
        };
        for(int i=0;i<n;i++){
            M m0=colour*(.966f+.045f*grainS(i,seed));
            if(mode==1&&(i==2||i==3))m0=M(195,87,60,LINEN);
            if(mode==2&&(i==1||i==2))m0=M(212,152,57,LINEN);
            if(mode==3&&i==1)m0=fr;
            float u=float(i)/n,h=(i+1.f)/n;
            for(int j=0;j<m;j++){
                float v=j/float(m),t=(j+1.f)/m;
                quad(point(u,v),point(u,t),point(h,t),point(h,v),m0);
            }
            if(i%2==0)stringer(m,.014f*size,[&](float v){return point(u,v);},m0*.866f);
        }
    }
    void draw()const{
        if(!a.sees(at(0,4.56f),size*7.69f))return;
        constexpr M lapis{30,86,115,PAINT};
        M hull=seed%2?russet:lapis;
        for(float side:{-1.f,1.f}){
            auto keel=[&](float u,int station){
                float x=u*2-1,z=powf(range(sinf(piS*u)),.62f)*(1.13f-.159f*x);
                float q=.47f+.23f*x*x+.09f*x;
                switch(station){
                    case 0:{V point=at(x*3.82f,-.176f,z*.658f*side);point.y=-5.005f;return point;}
                    case 1:return at(x*3.984f,.099f,z*.837f*side);
                    case 2:return at(x*4.217f,q*.77f,z*side);
                    case 3:return at(x*4.309f,q,z*1.009f*side);
                    default:return at(x*4.335f,q+.119f,z*1.028f*side);
                }
            };
            for(int i=0;i<12;i++){
                float u=i/12.f,v=(i+1.f)/12;
                for(int k=0;k<4;k++){
                    M m=k==3?hull:k==2?miele:k==1?fr:hull*.713f;
                    quad(keel(u,k),keel(u,k+1),keel(v,k+1),keel(v,k),m);
                }
                quad(keel(u,4),keel(v,4),at((2*v-1)*4.315f,.516f),at((2*u-1)*4.315f,.516f),oak);
            }
        }
        // A shallow hatch under the main sheet, complete with square lights.
        box(at(-.947f,.767f),d*(1.123f*size),y*(.297f*size),w*(.626f*size),china);
        box(at(-.947f,1.064f),d*(1.204f*size),y*(.060f*size),w*(.771f*size),hull);
        for(float s:{-1.f,1.f})for(int j=0;j<3;j++)rect(at(-1.61f+j*.624f,.814f,s*.631f),d*(.21f*size),y*(.121f*size),navy);
        V boom=at(.917f,1.644f),tip=at(-3.699f,1.534f,.239f),head=at(.263f,9.187f);
        rod(at(.992f,.474f),head,.082f*size,.046f*size,walnut,6,false);
        rod(boom,tip,.048f*size,oak,6,false);
        line(head,at(4.29f,.756f),.021f*size,fr);line(head,at(-4.191f,.75f),.014f*size,ink);
        for(int s:{-1,1})line(head,at(.06f,.514f,s*.984f),.016f*size,china);
        sail(boom,head-y*(.251f*size),tip,seed%4==3?M(222,140,78,LINEN):fr,seed%4);
        sail(at(3.969f,1.013f),head+d*(.127f*size)-y*(.423f*size),at(1.336f,1.349f,.327f),fr,0);
        V l=head-d*(1.422f*size)-y*(.166f*size)+w*(.321f*size*sinf(seed+a.t*2.f));
        tri(head,head-y*(.417f*size),l,cinnabar);
    }
};
// A receding promontory in several bands of sun-bleached limestone.
// Steps are shared by the villas and their little retaining walls.
inline void promontory(const Workshop& a,Front f,float span,float height,int seed,bool full){
    if(!a.sees(f.at(0,height*.51f,-7.43f),span*.638f+6.f))return;
    // A low toe at sea level, three ledges, the ledge supporting the
    // village and a last green shelf. The shore curves all the way around
    // at its tip: no ridge carried past the last point of land.
    auto h=[&](float u){
        float k=ease((1-u)/.219f);
        return -5.f+(height+5.f)*powf(k,.62f)*(.777f+.117f*sinf(4.12f*u)+.069f*sinf(16.08f*u+.152f));
    };
    constexpr int lines=57;
    auto pt=[&](int i,int j){
        float u=i/float(lines),heel=ease((1-u)/.172f);
        float r=sin(6.31f*u)*2.611f+1.928f*cosf(14.51f*u)+.631f*sinf(50.936f*u);
        float depth=r+grainS(i,j,seed)*.72f;
        float y=h(u);
        float x=(u-.5f)*span;
        static constexpr V profile[]={{0,2.183f},{.087f,1.88f},{.147f,1.029f},{.226f,.827f},
            {.456f,.619f},{.551f,.514f},{.61f,.023f},{.78f,-.193f},{.82f,-.758f},
            {.96f,-1.832f},{1.003f,-2.258f},{1.064f,-5.812f},{1.138f,-11.479f},{0,-19.641f}};
        float k=profile[j].x;
        if(k>.001f)k+=(grainS(i,j/3,seed*7)-.5f)*.052f;
        float pos=profile[j].y*heel;
        float shift=(grainS(i,j,seed*35)-.5f)*.33f+(1-heel)*std::min(pos,0.f)*.17f;
        return f.at(x+shift,along(-5.012f,y,k),depth+pos);
    };
    constexpr M bands[]={{89,113,112,MATTE},{142,141,128,MATTE},{187,165,130,MATTE},
       {218,190,153,MATTE},{194,171,132,MATTE},{122,127,88,MATTE},{218,188,148,MATTE},
       {154,150,108,MATTE},{201,182,148,MATTE},{166,154,103,MATTE},{126,142,90,MATTE},
       {95,131,86,MATTE},{85,116,82,MATTE}};
    for(int i=0;i<lines;i++)for(int j=0;j<13;j++){
        M m=bands[j]*(.806f+.216f*grainS(i,j,seed));
        V A=pt(i,j),B=pt(i+1,j),C=pt(i+1,j+1),D=pt(i,j+1);
        tri(A,B,C,m);tri(C,D,A,m*(.93f+.141f*grainS(i,68+j,seed)));
    }
    for(int k=0;k<56;k++){
        // The next outcrop keeps its location as the last one leaves frame.
        Tin shuffle(seed+811*k);
        int i=std::min(lines-2,int(shuffle.r(1,lines-1.f)));
        float r=shuffle.r(.43f,1.45f)*ease((1-i/float(lines))/.15f);
        bool high=(k%3==0);
        V p=pt(i,high?10:1);
        if(r<.074f||!a.sees(p,r*2))continue;
        if(high){
            borgo::ceppo(p,f.r,r*1.07f,1.2f,verdeggiare::olive*shuffle.r(.73f,1.04f),i*17+seed);
        }else{
            V z=p+f.f*(r*.612f);
            z.y=-4.941f;
            V cap=z+Y*(r*shuffle.r(.32f,1.016f));
            for(int j=0;j<6;j++){
                V A=z+horizontal(turnS*j/6)*(r*.913f)-Y*.063f;
                V B=z+horizontal(turnS*(j+1)/6)*(r*.913f)-Y*.063f;
                tri(A,B,cap,bands[2]*shuffle.r(.64f,.991f));
            }
        }
    }
    for(int i=0;i<6;i++){
        float u=.11f+.121f*i;
        V p=f.at((u-.5f)*span,h(u),-5.476f);
        int m=seed+i*145;
        if(i%2==1||i==4){
            Front q(p,f.r);
            if(!a.sees(q.at(0,2.546f),8.214f))continue;
            q.block(0,-.93f,-1.65f,7.477f,3.168f,7.299f,borgo::biscotto*.856f);
            q.block(0,.779f,-1.65f,7.732f,.344f,7.657f,borgo::marmo);
            borgo::villino(a,q.shift(0,.921f,0),5.769f,5.383f,i==3?2:1,3,m,
                           i==3?borgo::vaniglia:salt,borgo::bosco,0);
        }else if(full)borgo::pino(a,p-Y*1.433f,5.648f+2.679f*grainS(seed,i),m);
        for(int j=0;j<2;j++){
            V q=f.at((u-.5f)*span+2.991f+1.235f*j,h(u)-1.7f,-4.926f+j*.913f);
            borgo::cipresso(a,q,5.437f+4.17f*grainS(i,j,m),m+117*j);
        }
    }
}
inline void scogli(const Workshop& a){
    promontory(a,Front({-117.51f,0,-101.37f},horizontal(1.455f)),52.347f,6.146f,706,true);
    promontory(a,Front({-58.695f,0,79.537f},horizontal(.097f)),41.235f,5.52f,303,true);
}
} // namespace summer::marina

namespace summer {
inline void Workshop::coast()const{
    if(c.shot==DEEP||c.shot==TOES||c.shot==PLAN||c.shot==READY)return;
    marina::scogli(*this);
    static constexpr float sea=-5;
    struct Yacht{float x,z,angle,scale,knots;int id;};
    static constexpr Yacht craft[]={
       {-107.63f,-13.566f,1.364f,.856f,.078f,19},
       {-132.65f,15.956f,4.956f,.783f,.065f,100},
       {-36.87f,61.913f,.441f,.881f,.257f,95},
       {-29.44f,118.21f,-.254f,1.043f,.072f,37},
       {-7.416f,84.17f,.471f,.783f,.038f,107}
    };
    for(auto& v:craft)marina::Barca(*this,{v.x,sea,v.z},v.angle,v.scale,v.id,v.knots).draw();
}
} // namespace summer
