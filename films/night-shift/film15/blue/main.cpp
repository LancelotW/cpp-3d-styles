#include "lens.h"
#include "focus.h"
#include "air.h"
#include "medusa/portrait.h"
#include "medusa/snow.h"
#include "shoal/fish.h"
#include "shoal/traces.h"
#include "shutter.h"
#include <memory>

int main(int argc,char**argv){
    using namespace blue;
    if(argc!=7)return 1;
    int id=shotID(argv[1]),w=atoi(argv[2]),h=atoi(argv[3]),total=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
    if(id<0||w<8||h<8||total<=0||first<0||first>=total||count<1||count>total-first)return 2;
    std::unique_ptr<Sea> ocean;
    if(id!=VEIL)ocean=std::make_unique<Sea>(id==BREATH);
    shoal::School school(id);
    std::unique_ptr<glass::Veil> animal;
    if(id==VEIL)animal=std::make_unique<glass::Veil>();
    for(int q=first;q<first+count;q++){
        Timer t;
        Stage g=stage(id,w,h,q/float(max(1,total-1)));
        if(animal)glass::follow(g);
        Frame f(w,h);
        Exposure shutter(f,g);t.mark("skin");
        contact(f,g);t.mark("contact");
        vector<ShadowTri> tris;
        if(id!=VEIL)whaleShadow(g,tris);
        t.mark("hull");
        if(ocean){ocean->at(g.s);ocean->bow.stir(g);}
        t.mark("waves");
        Light l(g);l.prepare(ocean.get(),tris);
        t.mark("light");
        Water water(g,l);water.integrate();t.mark("beams");
        water.expose(f);t.mark("expose");
        shutter.resolve(f);t.mark("travel");
        if(id==BELOW||id==WEIGHT)shoal::Passage(f,g,water).draw(school);
        t.mark("fish");
        focus(f,g);t.mark("focus");
        if(id==WEIGHT)Traces(f,g,l).fall();
        Seston(f,g,l).scatter();t.mark("snow");
        Bubbles(f,g,l).draw();t.mark("air");
        if(animal){
            animal->seek(g.s-begins[VEIL]);
            glass::Dust(f,g).record();
            glass::Portrait(f,g,*animal).shoot();t.mark("medusa");
        }
        print(f,g,stdout);t.mark("print");
        if(getenv("BLUE_CPU")||getenv("BLUE_STATS"))fprintf(stderr,"%zu triangles\n",tris.size());
    }
    return 0;
}
