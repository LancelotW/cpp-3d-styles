#include "../proof.hpp"
#include "giants.hpp"
#include "../lenses.hpp"
#include <ctime>
#include <string>
int main(int argc,char**argv){
    using namespace ford;
    if(argc<5)return 2;
    std::string name=argv[1];double time=atof(argv[2]);int side=atoi(argv[3]),width=atoi(argv[4]);
    int ss=argc>5?atoi(argv[5]):2;
    int h=(width*41+32)/64;
    bool calf=time>=105.&&time<141.;
    if(getenv("CALF"))calf=true;
    auto r=giants::pose(time,RED,calf),b=giants::pose(time,BLUE,calf);
    const auto& g=side==RED?r:b;
    int id=0;while(id<21&&time>=seconds[id+1])id++;
    View v;v.set(Shot(id),int(round((time-seconds[id])*24.)));
    v.t=time;
    if(name=="film")v=rostrum::clock(int(round(time*24.)));
    else if(name=="single")v.lens(g.world({-48.,86.}),805.*g.scale);
    else if(name=="full")v.lens(g.world({-49.,39.}),913.*g.scale);
    else if(name=="double")v.lens({(r.shoulder.x+b.shoulder.x)*.5,calf?-66.:-178.},b.shoulder.x-r.shoulder.x+839.*g.scale);
    else if(name=="face")v.lens(g.world({94.,60.}),319.*g.scale);
    else if(name=="head")v.lens(g.world({103.,51.}),184.*g.scale);
    else if(name=="ear")v.lens(g.notch,61.*g.scale);
    else if(name=="moon")v.lens(g.crescent,68.*g.scale);
    else if(name=="eye")v.lens(g.eye,39.*g.scale);
    else if(name=="gait")v.lens(g.world({-108.,228.}),511.*g.scale);
    else if(name=="foot")v.lens(g.foot[side<0?1:0]+P{0,-32.}*g.scale,181.*g.scale);
    else if(name=="fold")v.lens(mix(r.tip,b.tip,.5)+P{0,12.}*r.scale,208.*r.scale);
    else if(name=="play")v.lens({.5*(r.eye.x+b.eye.x),r.eye.y-11.},309.*r.scale);
    else if(name=="heads")v.lens({0,r.eye.y+64*r.scale},801.*r.scale);
    else if(name=="knot")v.lens(mix(r.tip,b.tip,.5)+P{0,14.}*r.scale,109.*r.scale);
    else if(name=="cloth")v.lens(g.world({-124.,57.}),397.*g.scale);
    else if(name=="seat")v.lens(g.seat+P{0,4}*g.scale,403.*g.scale);
    else if(name=="charm")v.lens(g.world({27.,143.}),167.*g.scale);
    else if(name=="blade")v.lens(g.world({194.,88.}),177.*g.scale);
    else return 3;
    if(argc>8)v.lens({atof(argv[6]),atof(argv[7])},atof(argv[8]));
    begin(v,width,h,ss,calf?0xc5c496:0xebcf94);
    auto start=clock();
    auto draw=[&](const giants::Pose& g){
        giants::body(g);
        giants::furniture(g);
        if(getenv("PALS")&&!g.calf)crowns::riders(g);
        giants::railings(g);
        if(getenv("PALS")&&!g.calf)crowns::hands(g);
    };
    bool pair=name=="double"||name=="fold"||name=="knot"||name=="heads"||side==0;
    if(pair){
        draw(r);draw(b);giants::weave(r,b);
    }else draw(g);
    auto done=clock();
    bool ok=expose();
    fprintf(stderr,"%-8s s%.3f paint %.3f expose %.3f\n",argv[1],time,(done-start)/double(CLOCKS_PER_SEC),(clock()-done)/double(CLOCKS_PER_SEC));
    return !ok;
}
