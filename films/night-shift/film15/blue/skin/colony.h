#pragma once
#include "features.h"
namespace cetus {

// Atlas coordinates are span and section angle on the two foils, station
// and latitude elsewhere. Negative angles pass around the leading edge.
struct Mooring{
    Part field;
    int side;
    float u,v;
    V point(const Pose&p)const{
        if(field==HIDE)return p.skin(u,v,side);
        float c=.5f-.5f*cosf(v);
        float f=sinf(v)>=0?1.f:-1.f;
        return p.cover(side,u,c,f,field==TAIL);
    }
    Mooring shift(float x,float a)const{
        return {field,side,field==HIDE?clip(u+x,-6.993f,6.408f):clip(u+x,.006f,.995f),v+a};
    }
    BedPoint frame(const Pose&p,float&dx,float&dy)const{
        float eps=field==HIDE?.00131f:.00032f;
        constexpr float da=.0024f;
        V centre=point(p);
        V ex=(shift(eps,0).point(p)-shift(-eps,0).point(p))/(2*eps);
        V ey=(shift(0,da).point(p)-shift(0,-da).point(p))/(2*da);
        dx=max(len(ex)/p.scale,field==HIDE?.47f:1.72f);
        dy=max(len(ey)/p.scale,field==HIDE?.104f:.043f);
        V n=un(cross(ex,ey))*side;
        if(field==HIDE&&dot(n,centre-p.spine(u))<0)n=-n;
        return {centre,n,un(ex),un(cross(n,ex))};
    }
};
struct Recruit{
    Mooring m;
    float radius;
    int id;
    V rest;
    bool vacant;
};
struct Colony {
    vector<Recruit> shells;
    Pose neutral;
    Colony(bool mother){
        neutral.s=2.03f;
        if(mother)neutral.mode=MOTHER;
        auto outcrop=[&](Mooring home,int seed,int number,float width,float length,float large){
            float du,dv;
            home.frame(neutral,du,dv);
            if(mother)seed+=21131;
            RNG random(seed);
            int success=0;
            int candidates=number*17;
            for(int j=0;j<candidates&&success<number;j++){
                float a=random(-PI,PI);
                float d=success?powf(random(),.62f):0;
                float x=width*cosf(a)*d,y=length*sinf(a)*d;
                float radius=large*(success?
                    mix(.276f,.947f,powf(random(),1.33f))*(1-.317f*d):1.f);
                if(j>number*6)radius*=.73f;
                bool cast=success>1&&random.test(.108f);
                float dv1=dv;
                // Integrate approximately along the strongly rounded leading
                // edge. A fixed angular offset would throw the upper recruits
                // far up the blade and pinch those above the crest together.
                Mooring spot=home.shift(x/du,y/dv);
                if(spot.field!=HIDE&&success){
                    V p0=home.shift(x/du,0).point(neutral);
                    float stretch=len(spot.point(neutral)-p0)/max(.0001f,abs(y));
                    dv1*=clip(stretch,.67f,2.84f);
                    spot=home.shift(x/du,y/dv1);
                }
                V pos=spot.point(neutral);
                bool ok=true;
                for(auto&b:shells)if(len2(b.rest-pos)<sq((radius+b.radius)*(cast?.82f:.93f))){ok=false;break;}
                if(!ok)continue;
                int id=int(mixhash(key(seed,success,817))&65535);
                shells.push_back({spot,radius,id,pos,cast});
                success++;
            }
        };
        auto wing=[&](int k,int id,float t,float a,int count,float w,float l,float r){
            outcrop({WING,k,t,a},6731+id*91+81*k,count,w,l,r);
        };
        if(!mother){
            wing(-1,1,.315f,.039f,6,.079f,.064f,.023f);
            wing(-1,2,.482f,-.262f,9,.094f,.077f,.026f);
            wing(-1,3,.551f,.137f,16,.131f,.085f,.033f);
            wing(-1,4,.565f,-.291f,8,.097f,.047f,.021f);
            wing(-1,5,.583f,.43f,3,.045f,.051f,.016f);
            wing(-1,6,.634f,-.11f,14,.106f,.103f,.0308f);
            wing(-1,7,.643f,.475f,6,.092f,.075f,.023f);
            wing(-1,8,.709f,-.041f,4,.052f,.051f,.0142f);
            wing(-1,9,.714f,.38f,6,.073f,.079f,.021f);
            wing(-1,10,.775f,.093f,12,.11f,.079f,.0298f);
            wing(-1,11,.823f,-.292f,3,.056f,.067f,.022f);
            wing(-1,12,.8801f,-.206f,13,.096f,.067f,.0246f);
            wing(-1,13,.933f,.126f,7,.062f,.073f,.0229f);
            wing(-1,14,.965f,.14f,4,.043f,.057f,.0132f);
            wing(1,1,.404f,.08f,7,.089f,.077f,.021f);
            wing(1,2,.621f,-.326f,9,.119f,.104f,.0307f);
            wing(1,3,.702f,.19f,15,.121f,.089f,.028f);
            wing(1,4,.829f,-.028f,14,.106f,.073f,.0293f);
            wing(1,5,.913f,.21f,9,.096f,.06f,.0237f);
            wing(1,6,.962f,.19f,3,.061f,.038f,.017f);
        }else{
            for(int k:{-1,1}){
                wing(k,19,.64f,.132f*k,3,.09f,.071f,.018f);
                wing(k,25,.768f,.033f,7,.073f,.055f,.024f);
                wing(k,42,.904f+.025f*k,.12f,4,.061f,.054f,.0174f);
            }
        }
        for(int k:{-1,1}){
            float delta=.034f*k+(mother?.047f*k-.032f:0.f);
            int count=mother?5:14;
            outcrop({HIDE,k,-6.739f+delta,2.018f},6493+k*97,count,.102f,.096f,.0312f);
            outcrop({HIDE,k,-6.538f-delta,1.921f},4837+k*24,count+4,.152f,.073f,.0262f);
            outcrop({HIDE,k,-6.042f+.17f*k,1.832f},2881+k*91,count-4,.13f,.063f,.0277f);
            if(mother)continue;
            outcrop({HIDE,k,-5.397f-.186f*k,1.765f},1787+k*137,10,.13f,.071f,.0332f);
            outcrop({HIDE,k,-5.166f+.153f*k,1.793f},7871+k*741,4,.065f,.049f,.0211f);
            outcrop({HIDE,k,-4.408f+.076f*k,1.727f},6178+k*481,8,.106f,.059f,.0223f);
            outcrop({HIDE,k,-3.792f-.041f*k,1.673f},23447+k*17,3,.049f,.042f,.014f);
            outcrop({HIDE,k,-6.22f-.205f*k,1.235f},1392+k*97,5,.088f,.062f,.023f);
            outcrop({HIDE,k,-5.107f+.133f*k,1.257f},1941+k*519,4,.081f,.064f,.017f);
            outcrop({HIDE,k,-4.113f+.09f*k,1.392f},991+int(h(k)*911),4,.068f,.058f,.0176f);
            outcrop({TAIL,k,.763f-.047f*k,.126f},2391+k*107,4,.046f,.031f,.014f);
            outcrop({TAIL,k,.411f-.126f*k,PI+.17f},3141+k*837,5,.052f,.041f,.017f);
        }
        if(!mother){
            // Very young recruits fit into the shelter of a large colony.
            // Leave whole reaches of the white paddle clear between reefs.
            size_t mature=shells.size();
            for(size_t k=0;k<mature;k++){
                auto host=shells[k];
                if(host.vacant||host.radius<.0133f||host.m.field!=WING)continue;
                if(host.m.side>0&&h(host.id,107)>.29f)continue;
                if(h(host.id,317)<.24f)continue;
                int number=int(3+10*h(host.id,857));
                float du,dv;
                host.m.frame(neutral,du,dv);
                float theta=TAU*h(host.id,591);
                float dst=host.radius*1.135f;
                auto q=host.m.shift(dst*cosf(theta)/du,dst*sinf(theta)/dv);
                outcrop(q,host.id+67131,number,.024f,.017f,.0047f+.0021f*h(host.id,148));
            }
            outcrop({HIDE,-1,-6.868f,2.431f},3591,19,.119f,.097f,.0349f);
            outcrop({HIDE,1,-6.842f,2.697f},5631,14,.12f,.082f,.026f);
            outcrop({HIDE,-1,-6.637f,2.572f},5731,6,.062f,.057f,.022f);
            outcrop({TAIL,-1,.719f,PI+.558f},9481,8,.065f,.04f,.0157f);
            outcrop({TAIL,-1,.683f,PI+.121f},1291,3,.049f,.041f,.0138f);
        }
        // Keep the compact IDs unique within an individual so the
        // shutter can recover the exact support of every shell sample.
        vector<unsigned char> busy(65536,0);
        for(auto& b:shells){
            while(!b.id||busy[b.id])b.id=(b.id+1)&65535;
            busy[b.id]=1;
        }
    }
};
inline const Colony& colony(bool mother){
    if(mother){static const Colony adult(true);return adult;}
    static const Colony old(false);return old;
}
}
