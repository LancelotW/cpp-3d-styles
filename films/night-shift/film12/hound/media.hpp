#pragma once
#include "turn.hpp"
#include "water.hpp"
#include "pigment.hpp"
#include "anatomy.hpp"

namespace dog::atelier {
// The cartoon is transferred to the next surface by the five cameras.
// The impressions below change with the grain of each surface. No
// decorative mark lives in screen space.
struct Painter : Brush {
    using Brush::Brush;
    void keylines();
    void gouge(P a,P b,P c,P d,double w,Ink col,double alpha=1.,double cut=.48);
    void backMarks();
    void muscle(int limb);
    void toeMarks(int limb);
    void enamel();
    void faceMarks();
    void ink();
    void drawLeg(int i){leg(i);muscle(i);Pigment(*this).limb(i);Runoff(*this).limb(i);foot(i);toeMarks(i);}
};
inline void Painter::keylines(){
    if(!(mini||graphic||block))return;
    std::vector<Plate> below;below.reserve(44);
    // One printed trap under the entire contour, so even a white toe
    // keeps its shape when it comes to rest on a white ground.
    auto trap=[&](const Plate& p,double w,Ink ink,int id,double den){
        std::vector<P> v;v.reserve(p.points.size());
        for(auto q:p.points)if(v.empty()||(q-v.back()).len()>.0001)v.push_back(q);
        if(v.size()>2&&(v.front()-v.back()).len()<.0001)v.pop_back();
        if(v.size()<3)return;
        double signedArea=0;size_t n=v.size();
        for(size_t i=0,j=n-1;i<n;j=i++)signedArea+=v[j].x*v[i].y-v[i].x*v[j].y;
        if(std::abs(signedArea)<1.e-7)return;
        double facing=signedArea>0?-1.:1.;
        std::vector<P> out;out.reserve(n);
        for(size_t i=0;i<n;++i){
            P a=v[(i+n-1)%n],b=v[i],c=v[(i+1)%n];
            P x=(b-a).unit().perp(),y=(c-b).unit().perp(),u=(x+y).unit();
            double z=std::max(.613,dot(u,y));
            double press=graphic?1.:.96+.14*std::sin(tau*i/n*3.+p.id);
            out.push_back(b+u*(facing*w*press/z));
        }
        below.push_back({std::move(out),ink,den,p.grain,p.part,id+p.id,true});
    };
    for(auto& p:stack){
        if(p.detail)continue;
        bool pale=p.part==Part::Sock||p.part==Part::Blaze||p.part==Part::Collar||p.part==Part::Tongue;
        if(graphic&&!pale)continue;
        double width=pose.c.g*(mini?.00488:graphic?.0086:.0058);
        if(p.part==Part::Tail)width*=.52;
        trap(p,width,k.deep,2000000,1.);
    }
    stack.insert(stack.begin(),std::make_move_iterator(below.begin()),std::make_move_iterator(below.end()));
}
inline void Painter::gouge(P a,P b,P c,P d,double w,Ink ink,double opacity,double cut){
    // Wide facets near the knife entry, then the slivers become slender as
    // the cut runs out of the block.
    if(shadow||wool)return;
    P u=(b-a).unit(),n=u.perp()*w,q=(d-c).unit().perp()*w;
    Path s=from(a+n*(.28*cut));s.C(b+n*.65,c+q*.39,d,7)
        .C(c-q*.236,b-n*.48,a-n*(cut*.44)-u*(.379*w*cut),7);
    put(s,ink,Part::Detail,d-a,opacity,true);
}
inline void Painter::backMarks(){
    if(wool||shadow||oil)return;
    group(110);
    Bib r(m);Plane s=r.s,h=r.h,n=r.n;
    auto B=[&](double v,double a){return mix(h.o,s.o,v)+s.n*a;};
    double A=r.arch;
    if(graphic){
        // Two cobalt cut-paper planes, a blue-black sliver of shadow and
        // a diagonal flash of the cream stock above the shoulder blade.
        plane({h(-.144,-.114),B(.113,-.188-.441*A),B(.444,-.113-.422*A),B(.145,-.11-.166*A)},0x20396c);
        plane({B(.356,-.083-.289*A),s(-.133,-.166),n(.014,-.078),s(-.061,-.057)},0x11172a);
        plane({B(.549,-.114-.311*A),s(-.113,-.167),n(-.014,-.083),s(-.156,-.101)},0x163570);
        plane({s(-.251,-.136),s(-.107,-.173),s(-.019,-.174)},k.flax,Part::Detail,.97);
        plane({B(.201,.003),B(.443,.063),s(-.151,.227),B(.497,.034)},0x211d1f);
        plane({n(-.206,-.063),n(.131,-.093),n(.086,-.041)},0x2a3c5c);
        return;
    }
    // Draw the broken contour against the crest and continue into the
    // turning plane of the loin. Distances here are fractions of the span.
    P a=h(-.149,-.144-.243*A),b=B(.041,-.229-.51*A);
    P c=B(.178,-.231-.64*A),d=B(.422,-.176-.563*A);
    if(mini){
        stroke(a,b,c,d,.0065,k.rim,.87);
        stroke(h(-.106,-.126-.214*A),B(.067,-.198-.564*A),
               B(.208,-.193-.567*A),B(.392,-.168-.433*A),.0056,k.light,.9);
        stroke(B(.319,-.163-.456*A),B(.423,-.118-.48*A),B(.612,-.172-.224*A),s(-.127,-.149),
               .0071,0x738686,.88);
        stroke(B(.372,-.136-.456*A),B(.534,-.125-.399*A),B(.624,-.158-.233*A),s(-.098,-.115),
               .0063,k.silk,.98);
        // Fine brush hairs, laid in the same direction as the form turns.
        for(int j=0;j<8;j++){
            double u=.28+.047*j,dx=.035*hash(118+j),y=-.097-.137*A+.022*hash(541+j);
            P a=B(u,y),b=B(u+.053+dx,y+.027),c=B(u+.069,y+.123),d=B(u+.039,y+.161+.011*j);
            stroke(a,b,c,d,.0048+.001*hash(779+j),j&1?0x596477:0x716153,.82);
            stroke(B(u+.011,y+.031),B(u+.073+dx,y+.077),B(u+.06,y+.16),B(u+.026,y+.16+.011*j),
                   .0028,k.deep,.84);
        }
        stroke(s(-.114,-.169),n(-.119,-.133),n(-.079,-.105),n(.116,-.117),.0103,k.rim,.77);
        stroke(s(-.122,-.144),n(-.085,-.091),n(-.037,-.097),n(.091,-.104),.005,k.light,.78);
        auto p=r.trim(.16),v=r.trim(.877);
        stroke(p[3],p[4],p[5],p[6],.0063,k.bone,.98);
        stroke(v[3],v[4],v[5],v[6],.0045,k.ash,.97);
        stroke(v[6],v[7],v[8],v[9],.0052,k.deep,.91);
        return;
    }
    if(block){
        gouge(a,b,c,d,.0106,0x94afb1,1.,.67);
        gouge(h(-.085,-.146-.28*A),B(.062,-.211-.537*A),B(.198,-.202-.612*A),B(.411,-.155-.504*A),
              .0112,0x496e83,1.,.91);
        gouge(B(.377,-.142-.43*A),B(.556,-.118-.413*A),B(.721,-.137-.233*A),s(-.117,-.159),
              .009,0x75949c);
        gouge(s(-.289,-.139),s(-.102,-.171),n(-.159,-.112),n(-.063,-.091),.0152,k.light);
        gouge(s(-.216,-.113),s(-.169,-.134),n(-.243,-.089),n(-.092,-.058),.015,k.silk);
        gouge(s(-.112,-.182),n(-.113,-.133),n(-.077,-.09),n(.126,-.108),.0077,k.flax,.98);
        for(int j=0;j<5;j++){
            double t=.404+.047*j,y=-.087-.241*A+.017*hash(97*j),r=.076+.019*j;
            gouge(B(t,y),B(t+.077,y+.032),B(t+.073,r*.58),B(t+.028,r),
                  (.0081+.001*hash(141+j)),j%2?k.silk:0x416177,.92,.58);
        }
        gouge(B(.37,.003),B(.439,.034),B(.585,.154),B(.745,.192),.013,0x345064,.88,.19);
        gouge(B(.446,.064),B(.513,.102),B(.599,.173),B(.777,.22),.0087,0x678188,.92,.18);
        auto p=r.trim(.212),v=r.trim(.873);
        gouge(p[3],p[4],p[5],p[6],.0091,k.bone,.95,.42);
        gouge(v[3],v[4],v[5],v[6],.0078,k.ash,.97,.63);
        gouge(v[6],v[7],v[8],v[9],.0064,k.silk,.88);
    }
}
inline void Painter::muscle(int index){
    if(wool||shadow||oil)return;
    group(114+index);
    bool rear=index>1,far=index%2;
    auto& l=m.leg[index]; Bone femur(l.root,l.elbow),shank(l.elbow,l.ankle);
    auto& a=femur;auto& b=shank;double u=rear?.145:.088;
    if(graphic){
        if(far)return;
        plane({a(.029,-u*.365),a(.187,-u*.736),a(.875,-.041),a(.42,-.011)},
            rear?0x263458:0x1a3c7b);
        plane({a(.213,-u*.493),a(.329,-u*.442),a(.699,-.022)},rear?0x3a5071:0x425677);
        plane({b(.094,-.036),b(.752,-.019),b(.166,.003)},0x263453);
        if(rear)plane({a(.432,u*.572),a(.784,u*.357),a(.841,.049)},0x544641);
        return;
    }
    if(mini){
        Ink high=far?k.silk:k.light,edge=far?k.blue:k.rim;
        stroke(a.start(-.021,-u*.454),a(.02,-u*.96),a(.459,-u*.725),a(.776,-.036),.0063,high,.9);
        stroke(a(.147,-u*.621),a(.313,-u*.72),a(.557,-u*.469),a(.813,-.023),.0042,edge,.94);
        stroke(a(.309,u*.804),a(.543,u*.759),a(.793,.041),a(.927,.048),.0068,far?k.warm:k.silk,.96);
        stroke(b(.143,-.039),b(.368,-.046),b(.683,-.007),b(.896,-.012),.0048,high,.94);
        stroke(b(.159,.035),b(.377,.032),b(.578,.01),b(.868,.018),.0044,edge,.77);
        if(!far){
            for(int j=0;j<(rear?5:3);++j){
                double t=.143+.076*j;
                stroke(a(t,u*.463),a(t+.056,u*.54),a(t+.135,u*.31),a(t+.171,u*.066),
                   .0042,j&1?k.silk:0x685743,.92);
            }
        }
    }
    if(block){
        Ink high=far?k.silk:k.light,med=far?k.blue:0x446b82;
        gouge(a.start(-.026,-u*.341),a(.128,-u*.89),a(.372,-u*.704),a(.747,-.036),.016,high,.94);
        gouge(a(.221,-u*.47),a(.372,-u*.42),a(.476,-u*.22),a(.826,-.019),.0106,med,.96);
        gouge(a(.193,u*.749),a(.518,u*.704),a(.776,.039),a(.942,.045),.0081,med,.91);
        gouge(b(.148,-.042),b(.359,-.037),b(.63,-.009),b(.884,-.012),.0107,high,.94);
        gouge(b(.351,.013),b(.537,.026),b(.659,.005),b(.833,.019),.007,med,.89);
        if(!far&&rear){
            for(int j=0;j<4;++j){
                double t=.06+j*.091;
                gouge(a(t,u*.45),a(t+.131,u*.472),a(t+.171,u*.364),a(t+.228,u*.192),.0062,k.silk,.91,.753);
            }
        }
    }
}
inline void Painter::toeMarks(int index){
    if(wool||shadow||oil)return;
    group(120+index);
    auto& l=m.leg[index];bool front=index<2,far=index%2;
    Plane f(l.paw,l.toe);Bone ankle(l.ankle,f(-.015,-.049));
    if(graphic){
        if(front){
            plane({f(.006,-.062),f(.039,-.044),f(.055,-.014)},0x706D61,Part::Sock);
            plane({f(.052,-.061),f(.074,-.039),f(.078,-.015)},k.deep,Part::Sock);
            plane({ankle(.027,.017),ankle(.46,.016),ankle(.19,-.008)},far?k.ash:k.white,Part::Detail,.81);
        }
        return;
    }
    Ink ink=front?(far?k.warm:k.silk):(far?k.silk:k.light);
    double px=block?.008:.005;
    stroke(f(.016,-.057),f(.034,-.051),f(.046,-.025),f(.04,-.013),px,ink,.91);
    stroke(f(.046,-.059),f(.068,-.057),f(.073,-.026),f(.069,-.016),px*.91,ink,.94);
    tick(ankle(.138,-.021),ankle(.721,-.014),.0071,front?k.bone:ink,.84,-.004);
    if(!far&&front){
        tick(f(.061,-.056),f(.086,-.051),.0043,k.bone,.9,-.008);
        tick(ankle(.47,.009),ankle(.89,.013),.0049,k.ash,.95,-.003);
    }
}
inline void Painter::enamel(){
    if(wool||shadow||oil)return;
    group(125);Plane y(m.collar,m.collarAxis);
    auto pos=[&](double x,double z){return y(x-.03*(1.-z*z/.0225),z);};
    if(graphic){
        plane({pos(-.017,-.132),pos(.016,-.132),pos(.016,-.071),pos(-.017,-.077)},k.sun,Part::Collar);
        plane({pos(-.022,.079),pos(.022,.088),pos(.025,.104),pos(-.021,.096)},0x8b4512,Part::Collar);
        oval(pos(-.002,-.021),.008,.008,0,k.deep,Part::Collar);
        return;
    }
    if(block){
        trace(y(-.024,-.143),y(-.064,-.084),y(-.061,.092),y(-.024,.143),.0042,k.deep,1.,Part::Collar);
        trace(y(.016,-.144),y(-.025,-.103),y(-.024,.081),y(.016,.138),.0048,k.bone,1.,Part::Collar);
        return;
    }
    // Raised lozenges alternate turquoise and garnet with a chased gold
    // quatrefoil, alternately catching and losing the upper light.
    trace(y(-.021,-.144),y(-.062,-.083),y(-.061,.091),y(-.023,.14),.0032,k.bronze,1.,Part::Collar);
    trace(y(.012,-.144),y(-.029,-.086),y(-.027,.089),y(.012,.141),.0032,k.bronze,1.,Part::Collar);
    for(int j=-2;j<=2;++j){
        double z=j*.057;
        auto point=[&](double x,double d){return pos(x-.004,z+d);};
        plane({point(-.019,0),point(0,-.023),point(.019,0),point(0,.023)},k.bronze,Part::Collar);
        plane({point(-.014,0),point(0,-.018),point(.013,0),point(0,.017)},j&1?0x1d6e7a:0x842331,Part::Collar);
        plane({point(-.012,0),point(0,-.013),point(.005,0),point(0,.004)},j&1?0x69b9a9:0xd34e42,Part::Collar);
        oval(point(-.003,-.001),.0046,.0046,0,k.bone,Part::Collar);
        if(j<2)oval(point(.001,.027),.005,.005,0,k.sun,Part::Collar);
    }
}
inline void Painter::faceMarks(){
    if(wool||shadow||oil||m.front>.625)return;
    group(126);
    Portrait e(m);Bone earLobe(m.earRoot[0],m.earTip[0]);
    P n=earLobe.n.y<0?earLobe.n:earLobe.n*(-1);
    P a=m.earRoot[0],b=m.earTip[0];
    if(graphic){
        plane({a+n*.029,mix(a,b,.329)+n*.066,mix(a,b,.844)+n*.019,mix(a,b,.459)+n*.017},0x36486b);
        plane({e(-.073,-.087),e(-.013,-.112),e(.046,-.067),e(-.03,-.075)},0x263860);
        plane({e(.064,-.031),e(.213,-.016),e(.286,.0),e(.143,.001)},0x353a3c);
        if(m.blink<.63){
            plane({e(-.042,-.012),e(.021,-.034),e(.037,-.018),e(.011,-.021)},k.bone,Part::Eye,.94);
            oval(e(.009,-.004),.009,.008,m.head,k.white,Part::Eye);
        }
        plane({e(.296,-.001),e(.319,-.007),e(.343,.005)},k.bone,Part::Muzzle);
        return;
    }
    if(mini){
        stroke(a+n*.037,mix(a,b,.239)+n*.087,mix(a,b,.538)+n*.086,b,.0067,k.rim,.98);
        stroke(a-n*.023,mix(a,b,.246)-n*.055,mix(a,b,.72)-n*.026,b,.0048,0x806351,.94);
        stroke(e(-.155,-.117),e(-.084,-.152),e(-.013,-.13),e(.031,-.097),.0045,k.rim,.95);
        stroke(e(-.09,-.103),e(-.067,-.129),e(-.022,-.115),e(.012,-.086),.0038,0x82918e,.91);
        stroke(e(-.091,.024),e(-.073,.071),e(.023,.076),e(.044,.031),.0051,k.silk,.95);
        stroke(e(-.068,.006),e(-.048,.031),e(-.006,.05),e(.036,.017),.0047,k.rim,.92);
        for(int j=0;j<4;++j){
            double x=.147+.025*j;
            stroke(e(x,.054),e(x-.016,.052),e(x-.039,.063),e(x-.063,.074),.0025,k.white,.78);
        }
        if(m.blink<.51)tick(e(-.02,-.021),e(.026,-.022),.0053,k.sun,.91,-.019);
        return;
    }
    gouge(a+n*.029,mix(a,b,.215)+n*.076,mix(a,b,.537)+n*.083,b,.0117,0x90a8ad,.98);
    gouge(e(-.12,-.115),e(-.063,-.141),e(.003,-.118),e(.048,-.082),.013,k.light,.91);
    gouge(e(-.079,.027),e(-.037,.061),e(.009,.044),e(.028,.025),.0082,k.light,.92);
    gouge(e(.09,-.027),e(.124,-.023),e(.197,-.019),e(.272,-.006),.0075,k.light,.98);
    for(int j=0;j<4;j++){
        double x=.127+.035*j;
        tick(e(x,.047),e(x-.037,.073),.0046,k.flax,.78,.003);
    }
}
inline void Painter::ink(){
    Runoff dew(*this);tail();dew.tail();
    bool front=m.front>.625;
    drawLeg(3);
    if(front)drawLeg(2);else drawLeg(1);
    torso();backMarks();Pigment(*this).body();dew.back();
    if(front){frontChest();drawLeg(1);}else drawLeg(2);
    drawLeg(0);
    collar();enamel();ear(1);
    if(front){ear(0);turningFace();}
    else{chin();tongue();head();ear(0);muzzle();eye();}
    faceMarks();Pigment(*this).face();dew.face();
    keylines();
}
}
