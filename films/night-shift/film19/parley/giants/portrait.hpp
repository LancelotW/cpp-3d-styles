#pragma once
#include "gaze.hpp"
#include "water.hpp"
#include "proboscis.hpp"
namespace giants {
// The old broken edge and the scattered moon trace back to exactly the
// same places on the small animals in the water.
inline Stroke earLeaf(bool torn){
    Stroke e({79.8,21.16});
    e.B({64.73,2.87},{35.65,-4.1},{11.,12.33},18)
     .Q({7.33,15.07},{5.71,20.37})
     .B({-.75,25.38},{-6.28,37.14},{-6.41,50.04})
     .Q({-6.63,59.1},{-4.,62.9}).Q({-5.27,65.78},{-2.7,72.84})
     .Q({-2.49,79.04},{2.91,85.2})
     .Q({4.93,92.19},{11.48,96.91})
     .Q({14.81,101.98},{21.32,104.76})
     .Q({24.82,108.66},{29.14,108.3})
     .Q({31.53,112.82},{37.18,112.07})
     .Q({39.13,114.86},{41.99,114.98}).Q({44.27,115.98},{47.07,114.03})
     .Q({50.12,118.22},{53.48,115.66})
     .B({61.03,111.59},{66.71,96.24},{76.67,87.24})
     .B({84.32,79.81},{89.07,73.76},{90.23,67.8});
    if(torn){
        e.Q({90.29,66.4},{88.72,66.2}).Q({85.11,66.2},{84.73,65.19})
        .Q({81.24,64.55},{80.71,62.72}).Q({78.89,61.53},{80.57,60.31})
        .Q({81.94,58.21},{85.65,58.97}).Q({87.77,57.68},{91.251,57.87});
    }else e.Q({91.09,64.21},{91.62,58.1});
    e.B({92.73,52.17},{91.63,37.62},{79.8,21.16},16);
    return e;
}
inline void farPinna(const Pose&g,const Inks&m){
    if(!bounds(-27.,-34.,120.,138.))return;
    auto fold=[&](P p){return g.earPoint(p,true);};
    auto shape=moved(earLeaf(false),fold);
    paint(shape,tint(m.coal,m.hide,.64),m.black,1.38);
    Clip underside(shape);
    pen(shape,tint(m.flush,m.shade,.35),4.17);
    pen(shape,m.coal,1.33);
    for(int i=0;i<9;i++){
        double x=8.43+i*6.79;
        auto trace=quadratic(fold({x,6.41+.16*i}),fold({x+2.91,17.74}),fold({65.,49.}));
        seam(trace,tint(m.shade,m.black,.18),.47,{.32,-.67},m.hide);
    }
}
inline void ear(const Pose&g,const Inks&m){
    if(!bounds(-39.,-18.,114.,143.))return;
    bool torn=m.r;
    auto fold=[&](P p){return g.earPoint(p);};
    auto draw=[&](Stroke q){return moved(q,fold);};
    Stroke shape=draw(earLeaf(torn));
    for(int k=0;k<5;k++){
        Opacity shade(.115+.016*k);
        P d={-1.53*(5-k),1.96*(5-k)};
        paint(moved(shape,d),m.coal);
    }
    paint(shape,tint(m.hide,m.smoke,.267));
    {
        Clip clip(shape);
        bloom(fold({35,43}),75.,66.,m.haze,.61,.44,12);
        bloom(fold({67,77}),51.,76.,m.shade,.817,.65,9);
        bloom(fold({5.,59.}),13.,42.,m.flush,.68,-.229,8);
        bloom(fold({27.,99.}),32.,17.,m.flush,.74,.44,8);
        bloom(fold({66.,19.}),39.,17.,m.smoke,.876,.264,8);
        pen(shape,m.coal,6.);
        pen(shape,m.flush,4.6);
        pen(shape,m.pallid,1.92);
        if(!g.calf){
            auto border=draw(cubic({4.13,32.06},{-6.87,108.4},{45.53,98.93},{49.,119.73},26));
            sharp(border,tint(m.flush,m.pallid,.451),5.44);
        }
        Dice noise(torn?72111:201901);
        for(int j=0;j<92;j++){
            double a=noise.f(1.02,4.69),r=noise.f(.61,1.04);
            P p={44.+46.*cos(a)*r,54.+61.*sin(a)*r};
            C col=tint(m.flush,m.flesh,noise.f());
            for(int l=0;l<5;l++){
                P q=fold(p+P{noise.f(-4.,4.),noise.f(-4.,4.)});
                double spot=noise.f(.223,1.14);
                if(!g.calf||noise.p(.66))ellipse(q,spot,spot*noise.f(.4,1.),col,0,0,a);
            }
        }
        for(int j=0;j<25;j++){
            double t=(j+.26)/25.;
            double theta=.87+3.21*t;
            P root={83.07-11.14*t,35.8+18.34*cos(4.9*t)};
            P end={29.14+46.09*cos(theta),56.97+52.19*sin(theta)};
            P d=mix(root,end,.253)+P{-6.2*sin(11.67*t),1.1*sin(17.1*t)};
            P a=mix(root,end,.721)+P{-3.47*sin(4.17*t),2.68*sin(7.17*t)};
            Stroke z=draw(cubic(root,d,a,end,18));
            double thickness=j%4==1?.462:.243;
            if(j%4==1)sharp(moved(z,P{-.51,.581}),tint(m.haze,m.hide,.28),.476);
            sharp(z,tint(m.coal,m.hide,.393+.421*rnd(j,841)),thickness,.17+.46*t);
        }
        for(int j=0;j<13;j++){
            double r=(j+.27)/13.;
            auto crease=draw(cubic({74.19-2.*r,31.33+1.54*j},{83.68-2.21*j,36.13+3.94*j},
                {76.11-3.334*j,63.11+2.26*j},{67.-1.484*j,82.85+2.67*j},20));
            seam(crease,tint(m.shade,m.coal,.261),.497+.266*sin(5.1*j),{-.537,-.474},
              tint(m.hide,m.haze,.313),.768);
        }
        for(int j=0;j<7;j++){
            auto vein=draw(cubic({78.67-4.28*j,19.64-1.1*j},{60.77-6.04*j,5.43+j},
                                   {28.52-3.82*j,9.78+1.03*j},{13.-3.16*j,34.+3.46*j}));
            seam(vein,tint(m.shade,m.hide,.571),.51,{.44,.73},m.smoke);
        }
        speckle(fold({59,49}),41,52,m.shade,m.haze,610,84913,.437,-.31);
        dew::trickle(g,fold({41.,11.}),36.,91.,11,161,g.calf?.094:.66,-g.headAngle,.83);
        dew::scattered(g,fold({49.,51.}),47.,51.,33,836,g.calf?.066:.57,.83);
        if(torn){
            auto scar=draw(cubic({92.5,69.53},{72.76,70.07},{69.11,55.36},{91.28,56.55},32));
            pen(scar,tint(m.coal,m.flush,.39),2.83);
            sharp(moved(scar,P{-.354,.365}),tint(m.flesh,m.pallid,.57),.793);
            for(int j=0;j<63;j++){
                P a=scar.p[j%int(scar.p.size())];
                a+=P{rnd(j,751)-.5,rnd(j,965)-.5}*5.1;
                disk(a,.103+sq(rnd(j,1164))*.492,j%3?m.flush:m.pallid);
            }
        }
    }
    pen(shape,m.black,.968);
    sharp(draw(cubic({1.7,23.11},{19.11,-9.33},{65.,6.37},{83.891,30.1})),m.black,1.283);
    auto root=draw(cubic({81.21,34.67},{95.57,49.04},{78.7,69.3},{74.54,72.73},17));
    {
        Clip trim(shape);
        sharp(root,m.black,1.344);sharp(moved(root,P{-1.5,.7}),m.pallid,.508);
        if(torn){
            for(int i=0;i<9;i++){
                double y=i*.67;
                auto h=draw(cubic({91.47,57.34-y*.36},{86.11-y,57.82-y},
                  {79.97-y,57.67+y*.51},{79.65-y,62.81+y*.34}));
                sharp(h,tint(m.flush,m.pallid,.41+.21*sin(2*i)),.227);
            }
        }
    }
    if(screen(1.)>.91){
        for(int j=0;j<76;j++){
            int k=int(8.+(shape.p.size()-43.)*rnd(j,453));
            P p=shape.p[k],n=norm(p-fold({45,55}));
            sharp(quadratic(p-n*.36,p+n*.936+P{0,.54},p+n*(1.26+1.8*rnd(813,j))+P{-.33,1.11}),
                    j%9?m.coal:m.pallid,.189,.13);
        }
    }
}
inline void moon(const Pose&g,const Inks&m){
    if(m.r)return;
    Place z({133.1,64.74},1.,-.561);
    Dice random(836375);
    for(int k=0;k<258;k++){
        double u=random.f(-1.39,1.32),dist=random.f(-1.,1.);
        double w=(1.-.447*abs(u))*3.43;
        P p={5.08-cos(u)*12.86+dist*w,13.76*sin(u)+.364*dist};
        double t=1.-.17*cos(k);
        double r=(.18+.854*sq(random.f()))*t*(1.-.412*abs(u)/1.44);
        if(abs(u-.377)<.09||abs(u+.513)<.039)continue;
        C c=tint(m.flesh,g.calf?0xf0c294:0xf2cb94,.211+.759*random.f());
        unsigned key=hash(461+k);
        fleck(p,r+.091,tint(m.coal,c,.553),key);fleck(p,r,c,key);
        if(screen(r)>3.1){
            fleck(p+P{-.37*r,.16*r},.23*r,tint(c,m.flush,.33),key+4);
            fleck(p+P{.314*r,-.299*r},.19*r,tint(c,m.pallid,.546),key+9);
        }
    }
    for(int j=0;j<11;j++){
        double q=1.44-.32*j;
        P o={5.31-12.717*cos(q),13.745*sin(q)};
        if(j==3||j==7)continue;
        double w=(.644+.694*rnd(5,j))*(.82+.21*cos(q));
        Place point(o,vec(-q),vec(-q).perp()*1.261);
        fleck({},w+.076,m.flush,577+j);
        fleck({},w-.027,tint(m.pallid,sugar,.21),577+j);
        for(int i=0;i<8;i++){
            double d=w*rnd(i,j,31)*.813;
            fleck(vec(tau*rnd(i,j,27))*d,w*(.039+.164*rnd(j,i,61)),
               tint(m.pallid,i&1?m.hide:sugar,.214),173*j+i);
        }
    }
}
inline void skull(const Pose&g,const Inks&m){
    P o=g.face({0,0});
    Place head(o,g.face({1,0})-o,g.face({0,1})-o);
    if(!bounds(-1.,-42.,201.,151.))return;
    Stroke crown({12.1,17.6});
    crown.B({30.,12.22},{39.4,-2.48},{60.71,-.31})
         .Q({82.,2.9},{91.4,-9.6}).Q({99.71,-26.41},{112.27,-20.47})
         .B({120.46,-16.02},{122.97,-26.13},{136.32,-16.94})
         .Q({149.31,-10.43},{150.22,5.1});
    double drop=(g.calf?1.396:1.)*(
       (.866+.17*g.pulse(29.71,-.3))*g.call+.677*g.sip+.491*g.blow+.391*g.toss);
    Stroke jaw({138.61,83.25});
    jaw.B({136.34,87.93},{130.47,95.7},{123.48,96.5})
       .B({120.42,102.46+drop},{127.39,105.72+drop},{131.46,106.11+drop})
       .Q({134.18,108.63+drop},{128.3,111.06+drop})
       .Q({109.46,123.46+.53*drop},{92.31,119.84})
       .B({68.41,125.74},{50.73,117.77},{28.9,111.43});
    Stroke h=crown;join(h,jaw);h.L({10.64,61.4});
    paint(h,m.hide);
    Tube trunk{g,m};
    P dx=g.face({1,0})-o,dy=g.face({0,1})-o;
    auto neck=[&](int i,double k){
        P d=trunk.hoop(double(i)/112.)(k)-o;
        return P{dot(d,dx)/dot(dx,dx),dot(d,dy)/dot(dy,dy)};
    };
    Stroke flush=crown;
    for(int i=1;i<=47;i++)flush.L(neck(i,-1.));
    for(int i=47;i>=0;i--)flush.L(neck(i,1.));
    join(flush,jaw);
    flush.L({10.64,61.4});
    {
        Clip fold(flush);
        bloom({91.,97.},91.,48.,m.coal,.753,-.141,11);
        bloom({64.,33.},31.,75.,m.shade,.773,.043,9);
        bloom({144.5,60.03},39.,47.,m.haze,.721,-.237,9);
        bloom({126.,13.6},35.3,43.,m.smoke,.83,.41,9);
        bloom({119.,-.7},22.,13.,m.haze,.564,.35,7);
        bloom({135.8,71.},35.,29.,m.flush,.604,-.706,9);
        bloom({139.23,43.},18.,29.,m.haze,.473,-.514,8);
        bloom({127.64,95.},24.,13.,m.jaw,.684);
        bloom({95.22,114.71},39.,11.,m.mud,.642,.24,7);
        Stroke front=crown;
        for(int i=1;i<=23;i++)front.L(neck(i,-1.));
        pen(front,tint(m.flesh,m.haze,.59),3.1);
        pen(jaw,m.coal,5.39);
        for(int i=0;i<19;i++){
            double t=(i+.32)/19.;
            Stroke r=cubic({82.16+5.04*sin(10*t),109.7-2.41*i},
              {101.05-6.21*t,131.16-2.47*i},{116.53,104.14-2.13*i},{139.47-9.76*t,99.18-2.23*i},16);
            seam(furrow(r,531+i,.18),tint(m.shade,m.hide,.162+.721*rnd(i,113)),.293+.273*rnd(i,675),{.17,-.71},
                tint(m.haze,m.hide,.539),.647);
        }
        for(int i=0;i<11;i++){
            double q=3.83*i;
            auto fold=cubic({134.36-.19*q+1.69*sin(i*3.228),14.5+.969*q},
                 {144.16-.156*q,23.62+.901*q+.761*sin(i*4.32)},
                 {147.2,17.87+1.261*q},{157.66+.389*q,23.3+1.299*q},31);
            seam(furrow(fold,42+i,.155),m.shade,.287+.314*rnd(107,i),{.157,.736},m.haze);
            if((i%3)==1)sharp(furrow(cubic(fold.p[8],fold.p[10]+P{.1,.36},
                fold.p[17]+P{-.46,1.81},fold.p[23]+P{.0,.94},16),64+i,.11),m.coal,.142);
        }
        for(int i=0;i<17;i++){
            double q=i*1.55;
            auto f=cubic({94.22+q*.922,55.2+.86*cos(i)+1.41*rnd(i,323)},
                {94.53+q*.982,62.45+2.13*sin(1.147*i)},{88.16+q*1.104+.847*sin(i),68.77},
                {92.34+1.11*q+.311*cos(1.86*i),76.44+5.431*rnd(i,318)},21);
            sharp(furrow(f,i+41,.169),tint(m.hide,m.shade,.31+.45*rnd(782,i)),
                   .154+.171*rnd(i,91),.34+.29*rnd(i,723));
        }
        speckle({133.,50.},45.,72.,m.shade,m.haze,1311,364+(m.r?137:0),.286,.029);
        speckle({146.,64.},21.,17.,m.flush,m.flesh,245,m.r?42:308,.684,-.469);
        speckle({118.,94.},23.,18.,m.flush,m.haze,513,17399,.435);
        moon(g,m);
        double delay=g.calf?.016:.67;
        dew::trickle(g,{137.61,11.4},25.3,101.4,11,811,delay,0.,g.calf?.99:.704);
        dew::scattered(g,{127.67,49.1},36.93,58.71,75,9861,delay,.81);
        sharp(moved(jaw,P{.13,-1.956}),m.flush,1.03);
        auto lip=cubic({97.92,88.82},{106.21,99.33},{117.31,95.34},{123.41,101.73+.34*drop});
        sharp(lip,m.black,2.18+.293*drop);
        sharp(moved(lip,P{.51,.795+.14*drop}),0x92442e,.771);
        sharp(cubic({122.72,104.01+drop},{123.63,105.72+drop},
                    {125.97,106.45+drop},{129.83,106.91+drop}),m.pallid,.573);
    }
    for(int i=1;i<=29;i++)crown.L(neck(i,-1.));
    taper(crown,m.black,1.241,1.123);
    for(int i=1;i<=18;i++)line(neck(i-1,1.),neck(i,1.),m.black,.973);
    taper(jaw,m.black,1.281,.565);
    // Scattered bristles sit on the lower jaw throughout the call.
    if(screen(1.)>.39)for(int i=0;i<35;i++){
        double u=(i+.16+.712*rnd(i,518))/35.;
        P a={128.3,111.06+drop},b={109.46,123.46+.53*drop},c={92.31,119.84};
        P p=mix(mix(a,b,u),mix(b,c,u),u);
        double f=rnd(i,335);
        double l=(.967+4.632*sq(f))*(g.calf?.774:1.);
        double dx=.412+1.787*rnd(i,737);
        sharp(quadratic(p-P{.0,.414},p+P{-.47,.592*l},p+P{dx,l}),
              i%8?tint(m.black,m.coal,.211):m.smoke,.147+.099*f,.264);
    }
    if(g.calf&&screen(1.)>.37){
        for(int j=0;j<137;j++){
            double s=.271+.453*rnd(2089,j);
            int i=int(s*(crown.p.size()-1.));
            P p=mix(crown.p[i],crown.p[i+1],fract(s*(crown.p.size()-1.)));
            if(p.y>-4.||p.x>143.)continue;
            P v=norm(crown.p[i+1]-crown.p[i]);
            P n=-v.perp();
            double l=1.48+3.61*sq(rnd(38,j));
            sharp(quadratic(p-n*.48,p+n*l*.776-v*l*.213,
                      p+n*l-v*(l*(.492+.9*rnd(318,j)))),
                      j%5?tint(m.black,m.hide,.21):m.haze,.153+.133*rnd(j,86),.19);
        }
    }
    eye(g,m);
}
inline void ivoryBlade(const Pose&g,const Inks&m,bool far){
    if(g.calf)return;
    P base=g.face(far?P{143.,83.}:P{129.,87.});
    P tip=g.local(far?g.farTusk:g.tusk);
    if(!bounds(base.x-26.,min(base.y,tip.y)-26.,tip.x+11.,max(base.y,tip.y)+66.))return;
    P b=g.face(far?P{182.,109.}:P{181.,118.});
    P c=g.face(far?P{243.,103.}:P{238.,116.});
    double root=far?9.74:11.23;
    auto ivoryAt=[&](double t,double k){
        P d=norm(bez(base,b,c,tip,t+.002)-bez(base,b,c,tip,t-.002));
        return bez(base,b,c,tip,t)+d.perp()*(root*(1.-.437*t-.52*t*t)*k);
    };
    Stroke lower=sweep([&](double t){return ivoryAt(t,1.);},39),
        upper=sweep([&](double t){return ivoryAt(t,-1.);},39);
    Stroke iv=upper;join(iv,lower,true);
    auto gum=sweep([&](double t){return ivoryAt(.011+.043*sin(t*pi),mix(-1.,1.,t));});
    join(iv,gum,true);
    C bone=far?0xc2a174:0xffedc4;
    paint(iv,bone);
    {
        Clip clip(iv);
        pen(lower,far?0x785230:0xc38f49,root*.751);
        if(!far)dew::scattered(g,ivoryAt(.28,.34),53.,12.,41,482,.89,.821);
        pen(lower,far?0x5a341f:0x895729,root*.264);
        sharp(sweep([&](double t){return ivoryAt(t,-.51);},43),far?0xdfc492:0xfffae3,root*.39);
        for(int j=0;j<9;j++){
            double u=-.36+j*.131;
            sharp(sweep([&](double t){return ivoryAt(t,u+.037*sin(t*15.+j));},18,.161,.984),
                tint(bone,0x92592f,.21+.17*rnd(j,31)),.137+.083*(j%3));
        }
    }
    pen(iv,m.black,.871);
    if(!far){
        Stroke sleeve=gum;
        sleeve.Q(g.face({117.,105.}),g.face({115.,86.}));
        sleeve.Q(g.face({115.,74.}),gum.p.front());
        paint(sleeve,tint(m.hide,m.flush,.39));
        {
            Clip fold(sleeve);
            bloom(g.face({117.,94.}),18.,14.,m.coal,.67,-.81);
            bloom(g.face({125.,83.}),17.,11.,m.haze,.48);
            for(int i=0;i<12;i++){
                double f=(i+.14)/12.;
                P a=ivoryAt(.0-.072*f,-.76+.22*f);
                P b=ivoryAt(.0-.11*f,.81+.06*f);
                sharp(quadratic(a,g.face({139.-18.*f,84.+7.*f}),b),
                    i%2?tint(m.coal,m.hide,.23):m.smoke,.35);
            }
            speckle(g.face({132.,83.}),9.,9.,m.flush,m.pallid,43,1124,.541);
        }
        pen(gum,m.black,1.11);
        sharp(moved(gum,P{-1.43,-.68}),m.flesh,.82);
        sharp(moved(gum,P{-2.36,-1.2}),m.shade,.72);
        auto mouth=cubic(g.face({99.14,91.34}),g.face({104.4,98.17}),
                    g.face({113.42,96.1}),g.face({122.14,99.917}));
        sharp(mouth,m.black,1.82);
    }
    for(double t:{.093,.214}){
        Stroke band=sweep([&](double f){return ivoryAt(t+.0187*sin(pi*f),mix(-1.05,1.05,f));});
        pen(band,m.black,6.81);pen(band,old,5.63);pen(band,leaf,3.77);
        pen(band,m.border,2.01);
        for(int k=0;k<5;k++){
            double q=(k+.5)/5.;
            P p=ivoryAt(t+.0187*sin(pi*q),mix(-1.,1.,q));
            if(m.r)diskGold(p,.94);else pearlDot(p,.878);
        }
    }
}
}
