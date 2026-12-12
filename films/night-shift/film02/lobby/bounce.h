#pragma once
#include "optics.h"
namespace solaire {
// The high garden return faces a limestone villa across the side street.
// Its bounced light strikes the first metres of the dolly at a rake. Use
// window-space projection for the penumbra on the bristles and on the tiles.
struct Arcade {
    static constexpr float ratio=.4123f,slope=.5247f;
    static constexpr int w=1184,h=448;
    vector<float> depth;
    static V project(V p){
        float x=5.86f-p.x;
        return {p.z-slope*x,p.y+ratio*x,p.x};
    }
    static V tex(V p){V q=project(p);return {(q.x-1.20f)*251.f,(q.y-2.60f)*287.f,p.x};}
    Arcade(const Scene&s){
        depth.assign(w*h,-50.f);
        for(int j=0;j<s.machineEnd;j++){
            const auto&t=s.faces[j];
            if(t.m.texture==FLOOR||t.m.emit>1.1f||min({t.a.x,t.b.x,t.c.x})>5.79f)continue;
            V a=tex(t.a),b=tex(t.b),c=tex(t.c);
            raster<true>(depth,nullptr,w,h,a,b,c,0);
        }
    }
    float transmission(V p,float nl)const{
        V q=project(p);
        if(q.x<1.215f||q.x>5.836f||q.y<2.685f||q.y>4.003f)return 0;
        float pen=.024f+.008f*max(.01f,5.86f-p.x);
        float opening=min(min(q.x-1.341f,5.701f-q.x),min(q.y-2.796f,3.894f-q.y));
        float bright=step(-pen,pen,opening);
        float post=distline(q.x-1.34f,1.09f);
        bright*=.11f+.89f*step(.039f-pen,.039f+pen,post);
        bright*=.38f+.62f*step(.018f-pen,.018f+pen,abs(q.y-3.555f));
        V uv=tex(p);int i=int(uv.x),j=int(uv.y);
        if(i<2||i>=w-2||j<2||j>=h-2)return 0;
        const float*d=depth.data()+i+w*j;float z=p.x+.003f+min(.020f,.0056f/max(nl,.08f));
        float a=uv.x-i,b=uv.y-j;
        float filters=lerp(lerp(d[0]<z,d[1]<z,a),lerp(d[w]<z,d[w+1]<z,a),b);
        float wide=((d[-w-1]<z)+(d[-w+1]<z)+(d[w-1]<z)+(d[w+1]<z))*.25f;
        return bright*(filters*.63f+wide*.37f);
    }
};
inline const V sideLight=norm(V(1,.4123,-.5247));
}
