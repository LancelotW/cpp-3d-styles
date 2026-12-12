#pragma once
#include "dressing.hpp"
#include "tail.hpp"
namespace wire::gull {
// The small radiating fans on either side of the mantle cover the place
// where the wing joins the body. They are attached to both sets of
// measurements, slipping over one another when the shoulder rises.
struct Saddle {
    const Dressing& d;
    const WingRig& r;
    const Brush& b;
    const Plumage& skin;
    const Actor& actor;
    int s;
    explicit Saddle(const Dressing& D):d(D),r(d.r),b(d.b),skin(d.plumage),actor(d.actor),s(d.s){}
    V patch(double u,double v,double raised)const{
        double local=std::clamp(v,-.12,1.16);
        double e=bell(u,.41,.43);
        V p=skin.at(108.-290.*u,s*(.067+.063*e));
        V q=r.sheet(3.72+1.14*e,.024+.835*u,1,1.21);
        double index=std::clamp(dot(q-p,actor.spine.r)*s*500.,0.,55.);
        int k=int(index);
        // The scapula turns less than the humerus. Its far edge rests
        // just above the first row of short coverts.
        V up=norm(mix(actor.spine.u,mix(r.spar[k+8].y,r.spar[k+9].y,index-k)*1000.,.73*sat(local)));
        double arch=(6.3+4.3*e)*4.*local*(1.-local);
        return mix(p,q,local)+up*(.001*(arch+raised));
    }
    void row(int tier)const{
        int n=tier==0?8:tier==1?9:7;
        for(int i=n-1;i>=0;--i){
            int seed=8137*i+361*tier+s*79;
            double asym=.07*dice(seed+715);
            double y=(i+.36+.11*dice(seed+36))/n;
            double start=(tier==0?.26:tier==1?.109:.044)+.043*dice(seed+412)+.109*y;
            double end=(tier==0?.93:tier==1?.65:.415)-.17*y*y+.052*dice(seed+847);
            double v0=y*(.55-.137*tier)+.028+.024*dice(seed+349);
            double v1=y*(.97-.11*tier)+.042+asym*.46;
            double width=(.091+.019*dice(seed+12))*(1-.137*tier);
            double c=.849+.097*dice(seed+19);
            double fan=.93+.18*dice(seed+8);
            auto at=[&](double f,double g){
                double u=mix(start,end,f);
                double shape=Dressing::endShape(f,c,1.65);
                double m=.61+.39*std::sin(2.33*f);
                double w=width*(2*g-1)*shape*m;
                double v=mix(v0,v1,f)+w+.077*fan*std::sin(pi*f);
                double y=.8+1.7*tier+(.82+1.1*std::sin(pi*g))*m*shape+.35*std::sin(7*f+seed);
                return patch(u+.059*w,v,y*std::sin(pi*(.09+.75*f)));
            };
            V p=at(.43,.50),nrm=norm(cross(at(.82,.51)-at(.32,.51),at(.62,.88)-at(.62,.12)))*double(s);
            double dotEye=dot(nrm,b.facing(p));
            if(dotEye<-.38)continue;
            double sun=dot(nrm,b.sun);
            double warmth=smooth(-.12,.98,sun);
            double saturation=b.film*(.73+.24*hash(seed+832));
            double t=.1+.08*dice(seed+9);
            double back=.77+.22*y;
            C top=b.down(nrm,back,t),bot=b.down(nrm,.71+.17*y,.04);
            C colour=mix(top,C(0x536879),.14);
            C tip=mix(bot,C(0xFFF0C9),.14*warmth+.16*hash(seed+283));
            if(tier==2){
                colour=mix(colour,C(0xD4DDDC),.25);
                tip=mix(tip,C(0xE2E8DC),.22);
            }
            Point band[2][6];
            constexpr double cuts[]{0,.17,.312,.467,.61,.74,.849,.93,.971,.994,1.};
            for(int k=0;k<int(std::size(cuts));++k){
                double u=cuts[k];
                auto x=band[k%2],y=band[1-k%2];
                for(int j=0;j<=5;++j){
                    double v=j/5.,off=2*v-1.;
                    C q=shade(mix(colour,tip,smooth(.07,1.,u)),(5.2*off-9.4*off*off+2.6*std::sin(i-u*6.6)+2.9*dice(seed+29)));
                    double a=saturation*smooth(0.,.29,u);
                    if(tier==2)a*=.63;
                    V spot=at(u,v);x[j]={spot,b.cast(fix(q.alpha(a)),spot,nrm)};
                    if(k&&j)b.tile(y[j-1],x[j-1],x[j],y[j],.14+.07*tier);
                }
            }
            b.pen([&](double f){return at(.18+.803*f,.043);},9,
                .91+.41*hash(seed+47),C(0x314D61,.53*saturation),.45,.04,.11);
            b.pen([&](double f){return at(.19+.73*f,.413+.051*f);},10,
                .94,C(0xFFF5D4,.39*saturation),.39,.42,.02);
            if(i%3!=0)b.pen([&](double f){return at(.533+.454*f,.92);},7,
                1.05,C(0xFFF8DF,.64*saturation),.51,.05,.37);
            if(tier>1)continue;
            for(int j=0;j<6;++j){
                double t=mix(.32,.78,hash(seed+73*j));
                double side=j%2?-.41:.39;
                b.pen([&](double u){return at(t+.119*u,.46+side*u);},4,.76,
                    C(j%3==1?paper:lineBlue,.28*saturation),.43,.03,.24);
            }
        }
    }
    void draw()const{
        if(b.film<.021)return;
        row(0);row(1);row(2);
    }
};
}
