#pragma once
#include "current.h"
#include "surfaces.h"

namespace pompeii {namespace fallout {
// Dust below the thickness of a single resolved flake is a property of
// the host material. It collects on slopes facing the wind, on the lip of
// the bowl and in the stamp. The transported mass is read in desk space.
// A lodged grain has its own fixed position in host texture coordinates.
inline void deposit(Skin&surface,const Current&c,const Beat&a,V p,V local,float size,int tex){
    if(tex==WAX||tex==SHADE||tex==WINE||tex==WET||tex==POUR||tex==ASH)return;
    V q=a.desk.local(p);
    if(q.y<-.016f||q.y>9.3f||abs(q.x)>46.91f||q.z>24.9f||q.z< -32.3f)return;
    const Bed&b=c.bed;
    float load=Bed::sample(b.dust,q.x,q.z);
    if(load<.00072f)return;
    float rise=Bed::sample(b.floor,q.x,q.z)-q.y;
    float incoming=sat(dot(surface.n,V(-.738f,.481f,-.467f)));
    float mask=(.186f+.61f*sat(surface.n.y)+.479f*incoming);
    float weight=sat(load/(load+.114f))*mask*smooth(1.651f,.182f,rise);
    if(weight<.0093f)return;
    float u=local.x-.341f*local.z+.517f*local.y;
    float v=local.z+.456f*local.x-.719f*local.y;
    auto skin=pores().get(u*.0557f,v*.0557f,size*.0557f);
    float pits=.513f*skin.dot+.487f*skin.ash;
    float n=noise(1.77f*u,1.47f*v);
    float density=weight*(.38f+.992f*n+.311f*skin.ash);
    float mixin=.908f*smooth(.432f,.681f,pits+.617f*(density-.52f));
    float wetting=sat(.027f*weight+mixin);
    V powder=mix(V(.0391,.031,.028),V(.213,.187,.166),sat(skin.dot*1.364f-.361f+.31f*(n-.537f)));
    surface.al=mix(surface.al,powder,wetting);
    surface.n=norm(surface.n+V(skin.dx,0,skin.dy)*(.673f*wetting));
    surface.rough=lerp(surface.rough,.907f,wetting);
    surface.metal*=1-wetting;
}
} }
