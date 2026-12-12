#pragma once
#include "coat.hpp"
namespace dog::atelier {
inline void Brush::ear(int i){
    group(70+i);bool far=i;
    Portrait e(m);P root=m.earRoot[i],tip=m.earTip[i];
    P origin=root+(far?P{.018,-.02}:P{.0,.01});
    Bone l(origin,tip);
    // A rose ear. One plane bends back over the skull while a thin rose
    // of bare warm skin remains in the turn. The loose tip leads the wind.
    P v=(l.n.y>0?l.n*(-1):l.n);
    double fold=.047+.019*m.wet-.014*m.lunge;
    P crest=mix(root,tip,.38)+v*(.088+.022*m.ear);
    P point=mix(root,tip,.8)+v*(.027+.016*m.ear);
    P a=root-l.a*.035-v*.027,d=root+l.a*.058-v*fold;
    auto ear=from(a)
        .C(root-l.a*.044+v*.051,mix(root,tip,.13)+v*.098,crest)
        .C(mix(crest,point,.42)+v*.01,point+v*.013,tip)
        .Q(tip-l.a*.019-v*.011,mix(root,tip,.787)-v*.016)
        .C(mix(root,tip,.693)-v*.035,mix(d,tip,.437)-v*.006,d)
        .Q(root+l.a*.018-v*.072,a);
    put(ear,far?k.deep:k.coal,Part::Ear,l.a);
    if(shadow)return;
    auto inside=from(root-l.a*.005+v*.014)
        .C(mix(root,tip,.057)+v*.056,mix(root,tip,.49)+v*.037,mix(root,tip,.834)-v*.006)
        .Q(mix(root,tip,.703)-v*.01,mix(d,tip,.26)+v*.007)
        .C(root+l.a*.014-v*.006,root+l.a*.032+v*.016,root-l.a*.005+v*.014);
    put(inside,far?k.far:k.deep,Part::Ear,l.a,.98,true);
    auto flat=from(a+v*.003)
        .C(root-l.a*.044+v*.051,mix(root,tip,.13)+v*.098,crest)
        .C(mix(crest,point,.42)+v*.008,point+v*.011,tip)
        .C(mix(root,tip,.726)+v*.026,mix(root,tip,.46)+v*.056,mix(root,tip,.181)+v*.029)
        .Q(root+v*.029,a+v*.003);
    put(flat,far?k.blue:k.silk,Part::Ear,l.a,far?.84:oil?.93:1,true);
    if(graphic||wool)return;
    P rootlight=root-l.a*.009+v*.045;
    stroke(rootlight,mix(root,tip,.096)+v*.095,mix(root,tip,.299)+v*.091,mix(crest,point,.558)+v*.014,
        .017,far?k.silk:mini?k.rim:k.light,.94);
    stroke(mix(root,tip,.16)+v*.039,mix(root,tip,.36)+v*.035,mix(root,tip,.386)+v*.036,mix(root,tip,.61)+v*.018,
        .024,k.deep,.91);
    stroke(root-l.a*.009-v*.019,root+l.a*.044-v*.043,d+v*.006,mix(d,tip,.555),
        .021,far?k.blue:k.warm,.93);
    if(!far){
        auto glow=from(root+v*.005)
            .C(mix(root,tip,.145)+v*.038,mix(root,tip,.19)+v*.019,mix(root,tip,.35)+v*.009)
            .C(mix(root,tip,.232)+v*.011,root+l.a*.041-v*.026,root+v*.005);
        put(glow,tint(k.gum,k.warm,.62),Part::Ear,l.a,.91,true);
        tick(root+v*.012,root+l.a*.053+v*.01,.007,tint(k.rose,k.warm,.68),.93,-.019);
        stroke(crest-v*.009,mix(crest,point,.43),point+v*.014,tip,.0081,k.rim,oil?.85:.76);
    }
    if(oil||block){
        fan(root-l.a*.017+v*.028,mix(root,tip,.138)+v*.079,crest+v*.009,mix(crest,point,.797)+v*.006,
            .022,.0048,oil?19:3,1659+702*i,far?k.silk:k.light,.69);
        if(oil)fan(root-l.a*.017-v*.038,d-v*.011,mix(d,tip,.47),tip,.016,.0033,17,76213+i*427,
            far?k.warm:k.silk,.41);
    }
    (void)e;
}
inline void Brush::tongue(){
    double gape=m.mouth,show=m.tongue*ease(.027,.212,gape);
    if(show<.004||m.carry>.97)return;
    group(76); Portrait e(m);
    double beat=.5+.5*std::sin(tau*pose.c.phase-.7);
    double x=.164-.073*show-.032*show*m.lunge+.016*show*beat;
    double y=.104+.116*gape+.191*show+.036*show*beat;
    double w=.018+.023*show;
    P a=e(.077,.095),b=e(x,y),d=e(.196,.087+.039*gape);
    auto pink=from(a).C(e(.162,.113),e(x-w,.13+.083*gape),e(x-w,y-.025))
        .C(e(x-w-.004,y+.021),e(x+w-.004,y+.032),e(x+w,y-.013))
        .C(e(x+w+.008,y-.051),e(.209,.138),d)
        .Q(e(.148,.085),a);
    put(pink,k.rose,Part::Tongue,b-a);
    if(wool||shadow)return;
    put(from(e(.132,.112)).C(e(.167,.115),e(x-w+.002,y-.047),e(x-.009,y))
         .Q(e(x+.02,y+.009),e(x+w-.013,y-.019))
         .C(e(x+w-.004,y-.061),e(.219,.12),e(.132,.112)),k.pink,Part::Tongue,b-a,.82,true);
    if(graphic)return;
    stroke(e(.162,.127),e(x+.022,.129+.057*gape),e(x+.013,y-.051),e(x+.009,y-.01),.0084,k.gum,.68);
    stroke(e(x-.02,y-.042),e(x-.017,y-.011),e(x-.002,y+.011),e(x+.011,y+.009),.0065,tint(k.bone,k.pink,.5),.91);
}
inline void Brush::chin(){
    group(75);Portrait e(m); double f=m.mouth;
    double y=mix(.123+.144*f,.281,m.carry),x=mix(.281-.042*f,.313,m.carry);
    // Lower jaw sweeps back from the incisors under the cheekbone. The
    // negative space opens earlier at the nose than at the hinge.
    double aperture=ease(.015,.642,f);
    double tx=mix(mix(.297,.163,aperture),.267,m.carry),bx=mix(mix(.268,.172,aperture),.281,m.carry);
    auto dark=from(e(-.102,.041)).C(e(-.037,.025),e(.117,.028),e(tx,.066))
        .Q(e((tx+bx)*.5-.027*aperture,mix(.082,y,.55)),e(bx,y-.017))
        .C(e(.166,y+.008),e(.021,.138+.025*f),e(-.102,.041));
    put(dark,k.deep,Part::Muzzle,e.U);
    if(!shadow&&f>.143){
        double c=m.carry;
        auto colour=from(e(.026,.081))
            .C(e(.067,.078),e(.103,.098),e(.136+.068*c,.109+.047*f))
            .Q(e(.15+.076*c,.134+.054*f),e(.129+.069*c,.131+.067*f))
            .C(e(.111+.053*c,.126+.048*f),e(.089,.111+.032*f),e(.026,.081));
        put(colour,k.gum,Part::Muzzle,e.U,.97,true);
        if(c>.001&&!wool&&!graphic){
            stroke(e(.071,.107),e(.109,.12),e(.161,.169),e(.211,.182),.019,tint(k.rose,k.gum,.57),c*.89);
            stroke(e(.104,.109),e(.155,.113),e(.192,.145),e(.204,.155),.009,tint(k.gum,k.warm,.53),.87*c);
            stroke(e(.122,.136),e(.163,.164),e(.197,.197),e(.219,.2),.011,k.deep,.98*c);
        }
    }
    auto chin=from(e(-.137,.066))
        .C(e(-.032,.077),e(.029,.111),e(.093,.115+.03*f))
        .C(e(.158,.109+.083*f),e(x-.073,y-.033),e(x-.018,y-.051))
        .Q(e(x+.016,y-.051),e(x+.011,y-.021))
        .Q(e(x+.008,y+.003),e(x-.019,y+.007))
        .C(e(.194,.153+.13*f),e(.081,.136+.067*f),e(-.001,.126))
        .C(e(-.056,.128),e(-.084,.124),e(-.137,.066));
    put(chin,k.coal,Part::Muzzle,e.U);
    if(shadow)return;
    auto chinLight=from(e(-.052,.109))
        .C(e(.093,.147+.052*f),e(x-.054,y+.012),e(x+.006,y-.017))
        .Q(e(x-.012,y+.015),e(x-.041,y+.008))
        .C(e(.128,.172+.064*f),e(.013,.143),e(-.052,.109));
    put(chinLight,wool?k.flax:k.silk,Part::Muzzle,e.U,.9,true);
    if(!graphic&&!wool){
        stroke(e(-.006,.126),e(.068,.127+.036*f),e(.133,.169+.067*f),e(x-.016,y+.003),.0098,k.rim,.73);
        if(oil)fan(e(-.102,.074),e(-.054,.116),e(.031,.112),e(.112,.137+.067*f),
                .027,.0039,24,81097,k.light,.55);
    }
}
inline void Brush::head(){
    group(77); Portrait e(m);
    auto skull=from(e(-.189,.026))
        .C(e(-.236,-.045),e(-.197,-.13),e(-.131,-.143))
        .C(e(-.055,-.165),e(.013,-.132),e(.064,-.071))
        .Q(e(.079,-.048),e(.096,-.042))
        .C(e(.137,-.026),e(.228,-.018),e(.309,-.005))
        .C(e(.351,-.001),e(.36,.038),e(.332,.066))
        .C(e(.298,.088),e(.247,.086),e(.191,.087))
        .C(e(.078,.095),e(.074,.066),e(.012,.092))
        .C(e(-.072,.137),e(-.151,.091),e(-.189,.026));
    put(skull,k.coal,Part::Muzzle,e.U);
    if(shadow)return;
    auto brow=from(e(-.204,-.044))
        .C(e(-.206,-.107),e(-.155,-.135),e(-.115,-.142))
        .C(e(-.046,-.153),e(.019,-.121),e(.061,-.068))
        .Q(e(.086,-.041),e(.121,-.034))
        .C(e(.034,-.015),e(.052,-.063),e(.014,-.045))
        .C(e(-.046,-.032),e(-.041,-.003),e(-.095,.012))
        .C(e(-.133,.028),e(-.174,-.004),e(-.204,-.044));
    put(brow,k.blue,Part::Muzzle,e.U,.98,true);
    auto cheek=from(e(-.149,.036))
        .Q(e(-.117,-.015),e(-.061,-.02))
        .C(e(-.045,.005),e(-.015,.025),e(.033,.037))
        .Q(e(.074,.06),e(.027,.069))
        .C(e(-.019,.077),e(-.067,.096),e(-.149,.036));
    put(cheek,k.warm,Part::Muzzle,e.U,wool?.82:1,true);
    if(wool||graphic)return;
    auto glaze=from(e(-.171,-.097))
        .C(e(-.075,-.161),e(-.013,-.145),e(.061,-.069))
        .C(e(.038,-.091),e(-.014,-.08),e(-.057,-.064))
        .C(e(-.098,-.047),e(-.123,-.103),e(-.171,-.097));
    put(glaze,k.silk,Part::Muzzle,e.U,.91,true);
    stroke(e(-.142,-.13),e(-.066,-.158),e(-.002,-.129),e(.031,-.097),.018,k.light,.87);
    stroke(e(-.084,-.132),e(-.011,-.134),e(.018,-.099),e(.069,-.068),.0078,mini?k.rim:k.bone,oil?.89:.94);
    stroke(e(-.126,-.034),e(-.083,-.068),e(-.042,-.065),e(.004,-.094),.032,k.blue,.93);
    stroke(e(-.11,.009),e(-.087,-.014),e(-.021,.062),e(.083,.035),.03,k.silk,.67);
    stroke(e(-.122,.025),e(-.105,.051),e(-.063,.079),e(-.01,.069),.016,k.deep,.8);
    stroke(e(-.068,.081),e(-.022,.1),e(-.012,.075),e(.016,.074),.012,k.deep,.79);
    if(oil||block){
        int n=oil?33:4;
        fan(e(-.178,-.087),e(-.092,-.152),e(.016,-.115),e(.069,-.059),
            .038,.0038,n,98512,k.light,.63);
        fan(e(-.101,-.118),e(-.056,-.149),e(-.017,-.117),e(.011,-.103),
            .019,.0022,n,44773,k.bone,.5);
        fan(e(-.105,.021),e(-.067,.027),e(.023,.05),e(.061,.012),
            .049,.0038,n,80326,k.silk,.62);
        if(oil){
            fan(e(-.165,-.047),e(-.114,-.075),e(-.064,-.041),e(.005,-.057),
                .046,.0044,57,83062,k.light,.34);
            fan(e(-.107,.018),e(-.084,.079),e(-.032,.062),e(.025,.069),
                .028,.0041,37,64284,k.rim,.39);
            fan(e(-.203,-.057),e(-.179,-.027),e(-.122,.044),e(-.073,.075),
                .063,.0056,49,63465,k.deep,.5);
        }
    }
}
inline void Brush::muzzle(){
    group(79);Portrait e(m);
    double jaw=m.mouth;
    auto bridge=from(e(.031,-.014)).C(e(.068,-.056),e(.123,-.029),e(.174,-.023))
        .L(e(.312,-.004)).L(e(.307,.032))
        .C(e(.224,.027),e(.164,.014),e(.079,.019))
        .Q(e(.051,.002),e(.031,-.014));
    put(bridge,k.blue,Part::Muzzle,e.U,1,true);
    auto chops=from(e(.071,.063))
        .C(e(.102,.037),e(.223,.019),e(.285,.03))
        .Q(e(.325,.032),e(.323,.062))
        .C(e(.27,.093),e(.229,.104+.01*jaw),e(.194,.093))
        .C(e(.143,.083),e(.073,.09),e(.071,.063));
    put(chops,k.coal,Part::Muzzle,e.U);
    if(!shadow){
        auto lip=from(e(-.008,.084)).C(e(.031,.069),e(.03,.046),e(.111,.07))
            .C(e(.201,.103),e(.246,.084),e(.318,.057))
            .C(e(.282,.094),e(.221,.113),e(.177,.096))
            .C(e(.101,.081),e(.067,.062),e(-.008,.084));
        put(lip,k.deep,Part::Muzzle,e.U,1,true);
        if(!graphic&&!wool){
            stroke(e(.053,-.021),e(.103,-.045),e(.139,-.012),e(.279,-.011),.017,k.silk,.93);
            stroke(e(.09,-.038),e(.145,-.022),e(.214,-.023),e(.281,-.003),.0072,k.rim,mini?.98:.89);
            stroke(e(.036,.039),e(.081,.03),e(.19,.034),e(.256,.016),.027,k.warm,.98);
            stroke(e(.137,.052),e(.18,.047),e(.23,.022),e(.271,.048),.017,k.silk,.96);
            stroke(e(.218,.082),e(.24,.088),e(.272,.066),e(.309,.058),.009,k.light,.83);
            stroke(e(.015,.062),e(.062,.045),e(.113,.071),e(.179,.089),.0097,k.warm,.96);
            if(jaw>.268&&m.carry<.71){
                auto tooth=from(e(.203,.094)).Q(e(.207,.107),e(.221,.119))
                    .Q(e(.227,.108),e(.229,.098));
                put(tooth,k.flax,Part::Muzzle,e.N,ease(.268,.52,jaw),true);
            }
        }
        if(oil||block){
            fan(e(.049,-.019),e(.102,-.033),e(.18,-.012),e(.277,-.005),.021,.0034,oil?34:3,86685,k.light,.59);
            if(oil){
                fan(e(.038,.046),e(.137,.048),e(.138,.012),e(.224,.013),.04,.0034,31,49516,k.silk,.51);
                fan(e(.154,.059),e(.206,.022),e(.263,.027),e(.296,.042),.034,.0032,23,25438,k.light,.38);
                fan(e(.124,.066),e(.198,.042),e(.22,.07),e(.284,.065),.023,.0028,24,17362,k.rim,.53);
            }
        }
    }
    auto nose=from(e(.274,.015))
        .C(e(.27,-.004),e(.297,-.018),e(.323,-.012))
        .Q(e(.356,-.011),e(.358,.016))
        .C(e(.357,.039),e(.345,.062),e(.325,.064))
        .C(e(.308,.059),e(.294,.031),e(.274,.015));
    put(nose,k.deep,Part::Muzzle,e.U);
    if(shadow)return;
    auto gloss=from(e(.28,.011)).C(e(.299,-.019),e(.324,-.012),e(.35,.001))
        .C(e(.333,.001),e(.308,.019),e(.28,.011));
    put(gloss,wool?k.silk:k.light,Part::Muzzle,e.U,.96,true);
    if(!graphic&&!wool){
        auto side=from(e(.295,.032)).C(e(.296,.012),e(.316,.005),e(.33,.009))
            .C(e(.349,.017),e(.337,.04),e(.32,.038))
            .Q(e(.31,.038),e(.295,.032));
        put(side,k.silk,Part::Muzzle,e.U,.85,true);
        auto nostril=from(e(.298,.034)).Q(e(.315,.005),e(.329,.016))
            .Q(e(.343,.028),e(.323,.03)).Q(e(.313,.027),e(.298,.034));
        put(nostril,k.deep,Part::Muzzle,e.U,1,true);
        tick(e(.295,.001),e(.324,-.006),.0068,k.bone,.98,-.006);
        tick(e(.331,-.003),e(.346,.003),.0036,k.rim,.96,-.003);
        tick(e(.352,.013),e(.343,.045),.0037,k.light,.96,-.008);
        for(int j=0;j<(oil?11:5);++j){
            double x=.134+.132*hash(j*25+143),y=.04+.033*hash(j*45+765);
            oval(e(x,y),.0037,.0024,m.head,k.deep,Part::Muzzle,.93);

        }
    }
}
inline void Brush::eye(){
    group(81); Portrait e(m);double shut=clamp(m.blink),open=1.-shut;
    double glint=ease(.037,.346,open),up=-.023*open+.012*shut,low=.024*open+.012*shut;
    auto mask=from(e(-.07,.004))
        .C(e(-.03,-.023),e(-.014,-.041),e(.035,-.035))
        .C(e(.052,-.021),e(.055,.005),e(.03,.023))
        .Q(e(-.017,.046),e(-.07,.004));
    put(mask,k.deep,Part::Eye,e.U,.347+.653*open,true);
    double l0=.002+.008*shut,r0=-.004+.011*shut;
    P corner0=e(-.043,l0),corner1=e(.04,r0);
    P arch0=e(-.023,l0-.034*open),arch1=e(.024,r0-.039*open);
    P base0=e(-.017,l0+.032*open),base1=e(.029,r0+.035*open);
    if(open>.008&&(oil||mini||block)){
        // The cornea stays round as the two lids pass over it. Clip the
        // glints, limbus and pupil to the curved palpebral opening.
        auto aperture=from(corner0).C(arch0,arch1,corner1,10).C(base1,base0,corner0,10);
        auto hull=aperture.v;hull.pop_back();
        put(aperture,tint(k.ash,k.flax,.19),Part::Eye,e.U,1,true);
        auto cross=[](P a,P b){return a.x*b.y-b.x*a.y;};
        auto glass=[&](Path& p,Ink ink,double alpha){
            for(size_t i=0;i<hull.size()&&p.v.size()>2;++i){
                P v=hull[i],w=hull[(i+1)%hull.size()],axis=w-v;
                std::vector<P> within;within.reserve(p.v.size()+1);
                P prev=p.v.back();double last=cross(axis,prev-v);
                for(P q:p.v){
                    double c=cross(axis,q-v);
                    if((last<0)!=(c<0))within.push_back(mix(prev,q,last/(last-c)));
                    if(c>=0)within.push_back(q);
                    last=c;prev=q;
                }
                p.v.swap(within);
            }
            if(p.v.size()>=3)put(p,ink,Part::Eye,e.U,alpha,true);
        };
        auto disc=[&](double x,double y,double w,double h,Ink ink,double alpha=1.){
            constexpr double c=.552284749831;
            auto arc=from(e(x+w,y)).C(e(x+w,y+c*h),e(x+c*w,y+h),e(x,y+h),4)
                .C(e(x-c*w,y+h),e(x-w,y+c*h),e(x-w,y),4)
                .C(e(x-w,y-c*h),e(x-c*w,y-h),e(x,y-h),4)
                .C(e(x+c*w,y-h),e(x+w,y-c*h),e(x+w,y),4);
            glass(arc,ink,alpha);
        };
        double x=.0098-.002*m.gaze,y=.0091*m.gaze+.001*m.energy;
        disc(x-.003,y,.032,.032,k.deep);
        disc(x,y,.0254,.0258,tint(k.iris,k.deep,.244));
        auto jewel=from(e(x-.023,y+.006)).C(e(x-.019,y+.028),e(x+.011,y+.031),e(x+.022,y+.006),7)
            .Q(e(x+.008,y+.016),e(x-.023,y+.006));
        glass(jewel,tint(k.iris,k.gold,.279),.88);
        if(oil)for(int i=0;i<9;++i){
            double a=(i+.134+hash(86118+i)*.6)*.299;
            double len=.022+.002*hash(8321+i);
            auto ray=[&](double r,double v=0.){return e(x+r*std::cos(a+v),y+r*std::sin(a+v));};
            auto r=from(ray(.0142)).L(ray(len,-.057)).L(ray(len+.001,.036));
            glass(r,i%3==1?k.gold:k.warm,.61);
        }
        disc(x+.001,y-.001,.0178,.0208,k.deep);
        auto sky=from(e(x-.022,y-.015)).Q(e(x+.004,y-.031),e(x+.021,y-.011))
            .Q(e(x+.008,y-.006),e(x-.022,y-.015));
        glass(sky,k.silk,.76);
        disc(x-.0055,y-.0092,.00615,.00544,k.bone);
        disc(x+.0032,y-.0122,.00293,.00207,k.white);
        disc(x+.016,y+.013,.00183,.00127,k.sun,.83);
    }else if(open>.015){
        auto white=from(e(-.043,.002)).C(e(-.003,up-.004*open),e(.015,up-.007*open),e(.037,-.005))
            .Q(e(.029,low+.006*open),e(.005,low))
            .Q(e(-.023,low-.005),e(-.043,.002));
        put(white,k.ash,Part::Eye,e.U,glint,true);
        double gaze=.009*m.gaze,dy=open*(gaze-.001)+.004*shut;
        double x=.008-.002*m.gaze;
        oval(e(x,dy),.026,.026*open,m.head,k.deep,Part::Eye,glint);
        oval(e(x,.003+dy),.0215,.021*open,m.head,tint(k.iris,k.deep,.19),Part::Eye,glint);
        oval(e(x+.001,-.001+dy),.0161,.018*open,m.head,k.deep,Part::Eye,glint);
        if(!wool&&!graphic){
            stroke(e(x+.003,dy+.019*open),e(x+.005,dy+.025*open),e(x+.023,dy+.013*open),e(x+.02,dy-.001),
                .0049,k.gold,.83*glint,Part::Eye);
            tick(e(x-.014,dy+.013*open),e(x-.002,dy+.019*open),.0034,k.rim,.84*glint);
        }
        oval(e(x-.006,dy-.009*open),.0065,.0056*open,m.head,k.bone,Part::Eye,glint);
        if(!wool&&!graphic)oval(e(x+.004,dy-.011*open),.0026,.0021*open,m.head,k.white,Part::Eye,glint);
    }
    if(wool||graphic){
        auto lid=from(e(-.056,.006)).C(e(-.027,up-.0022),e(.017,up-.018),e(.04,.002))
            .C(e(.02,up-.004),e(-.013,up+.003),e(-.056,.006));
        put(lid,k.deep,Part::Eye,e.U,1,true);
    }
    if(!graphic&&!wool){
        auto lid=from(e(-.055,.005+.003*shut))
            .C(arch0-e.N*.009,arch1-e.N*.008,corner1)
            .C(arch1,arch0,corner0);
        put(lid,k.deep,Part::Eye,e.U,1,true);
        stroke(corner0-e.U*.007,arch0-e.N*.002,arch1-e.N*.003,corner1,.0037+.0019*shut,
               tint(k.rim,k.warm,.27*(1.-shut)),.92,Part::Eye);
        stroke(corner0+e.N*.001,base0+e.N*.001,base1+e.N*.002,corner1,.0033,k.silk,.91,Part::Eye);
        if(shut>.005){
            stroke(e(-.055,.011),e(-.012,.019),e(.016,.019),e(.035,.009),.0038,k.deep,.96*shut,Part::Eye);
            stroke(corner0-e.N*.013,arch0-e.N*.023,arch1-e.N*.023,corner1-e.N*.012,.013,k.silk,.71*shut,Part::Eye);
            if(oil)fan(corner0-e.N*.005,arch0-e.N*.011,arch1-e.N*.013,corner1-e.N*.004,.009,.0027,19,8711,k.light,.52*shut);
        }
        stroke(e(-.026,.021),e(.003,.027+.01*open),e(.037,.016),e(.037,.0),.0041,k.silk,.91,Part::Eye);
        stroke(e(-.049,-.021),e(-.019,-.049),e(.018,-.06),e(.042,-.029),.016,k.light,.91,Part::Eye);
        tick(e(-.012,-.037),e(.035,-.037),.0073,k.rim,.94,-.02);
        if(oil){
            fan(e(-.087,-.023),e(-.041,-.032),e(.003,-.081),e(.049,-.041),.018,.0034,21,59234,k.rim,.61);
            fan(e(-.042,.011),e(-.002,.039),e(.016,.033),e(.045,.009),.014,.0029,19,68844,k.silk,.63);
        }
    }else if(shut>.15)tick(e(-.055,.004),e(.041,.001),.013,k.flax,shut,.016,Part::Eye);
}
inline void Brush::lips(){
    if(m.carry<.001)return;
    group(84);Portrait e(m);
    double opacity=ease(.001,.84,m.carry);
    // The weight of the ball distends both folds. A strip of the near
    // lip passes over the ball above and below the equator. The rest
    // of the jaw, doubled into the warm shadow of the mouth, is behind it.
    auto fold=from(e(.136,.074))
        .C(e(.213,.067),e(.223,.045),e(.276,.034))
        .Q(e(.316,.031),e(.338,.035))
        .C(e(.337,.053),e(.316,.057),e(.298,.068))
        .C(e(.283,.079),e(.266,.105),e(.237,.104))
        .Q(e(.196,.102),e(.136,.074));
    put(fold,k.deep,Part::Muzzle,e.U,opacity,true);
    auto upper=from(e(.148,.061)).C(e(.218,.054),e(.239,.025),e(.302,.035))
        .Q(e(.318,.055),e(.296,.059))
        .C(e(.256,.068),e(.25,.093),e(.221,.093))
        .Q(e(.183,.084),e(.148,.061));
    put(upper,k.coal,Part::Muzzle,e.U,opacity,true);
    double x=mix(.281-.042*m.mouth,.313,m.carry),y=mix(.123+.144*m.mouth,.281,m.carry);
    auto lower=[&](double u,double v){return e(.038+(u-.038)*(x-.038)/.275,.089+(v-.089)*(y-.089)/.192);};
    auto chin=from(lower(.138,.174))
        .C(lower(.2,.226),lower(.223,.241),lower(.26,.248))
        .Q(lower(.288,.25),lower(.301,.265))
        .C(lower(.309,.284),lower(.288,.293),lower(.264,.284))
        .C(lower(.222,.269),lower(.177,.222),lower(.138,.174));
    put(chin,k.coal,Part::Muzzle,e.U,opacity,true);
    if(!wool&&!graphic){
        auto rim=from(lower(.199,.22)).C(lower(.23,.247),lower(.286,.246),lower(.305,.266))
            .Q(lower(.281,.264),lower(.265,.263)).Q(lower(.229,.261),lower(.199,.22));
        put(rim,k.deep,Part::Muzzle,e.U,opacity,true);
        stroke(e(.114,.065),e(.168,.067),e(.219,.111),e(.264,.085),.0086,k.silk,.94*opacity);
        stroke(e(.177,.069),e(.219,.083),e(.239,.075),e(.278,.051),.008,k.warm,.98*opacity);
        stroke(e(.202,.074),e(.238,.082),e(.276,.051),e(.303,.05),.0047,k.rim,.93*opacity);
        stroke(lower(.167,.206),lower(.208,.253),lower(.267,.282),lower(.295,.278),.011,k.silk,.94*opacity);
        stroke(lower(.216,.247),lower(.242,.268),lower(.272,.284),lower(.294,.28),.0048,k.rim,.94*opacity);
        tick(lower(.271,.265),lower(.296,.269),.0049,k.light,.92*opacity,-.003);
        if(oil){
            fan(e(.161,.066),e(.217,.08),e(.228,.069),e(.286,.052),.017,.0028,21,57321,k.light,.57*opacity);
            fan(lower(.16,.201),lower(.231,.259),lower(.268,.268),lower(.281,.279),.016,.0027,23,25233,k.light,.61*opacity);
            for(int j=0;j<4;++j){
                double x=.213+.009*j,y=.041+.0061*j;
                stroke(e(x,y),e(x-.035,y-.003+.002*j),e(x-.076,y+.006*j),e(x-.113,y+.01*j),
                       .0016,k.flax,.67*opacity,Part::Muzzle);
            }
        }
    }
}
}
