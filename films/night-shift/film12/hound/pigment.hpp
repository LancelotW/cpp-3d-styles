#pragma once
#include "portrait.hpp"

namespace dog::atelier {
// The coat in the oil portrait is built in three stages. The broad
// anatomical planes give the value structure. A dry hog brush beds the
// transitions into each other. Shorter sable marks bring the light back.
struct Pigment {
    Brush& d;
    const action::Rig& m;
    const Colour& k;
    explicit Pigment(Brush& b):d(b),m(b.m),k(b.k){}
    bool on()const{return d.oil;}
    void drag(P a,P b,P c,P end,double spread,double w,int count,unsigned seed,
              Ink sepia,Ink light,double density,double startCap=.5){
        if(!on()||density<.01)return;
        auto rn=[&]{return hash(++seed);};
        P x=(b-a).unit().perp(),y=(c-a).unit().perp();
        P z=(end-b).unit().perp(),f=(end-c).unit().perp();
        for(int i=0;i<count;++i){
            double place=((i+rn())/count-.5);
            double offset=spread*place,t0=.36*rn(),t1=.644+.356*rn();
            if(i%3==0){t0=.028+.619*rn();t1=std::min(1.,t0+.118+.356*rn());}
            double v=rn(),blot=w*(.18+.87*v*v),chroma=rn();
            Ink ink=tint(sepia,light,chroma*.967);
            P aa=a+x*offset*startCap,ab=b+y*(offset*(1.+.2*rn()));
            P ac=c+z*(offset*(1.+.21*rn())),ad=end+f*offset*(.409+rn()*.42);
            auto at=[&](double u){return cubic(aa,ab,ac,ad,u);};
            P begin=at(t0),one=at(mix(t0,t1,.269)),two=at(mix(t0,t1,.744)),last=at(t1);
            double alpha=density*(.246+.72*rn())*(1.-1.94*place*place);
            d.stroke(begin,one,two,last,blot,ink,alpha,Part::Detail,.409+rn()*.912);
            if(i%7==3){
                P op=(last-begin).unit().perp()*(blot*.423);
                d.stroke(begin+op,one+op,two+op,last+op,blot*.147,light,alpha*.96);
            }
        }
    }
    void body(){
        if(!on())return;d.group(160);
        Bib r(m);auto h=r.h,s=r.s,n=r.n;
        double F=m.folded,A=r.arch,W=m.wet,T=m.front;
        auto B=[&](double v,double z){return mix(h.o,s.o,v)+s.n*z;};
        auto graphite=tint(k.blue,k.silk,.47);
        auto umber=tint(0x554035,0x233342,W*.627);
        auto ochre=tint(0x927051,0x6c7985,W);
        if(T<.728){
            // The broken ribbon of cool skylight below the turn of the back.
            P a=h(-.163,-.074-.28*A),b=B(.012,-.198-.61*A);
            P c=B(.244,-.166-.553*A),z=B(.395,-.132-.467*A);
            d.stroke(a,b,c,z,.094,k.blue,.51);
            drag(a,b,c,z,.081,.0138,54,2355,k.deep,k.silk,.44);
            drag(h(-.123,-.144-.267*A),B(.063,-.209-.572*A),B(.185,-.194-.652*A),B(.375,-.166-.58*A),
                 .029,.0093,44,9071,graphite,k.light,.42,.261);
            drag(B(.086,-.074-.296*A),B(.179,-.128-.52*A),B(.339,-.062-.29*A),B(.536,-.09-.189*A),
                 .113,.0199,74,10752,k.deep,graphite,.39);
            drag(B(.356,-.106-.278*A),B(.511,-.113-.46*A),B(.682,-.104-.329*A),s(-.081,-.126),
                 .103,.0145,68,11642,k.coal,k.silk,.468);
            drag(B(.432,-.134-.407*A),B(.517,-.131-.411*A),B(.705,-.129-.249*A),s(-.078,-.154),
                 .029,.0088,36,11791,k.blue,k.light,.33);
            drag(B(.094,-.009-.231*A),B(.153,-.017-.111*A),B(.243,-.056-.191*A),B(.457,-.022-.148*A),
                 .094,.0186,57,33657,k.deep,umber,.38);
            // Cool ribs are crossed by a near-transparent warm reflected
            // glow from the pile of the carpet.
            d.stroke(B(.305,-.056),B(.383,-.079),B(.568,.076),B(.761,.147-.049*F),.106,k.deep,.48);
            for(int i=0;i<6;++i){
                double v=.315+i*.063+.012*hash(170+i);
                double z=.022*hash(3921+i)-.053-.28*A;
                double w=.069+.018*i-.006*F;
                P a=B(v,z),b=B(v+.055,z+.034),c=B(v+.103,.062),e=B(v+.075,w);
                drag(a,b,c,e,.066,.011,21,5119+i*79,k.deep,i&1?graphite:umber,.436);
                d.stroke(a,b,c,e,.0085,i%3?k.silk:umber,.46);
            }
            drag(B(.275,.013+.02*F),B(.433,.014),B(.592,.126),s(-.205,.226-.058*F),
                 .073,.0131,56,61742,k.deep,umber,.59);
            drag(B(.407,.049),B(.536,.096),B(.682,.206-.045*F),s(-.156,.239-.066*F),
                 .026,.0077,25,39224,k.warm,ochre,.38);
            drag(B(.495,-.023-.137*A),B(.586,-.01),B(.651,.052),s(-.037,.082),
                 .106,.0156,68,12920,k.coal,graphite,.378);
        }
        // Scapula and neck are lit in opposite directions.
        P a=s(-.294,-.059),b=s(-.156,-.159),c=s(-.096,-.162),z=s(.017,-.091);
        drag(a,b,c,z,.103,.0132,51,20189,k.coal,k.silk,.685);
        drag(a,b,c,z,.031,.0084,25,19189,graphite,k.light,.42);
        drag(s(-.252,-.123),s(-.137,-.117),s(-.058,-.08),s(-.02,-.019),
             .058,.0131,32,28397,k.deep,k.blue,.41);
        drag(s(-.014,-.145),n(-.128,-.091),n(.004,-.07),n(.135,-.064),
             .057,.0091,49,73380,k.coal,k.silk,.57);
        drag(s(-.074,-.166),n(-.084,-.097),n(-.045,-.084),n(.126,-.091),
             .029,.0047,38,13271,k.silk,k.light,.49);
        drag(n(-.24,.024),n(-.137,.03),n(.032,.017),n(.113,.032),
             .069,.0072,43,38112,k.deep,umber,.52);
        auto p=r.trim(.603),v=r.trim(.909);
        drag(p[0],p[1],p[2],p[3],.011,.0056,22,34951,k.ash,k.white,.76);
        drag(v[3],v[4],v[5],v[6],.018,.0055,23,77182,k.ash,k.white,.81);
        drag(p[6],p[7],p[8],p[9],.034,.0046,25,40717,k.flax,k.bone,.82);
        // A pale break along the white bib marks the edge of the folded coat.
        for(int i=0;i<22;++i){
            double u=(i+.269*hash(551+i))/22.;
            auto at=[&](double t){return cubic(v[3],v[4],v[5],v[6],clamp(t));};
            auto P0=at(u),P1=at(u+.045),perp=(P1-P0).unit().perp();
            d.tick(P0,P1+perp*(.003+.018*hash(1771+i)),.0018+.0011*hash(820+i),k.flax,.62,.0023);
        }
    }
    void limb(int i){
        if(!on())return;d.group(161+i);
        auto& l=m.leg[i];bool rear=i>=2,far=i&1;
        Bone a(l.root,l.elbow),b(l.elbow,l.ankle);
        double z=rear?.161:.091,w=far?.62:1.;
        Ink shade=far?k.blue:k.silk;
        Ink turn=far?k.blue:tint(k.blue,k.light,.562);
        Ink umber=far?k.warm:tint(k.warm,0x79543e,.482);
        unsigned id=8551+32*i;
        // The contour sharpens as the fat part of the contracting muscle
        // passes the tendon. Keep the opposite leg down in the shadows.
        drag(a.start(-.053,-z*.311),a(.127,-z*.819),a(.471,-z*.56),a(.733,-.023),
             z*.71,.0139,far?27:51,id,k.deep,shade,.57*w);
        drag(a.start(-.043,z*.171),a(.191,z*.27),a(.549,z*.369),a(.941,.022),
             z*.634,.0143,far?23:38,id+779,k.deep,umber,.427*w);
        drag(a(.029,-z*.071),a(.155,-z*.207),a(.468,-z*.319),a(.849,-.016),
             z*.443,.0096,far?21:41,id+257,k.coal,turn,.49*w);
        if(!far){
            drag(a(.112,z*.401),a(.288,z*.504),a(.526,z*.431),a(.791,.037),
                 z*.26,.0062,27,id+13,k.warm,k.silk,.53);
            drag(a.start(-.021,-z*.555),a(.083,-z*.827),a(.313,-z*.671),a(.587,-.041),
                 .024,.0045,27,id+198,k.silk,k.light,.34);
        }
        drag(b(.056,-.027),b(.177,-.032),b(.444,-.027),b(.791,-.009),
             .052,.0081,27,id+569,k.deep,turn,.58*w);
        drag(b(.157,.033),b(.376,.036),b(.481,.015),b(.875,.017),
             .021,.0056,22,id+137,k.deep,umber,.56*w);
        if(!rear){
            double f=far?.747:.634;
            drag(b(f,-.005),b(f+.098,-.004),b(.894,.001),b.end(.017,.019),
                 .037,.0056,22,id+931,k.ash,k.bone,.62);
            for(int j=0;j<12;j++){
                double y=-.021+j*.0033,x=f+hash(j+918)*.031;
                d.tick(b(x-.057,y-.003),b(x+.076,y+.003),.0038,k.flax,.49,-.002);
            }
        }
    }
    void face(){
        if(!on()||m.front>.622)return;
        d.group(169);
        Portrait e(m);P a=m.earRoot[0],b=m.earTip[0];
        P n=(b-a).unit().perp();if(n.y>0)n=n*(-1);
        auto warm=tint(k.warm,0x976d43,.42),cool=tint(k.blue,k.light,.612);
        drag(a+n*.034,mix(a,b,.158)+n*.061,mix(a,b,.463)+n*.036,b,.019,.0048,26,61350,k.silk,cool,.62);
        drag(a-n*.012,mix(a,b,.32)-n*.049,mix(a,b,.558)-n*.026,b,.014,.0035,23,77261,k.coal,warm,.62);
        drag(e(-.122,-.074),e(-.069,-.147),e(.012,-.105),e(.051,-.063),
             .024,.0043,29,19328,k.silk,k.light,.63);
        drag(e(-.146,.029),e(-.119,.069),e(-.059,.097),e(-.012,.08),
             .036,.0063,34,15761,k.deep,k.silk,.54);
        drag(e(-.099,.002),e(-.054,.039),e(-.026,.061),e(.041,.044),
             .023,.0037,31,32112,k.warm,warm,.66);
        drag(e(-.059,.029),e(-.033,.056),e(.003,.047),e(.047,.031),
             .019,.0032,19,90973,k.light,warm,.54);
        drag(e(.069,-.018),e(.122,-.016),e(.201,-.019),e(.267,.001),
             .017,.0031,27,76281,k.blue,k.light,.61);
        drag(e(.045,.026),e(.101,.033),e(.164,.005),e(.215,.017),
             .035,.0042,25,10068,k.coal,k.silk,.54);
        // Sable hairs at the stop and the root of the whiskers.
        for(int i=0;i<17;++i){
            double x=.147+.143*hash(557+i),y=.031+.029*hash(4836+i);
            d.oval(e(x,y),.0024,.00155,m.head,k.deep,Part::Muzzle,.71);
            d.tick(e(x-.001,y-.003),e(x+.008,y-.0037),.0016,tint(k.light,k.rim,.47),.62,-.0031);
        }
        // Only a few vibrissae catch the light. They track the curve of
        // the taper rather than forming a grid on top of the muzzle.
        for(int i=0;i<4;++i){
            double x=.213+.009*i,y=.041+.0061*i;
            d.stroke(e(x,y),e(x-.035,y-.003+.002*i),e(x-.076,y+.006*i),e(x-.113,y+.01*i),
                .00171,k.flax,.61*(1.-m.carry),Part::Muzzle);
        }
    }
};
}
