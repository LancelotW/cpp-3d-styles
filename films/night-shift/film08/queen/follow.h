#pragma once
#include "actor.h"
namespace loge {
// The moving beam uses a small second camera where the limelight is.
// Its stop is circular. Silks and plaster receive the shadow of the
// Queen at the angle of the lamp, independently of the viewing lens.
struct Follow {
    V o,d,x,y;
    Buffer depth;
    float half,lens;
    void init(V source,V aim,float radius,int n){
        o=source;d=unit(aim-o);x=unit(cross(Y,d));y=cross(d,x);
        depth.reset(n,n,false);half=n*.5f;
        lens=(half*.823f)*len(aim-source)/radius;
        auto proj=[&](V p){V v=p-o;float k=1.f/dot(v,d);return V{half+lens*k*dot(v,x),half+lens*k*dot(v,y),k};};
        for(auto& t:mesh){
            if(t.mat.kind==LIGHT||t.layer==LUSTRE)continue;
            depth.scan(proj(t.a),proj(t.b),proj(t.c),-1);
        }
    }
    float sample(V p,V normal,float nl,bool detailed)const{
        V v=p-o;
        float z=dot(v,d),iz=1.f/z;
        float fx=half+lens*dot(v,x)*iz-.5f,fy=half+lens*dot(v,y)*iz-.5f;
        int ix=int(fx),iy=int(fy);
        int n=depth.w;
        if(ix<14||ix>=n-14||iy<14||iy>=n-14)return 1.f;
        const auto* map=&depth.z[iy*n+ix];
        float h=fx-ix,k=fy-iy;
        float plane=min(-.186f,dot(normal,v));
        float sx=dot(normal,x)/(plane*lens),sy=dot(normal,y)/(plane*lens);
        float bias=(.331f+.38f*(1.f-nl))*iz/(max(.19f,nl)*lens);
        float gate=iz+bias;
        auto check=[&](int i,int j){return map[i+n*j]-(gate+(i-h)*sx+(j-k)*sy);};
        auto test=[&](float a,float b){
            int i=int(floorf(a)),j=int(floorf(b));
            a-=i;b-=j;
            float l=lerp(float(check(i,j)<0),float(check(i+1,j)<0),a);
            float r=lerp(float(check(i,j+1)<0),float(check(i+1,j+1)<0),a);
            return lerp(l,r,b);
        };
        float mid=max(max(check(0,0),check(0,1)),max(check(1,0),check(1,1)));
        // On the set a softly defocused silhouette appears behind her
        // at the full throw to the back cloth. The four probe positions
        // extend into that softness from either side of the silhouette.
        if(!detailed){
            float probe=max(max(check(-9,-4),check(9,4)),max(check(4,-9),check(-4,9)));
            mid=max(mid,.72f*probe);
        }
        if(mid<.0000002f)return 1.f;
        float width=clamp(mid*lens*(detailed?.079f:.041f),1.16f,detailed?6.88f:11.1f);
        static constexpr float taps[][2]={
            {-.928f,.21f},{-.561f,-.587f},{.101f,-.869f},{.781f,-.384f},
            {.77f,.386f},{.159f,.904f},{-.437f,.591f},{-.23f,-.297f},
            {.096f,.372f},{.415f,-.105f},{-.421f,.162f},{.593f,.762f},
            {.891f,-.073f},{.474f,-.708f},{-.035f,-.545f},{-.719f,.403f}};
        float sum=1.81f*test(h,k);
        int count=detailed?10:16;
        for(int j=0;j<count;j++)sum+=test(h+width*taps[j][0],k+width*taps[j][1]);
        return sum/(count+1.81f);
    }
};
}
