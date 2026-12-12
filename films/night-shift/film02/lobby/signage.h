#pragma once
#include "stage.h"
#include "../../common/type.h"
#include <map>
#include <memory>

namespace solaire {
// All typography lives on a physical plaque. A worn bevel and slight
// surface relief separate the letters from the stained backing.
struct Sign{
    V center,u;float width,height;
    Mat backing,ink;
    const Letterpress* face;
};
inline vector<Sign> signs;
inline const Letterpress* typeset(const char*word,const char*font,float track){
    static std::map<string,std::unique_ptr<Letterpress>> cache;
    string k=string(word)+" / "+font+std::to_string(track);
    auto&p=cache[k];if(!p)p=std::make_unique<Letterpress>(word,font,136,track);
    return p.get();
}
inline void engraved(Scene&s,V p,V u,float w,float h,const char*txt,const char*font,float track,
                     Mat backing,Mat ink=Mat(0xF2C16A,.25,.58,.24,BRASS)){
    const Letterpress*f=typeset(txt,font,track);
    if(h==0)h=w*f->h/f->w;
    int id=100+int(signs.size());
    signs.push_back({p,u,w,h,backing,ink,f});
    V x=u*(w*.512f),y=Y*(h*.56f);
    backing.texture=id;s.quad(p-x-y,p+x-y,p+x+y,p-x+y,backing);
}
inline Mat labelLook(Mat m,V p,V&n,float&coverage,float&bevel,float footprint){
    const auto&l=signs[m.texture-100];
    float x=dot(p-l.center,l.u),y=l.center.y-p.y;
    float aspect=l.height*l.face->w/(l.face->h*l.width);
    auto mask=[&](float x,float y){return l.face->mask(x,y,l.width,aspect);};
    float dx=min(l.height*.021f,max(footprint*.4f,l.height*.008f));
    float a=mask(x-dx,y),b=mask(x+dx,y),c=mask(x,y-dx),d=mask(x,y+dx);
    coverage=mask(x,y)*.59f+(a+b+c+d)*.1025f;
    bevel=1+.40f*(d-c)+.17f*(a-b)-.31f*max(0.f,c-coverage);
    n=norm(n+l.u*((a-b)*.33f)+Y*((d-c)*.33f));
    return l.backing;
}
}
