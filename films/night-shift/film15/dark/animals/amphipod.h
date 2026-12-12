#pragma once
#include "limb.h"
namespace animals::amphipods {
using driftwood::Space;
enum Shell{TERGUM=350,SIGHT,PERAEON,GNATHOPOD,ANTENNA,EPIMERON,EYESPOT};
struct Amphipod{
    int id;
    float L,t,curl,effort;
    V centre,tail,up,velocity;
};
struct Hopper:driftwood::Studio{
    const Amphipod& flea;
    int id,q;
    float size,L,t,tick,load;
    V dorsal[19];
    Space frame;
    Mat rind,pair,spot,buttress,cuticle,feeler,brush;
    Hopper(Scene&s,const Amphipod&k):Studio(s,k.L*detail(s,k.centre)),flea(k){
        id=k.id;size=g.size;L=k.L;t=k.t;
        q=size<4.8f?0:size<8.9f?1:size<17.4f?2:size<45.f?3:4;
        load=k.effort;
        tick=(t-87)*(22.619f+4.196f*h(id,430))+h(id,18)*TAU;
        frame=driftwood::local(k.centre,k.tail,k.up,L);
        V warm=mix(rgb(121,64,44),rgb(188,137,78),h(id,662));
        V lime=mix(rgb(145,133,124),rgb(220,204,176),h(id,61));
        V salt=mix(warm,lime,.217f+.72f*h(id,54));
        float age=.729f+.286f*h(id,919);
        float feeding=ss(.885f,.313f,load);
        V carapace=mix(salt,rgb(216,192,155),.436f*feeding);
        rind=Mat(carapace*age,.311f,TERGUM,.36f,.196f);
        cuticle=Mat(mix(lime,warm,.425f)*age,.26f,PERAEON,.4f,.179f);
        buttress=Mat(mix(lime,salt,.476f),.297f,EPIMERON,.36f,.311f);
        brush=Mat(lime,.326f,GNATHOPOD,.492f,.278f);
        feeler=Mat(mix(warm,lime,.387f),.26f,ANTENNA,.498f,.236f);
        spot=Mat(rgb(44,23,17),.778f,SIGHT,.209f,.083f);
        pair=Mat(mix(salt,warm,.72f)*.72f,.277f,EYESPOT,.31f,.14f);
        V p={0,0,0};
        dorsal[0]=p;
        for(int i=0;i<18;i++){
            float u=(i+.5f)/18.f;
            float bend=.613f-.974f*u-.483f*ss(.489f,.829f,u);
            bend-=(1.966f*k.curl+.168f*sinf(tick-3.37f*u))*ss(.463f,.979f,u);
            p+=V(cosf(bend),sinf(bend),.087f*load*sinf(tick*.74f-6.f*u)*sq(u))*(1.f/18);
            dorsal[i+1]=p;
        }
        p=dorsal[8];
        for(auto&v:dorsal)v=frame.on(v-p);
    }
    V at(float u)const{
        float d=sat(u)*18.f;int i=min(17,int(d));
        if(q==4)return spline(dorsal,u);
        return mix(dorsal[i],dorsal[i+1],d-i);
    }
    Space path(float u)const{
        V a=un(at(u+.026f)-at(u-.026f));
        return driftwood::local(at(u),a,un(cross(frame.f.c,a)),L);
    }
    float height(float u)const{
        float start=ss(0.f,.066f,u);
        float tip=.013f+.987f*ss(1.f,.696f,u);
        float head=.962f-.281f*ss(.27f,.068f,u);
        return (.132f+.023f*sin01(7.238f*u-1.11f))*head*(.049f+.951f*start)*(.15f+.85f*tip);
    }
    void casework()const{
        int rings[]={6,9,16,28,87};
        int sides[]={4,5,6,9,24};
        int n=rings[q];
        Space fields[88];
        for(int i=0;i<=n;i++){
            float u=i/float(n);
            V a=un(at(u+.024f)-at(u-.024f));
            V top=un(cross(frame.f.c,a));
            fields[i]={{at(u),a,top,frame.f.c},L};
        }
        net(s,n,sides[q],rind,[&](float u,float v)->Point{
            float phase=TAU*v,y=cosf(phase),z=sinf(phase);
            auto& a=fields[int(u*n+.49f)];
            float scute=u*12.186f-.439f+.127f*y+.081f*sq(z);
            float lip=ss(.083f,.224f,u)*ss(.96f,.821f,u);
            float rim=.991f+lip*(.043f*sinf(TAU*scute)-.052f*gaussian((fr(scute)-.857f)*11.49f));
            rim+=.021f*gaussian((u-.113f)*23.951f)*ss(.12f,.926f,y);
            float h=height(u)*rim;
            float dy=y*h*(y<0?.791f:.965f);
            float dx=h*(.084f+.204f*ss(.34f,-.63f,y))*ss(.113f,.327f,u);
            float dz=z*h*(.743f+.071f*y+.213f*ss(.249f,.141f,u));
            dz*=1-.136f*gaussian((u-.079f)*35.f)*ss(.783f,.147f,y);
            return {a.at(dx,dy,dz),{u,y,z}};
        });
        if(q==0)return;
        auto cranium=path(.088f);
        for(int side:{-1,1}){
            auto temple=cranium.yaw(.217f*side).pitch(-.24f);
            if(q>=3){
                lens(temple,{-.008f,.011f,.078f*side},{.041f,.044f,.0159f},pair,q>3?16:7,q>3?9:4);
                lens(temple,{-.019f,-.017f,.079f*side},{.024f,.019f,.0121f},pair,q>3?12:6,q>3?7:3);
            }
            // A kidney-shaped compound eye within a shallow hollow.
            int facets=q>3?16:q==3?7:4;
            lens(temple,{-.011f,.014f,.086f*side},{.031f,.032f,.0147f},spot,facets,max(3,facets/2));
            if(q>=3){
                lens(temple,{-.018f,-.003f,.087f*side},{.0218f,.0267f,.0119f},spot,facets,max(3,facets/2));
                if(q>3){
                    V u=temple.at(-.047f,.021f,.085f*side),v=temple.at(.02f,.038f,.101f*side);
                    tendon(s,u,u+temple.dir(.002f,.032f,.006f*side),v+temple.dir(-.014f,.014f,.002f*side),v,
                        L*.0044f,L*.0013f,buttress,12,5);
                    lens(cranium,{-.019f,-.062f,.06f*side},{.053f,.032f,.024f},cuticle,17,7);
                }
            }
        }
        if(q<=1)return;
        for(int i=0;i<10;i++){
            float u=.171f+i*.0713f;
            Space a=path(u);
            float h=height(u);
            for(int side:{-1,1}){
                float p=.681f-.099f*ss(.376f,.856f,u);
                V x=a.at(-.047f,h*.124f,h*p*side);
                V y=a.at(.019f,-h*1.084f,h*.436f*side);
                if(q<3){
                    s.tri(a.at(.051f,.01f,h*p*side),x,y,buttress);
                }else{
                    // Side plates overlap like the courses of an arch.
                    // The anterior four cover the stout proximal joints.
                    Space b=a.pitch(-.093f-.156f*i/10.f);
                    float form=i<4?.153f:i<7?.072f:.183f;
                    float taper=.976f-.261f*ss(6.17f,9.42f,float(i));
                    float back=i<4?.011f:.037f;
                    net(s,q==3?3:10,q==3?5:15,i<3?cuticle:buttress,[&](float u,float v)->Point{
                        float a=TAU*v,z=sinf(a),x=cosf(a),root=ss(.008f,.21f,u);
                        float rim=sqrtf(max(.003f,1.f-powf(abs(2.f*u-1.f),2.916f)));
                        float width=.051f*rim*(1.f+form*u);
                        float retreat=.011f+.036f*(i>=7)*sq(u);
                        float dx=width*x+back*u+retreat-.029f*(1.f-u);
                        float dy=(.376f-u*1.538f)*h*taper;
                        float dz=side*h*(.517f+.11f*root-.201f*u*u+.241f*z*rim);
                        return {b.at(dx,dy,dz),{u,z,x}};
                    });
                }
            }
        }
    }
    void paddle(int side)const{
        Space head=path(.061f);
        float f=sin01(.779f*tick+side*1.242f);
        V a=head.at(-.021f,.019f,side*.039f);
        V b=head.at(-.089f,.057f+.021f*f,side*.063f);
        V c=head.at(-.235f,.047f+.079f*f,side*.113f);
        if(q==1){
            spike(a,c,L*.0182f,L*.0023f,feeler,3);
        }else{
            spike(a,b,L*.017f,L*.012f,cuticle,4);
            tendon(s,b,head.at(-.154f,.082f,side*.088f),head.at(-.197f,.081f,side*.09f),c,
                   L*.0107f,L*.0014f,feeler,q>=3?5:2,3);
            V p=head.at(-.009f,-.039f,.056f*side);
            V q1=head.at(-.092f,-.026f,.081f*side);
            V e=head.at(-.332f,-.193f+.096f*f,side*(.119f+.098f*f));
            spike(p,q1,.017f*L,.014f*L,cuticle,4);
            tendon(s,q1,head.at(-.218f,.017f,.09f*side),head.at(-.273f,-.074f,.118f*side),e,.009f*L,.0009f*L,feeler,4,3);
        }
        auto tail=path(.936f);
        V u=tail.at(.158f,.067f+.031f*f,side*.047f);
        spike(tail.f.p,u,.0187f*L,.0024f*L,cuticle,3);
        if(q<2)return;
        if(q==4){
            V jaw=head.at(-.027f,-.074f,.032f*side);
            V tip=head.at(-.074f,-.122f+.021f*f,.018f*side);
            tendon(s,jaw,jaw+head.dir(-.037f,-.011f,.023f*side),
                tip+head.dir(.003f,-.009f,.014f*side),tip,.014f*L,.002f*L,pair,9,6);
            for(int j=0;j<3;j++){
                float u=.21f*j+.178f;
                V bulb=mix(a,b,u);
                shank(bulb,bulb+head.dir(-.013f,.042f,.022f*side),head.dir(.001f,.013f,.005f*side),
                    L*.0013f,L*.00021f,brush,4);
            }
            s.ball(a,.018f*L,cuticle,9,5);s.ball(b,.013f*L,buttress,9,5);
            V end=tail.at(.17f,-.015f+.037f*f,side*.063f);
            V hold=tail.at(.02f,.007f,side*.02f);
            petal(hold,end,tail.dir(-.004f,.011f,-.008f*side),tail.dir(.003f,.021f,.011f*side),cuticle,L,.33f);
            shank(hold,u,tail.dir(0,.019f,side*.013f),.0141f*L,.00197f*L,feeler,5);
        }
        for(int i=0;i<7;i++){
            float f=sin01(tick*(i<2?.41f:.721f)+1.338f*i+1.113f*side);
            float u=.175f+.0713f*i;
            Space a=path(u);
            V root=a.at(.008f,-.089f,.076f*side);
            float sign=i<4?-1:1;
            V knee=a.at(sign*(.056f+.044f*f),-.121f-.029f*f,side*(.086f+.071f*f));
            float reach=i<2?.13f:.23f+.063f*(i>4);
            V pad=a.at(sign*reach*(.666f+.337f*f),-.196f-.041f*load,side*(.056f+.037f*f));
            if(q==2){
                if(i%2==0)spike(root,pad,L*.015f,L*.005f,cuticle,3);
                continue;
            }
            V cuff=mix(knee,pad,.61f)+a.dir(sign*.017f,-.046f,side*.007f);
            if(q==4){
                V hinge=mix(cuff,pad,.577f)+a.dir(.005f,.006f,.013f*side);
                shank(root,knee,a.dir(.014f*sign,.006f,.003f*side),.0154f*L,.013f*L,cuticle,5);
                shank(knee,cuff,a.dir(-.002f,-.004f,.01f*side),.0126f*L,.0093f*L,buttress,5);
                shank(cuff,hinge,a.dir(-.002f,-.007f,.003f*side),.008f*L,.0053f*L,brush,4);
                shank(hinge,pad,a.dir(.003f,-.004f,.002f*side),.005f*L,.0024f*L,feeler,4);
                s.ball(knee,.0137f*L,cuticle,8,5);s.ball(cuff,.00993f*L,buttress,7,4);
                V hook=pad+a.dir(-sign*.008f,-.013f,-.004f*side);
                spike(pad,hook,.0031f*L,.00088f*L,pair,5);
                for(int j=0;j<4;j++){
                    V start=mix(knee,cuff,(j+.43f)*.25f);
                    V tip=start+a.dir(.012f*sign,-.024f,side*.0187f);
                    spike(start,tip,L*.00126f,L*.00026f,brush,4);
                }
            }else{
                spike(root,knee,.0163f*L,.013f*L,cuticle,4);
                spike(knee,cuff,.012f*L,.0099f*L,buttress,4);
                spike(cuff,pad,.0088f*L,.0027f*L,brush,3);
            }
            if(i<2){
                V grip=mix(cuff,pad,.461f);
                auto palm=driftwood::local(grip,pad-cuff,a.f.a,L);
                lens(palm,{0,0,0},{.038f,.025f,.013f},cuticle,q>3?14:7,q>3?8:4);
                V tip=pad+a.dir(.039f,.033f,-.022f*side);
                tendon(s,pad,pad+a.dir(.014f,.011f,.004f*side),tip-a.dir(.008f,.001f,0),tip,
                    .0082f*L,.0017f*L,brush,q>3?7:2,q>3?6:3);
            }
        }
        for(int i=0;i<3;i++){
            float z=.668f+.068f*i;
            float kick=sinf(tick-.866f*i+.382f*side);
            Space a=path(z);
            V root=a.at(.018f,-.073f,.017f*side);
            V end=a.at(.046f+.112f*kick,-.189f+.06f*sq(kick),.077f*side);
            petal(root,end,a.dir(.032f,0,.01f*side),a.dir(-.0161f,.003f,.02f*side),cuticle,L,.61f);
            Space b=path(.841f+.062f*i);
            V back=b.at(.137f,.014f+.013f*kick,side*.081f);
            spike(b.at(.031f,-.036f,.011f*side),back,.012f*L,.0041f*L,buttress,3);
            spike(back,back+b.dir(.052f,.016f,-.023f*side),.0052f*L,.00071f*L,brush,3);
        }
    }
    void draw()const{
        s.velocity=flea.velocity;
        s.shadow=size>=4.93f;
        casework();
        if(q>0)for(int side:{-1,1})paddle(side);
    }
};
inline void shade(const Hit&h,Mat&m,V&n){
    if(m.tag==TERGUM){
        V a=h.uv;
        float seam=fr(a.x*12.186f-.439f+.127f*a.y+.081f*sq(a.z));
        float r=ss(.376f,.942f,a.x);
        float line=gaussian((seam-.848f)*12.617f);
        float light=ss(.447f,.938f,abs(a.z));
        float organ=ellipse((a.x-.353f)*6.863f,(a.y+.192f-.03f*sinf(16.8f*a.x))*3.087f);
        float speckle=ss(.66f,.922f,noise(76.53f*a.x,12.496f*a.y+7.617f*a.z,117));
        float depth=gaussian(a.z*13.518f)*ss(.415f,.917f,a.y);
        m.base=mix(m.base,rgb(144,64,29),organ*.694f);
        float silt=noise(a.x*38.37f,14.87f*a.y+a.z*3.69f,49);
        float ink=gaussian((a.y-.063f*sinf(28.f*a.x)-.118f)*19.81f);
        float stripe=arc(a.x,.211f,.314f,.646f,.893f)*ink;
        m.base=mix(m.base,rgb(146,71,34),stripe*(.18f+.28f*silt));
        m.base*=.937f+.243f*silt+.164f*light+.17f*depth-.162f*r-.412f*line-.237f*speckle;
        n=stipple(n,.091f*line+.048f*sin01(TAU*seam),-.132f*line);
    }else if(m.tag==SIGHT){
        float cells=noise(h.uv.x*14.3f,h.uv.y*13.9f+.731f*h.uv.z,617);
        m.base=mix(rgb(24,14,9),rgb(82,38,21),sq(cells));
        m.rough=.098f+.073f*cells;
    }else if(m.tag==PERAEON||m.tag==EPIMERON){
        float edge=ss(.71f,.986f,h.uv.x),grain=noise(15.f*h.uv.x,h.uv.z*11.89f+8.737f*h.uv.y,781);
        m.base*=.784f+.269f*grain+.194f*edge;
        m.trans+=edge*.18f;
    }
}
}
