#pragma once
#include "arcade.h"
#include "column.h"
#include "hand.h"
#include "cranium.h"

namespace reef {
// During winter the skin department owns the visible envelope. Fold only
// concealed surfaces into it until their local covering has begun to recede.
// At full reveal the vertices are identical to the following vault shot.
struct Underneath:Scene{
    Scene& out;
    enum Group{RACK,BACK,BEAK,FLIP} which=RACK;
    float reveal=0.f;
    static constexpr int samples=96;
    std::array<V,samples+1> axis;
    std::array<V,2*(samples+1)> hands;
    explicit Underneath(Scene&s):Scene(s.cam,s.s,s.shot,s.t),out(s){
        pose=s.pose;loss=s.loss;
        for(int j=0;j<=samples;j++){
            float a=j/float(samples);
            V v=pose.spine(mix(-7.f,6.43f,a));
            v.y=mix(v.y,max(dark::bed(v.x,v.z)+.041f,v.y-.331f),ss(.33f,.82f,loss));
            axis[j]=v;
            hands[j]=pose.fin(-1,a,.412f);
            hands[j+samples+1]=pose.fin(1,a,.412f);
        }
    }
    void begin(Group g,float a,float b){which=g;reveal=ss(a,b,loss);}
    dark::Vertex draw(dark::Vertex v)const{
        if(reveal>=.999999f)return v;
        float x=sat((v.p.x+7.f)/13.43f)*samples;
        int k=min(int(x),samples-1);
        V centre=mix(axis[k],axis[k+1],x-k);
        float mixin=1.f-reveal;
        if(which==FLIP){
            int side=v.p.z<0?0:samples+1;
            V p=hands[side],d=hands[samples+side]-p;
            float t=sat(dot(v.p-p,d)/len2(d))*samples;
            int q=min(samples-1,int(t));t-=q;q+=side;
            V b=mix(hands[q],hands[q+1],t);
            centre=mix(centre,b,ss(.647f,.991f,abs(v.p.z)));
        }
        float factor=which==FLIP?.254f:which==BACK?.478f:which==BEAK?.391f:.681f;
        v.p=mix(v.p,centre,mixin*(1.f-factor));
        return v;
    }
    void triangle(const dark::Vertex&a,const dark::Vertex&b,const dark::Vertex&c,const Mat&m)override{
        out.triangle(draw(a),draw(b),draw(c),m);
    }
};
inline void anatomy(Scene&s){
    if(s.shot==dark::WINTER&&s.loss<.769f){
        if(s.loss<=.10f)return;
        Underneath coat(s);
        coat.begin(Underneath::RACK,.105f,.284f);ribs(coat);
        if(s.loss>.196f){
            coat.begin(Underneath::BACK,.197f,.58f);spine(coat);
        }
        if(s.loss>.327f){
            coat.begin(Underneath::BEAK,.329f,.735f);head(coat);remnants(coat);
        }
        if(s.loss>.361f){
            coat.begin(Underneath::FLIP,.362f,.728f);flippers(coat);
        }
    }else{
        spine(s);ribs(s);flippers(s);head(s);remnants(s);
    }
}
}
