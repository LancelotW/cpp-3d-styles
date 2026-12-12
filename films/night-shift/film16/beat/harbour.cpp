#include "gazette.h"
#include "../wire/city/map.h"
#include "../wire/city/light.h"
#include "../wire/city/river.h"
#include "../wire/city/roofs.h"
#include "../wire/city/avenue.h"
#include "../wire/city/vessels.h"
#include "../wire/city/wharf.h"
#include "../wire/city/Jersey.h"
#include "../wire/city/basin.h"
#include "../wire/city/reaches.h"
#include "../wire/city/sand.h"
#include "../wire/city/viaduct.h"
#include "../wire/city/worksite.h"
#include "../wire/city/west.h"
#include "../wire/city/people.h"
#include "../wire/city/isles.h"
#include "../wire/city/battery.h"
#include "wakes.h"

namespace gazette {
namespace {
using namespace wire::town;
// A serrated bank of reflected light. The long, cut ends of the marks stay
// attached to the moving water in metres as a lens passes over the harbour.
struct Chop {
    Brush& city;
    double t;
    static double band(double x,double z,double t,double size,int seed){
        double a=x/size,b=z/size;
        double y=b+.22*std::sin(a*.43+b*.096+t*.47)+.065*std::sin(.81*a-.078*b+t*.69);
        int j=int(std::floor(y));
        double phase=::gazette::random(j,seed+12);
        double u=.132*a+phase+(t*.107)*(.4+.24*phase);
        int i=int(std::floor(u));
        double d=::gazette::random(i+seed,j+477);
        double q=std::abs(u-i-.5)*2.;
        double p=std::abs(y-j-.5+.051*(u-i-.5)-.088*(d-.5));
        return std::min(.192*(.80+.2*d)-p-q*(.084+.064*d),(.36+.62*d-q)*.3);
    }
    static C shade(V pos,double px,const void* raw){
        auto& s=*static_cast<const Chop*>(raw);
        P pt=G(pos);
        double x=pos.x+.123*pos.z,y=pos.z-.123*pos.x;
        double dx=x+.17*s.t;
        int strip=int(std::floor((dx+9.6)/28.));
        double seed=::gazette::random(strip,73);
        double flow=std::sin(.0113*x+.023*y+.078*s.t)+.6*std::sin(.038*x-.015*y-.17*s.t);
        double shaft=std::abs(x-.283*y+187+flow*38.);
        double flash=smooth(564.,25.,shaft);
        double c=0.;
        if(pt.x>-1900&&pt.x<155&&pt.y>-1570&&pt.y<420)c=s.city.light.query(pt,water);
        double bank=std::abs(pt.x+555.);
        double shade=std::max(c,smooth(300.,38.,bank)*(.13+.83*seed));
        double wide=band(x+1.29*flow,y+1.27*flow,s.t,14.66,456);
        double a=band(x+.47*flow,y+.3*flow,s.t,6.3,217);
        double b=band(x+1.07*flow,y+.26*flow,s.t*1.31,2.47,78);
        double d=band(x+.3*flow,y+.097*flow,s.t*1.57,.903,511);
        double gate=std::abs(x-.68*y-353.+84.*flow);
        double aisle=smooth(359.,24.,gate);
        double gleam=std::max(flash*.82,aisle*.838);
        double cut=.118-.105*gleam+.022*flow+.040*shade;
        double white=smooth(cut-.015-px*.031,cut+.015+px*.031,a);
        double face=.141-.084*gleam+.029*flow+.017*shade;
        white=std::max(white,smooth(face-.011-px*.016,face+.011+px*.016,wide)*.89);
        if(px<4.6)white=std::max(white,smooth(4.6,.65,px)*smooth(cut+.009-px*.05,cut+.05+px*.05,b));
        if(px<1.8)white=std::max(white,.91*smooth(1.8,.3,px)*smooth(.13-.03*flash,.189,d));
        double reflection=std::max(c*.97,smooth(.58,.85,shade)*.77);
        if(flow<-.436&&a>-.114)reflection=std::max(reflection,smooth(-.436,-1.24,flow)*.794);
        double fractured=smooth(.024,.077,wide)*smooth(.38,.72,reflection);
        reflection*=1.-.513*fractured;
        C base=mix(blue,deep,reflection);
        if(white>.0001)base=mix(base,paper,white*(1.-.47*reflection));
        return base;
    }
};
}
void harbour(Film& film,Canvas& p,const Page& page){
    if(page.shot==Shoes||page.shot==Bow||page.shot==Air||page.shot==Pass6||page.shot==Hush)return;
    auto f=page.f;f.t=page.cityClock;
    using namespace wire::town;
    Brush s(p,f);
    s.light.prepare(s.map);
    film.layer=Town;
    buildings(s);gilbert::paint(s);
    ground(s);paving(s);crossings(s);traffic(s);
    Chop waves{s,f.t};
    film.layer=River;
    p.surface(W({-38510,-37500},water),W({38490,-37500},water),
              W({38490,39500},water),W({-38510,39500},water),Chop::shade,&waves);
    film.layer=Town;
    haulTracks(s);dunes(s);seawall(s);viaduct(s);sidewalks(s);tipSite(s);
    inland(s);outer::reaches(s);piers(s);yard::industry(s);islands(s);battery(s);
    film.layer=Uniform;
    riverTraffic(s);port::cross(s);
}
}
