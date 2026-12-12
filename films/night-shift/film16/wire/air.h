#pragma once
#include "press.h"
namespace wire::sky {
using std::max;
using std::min;
inline unsigned shuffle(unsigned z){
    z=(z^(z>>16))*0x7feb352du;
    z=(z^(z>>15))*0x846ca68bu;
    return z^(z>>16);
}
inline float hash(int i,int j,int seed){
    unsigned k=unsigned(i)*78223483u+unsigned(j)*98142343u+unsigned(seed)*125824327u;
    return (int(shuffle(k)>>8)-8388608)*(1.f/8388608.f);
}
inline float n2(float x,float y,int seed){
    int i=int(std::floor(x)),j=int(std::floor(y));
    x-=i;y-=j;x=x*x*(3-2*x);y=y*y*(3-2*y);
    float a=hash(i,j,seed),b=hash(i+1,j,seed),c=hash(i,j+1,seed),d=hash(i+1,j+1,seed);
    return (a+(b-a)*x)*(1-y)+(c+(d-c)*x)*y;
}
inline double sq(double a){return a*a;}
inline C light(C c,double a){return {c.r+a,c.g+a*.941,c.b+a*.813};}
inline C aerosol(V ray){
    // One layer of humid air is shared by the sky and the furthest land.
    // There is no line at the end of a drawing of the world.
    double az=sat(.47+.39*ray.x-.16*ray.z);
    C low=mix(C(0xeac4a6),C(0xffdbb1),az);
    return mix(low,C(0x92a6b5),.83*smooth(-.007,-.137,ray.y));
}
struct Ribbon {
    double left,right,level,incline,bend,height,alpha,colour;
};
// Great broken bands of cirrus. The bearings live in the world, so that
// the same distant strokes come back on the last outward flight. The
// paper in the middle, above the paired roofs, is intentionally spare.
constexpr Ribbon ribbons[]={
    {-1.471,-.552,.323, -.051, .041,.059,.71,.79},
    {-1.233,-.373,.281, -.036, .012,.031,.55,.58},
    {-1.045,-.535,.238, -.039, .007,.014,.48,.52},
    {-1.11, -.716,.158, -.023, .016,.017,.54,.31},
    { -.938,-.596,.155, -.017, .003,.004,.48,.65},
    {-1.219,-.427,.394, -.022, .031,.028,.55,.37},
    { -.412, .155,.291,  .009, .016,.029,.56,.72},
    { -.530, .059,.271,  .027, .009,.006,.45,.79},
    { -.453, .246,.236,  .059,-.008,.015,.35,.71},
    {  .126, .753,.130,  .049, .021,.027,.38,.67},
    {  .299, .845,.246,  .041, .025,.051,.70,.49},
    {  .477, .934,.273,  .044, .020,.012,.53,.83},
    {  .487,1.110,.091,  .016, .018,.013,.39,.54},
    {  .843,1.072,.115, -.006, .002,.005,.42,.72},
    {  .875,1.326,.226,  .051, .014,.032,.54,.70},
    {  .701,1.778,.331, -.047, .031,.046,.78,.82},
    { 1.291,1.811,.176, -.017, .028,.025,.61,.82},
    { 1.455,2.118,.109, -.022, .002,.006,.58,.61},
    { 1.711,2.373,.228, -.036, .012,.047,.49,.65}
};

static inline C colour(V ray,double t){
    double h=ray.y;
    C horizon=aerosol(ray);
    if(h<-.012)return horizon;
    double u=std::atan2(ray.x,-ray.z);
    double a=u+.000243*t,b=h+.0038*u;
    double east=sat(.54+.29*ray.x-.13*ray.z);
    double wid=smooth(-.014,.415,h);
    C c=mix(horizon,mix(C(0x628aa5),C(0x96b2bd),east),wid);
    c=mix(c,C(0x406d8b),smooth(.31,.91,h)*.74);
    double l0=n2(a*3.04,b*9.27,73);
    double l1=n2(a*5.83-.41*l0,b*23.65+.53*l0,41);
    double v=b+.0097*l0+.0049*l1;
    double n=n2(10.9*a,41.*v+.49*l1,871);
    double g=n2(35.36*a,137.1*v+.84*n,887);
    double q=n2(105.4*a-1.9*n,351.2*v+.75*g,912);
    double r=n2(a*279.6,v*714.64,17);
    double grain=.49*n+.29*g+.16*q+.06*r;
    double bank=.64*l0+.43*l1+.26*grain;
    double layer=smooth(-.012,.025,h)*smooth(.84,.27,h);
    // Some ultramarine left in the bottom of the wash. A great deal of
    // untouched paper catches the reflected light from the other shore.
    double back=smooth(-.011,.043,h)*smooth(.219,.057,h);
    c=mix(c,C(0xffefcd),.54*back);
    c=mix(c,C(0xe8ad92),(.16+.16*l0)*smooth(.08,.018,h)*smooth(-.009,.024,h));
    c=mix(c,C(0x838497),(.10+.18*smooth(.16,-.51,bank))*layer);
    c=mix(c,C(0xffebbf),(.14+.28*smooth(-.03,.61,bank))*layer);
    // Small displacements in the edges of the wet strata. A broken rim of
    // light sometimes survives when the middle of a brushstroke is dry.
    double slip=u+.000331*t+.0114*l1+.0051*n;
    double fiber=h+.0032*l1+.0021*n+.0011*g+.00054*q;
    int id=0;
    for(const auto& reach:ribbons){
        ++id;
        if(slip<reach.left||slip>reach.right)continue;
        double x=(slip-reach.left)/(reach.right-reach.left);
        double e=4.*x*(1.-x);
        double curve=reach.level+reach.incline*x+e*reach.bend;
        double height=reach.height*(.22+.78*e);
        if(std::abs(fiber-curve)>height*2.1+.009)continue;
        double d=n2(x*7.32+.8*grain,id*.541,67);
        double rag=grain+.28*d;
        double y=(fiber-curve)/height;
        double swell=1.+.32*d+.37*n+.24*g+.157*q+.059*r;
        double coat=smooth(.0,.072,x)*smooth(1.,.79,x);
        double foot=-.703+.221*rag-.14*l0;
        double wet=coat*smooth(foot-.29,foot+.28,y)*smooth(swell+.31,swell-.46,y);
        double copper=smooth(-.022,.13,h)*smooth(.446,.265,h);
        C highlight=mix(C(0xf0ddbd),C(0xfff3d0),reach.colour);
        C shadow=mix(C(0x98939d),C(0xd6c6b6),reach.colour);
        double yellow=sat(.71-.57*y+.46*grain+.12*d);
        C wash=mix(shadow,highlight,yellow);
        double strength=reach.alpha*layer*(.89+.17*grain);
        c=mix(c,wash,wet*strength);
        double gild=coat*(1.-smooth(.025,.168,std::abs(y-foot+.11)));
        c=mix(c,C(0xffdaa7),gild*copper*strength*(.28+.34*smooth(.12,.58,rag)));
        // A very fine skip left by the point of the nearly dry brush.
        double dry=coat*smooth(.093,.012,std::abs(y+.15*d-.78*e+.43))*smooth(-.11,.44,q+.53*r);
        c=mix(c,highlight,dry*strength*.38);
    }
    c=light(c,layer*(2.6*g+2.1*q+1.58*r));
    return mix(horizon,c,smooth(-.012,.003,h));
}

// At native size we can take the broad wash once every two pixels. The
// pinpricks of paper and all etched geometry are resolved independently.
struct Sky {
    const Film& plate;
    int step,w,h;
    vector<C> lake;
    Sky(const Film&film):plate(film),step(film.f.w>=1330?2:1),w(film.f.w/step+2),h(film.f.h/step+2){}
    C get(int x,int y){
        C& c=lake[y*w+x];
        if(c.r>0)return c;
        double X=(x*step+.5)*plate.ss,Y=(y*step+.5)*plate.ss;
        c=colour(norm(plate.zero+plate.dx*X+plate.dy*Y),plate.f.t);
        return c;
    }
    C sample(int i,int j,V ray){
        if(step==1)return colour(ray,plate.f.t);
        if(lake.empty())lake.resize(size_t(w)*h);
        int x=i/2,y=j/2;
        if(i%2){
            C a=mix(get(x,y),get(x+1,y),.5);
            if(j%2)return mix(a,mix(get(x,y+1),get(x+1,y+1),.5),.5);
            return a;
        }
        if(j%2)return mix(get(x,y),get(x,y+1),.5);
        return get(x,y);
    }
};
}
