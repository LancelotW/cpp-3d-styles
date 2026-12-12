#pragma once
#include "scree.hpp"
namespace shore::ghat {
using namespace ford;
struct Slab {
    const View&v;
    int side;
    double near,far,low,high,lift; // z bounds, distance inland, rise
    int id;
    P at(double u,double f,double h=0.)const{
        return bankAt(v,side,mix(near,far,f),mix(low,high,u),lift+h);
    }
    P p(double u,double f)const{return at(u,f);}
    void rosette(double radius)const{
        P point=at(.5,.5);
        double x0=.333*(high-low),z0=.333*(far-near);
        double radiusX=min(z0,x0)*radius;
        double d=radiusX/(high-low),f=radiusX/(far-near);
        P x=p(.5+d,.5)-point,u=p(.5,.5+f)-point;
        if(abs(cross(x,u))<.001)return;
        Place stone(point,x,u);
        C cut=0x873d2b,light=0xebae72;
        arc({0,.043},{1.,0},{0,1.},.0,tau,light,.045,28);
        arc({},{1.,0},{0,1.},0.,tau,cut,.046,28);
        arc({},{.81,0},{0,.81},0.,tau,cut,.031,26);
        for(int j=0;j<8;j++){
            double a=tau*j/8.;P head=vec(a);
            blade(head*.11,head*.43,head*.813,.199,cut);
            blade(head*.156,head*.475,head*.68,.076,light);
            disk(vec(a+pi/8)*.669,.068,cut);
        }
        disk({},.178,cut);disk({0.,.019},.094,light);
    }
    void top(double tone,bool landing=false)const {
        P a=p(0.,0.),b=p(1.,0.),c=p(1.,1.),d=p(0.,1.);
        double size=v.scale(near),r=screen((high-low)*size);
        if(max({a.y,b.y,c.y,d.y})<v.top()-9||min({a.y,b.y,c.y,d.y})>v.bottom()+18)return;
        if(max({a.x,b.x,c.x,d.x})<v.left()-8||min({a.x,b.x,c.x,d.x})>v.right()+6)return;
        Dice D(id);double light=D.f(.93,1.03);
        double wear=D.f(.06,.46);
        C color=tint(0xa54531,0xe1985d,tone);
        C sunlit=shade(tint(color,0xf4c089,.29),light);
        C dark=tint(color,0x592b25,.62),honey=tint(color,0xffd793,.65);
        C upper=tint(color,0xf6c886,.21),lower=tint(color,0x602c27,.22);
        if(landing) {
           upper=tint(upper,0xe4ac67,.21);lower=tint(lower,0xdf8b5c,.33);
           sunlit=tint(sunlit,0xffcb85,.27);
        }
        P frontA=at(0,0.,-6.7),frontB=at(1,0.,-6.91);
        paint({frontA,frontB,b,a},dark);
        swatch(a,b,c,d,lower,tint(color,sunlit,wear),sunlit,tint(upper,sunlit,.47));
        double w=std::max(size*.51,.003);
        line(a,b,dark,1.24*w);
        line(b,c,0x733622,w);
        P slope={3.91*size*side,2.47*size};
        swatch(a+slope,d+slope,d,a,0x653124,0x71392a,tint(dark,color,.36),dark);
        line(a+slope,d+slope,0x572f24,1.12*w);
        line(a+P{-.31*size*side,-.101*size},d+P{-.31*size*side,-.101*size},honey,1.72*w);
        line(c,d,honey,1.6*w);
        line(d,a,tint(dark,color,.68),w);
        // A broad arris, won back from the old stone by many pairs of bare feet.
        double ed=(landing?.038:.067)*(1.+.5*sin(id*17.13));
        P f=p(ed,.08),g=p(ed,.94);
        swatch(a,f,g,d,tint(dark,color,.37),tint(honey,color,.41),honey,color);
        line(f,g,honey,1.23*w);
        saltBloom(*this,size,r,color,dark,sunlit,landing);
        if(r<5.)return;
        P z=p(.924,.024),y=p(.036,.027);
        taper(Stroke(y).Q(p(.412,.011),z,5),sunlit,w*2.83,w*.39);
        if(D.p(.62)){
           double s=D.f(.124,.247),len=D.f(.273,.72);
           blade(p(s,len),p(s+D.f(.027,.14),len*.48),p(s+.17,.067),D.f(1.1,4.)*size,tint(color,sunlit,D.f(.22,.644)));
        }
        if(D.p(.52)){
           double pivot=D.f(.16,.84),nick=D.f(.017,.079);
           paint({p(0,pivot),p(.081,pivot+.014),p(.042,pivot+nick+.015),p(.01,pivot+nick+.023)},tint(dark,0x5e4537,.25));
           line(p(.035,pivot+nick+.019),p(.131,pivot+nick+.026),sunlit,w*.81);
        }
        if(r>10.){
           Opacity stain(step(10.,31.,r));
           bool crack=D.p(.24);
           if(crack){
               double x=D.f(.033,.211),y=D.f(.096,.794);
               Stroke la;
               for(int i=0;i<=7;i++){
                 double u=i/7.;
                 la.L(p(x+u*.45,y+.147*u+.046*D.f(-1.,1.)));
               }
               taper(la,tint(dark,color,.2),.71*size,.067*size);
               taper(offset(la,{0.,.61*size}),tint(color,honey,.56),.251*size,.021*size);
               P q=la.p[4];taper(Stroke(q).L(q+P{4*side*size,-2.*size}).L(q+P{10*side*size,-2.41*size}),dark,.28*size,.061*size);
           }
           for(int i=0;i<16;i++){
              double t=D.f(.048,.951),u=D.f(.03,.973);
              P x=at(u,t);
              C ink=D.p(.51)?tint(dark,color,.53):tint(honey,color,.24);
              line(x,p(u+D.f(-.029,.035),t+D.f(-.023,.019)),ink,D.f(.17,.92)*size);
           }
           if(landing&&abs(far-near)>95.)rosette(.86);
        }
        if(r>9.){
           double opacity=step(9.,35.,r);
           Opacity patina(opacity);
           Dice tile(id*11+3);
           for(int j=0;j<22;j++){
              double w=tile.f(.021,.25),f=tile.f(.03,.948);
              P x=p(w,f);double k=tile.f(.31,1.624)*size;
              C c=tile.p(.47)?tint(dark,upper,.48):tint(honey,upper,.14);
              Opacity shade(tile.f(.12,.72));
              ellipse(x,k,k*tile.f(.136,.324),c,0,.07,tile.f(-.74,.56));
           }
           if(rnd(id,14)<.34){
              double f=.18+.55*rnd(id,51);
              P base=p(.04,f);
              Stroke seam(base);
              seam.Q(p(.09,f+.041),p(.104,f+.019),4).Q(p(.15,f-.001),p(.181,f+.086),4);
              taper(seam,tint(dark,0x474222,.49),1.17*size,.054*size);
           }
        }
        if(r>76){
           Opacity sheen(step(76.,205.,r));
           for(int i=0;i<96;i++){
              double u=D.f(.086,.979),t=D.f(.02,.953);
              C pigment=D.p(.57)?tint(color,dark,D.f(.19,.51)):tint(color,honey,D.f(.21,.629));
              ellipse(at(u,t),D.f(.043,.673)*size,D.f(.033,.319)*size,pigment);
           }
        }
    }
    void drowned(double degree)const{
        double size=v.scale(.5*(near+far));
        double lens=screen((high-low)*size),close=step(5.,28.,lens);
        double angle=1.96*v.t,stamp=id*.1371;
        auto wobble=[&](double u,double f){
            double z=mix(near,far,f),in=mix(low,high,u);
            double phase=z*.099+angle,depth=.114+inc(0.,-130.,in);
            double roll=.829*sin(phase+.067*in)+.713*cos(.944*phase+.53*v.t-.117*in);
            double sway=.449*sin(1.374*phase)+.16*cos(phase*.682-.43*in);
            return p(u,f)+P{roll*1.429,sway}*(size*depth);
        };
        P a=wobble(0.,.02),b=wobble(1.,.02),c=wobble(1.,.983),d=wobble(0.,.983);
        if(!v.sees((a+c)*.5,.563*max((c-a).len(),(b-d).len())+17.*size))return;
        C stone=tint(0x91683e,0x79ac91,.35+.53*degree);
        C sun=tint(0xd9ba7f,0x91bc91,.58*degree),shade=0x376c5b;
        if(close<.998){
           Opacity glaze((.317-.173*degree)*(.94+.06*cos(id*3.7))*(1.-close));
           swatch(a,b,c,d,shade,stone,sun,tint(sun,stone,.57));
           blade(b,mix(b,c,.34),c,1.79*size,shade);
           blade(c,mix(c,d,.47),d,1.91*size,shade);
        }
        if(close<.003)return;
        // Under a hand's breadth of water the steps lose their corners.
        // Several thin pools of green and amber lay a soft edge over
        // the dry stones. Near the bank sand covers the end of the slab.
        for(int layer=0;layer<6;layer++){
            double fall=layer*.18,shift=sin(layer*1.719+stamp)*.031;
            double cx=.477-.032*fall+shift;
            double r=.557-.191*fall;
            Stroke soft;
            for(int i=0;i<58;i++){
                double t=tau*i/58.,x=cos(t),z=sin(t);
                double u=cx+copysign(pow(abs(x),.417)*r,x);
                double h=.497+copysign(pow(abs(z),.47)*(.547-.129*fall),z);
                u+=.016*sin(t*9.01+stamp)+.011*cos(t*21.43+angle);
                h+=.012*sin(5.02*t-stamp)+.009*cos(t*11.53-.111*angle);
                soft.L(wobble(u,h));
            }
            Opacity glaze((.043-.017*degree)*close);
            paint(soft,layer==0?stone:layer%2?shade:tint(stone,sun,.387));
        }
        // The lip is visible only in broken gleams. Long strokes turn
        // towards the current, while a fainter band describes the riser.
        double delta=(.083+.083*degree)*cos(v.t*.96+stamp);
        for(int j=0;j<8;j++){
            Dice d(uint32_t(id)*8929u+uint32_t(j)*173u);
            double u=j<4?d.f(.89,1.01):d.f(-.011,.124);
            double t=d.f(.103,.72),length=min(.916-t,d.f(.097,.41));
            double flow=.016*sin(v.t*.571+stamp+1.61*j);
            double width=d.f(.239,1.24)*size;
            Stroke h;
            for(int k=0;k<=10;k++){
               double q=k*.1;
               h.L(wobble(u+flow*sin(q*4.21+j)+.037*q,t+length*q));
            }
            double phase=d.f(.08,.19)+.051*sin(angle*.648+j);
            {Opacity light(close*phase);taper(h,j%2?0xe5dc96:0x2f6658,width,.011*width);}
            if(j%3==1){
               Opacity stain(.061*close);
               blade(h.p[0],h.p[4],h.p[10],width*4.719,shade);
            }
        }
        double nearLight=step(23.,148.,lens);
        if(nearLight<.002)return;
        for(int j=0;j<42;j++){
           Dice d(4813u*uint32_t(id)+uint32_t(j)*317u);
           double u=d.f(.08,.927),f=d.f(.041,.977);
           P q=wobble(u,f);
           double w=d.f(.583,4.37)*size;
           if(!visible(q,w*2.171))continue;
           double intensity=d.f(.09,.316)+.077*cos(1.49*j+v.t);
           if(j%3==1){
              Opacity wash(nearLight*intensity);
              double shift=sin(angle*.414+3.571*j);
              blade(q-P{w*.78,0.},q+P{delta*w,w*(.027+.081*shift)},q+P{w*.811,.021*w},w*.096,0xf2eaba);
           }else{
              Opacity silt(nearLight*intensity*.851);
              ellipse(q,w*.239,w*.09,shade,0,.07,-.213*cos(stamp+j));
              blade(q-P{w*.229,.047*w},q-P{w*.061,.107*w},q+P{.176*w,0.},w*.11,sun);
           }
        }
    }
};
struct Flight {
    const View& v;int side;double a,b;
    int seed;bool landing;
    double span; // physical width in the bank
    void draw()const{
       P c=bankAt(v,side,(a+b)*.5,span*.36);
       if(!v.sees(c,(span+abs(a-b)+140.)*v.scale(a)))return;
       double s=v.scale((a+b)*.5);
       int count=landing?4:int(ceil(span/69.));
       for(int k=-2;k<count;k++){
          int id=seed*869+k*32;
          int tiles=landing?1:max(1,int((b-a)/(169.+46.*rnd(k,145))));
          double low=k<0?56.*k:span*k/count,high=k<0?56.*(k+1.):span*(k+1.)/count;
          double height=k<0?4.+k*10.:(low*.05+1.413);
          for(int j=tiles-1;j>=0;j--){
             double z0=mix(a,b,j/double(tiles)),z1=mix(a,b,(j+1.)/tiles);
             if(j>0)z0+=21.*(rnd(seed,k,j)-.5);
             if(j+1<tiles)z1+=21.*(rnd(seed,k,j+1)-.5);
             Slab p{v,side,z0,z1,low,high,height,id+j};
             if(k<0){p.drowned(-.5*k);continue;}
             double tone=.21+.51*rnd(id,j,31)+.058*cos(k*1.19+side);
             p.top(tone,landing);
          }
          // Short cut corners at the turn of a flight.
          if(k>=0){
             Slab t{v,side,a,b,low,high,height,id};
             C dark=landing?0x6b2c24:0x86432c;
             C edge=landing?0xffcf81:0xf9b06c;
             P z0=t.p(0,0),z1=t.p(0,1),z2=t.p(1,0);
             line(z0,z2,dark,1.73*s);
             if(k==0){
                line(z0,z1,0x512c23,3.13*s);
                line(t.p(.029,0.),t.p(.029,1.),edge,1.68*s);
             }
             if(landing){
                line(t.p(.014,.092),t.p(.951,.092),dark,1.83*s);
                line(t.p(.014,.864),t.p(.936,.864),dark,1.83*s);
                line(t.p(.014,.837),t.p(.936,.837),edge,.71*s);
             }
             if(k==count-1&&landing){
                line(t.p(.931,.062),t.p(.931,.951),dark,1.95*s);
                line(t.p(.879,.062),t.p(.879,.951),edge,.937*s);
             }
          }
       }
       for(int i=0;i<20;i++){
           Dice D(seed*37+i*126);
           double z=D.f(a,b);
           if(D.p(.52)){
              P p=bankAt(v,side,z,D.f(-20.,4.),-1.);
              double w=D.f(1.7,10.1)*s;
              C dark=tint(0x8a7440,0x34644c,D.f(.1,.91));
              Opacity shadow(.53);
              blade(p-P{w*.51,0.},p+P{.26*w,w*.14},p+P{w,.037*w},w*.16,dark);
           }
           if(D.p(.19)){
              double h=D.f(2.63,11.1);
              P p=bankAt(v,side,z,D.f(.4,4.),1.4);
              banks::rushes(p,h*s,seed+i,.292,woods::neem,5);
           }
           if(D.p(.57)){
              double drift=sin(.97*v.t+z*.0617);
              P p=bankAt(v,side,z,D.f(-61.,-3.)+drift*2.,-1.);
              double w=s*D.f(2.61,17.2);
              Opacity glow(.46+.327*drift);
              blade(p-P{w*.63,0.},p+P{.23*w,-w*.038},p+P{w,.037*w},w*.056,D.p(.62)?0xf0e3af:0x9de8b2);
           }
       }
    }
};
inline void terraces(const View&v){
    if(v.calf||v.shot==Shot::tremor||v.shot==Shot::regalia)return;
    if(v.bottom()<v.waterY(2580.)-127.||v.top()>v.waterY(-2620.)+124.)return;
    struct Set {double a,b,depth;bool open;};
    constexpr Set risers[]={
        {286.,389.,506.,true},{389.,856.,437.,false},{856.,992.,552.,true},
        {992.,1570.,583.,false},{1570.,1684.,723.,true},{1684.,2191.,604.,false},{2191.,2348.,783.,true}
    };
    for(int side:{RED,BLUE}){
       if((side==RED&&v.left()>-543.)||(side==BLUE&&v.right()<1460.))continue;
       toe(v,side);
       for(int flow:{1,-1})for(int j=0;j<7;j++){
          int k=flow>0?6-j:j;
          auto r=risers[k];
          double a=flow==1?r.a:-r.b,b=flow==1?r.b:-r.a;
          int id=12814+side*417+flow*131+k*79;
          Apron apron{v,side,a,b,r.depth,r.open,id};
          apron.outset();
          Flight{v,side,a,b,id,r.open,r.depth}.draw();
          apron.edge();
       }
    }
}
}
