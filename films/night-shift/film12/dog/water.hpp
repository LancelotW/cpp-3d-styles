#pragma once
#include "portrait.hpp"

namespace dog::atelier {
// The droplets which leave him belong to the cameras. Here the short
// coat is lacquered with water and still holds a few jewelled beads.
struct Runoff {
    Brush& b;
    const action::Rig& m;
    const Colour& k;
    double w,t;
    bool carved;
    Ink edge,light,cold,returning;
    explicit Runoff(Brush& p):b(p),m(p.m),k(p.k),w(ease(.012,1.,p.m.wet)),t(p.pose.c.t),carved(p.block),
           edge(carved?0xe4e9d6:0xd1d9d5),light(carved?0x9ebbc1:0x84919b),
           cold(carved?0x3a6882:0x384457),returning(carved?0xfff5d8:0xffedc7){}
    bool on()const{return w>.002&&(b.oil||carved);}
    void bead(P o,P along,double size,unsigned seed,double density=1.){
        if(!on())return;
        double glint=.53+.47*std::cos(t*(4.1+4.4*hash(12+seed))+seed*.687);
        double flash=(.173+.827*glint*glint)*density*w;
        double width=size*(.78+.22*glint);
        Plane d(o,along);
        auto point=[&](double x,double y){return d(x*size,y*width);};
        auto tear=b.from(point(-1.43,.022)).C(point(-.57,-.247),point(-.179,-.662),point(.369,-.591),4)
            .Q(point(.987,-.484),point(1.015,.086),3)
            .C(point(.994,.754),point(.084,.778),point(-.437,.391),4)
            .Q(point(-.901,.1),point(-1.43,.022),3);
        b.put(tear,tint(k.blue,cold,.47),Part::Detail,d.a,.79*density*w,true);
        b.stroke(point(-1.39,.027),point(-.417,-.286),point(.04,-.879),point(.74,-.41),
                 width*.298,light,.94*density*w);
        b.stroke(point(.097,.549),point(.659,.786),point(1.163,.282),point(.901,-.204),
                 width*.38,returning,.83*flash);
        b.oval(point(.059,-.287),size*.334,width*.174,angle(d.a)-.22,edge,Part::Detail,.87*w*density);
        b.oval(point(.316,-.247),size*.131,width*.113,angle(d.a),k.bone,Part::Detail,flash);
    }
    void shard(P p,P q,P r,P z,double width,unsigned seed,double density=1.){
        if(!on())return;
        double spec=.46+.54*std::pow(.5+.5*std::cos(3.19*t+seed*1.491+m.drag*1.256),2);
        double f=density*w;
        auto v=(z-p).unit().perp();
        b.stroke(p,q,r,z,width*1.83,cold,.83*f);
        b.stroke(p+v*(.23*width),q,r,z+v*(.34*width),width,light,.94*f);
        double a=.021+.24*hash(seed+83)+.076*std::sin(t*4.95+seed*3.68);
        double d=clamp(a+.248+.407*hash(seed+16),.23,1.);
        auto at=[&](double u){return cubic(p,q,r,z,u);};
        b.stroke(at(a),at(mix(a,d,.23)),at(mix(a,d,.767)),at(d),width*.437,edge,f*spec);
        if(!carved&&density>.5){
            b.fan(p,q,r,z,width*1.01,width*.217,5,seed*15+1,k.bone,f*spec*.671);
        }
    }
    void tail(){
        if(!on())return;b.group(140);
        for(int i=0;i<4;++i){
            P a=m.tail[i],z=m.tail[i+1],u=(m.tail[i+1]-m.tail[std::max(0,i-1)]).unit();
            P v=(m.tail[std::min(4,i+2)]-m.tail[i]).unit();
            double rad=.0147*(1.-.23*i);
            shard(a+u.perp()*rad,a+u*.071+u.perp()*rad,z-v*.059+v.perp()*rad*.744,z+v.perp()*rad*.713,
                  .0068-i*.00094,5074+i,.82);
        }
        bead(m.tail[4],P{.059,.999},.0087,299);
    }
    void back(){
        if(!on())return;b.group(141);
        Bib r(m);Plane s=r.s,h=r.h,n=r.n;double A=r.arch;
        auto v=[&](double t,double x){return mix(h.o,s.o,t)+s.n*x;};
        shard(h(-.137,-.146-.306*A),h(.027,-.209-.714*A),v(.228,-.214-.647*A),v(.398,-.157-.599*A),
              .018,102,.78);
        shard(h(-.077,-.174-.166*A),h(.091,-.189-.581*A),v(.198,-.16-.635*A),v(.349,-.146-.512*A),
              .0096,410,.84);
        shard(v(.409,-.149-.51*A),v(.526,-.159-.464*A),v(.719,-.178-.237*A),v(.872,-.174-.087*A),
              .0099,771,.75);
        shard(s(-.39,-.119),s(-.235,-.197),s(-.097,-.192),s(.006,-.172),.0224,683,.87);
        shard(s(-.233,-.098),s(-.136,-.164),s(-.093,-.122),s(-.036,-.097),.0134,126,.83);
        shard(s(-.129,-.158),n(-.15,-.121),n(.036,-.115),n(.131,-.103),.018,529,.92);
        shard(s(-.045,-.162),n(-.071,-.078),n(.04,-.076),n(.195,-.087),.0077,530,.95);
        P av=v(.719,-.131-.049*A);
        bead(av,s.a*.76+s.n*.656,.0098,409);
        bead(s(-.161,-.09),s.a*.89+s.n*.45,.0089,852);
        bead(n(.04,-.041),P{-.17,1.},.0111,561);
        bead(n(-.145,.026),P{-.342,.947},.0091,542);
        // Tiny dark tongues of hair, held in clumps by the water.
        auto a=v(.279,r.waist-.026+.074*r.fold),z=r.breast();
        auto p1=v(.461,r.waist-.036+.161*r.fold);
        auto p2=s(-.365*(1.-.643*m.front),r.hang+.038);
        auto underside=[&](double q){return cubic(a,p1,p2,z,q);};
        constexpr double clumps[]={.057,.113,.168,.229,.354,.506,.551,.678,.736,.801};
        for(int i=0;i<10;i++){
            double f=clumps[i]+.009*hash(321+i);
            auto o=underside(f);
            double t0=hash(11248+i),d=.0028+.011*t0*t0;
            P down=P{-.28-.516*m.lunge+.36*m.shake+.26*hash(453+i),1.}.unit();
            P p=o+down*d*w;
            auto cut=b.from(underside(f-.017)-P{0,.002})
                .Q(o+down*(.007*w),p,3).L(underside(f+.013)-P{0,.002});
            b.put(cut,k.deep,Part::Detail,down,.91*w,true);
            b.tick(underside(f-.033),p,.0034,light,.78*w,-.002);
            if(i==2||i==7||i==9)bead(p,down,.0086+.0028*t0,615+i,.89);
        }
        if(!carved)for(int j=0;j<6;j++){
            double u=.364+.054*j;
            P a=v(u,-.069-.22*A),c=v(u+.076,.031+.008*j);
            b.fan(a,v(u+.058,-.043),c,v(u+.049,.092+.005*j),.014,.0033,9,3225+j*81,light,.46*w);
        }
    }
    void limb(int i){
        if(!on()||i%2)return;b.group(142+i);
        auto& leg=m.leg[i];bool rear=i>1;
        Bone a(leg.root,leg.elbow),c(leg.elbow,leg.ankle);
        double y=rear?.149:.077;
        shard(a(.021,-y*.291),a(.119,-y*.839),a(.394,-y*.697),a(.644,-y*.336),.014,399+i,.83);
        shard(a(.192,-y*.326),a(.339,-y*.51),a(.579,-y*.39),a(.881,-.019),.007,1181+i,.79);
        shard(c(.16,-.044),c(.3,-.037),c(.417,-.022),c(.616,-.014),.0089,771+i,.86);
        bead(a(.327,-.029),a.a,.0091,186+i,.93);
        bead(c(.031,-.012),c.a,.0078,431+i,.85);
        bead(c(.491,-.002),c.a,.0081,2919+i,.77);
        if(rear)shard(c(.64,.021),c(.816,.004),c(.872,.019),c(.997,.027),.0076,771,.73);
    }
    void face(){
        if(!on()||m.front>.3)return;b.group(148);
        Portrait e(m);P a=m.earRoot[0],d=m.earTip[0];
        P v=(d-a).unit().perp();if(v.y>0)v=v*(-1);
        shard(a+v*.028,mix(a,d,.238)+v*.073,mix(a,d,.434)+v*.092,d,.0095,729,.95);
        shard(e(-.138,-.119),e(-.083,-.153),e(-.016,-.119),e(.046,-.073),.0112,657,.93);
        shard(e(-.113,-.09),e(-.057,-.129),e(-.022,-.111),e(.023,-.086),.0049,658,.84);
        shard(e(.092,-.031),e(.155,-.019),e(.172,-.017),e(.248,-.011),.0062,782,.78);
        // No drips under the eye. Tiny points of reflected daylight stay
        // behind the brow and at the outer fold of the ear.
        bead(mix(a,d,.67)+v*.032,(d-a).unit(),.0081,371,.93);
        bead(d+(a-d).unit()*.007,P{-.194,.978},.0096,545,.83);
        bead(e(-.084,-.076),P{.824,.561},.0077,991,.91);
        bead(e(.189,.016),e.U,.0066,819,.81);
        b.tick(e(.319,.004),e(.349,.007),.0037,k.bone,.83*w,-.007);
    }
};
}
