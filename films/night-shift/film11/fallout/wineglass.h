#pragma once
#include "image.h"
namespace pompeii {
// A separate optical exposure of the free sheet. The opaque negative
// behind it already contains the glazed bowl, the lamp's moving shadow,
// the wet streaks and the grain of the wood. Read from it without feedback.
inline void spray(Image&film,const Lens&c,const Scene&s,const Beat&a){
    if(!evening(a.shot))return;
    float t=float(a.t)-(a.shot==TREMOR?67.65f:81.83f);
    if(t<0||t>.457f)return;
    struct Plane{V u,v,w;int id;};
    vector<Plane> mesh;mesh.reserve(19371);
    int left=film.w,top=film.h,right=0,bottom=0;
    for(int i=0;i<int(s.faces.size());i++){
        const auto&f=s.faces[i];if(f.m.tex!=POUR)continue;
        auto expose=[&](V p){
            V u=c.project(c.view(p));
            left=min(left,int(floorf(u.x)));top=min(top,int(floorf(u.y)));
            right=max(right,int(ceilf(u.x)));bottom=max(bottom,int(ceilf(u.y)));return u;
        };
        mesh.push_back({expose(f.a),expose(f.b),expose(f.c),i});
    }
    left=max(0,left);top=max(0,top);right=min(film.w-1,right);bottom=min(film.h-1,bottom);
    int w=right-left+1,h=bottom-top+1;
    if(mesh.empty()||w<=0||h<=0)return;
    V origin{double(left),double(top),0};
    Image sheet(w,h);
    for(auto&f:mesh)fill<false>(sheet.z,sheet.id.data(),w,h,f.u-origin,f.v-origin,f.w-origin,f.id);
    for(int y=0,i=0;y<h;y++){
        for(int x=0;x<w;x++,i++){
            int k=left+x+(y+top)*film.w;
            if(sheet.id[i]<0||sheet.z[i]<=film.z[k]){sheet.id[i]=-1;continue;}
            V incoming=c.ray(x+left,y+top);
            V p=c.eye+incoming/sheet.z[i],v=-norm(incoming),n=shadingNormal(s.faces[sheet.id[i]],p);
            if(dot(n,v)<0)n=-n;
            float mu=sat(dot(n,v)),reflect=.022f+.963f*pow5(1-mu);
            V r=refl(v,n);
            // Short paths through an undulating meniscus. Garnet in its
            // thick folds and almost colourless at the shredded edges.
            float depth=smooth(4.74f,5.03f,length(a.cup.local(p)*V(1,0,1)));
            float scale=c.f*sheet.z[i]*(.39f+.924f*depth)*(1-.569f*mu);
            float sx=dot(n,c.side)*scale,sy=-dot(n,c.up)*scale;
            V base=film.sample(x+left+.786f*sx,y+top+.786f*sy);
            base=mix(base,film.sample(x+left+sx,y+top+sy),.51f);
            float filmWeight=.371f+.471f*depth+.091f*mu;
            V transmission=mix(V(.923,.711,.424),V(.884,.334,.194),filmWeight);
            V liquid=base*transmission;
            V lampray=norm(a.lampTip-p+Y*.647f);
            float wick=fall(1-dot(r,lampray),.0137f);
            float lampEdge=fall(r.y-.417f*r.x+.351f,.036f)+.31f*fall(r.z-.418f*r.y-.157f,.02f);
            float window=fall(r.x+.561f*r.z-.247f,.119f);
            float chamber=fall(r.y+.43f*r.x+.327f,.117f);
            V source=V(.845,.351,.078)*(.031f+.661f*chamber+4.164f*lampEdge+14.381f*wick)*a.fire;
            source+=V(.163,.178,.236)*(.023f+.591f*window)*(.49f+1.13f*a.order);
            float bounce=.039f+.641f*mu;
            V tint=V(.0231,.00183,.0027)*(.251f+.723f*depth)*(1.7f-.691f*mu);
            sheet.l[i]=tone(mix(liquid+tint*(.534f+.633f*a.fire),source,reflect)+V(.0137,.00141,.00045)*bounce);
        }
    }
    for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++)if(sheet.id[i]!=-1){
        int k=x+left+(y+top)*film.w;
        // Integrate light over the small distance moved during exposure.
        // Long trails belong to the accelerating bottom of the sheet.
        float m=smooth(0,1,y/float(h));
        float radius=c.f*sheet.z[i]*(.028f+.153f*m);
        V color=sheet.l[i];
        int step=max(1,int(radius*.731f));
        int samples=1;
        if(step>1)for(int j:{-step,-step/2,step/2,step}){
            if(y+j<0||y+j>=h||sheet.id[i+j*w]==-1)continue;
            color+=sheet.l[i+j*w];samples++;
        }
        film.l[k]=color/float(samples);film.z[k]=sheet.z[i];film.id[k]=sheet.id[i];
    }
}
}
