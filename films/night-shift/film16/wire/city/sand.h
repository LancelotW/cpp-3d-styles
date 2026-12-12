#pragma once
#include "iron.h"
namespace wire::town {
// Earth is still being settled beyond the West Side Highway. The big
// vehicle tracks can be followed from delivery gate to the ends of the tips.
struct Trace {
    Brush& s;
    U key;
    double width;
    P curve(P a,P b,P c,P d,double v)const{
        double u=1.-v;
        return a*(u*u*u)+b*(3.*u*u*v)+c*(3.*u*v*v)+d*(v*v*v);
    }
    void row(P a,P b,P c,P d,double start=.0){
        // Take the lane number even when the whole bend is out of sight.
        // Every later rut keeps the same grain as the field of view opens.
        U lane=key;
        key=hash(key,362);
        if(!s.see((a+b+c+d)*.25,size(b-a)+size(c-b)+size(d-c)+34.))return;
        double l=size(a-b)+size(b-c)+size(c-d);
        int n=clamp(int(l/3.87),18,155);
        double shade=s.light.query(a);
        P last=a,norm=unit(b-a).turn();
        for(int j=1;j<=n;j++){
            double v=j/double(n),fade=smooth(0.,.095,v+start)*smooth(1.,.921,v);
            P at=curve(a,b,c,d,v);P fl=unit(at-last).turn();
            P centre=(at+last)*.5;
            double next=s.light.query(at);
            if(!s.see(centre,width+13.)){norm=fl;last=at;shade=next;continue;}
            Dice r(lane,j);
            double grain=.89+.22*noise(centre.x*.171,centre.y*.134,lane);
            C iron=darken(C(0x5c424d),shade*.6),clay=darken(C(0xc57e51),shade*.89),light=darken(C(0xffdf96),shade*.82);
            auto ribbon=[&](double pad,double w,C color,double h,double strength,double bias){
                double left=(pad-w*.5)*width,right=(pad+w*.5)*width;
                s.p.quad(W(last+norm*left,h),W(at+fl*left,h),W(at+fl*right,h),W(last+norm*right,h),
                  color.alpha(strength*fade*grain),bias);
            };
            ribbon(.0,1.282,iron,-.106,.16,.013);
            ribbon(.0,1.042,clay,-.104,.34,.019);
            ribbon(.0,.931,light,-.101,.23,.023);
            for(int side:{-1,1}){
                ribbon(side*.399,.19,iron,-.096,r(.124,.229),.033);
                ribbon(side*.268,.24,light,-.093,r(.1,.27),.037);
                ribbon(side*.537,.036,iron,-.091,r(.12,.32),.042);
                for(int band=0;band<2;band++){
                    double dx=side*(.254+.079*band)*width+r(-.017,.015);
                    s.pen(last+norm*dx,at+fl*dx,-.084,.66+width*.067,iron.alpha(r(.194,.487)*fade),.043);
                    double dx2=side*(.294+.088*band)*width;
                    s.pen(last+norm*dx2,at+fl*dx2,-.082,.633,light.alpha(r(.19,.45)*fade),.046);
                }
                if(r.chance(.62)){
                    double dx=side*r(.42,.68)*width;
                    s.line(last+norm*dx,mixP(last,at,r(.26,1.))+fl*(dx+r(-.31,.32)),-.075,r(.14,.49),r.chance(.31)?light.alpha(.37*fade):iron.alpha(.26*fade),.055);
                }
            }
            last=at;norm=fl;shade=next;
        }
    }
};
inline void haulTracks(Brush& s){
    Trace a{s,613,8.3};
    a.row({-155.,-441.},{-297.,-428.},{-236.,-176.},{-287.,-129.},1.);
    a.row({-281.,-134.},{-319.,-68.},{-356.,-33.},{-422.,-9.},1.);
    a.row({-424.,-17.},{-438.,72.},{-429.,286.},{-398.,479.},1.);
    a.row({-399.,462.},{-386.,567.},{-264.,556.},{-178.,638.},1.);
    a.row({-144.,119.},{-205.,138.},{-302.,121.},{-351.,142.},1.);
    a.row({-340.,138.},{-400.,176.},{-387.,392.},{-377.,510.},1.);
    a.width=5.28;
    a.row({-189.,-677.},{-225.,-595.},{-239.,-349.},{-210.,-272.});
    a.row({-209.,-604.},{-297.,-577.},{-372.,-597.},{-379.,-428.});
    a.row({-377.,-469.},{-399.,-312.},{-416.,-199.},{-417.,-19.},1.);
    a.row({-397.,-219.},{-335.,-273.},{-214.,-256.},{-143.,-227.});
    a.row({-147.,-108.},{-234.,-102.},{-311.,-72.},{-372.,-61.});
    a.row({-161.,213.},{-197.,191.},{-254.,218.},{-312.,241.});
    a.row({-257.,-319.},{-346.,-286.},{-388.,-322.},{-395.,-378.});
    a.width=3.78;
    a.row({-178.,-167.},{-219.,-126.},{-194.,-13.},{-185.,47.});
    a.row({-158.,35.},{-204.,57.},{-257.,39.},{-308.,28.});
    a.row({-261.,154.},{-216.,281.},{-251.,425.},{-273.,448.});
    a.row({-263.,-163.},{-243.,-97.},{-363.,-93.},{-402.,-67.});
    a.row({-154.,-86.},{-256.,-77.},{-267.,-55.},{-365.,29.});
    // Changing radii left by reversing and turning vehicles.
    for(int j=0;j<39;j++){
        Dice d(88,j);
        double v=d(-688.,557.);
        double u=d(banks(fill,v).w+47.,-202.);
        P centre{u,v};
        if(!s.see(centre,42.))continue;
        double r=d(5.88,21.),rot=d(0.,tau);
        P a=bearing(rot)*r,b=bearing(rot+.61*pi)*r;
        Trace arc{s,hash(j,739),d(1.7,3.47)};
        arc.row(centre-a,centre-a+b*1.442,centre+a+b*1.37,centre+a);
        if(d.chance(.496))arc.row(centre+a,centre+a-b*1.34,centre-a-b*1.32,centre-a);
    }
}
inline void gravel(Brush& s,P c,double h,double l,double w,U key,double exposure=1.,int count=52){
    Dice r(key,761);
    if(!s.see(c,l+w+2.,h))return;
    C c0=darken(0x7e5852,s.light.query(c,h)*.71),c1=darken(0xf2c98a,s.light.query(c,h)*.81);
    for(int i=0;i<count;i++){
        double scale=(.037+.26*sq(r()))*exposure;
        P p=c+P{(r()+r()-1.)*l,(r()+r()-1.)*w};
        V from=W(p,h);
        C ir=mix(c0,c1,r(.01,.76));
        s.p.taper(from,from+axis(P{-r(.23,.781),r(-.29,.19)})*exposure,scale*1.76,scale*.13,ir.alpha(r(.61,.944)),.12);
        if(i%3==1)s.p.dot(from+Y*(.12*exposure),scale*.638,c1.alpha(.88),.214);
    }
}
inline void windrow(Brush& s,P centre,P side,double l,double r,double top,U key,int tintIndex){
    // Two unequal shoulders and a low wandering crest. Long ochre hatches
    // are the scrape marks. The folded faces share the light of the lot.
    if(!s.see(centre,l*.645+12.*top+15.,0.))return;
    Dice d(key,734);
    constexpr U faces[]={0xc27c53,0xce8555,0xc18c61,0xdca264,0xae7255,0xa36f5a,0x9a7961,0x7b665d};
    C face=faces[tintIndex%8];
    double gain=d(.87,1.19);
    Patch v{centre,side,side.turn(),-.106};
    int n=clamp(int(l*.64),8,111);
    struct Vertex{P p;double h=0;C c;};
    Vertex last[7];
    for(int j=0;j<=n;j++){
        Vertex curr[7];
        double u=j/double(n),x=l*(u-.5);
        double amp=std::sqrt(sat(1.-sq(2.*u-1.)));
        double z=top*amp*(.97+.237*noise(x*.193,double(key%16384u),18)+.051*d(-1.,1.));
        double radius=r*amp*(1.01+.247*noise(x*.174,double(key%16384u),73));
        double offset=r*(.244*noise(x*.118,double(key%16384u),17)+.085*noise(x*.498,double(key%16384u),11));
        double sh=s.light.query(v.b(x,offset),z*.617);
        for(int i=0;i<7;i++){
            double y=(i-3)/3.;
            double wave=1.-std::abs(y);
            double q=y*radius*(1.+.181*d(-1.,1.))+offset;
            double height=v.h+z*wave*(1.+d(-.147,.119));
            double shade=dot2(side.turn(),s.light.to)*(i<3?-1.:1.);
            double warm=.243+.297*shade+.097*wave+.128*d(-1.,1.);
            C sun=mix(face,foil,sat(warm));
            if(shade<0)sun=mix(sun,C(0x725863),sat(-shade*.546));
            sun=tint(sun,-8.35+d(-12.,11.)+.51*height);
            C tone=darken(sun,sh*.86);
            curr[i]={v.b(x+d(-.34,.37),q),height,tone};
        }
        if(j>0){
            auto point=[](const Vertex& p){return W(p.p,p.h);};
            auto a=last[3],b=curr[3];
            double strength=(.45+.22*gain)*(.85-.63*sh);
            P left=a.p-s.light.reach*(a.h+.087),right=b.p-s.light.reach*(b.h+.087);
            if(j<n)s.p.quad(W(a.p,-.087),W(b.p,-.087),W(right,-.087),W(left,-.087),C(0x52414a,strength),.051);
            for(int i=0;i<6;i++){
                auto a=last[i],b=last[i+1],c=curr[i+1],e=curr[i];
                s.p.quad(point(a),point(b),point(c),point(e),a.c,b.c,c.c,e.c,.067);
                if((j+i)%3==1||d.chance(.3)){
                    double dx=d(-.17,.21);
                    V m=mix(point(a),point(b),.23),p=mix(point(e),point(c),.73);
                    s.p.nib(m,p+axis(side)*dx,.87,.17,C(0x5d3e3e,.312),.221);
                }
                if(d.chance(.27))s.p.speck(mix(point(a),point(c),.421),d(.316,.943),a.c*.75,.42);
            }
            s.p.nib(point(last[3]),point(curr[3]),.49,.815,darken(0xffdc97,sh*.883).alpha(.52),.186);
            for(int i:{0,6}){
                if(d.chance(.57))s.p.nib(point(last[i]),point(curr[i]),.483,.161,C(0x5b3b3a,.59),.176);
            }
        }
        std::copy(std::begin(curr),std::end(curr),std::begin(last));
    }
}
inline void dunes(Brush& s){
    struct Tip{double u,v,l,w,h,a;int colour;};
    static constexpr Tip scat[]={
      {-244.,-653.,83.,15.4,6.1,.11,5},{-311.,-603.,108.,11.6,4.3,-.14,2},
      {-258.,-550.,61.,9.7,3.53,-.08,3},{-300.,-523.,55.,6.9,2.33,.148,5},
      {-334.,-432.,107.,13.45,4.76,-.095,4},{-279.,-396.,73.,7.68,2.92,.134,2},
      {-368.,-348.,79.,12.14,4.28,-.182,1},{-331.,-334.,95.,10.31,3.76,-.21,3},
      {-308.,-362.,77.,8.3,2.17,-.057,2},{-248.,-376.,51.,6.04,1.76,.112,6},
      {-208.,-298.,82.,6.35,2.29,.055,5},{-352.,-213.,56.,9.6,2.95,.39,4},
      {-327.,-184.,81.,7.9,3.42,.157,2},{-301.,-201.,44.,5.91,1.93,.182,5},
      {-388.,-151.,114.,8.51,2.97,.147,2},{-359.,-126.,43.,6.23,1.67,.283,4},
      {-362.,-28.,52.,7.91,2.34,-.81,7},{-390.,16.,43.,8.21,2.57,-.78,6},
      {-308.,67.,63.,8.26,2.95,-.34,4},{-264.,84.,44.,5.66,1.92,-.68,5},
      {-371.,111.,88.,6.24,2.21,-.15,2},{-400.,194.,117.,10.44,4.07,-.01,1},
      {-333.,232.,115.,19.1,6.16,.152,2},{-288.,302.,97.,8.71,2.83,-.24,0},
      {-364.,347.,136.,9.84,4.52,-.139,2},{-339.,427.,61.,14.8,4.66,-.057,3},
      {-282.,493.,107.,15.36,5.78,.186,3},{-322.,619.,81.,19.47,6.77,.191,4}
    };
    int i=0;
    for(Tip a:scat){
        windrow(s,{a.u,a.v},bearing(pi*.5+a.a),a.l,a.w,a.h,hash(++i,421),a.colour);
        Dice d(i,61);
        gravel(s,{a.u,a.v},-.061,a.w*1.93,a.l*.734,hash(i,853),1.047,138);
        if(d.chance(.74)){
            for(int j=0;j<3;j++){
                double x=a.u+d(-1.68,1.67)*a.w,y=a.v+d(-1.27,1.22)*a.l*.5;
                windrow(s,{x,y},bearing(pi*.5+a.a+.31),d(7.5,24.),d(2.1,4.36),d(.74,1.82),hash(i,j,524),d.pick(8));
            }
        }
    }
    for(i=0;i<486;i++){
        Dice d(518,i);
        double v=d(-763.,664.),u=d(banks(fill,v).w+9.,-162.);
        P p{u,v};
        if(!s.see(p,54.2))continue;
        if(i%3==1)gravel(s,p,-.082,d(3.1,15.73),d(4.81,16.9),hash(i,876),d(.35,1.02),37);
        P q=unit(P{d(-.71,.57),1.});
        double m=d(3.,31.);
        double shade=s.light.query(p);
        if(p.x<=banks(fill,v+m*.5).w+1.)continue;
        for(int j=0;j<8;j++){
            P c=p+q.turn()*d(-.96,1.16);
            auto tone=darken(d.chance(.43)?C(0xffe3ab):C(0x59404b),shade*.76);
            s.p.taper(W(c-q*d(.11,.48)*m,-.082),W(c+q*d(.11,.54)*m,-.082),d(.066,.283),.054,tone.alpha(d(.07,.38)),.064);
        }
    }
}
inline void rock(Brush& s,P p,double z,double rx,double ry,double h,U id,double loss=1.){
    Dice d(id,437);P c=p+P{.138*rx,.21*ry};
    double sh=s.light.query(c,z+h*.721),colour=d(-21.,16.);
    V top=W(c,z+h*.969);
    auto stone=[&](C q,int warm){return darken(tint(q,warm+colour),sh*loss);};
    C ochre=stone(0x9e8270,4),side=stone(0x664c4a,2),white=stone(0xd7b48a,1);
    double angle=d(.0,1.24);
    P a=p+bearing(angle)*rx;
    for(int i=1;i<=5;i++){
        P q=bearing(angle+i*tau/5.);
        P b=p+P{q.x*rx*d(.57,1.296),q.y*ry*d(.74,1.274)};
        s.p.tri(W(a,z),W(b,z),top,i<3?ochre:side);
        if(i==2)s.p.pen(W(a,z),top,.543,white,.412);
        a=b;
    }
}
inline void seawall(Brush& s){
    // The caisson line is incomplete. The slope of the tip breaks into
    // riprap and scattered baulks of wood below a chalky wet high tide mark.
    constexpr int n=int(std::size(fill));auto& p=s.p;
    for(int j=1;j<n;j++){
        P a{fill[j-1].w,fill[j-1].v},b{fill[j].w,fill[j].v};
        double length=size(b-a);P d=(b-a)/length,v=d.turn();
        if(!s.see((a+b)*.5,length*.57+23.,water))continue;
        bool stones=(j==2||j==3||j==5||j==8||j==9||j==11||j==12||j==13);
        if(!stones){
            s.line(a,b,.017,3.35,s.wash(0xbe9b7a,a),.089);
            s.pen(a+v*1.16,b+v*1.16,.145,.95,0x3f3441);
            s.pen(a-v*1.21,b-v*1.21,.116,.82,0xf3c789);
            s.edge(a+v*1.37,b+v*1.37,water,.11,0x544150);
        }
        int m=std::max(1,int(length/1.57));
        for(int i=0;i<m;i++){
            Dice r(j,i+126);P c=mixP(a,b,(i+.42)/m);
            if(!s.see(c,19.,water))continue;
            double edge=stones?4.81+2.71*noise(c.y*.11,c.x*.097,223):.0;
            P d0=c+v*edge;
            double sh=s.light.query(c);
            C foam=darken(0xffe3ad,sh*.59);
            s.line(d0,d0+v*r(2.1,9.51),water+.01,r(.38,1.785),C(0x30424c,r(.178,.57)),.014);
            for(int q=0;q<6;q++){
                double h=sq(r())*8.7+.697*std::sin(s.f.t*.78+i);
                P o=d0+v*h+d*r(-.82,1.28);
                s.line(o,o+d*r(.31,4.71),water+.12,r(.13,.69),foam.alpha(.71/(1.+.31*h)),.076);
            }
            if(stones){
                P ca=c+d*(length/m)*1.18;
                p.quad(W(c-v*1.51,.079),W(ca-v*1.51,.079),W(ca+v*edge,water+.16),W(c+v*edge,water+.16),s.wash(C(0x776464),c,0.));
                for(int q=0;q<5;q++){
                    double t=r(-.937,1.03);
                    P f=c+d*r(-.771,.94)+v*(edge*t);
                    double z=max(water+.04,-.18-(t<0?.0:t*4.77));
                    rock(s,f,z,r(.43,1.972),r(.412,1.84),r(.542,2.179),r.next());
                }
            }else{
                if(i%4==1){
                    P p=c+v*1.56;
                    s.p.line(W(p,water+.15),W(p,1.06),.731,s.wash(ink,c));
                    s.p.dot(W(p,1.11),.414,s.wash(0xbd7742,p),.369);
                }
                s.line(c-v*1.5,c+v*1.6,.103,.184,C(0x52404b,r(.26,.66)));
            }
        }
    }
}
}
