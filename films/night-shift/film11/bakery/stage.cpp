#include "peel.h"
namespace pompeii {
// The large bread is indexed at the sculptor's full resolution. Its private
// mesh stays in bread space for shading. Only positions and normals go onto
// the world-space negative. Resting loaves are shared across a frame range.
static void sculpture(Scene&s,Request r,T tr,Beat* load=nullptr){
    struct Entry{Request recipe;std::shared_ptr<Mesh> mesh;};
    static Entry archive[8];
    auto&e=archive[r.hero];auto&old=e.recipe;
    if(!e.mesh||old.shot!=r.shot||old.bake!=r.bake||old.release!=r.release||
       old.charred!=r.charred||old.hero!=r.hero){
        e.mesh=std::make_shared<Mesh>();e.recipe=r;
        baker::bread(*e.mesh,r);
    }
    if(load){seat(*load,*e.mesh);tr=load->loaf;}
    const auto&v=e.mesh->verts;
    const auto&tri=e.mesh->tris;
    int group=s.add(tr,int(s.loaves.size()));
    s.loaves.push_back({r,e.mesh});
    vector<V>wp(v.size()),wn(v.size());
    for(size_t i=0;i<v.size();i++){
        wp[i]=tr(v[i].p);wn[i]=tr.vec(v[i].n);
    }
    M plain({1,1,1},.0,.73,CRUST);
    int count=0;
    for(auto k:tri)s.faces.push_back({wp[k.i],wp[k.j],wp[k.k],wn[k.i],wn[k.j],wn[k.k],plain,group,count++});
}
void assemble(Scene&s,Beat&a){
    s.faces.clear();s.groups.clear();s.loaves.clear();
    s.faces.reserve(gallery(a.shot)?660000:924000);
    Pen p(s);
    sculpture(s,a.recipe,a.loaf,a.shot==HEARTH?&a:nullptr);
    if(mantel(a.shot)){
        Request r=a.recipe;
        r.hero=2;sculpture(s,r,at({-20.64f,0,-16.174f})*ry(.58f));
        r.hero=3;sculpture(s,r,at({-30.271f,0,6.914f})*ry(-1.431f));
        r.hero=4;sculpture(s,r,at({1.827f,0,-25.36f})*ry(-.363f));
    }
    if(mantel(a.shot)||a.shot==STAMP)bakery(p,a);
    if(meal(a.shot))triclinium(p,a);
    if(gallery(a.shot))gallerySet(p,a);
}
}
