#pragma once
#include "brush.hpp"
namespace dog::atelier {
struct Portrait {
    P e,U,N;
    double profile,front;
    explicit Portrait(const action::Rig&m):e(m.eye),U(unit(m.head)),N(U.perp()),profile(m.profile),front(m.front){}
    P operator()(double x,double y)const{
        P a=U*x+N*y;a.x*=profile;return e+a;
    }
};
struct Bib {
    Plane s,h,n;
    Portrait e;
    double fold=0,turn=0,hang=0,arch=0;
    double span,waist;
    explicit Bib(const action::Rig&m):
        s(m.s,(m.s-m.h).unit()*(1.-m.front)+P{1,0}*m.front),
        h(m.h,s.a),n(m.collar,m.collarAxis),e(m),fold(m.folded),turn(m.front),
        hang(.292-.092*m.folded-.026*m.bow+.014*m.breath+.021*m.drag),arch(m.arch),span((m.s-m.h).len()),waist(.123-.037*m.tuck){}
    P back()const{return s(-.136*span,-.196-.061*arch);}
    P throat()const{return e(-.034,.098)+P{.147*turn,0};}
    P crest()const{return e(-.172,-.067)+P{-.135*turn,0};}
    P breast()const{return s(-.141+.141*turn,hang);}
    std::array<P,10> trim(double fraction=0.)const{
        // The underside is one smooth S, even when the nose goes below
        // the sternum. The inside edge is offset along moving normals.
        double down=ease(-.674,.21,n.a.y);
        P a=throat(),b=n(.151,.123),c=n(.052,.112),d=n(-.008,.137);
        P h1=n(-.117,.154);
        P h2=mix(s(.191,-.065),s.o+n.a*.177+n.n*.146,down);
        P x=mix(s(.155,.068),s.o+n.a*.092+n.n*.147,down);
        P h3=x+(x-h2).unit()*(.117-.047*down);
        P h4=s(.045-.073*down,hang-.016);
        P z=breast();
        double width=fraction*(.065+.133*turn);
        P dir=n.n*(-width),mid=(x-h2).unit().perp()*width,tip=s.n*(-width*.514);
        return {a+dir*.291,b+dir*.696,c+dir*.802,d+dir*.942,
                h1+dir,h2+mix(dir,mid,.75),x+mid*1.12,h3+mid*1.21,h4+tip,z};
    }
    void lower(Path& path,double u=0)const{
        auto p=trim(u);
        path.C(p[1],p[2],p[3]).C(p[4],p[5],p[6]).C(p[7],p[8],p[9]);
    }
    void returnEdge(Path& path,double u=1.)const{
        auto p=trim(u);
        path.C(p[8],p[7],p[6]).C(p[5],p[4],p[3]).C(p[2],p[1],p[0]);
    }
};
inline void Brush::torso(){
    group(50);
    Bib r(m);auto s=r.s,h=r.h,n=r.n;auto e=r.e;
    double w=r.waist,A=r.arch,F=m.folded,T=m.front;
    double X=1.-.643*T;
    double shoulder=.195-.012*F;
    auto saddle=[&](double t,double y){return mix(h.o,s.o,t)+s.n*y;};
    auto back=from(h(-.178,.107));
    back.C(h(-.259,.012),h(-.241,-.183-.077*A),h(-.048,-.197-.473*A))
        .C(saddle(.147,-.246-.71*A),saddle(.324,-.176-.83*A),saddle(.525,-.17-.55*A))
        .C(saddle(.662,-.165-.36*A),saddle(.761,-shoulder-.164*A),r.back())
        .C(s(-.001,-.209),n(-.146,-.164),n(-.033,-.126))
        .C(n(.037,-.106),n(.074,-.117),r.crest())
        .C(e(-.077,-.029),e(-.018,.008),r.throat());
    r.lower(back);
    back.C(s(-.365*X,r.hang+.038),saddle(.461,w-.036+.161*F),saddle(.279,w-.026+.074*F))
        .C(h(.111,w-.017+.046*F),h(-.058,.229-.041*F),h(-.178,.107));
    put(back,k.coal,Part::Body,s.a);
    if(!shadow){
        auto dusk=from(h(-.184,-.077))
            .C(h(.097,.05),saddle(.307,-.097),saddle(.51,-.006))
            .C(saddle(.658,.061),s(-.276*X,.092),s(-.058,.063))
            .C(s(.023,.18),s(-.064,.238-.044*F),r.breast())
            .C(s(-.365*X,r.hang+.038),saddle(.461,w-.036+.161*F),saddle(.279,w-.026+.074*F))
            .C(h(.111,w-.017+.046*F),h(-.058,.229-.042*F),h(-.178,.107))
            .Q(h(-.225,.01),h(-.184,-.077));
        put(dusk,k.deep,Part::Body,s.a,1,true);
        auto cape=from(h(-.195,-.109))
            .Q(h(-.143,-.193-.395*A),h(-.048,-.186-.473*A))
            .C(saddle(.147,-.236-.71*A),saddle(.324,-.166-.83*A),saddle(.525,-.16-.55*A))
            .C(saddle(.662,-.155-.36*A),saddle(.761,-shoulder+.01-.164*A),r.back())
            .C(s(-.001,-.207),n(-.146,-.16),n(-.033,-.124))
            .C(n(.037,-.104),n(.074,-.115),r.crest())
            .L(n(.093,-.033))
            .C(n(.016,-.026),s(.021,-.033),s(-.152,-.076))
            .C(s(-.391*X,-.142),saddle(.472,-.069-.606*A),saddle(.301,-.114-.486*A))
            .Q(h(.038,-.129-.37*A),h(-.195,-.109));
        put(cape,k.blue,Part::Body,s.a,graphic?.9:1,true);
        if(!wool&&!graphic){
            P a=h(-.154,-.153-.22*A),b=h(.103,-.24-.504*A),c=saddle(.217,-.174-.883*A),d=saddle(.482,-.147-.603*A);
            stroke(a,b,c,d,.041,k.silk,oil?.68:.83);
            stroke(a,b-P{0,.003},c-P{0,.019},d,.012,mini?k.rim:k.light,oil?.83:.88);
            stroke(saddle(.432,-.152-.526*A),saddle(.603,-.151-.424*A),saddle(.768,-.181-.092*A),s(-.068,-.183),.035,k.silk,.87);
            stroke(saddle(.416,-.163-.57*A),saddle(.60,-.161-.49*A),saddle(.818,-.197-.112*A),s(-.071,-.188),.0087,k.rim,oil?.71:.96);
            stroke(s(-.33*X,-.092),s(-.196,-.159),s(-.031,-.163),s(.031,-.077),.063,k.silk,.81);
            stroke(s(-.266*X,-.051),s(-.158,-.066),s(-.104,-.122),s(-.075,-.146),.034,k.deep,.79);
            stroke(h(.045,.031),h(.203,.036),saddle(.336,.052),saddle(.426,.087),.038,k.warm,.71);
            stroke(saddle(.304,-.028-.197*A),saddle(.49,-.06),saddle(.492,.099),saddle(.72,.136),.057,k.warm,.42);
            if(oil||block){
                // The long glazes along the top edges, and the short soft
                // strokes down the turning plane of the ribs.
                fan(a,b,c,d,.034,.0069,oil?43:3,34767,k.light,.57);
                fan(saddle(.21,-.163-.67*A),saddle(.318,-.119-.69*A),saddle(.502,-.11-.61*A),s(-.194,-.154),
                    .069,.0092,oil?37:4,47431,k.silk,.41);
                fan(s(-.341*X,-.116),s(-.199,-.158),s(-.151,-.188),s(-.031,-.186),
                    .043,.0085,oil?33:3,267144,k.light,.49);
                fan(s(-.245*X,-.076),s(-.111,-.186),s(-.091,-.14),s(.037,-.072),
                    .053,.0055,oil?35:4,57721,k.silk,.69);
                for(int j=0;j<7;++j){
                    double t=.37+.047*j+.013*hash(j+466),dd=.004+.012*j;
                    P v0=saddle(t,-.077-.29*A+.018*hash(j*42)),v1=saddle(t+.037+.015*hash(j+64),-.072-.276*A);
                    P v2=saddle(t+.071,.061),v3=saddle(t+.048,.078+dd);
                    stroke(v0,v1,v2,v3,.013+.001*j,j%3==0?k.warm:k.silk,.16+.143*hash(j+356));
                    if(oil)fan(v0,v1,v2,v3,.049,.0061,13,79021+302*j,j%3==0?k.warm:k.silk,.32);
                }
                if(oil){
                    fan(saddle(.276,.021),saddle(.425,.023),saddle(.627,.115),s(-.201,.234-.071*F),
                        .059,.0076,46,982042,k.warm,.43);
                    fan(h(-.118,-.17-.25*A),h(.111,-.258-.446*A),saddle(.214,-.167-.899*A),
                        saddle(.438,-.168-.694*A),.011,.0039,26,50114,k.rim,.75);
                }
            }
            // Column of the neck, under the ear. A dark soft return under
            // the jaw sets off the white throat and gives the chin weight.
            auto throat=from(r.crest())
                .C(n(.118,-.094),n(-.046,-.093),n(-.169,-.035))
                .C(s(.075,-.132),s(.066,.012),s(-.061,.063))
                .C(s(.147,.018),n(-.063,.151),r.throat());
            put(throat,k.deep,Part::Body,n.a,.83,true);
            double pivot=ease(.013,.371,T);
            stroke(mix(s(-.131,-.186),n(-.033,-.101),pivot),
                mix(n(-.156,-.155),n(.037,-.084),pivot),
                mix(n(.001,-.087),n(.074,-.095),pivot),r.crest(),.044,k.silk,.82);
            stroke(s(-.049,-.189),n(-.109,-.143),n(.006,-.099),n(.128,-.106),.013,mini?k.rim:k.light,.83);
            stroke(s(-.145,-.097),n(-.151,-.056),n(-.12,-.026),n(.032,-.088),.048,k.silk,.71);
            stroke(n(-.198,.081),n(-.086,.008),n(-.059,.046),n(.056,.021),.047,k.warm,.92);
            if(oil||block){
                fan(s(-.141,-.117),n(-.131,-.128),n(-.038,-.086),n(.133,-.101),
                    .059,.0058,oil?43:5,734412,k.light,.42);
                if(oil)fan(n(-.236,.062),n(-.119,-.011),n(.022,.029),n(.107,-.039),
                    .084,.0053,46,808661,k.silk,.42);
            }
        }
    }
    // Ivory blaze. The irregular boundary is a change in coat colour.
    auto bib=from(r.throat());r.lower(bib);r.returnEdge(bib);
    put(bib,k.flax,Part::Blaze,n.a);
    if(shadow)return;
    if(!wool&&!graphic){
        auto l=r.trim(.12),a=r.trim(.46),b=r.trim(.81);
        auto high=from(l[0]);r.lower(high,.085);r.returnEdge(high,.587);
        put(high,k.white,Part::Blaze,n.a,.98,true);
        stroke(a[0],a[1],a[2],a[3],.019,k.ash,.94,Part::Blaze);
        stroke(l[3],l[4],l[5],l[6],.012,k.bone,.96);
        stroke(b[6],b[7],b[8],b[9],.012,k.ash,.93);
        if(oil||block){
            fan(a[0],a[1],a[2],a[3],.021,.0043,oil?31:4,428017,k.white,.77);
            fan(l[3],l[4],l[5],l[6],.017,.0038,oil?42:6,583522,k.bone,.88);
            fan(b[3],b[4],b[5],b[6],.027,.0052,oil?35:3,174425,k.ash,.7);
            if(oil)fan(a[6],a[7],a[8],a[9],.021,.0039,26,417862,k.bone,.92);
        }
    }
}
inline void Brush::collar(){
    group(65);Plane y(m.collar,m.collarAxis);
    // Across the far side, behind the folds of the coat a narrow strip of
    // burnished brass catches the light above the throat.
    double far=-.148-.008*m.front,near=.148+.013*m.front;
    auto rim=[&](Path& p,double u,bool rev){
        if(rev)p.C(y(u-.039,.092),y(u-.041,-.088),y(u,far));
        else p.C(y(u-.041,-.088),y(u-.039,.092),y(u,near));
    };
    auto band=from(y(-.033,far));rim(band,-.033,false);
    band.Q(y(.001,near+.013),y(.025,near));rim(band,.025,true);
    band.Q(y(-.002,far-.011),y(-.033,far));
    put(band,k.bronze,Part::Collar,y.n);
    if(shadow)return;
    auto gold=from(y(-.027,far+.003));
    rim(gold,-.027,false);gold.L(y(.021,near));rim(gold,.021,true);
    put(gold,k.gold,Part::Collar,y.n);
    if(wool||graphic)return;
    trace(y(.018,far),y(-.023,-.088),y(-.021,.092),y(.018,near),.006,k.sun,.91,Part::Collar);
    trace(y(-.024,far),y(-.065,-.088),y(-.063,.092),y(-.024,near),.004,k.sun,.79,Part::Collar);
    auto patch=[&](double t,double w,Ink c,double alpha){
        double shift=-.03*(1.-(t*t/.0225));
        plane({y(-.02+shift,t-w),y(.013+shift,t-w-.002),y(.014+shift,t+w),y(-.022+shift,t+w+.002)},c,Part::Collar,alpha);
    };
    patch(-.114,.015,k.sun,.82);patch(-.072,.018,k.bronze,.62);
    patch(.025,.013,k.sun,.68);patch(.09,.029,k.bronze,.8);
    for(int j=0;j<5;++j){
        double t=-.123+j*.055;
        P stud=y(-.004-.029*(1.-(t*t/.0225)),t);
        oval(stud,.009,.008,angle(y.a),k.bronze,Part::Collar,.92);
        oval(stud-y.a*.002-y.n*.003,.005,.004,angle(y.a),k.sun,Part::Collar,.95);
    }
    stroke(y(-.033,-.121),y(-.041,-.105),y(-.041,-.078),y(-.043,-.066),.011,k.bone,.83);
    tick(y(-.026,.012),y(-.019,.043),.006,k.bone,.89);
    if(oil)fan(y(-.02,-.143),y(-.069,-.091),y(-.051,.057),y(-.017,.137),.021,.0029,32,
              692148,k.sun,.83);
}
}
