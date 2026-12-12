#pragma once
#include "roofer.h"
namespace wire::twins {
// Louver blades are bent plates, open a little at the bottom. The last few
// are in the shadow of the frame, even on a sunward elevation.
inline void Roofer::vent(Basis a,double w,double h,C frame,int blades)const{
    if(!shadow&&(!s.seen(a.o,len(V{w,h} )+.21)||dot(s.eye-a.o,a.w)<-.07))return;
    bool little=w<1.;
    double gauge=little?.037:.064;
    box(a,{0.,0.,.033},{w,h,.094},C(0x3d414b),.22,.52,false);
    for(int j:{-1,1}){
        box(a,{j*(w-gauge)*.5,.0,.086},{gauge,h+.012,.122},frame,.77,.69,false);
        box(a,{.0,j*(h-gauge)*.5,.088},{w,gauge,.135},frame,.77,.58,false);
    }
    box(a,{0.,h*.5+.021,.124},{w+.063,.043,.223},dark(frame,.24),.83,.48,true);
    if(shadow)return;
    auto pt=[&](double x,double y,double z){return a.p(x,y,z);};
    double sale=s.scale(a.o),step=(h-2*gauge)/blades;
    double dotSun=.5+.5*dot(a.w,s.sun);
    C line=mix(C(0x596678),C(0xb19776),dotSun);
    C iron=mix(C(0x374251),C(0x826b55),dotSun);
    C below=mix(C(0x303342),C(0x544e4b),dotSun);
    double L=-.5*w+gauge-.003,R=.5*w-gauge+.003;
    for(int i=0;i<blades;i++){
        double y=-.5*h+gauge+step*(i+.31);
        double f=i==blades-1?.66:i==0?.81:.948;
        V P=pt(L,y,.129),Q=pt(R,y,.129),U=pt(R,y+.618*step,.085),W=pt(L,y+.618*step,.085);
        c.quad(P,Q,U,W,line*f,line*f,iron*f,iron*f);
        if(sale*step>1.48)c.quad(P,Q,Q-a.v*(step*.133),P-a.v*(step*.133),iron);
        if(sale*step>3.72){
            c.nib(P,Q,.713,.408,bleach(line,.436),.131);
            c.nib(P-a.v*(step*.141),Q-a.v*(step*.141),.893,.711,below,.23);
        }
    }
    if(w>1.25){
        int braces=max(1,int(nearbyint(w/1.163)));
        for(int i=1;i<braces;i++){
            double x=mix(L,R,i/double(braces));
            box(a,{x,0.,.151},{.036,h-.068,.043},frame,.77,.48,false);
        }
    }
    if(sale>37.)for(int j:{-1,1})for(int i:{-1,1})
       bolt(a.p(j*(w*.5-gauge*.61),i*(h*.5-gauge*.51),.162),.0116,.27);
}
inline void Roofer::lamp(Basis a,bool on)const{
    box(a,{0.,0.,.041},{.23,.132,.097},ink,.72,.63);
    pipe(a.p(0,.02,.052),a.p(0,.056,.233),.047,oil);
    pipe(a.p(0,.056,.231),a.p(0,-.012,.231),.063,oil);
    if(shadow)return;
    auto p=a.p(0,-.038,.232);
    s.tube(p,p+Y*.061,.091,C(0x705c4b),16);
    s.plate(p+Y*.016,a.u*.138,a.w*.138,C(0x786c59),16);
    C lens=on?C(0xffdb85):C(0xb89467);
    s.tube(p-Y*.099,p,.072,lens,16);
    s.tube(p-Y*.112,p-Y*.093,.069,slate,16);
    s.plate(p-Y*.115,a.u*.037,a.w*.037,lens,13);
    for(int i=0;i<7;i++){
        double b=i*tau/7;
        V n=(a.u*sin(b)+a.w*cos(b))*.077;
        c.line(p+n,p-Y*.104+n,.009,black,.152);
        c.line(p-Y*.104+n,p-Y*.139+n*.35,.007,oil,.19);
    }
    if(on){
        c.dot(p+a.w*.076-Y*.057,.042,C(0xffe49f,.82),.21);
        c.dot(p+a.w*.081-Y*.053,.026,C(0xfff4cd),.31);
        c.speck(p+a.w*.082-Y*.054,1.16,white,.386);
    }
}
inline void Roofer::ladder(Basis a,double width,double h,double depth,bool cage)const{
    V o=a.p(0,h*.5,depth);
    double k=s.scale(o);
    if(!shadow&&!window(s.f,o,a.u*.77,Y*(h*.5+1.11),a.w*.88))return;
    auto p=[&](double x,double y,double z=0.){return a.p(x,y,z+depth);};
    for(int j:{-1,1}){
        double x=j*width*.5;
        V P=p(x,.201),Q=p(x,h+.839);
        pipe(P,Q,.046,C(0x8f7552));
        pipe(Q,p(x,h+.944,-.131),.047,C(0x9f8564));
        pipe(p(x,h+.944,-.131),p(x,h+.944,-depth-.118),.049,finish);
        pipe(p(x,h+.944,-depth-.118),p(x,h+.084,-depth-.272),.043,finish);
        for(double y=.277;y<h;y+=1.173){
            box(a,{x,y,.026},{.137,.119,.046},oil,.77,.49);
            brace(p(x,y,-depth),p(x,y,.006),.039,.046,oxide,a.u);
            if(!shadow&&k>28.){
                bolt(p(x-.045,y,-depth+.061),.0135,.7);
                bolt(p(x+.045,y,-depth+.061),.0135,.7);
            }
        }
        if(!shadow){
            c.nib(P+a.w*.026,Q+a.w*.026,.914,.56,cream.alpha(.82),.18);
            c.nib(P+a.u*.025,Q+a.u*.025,1.03,.523,ink,.146);
        }
    }
    int rungs=int(nearbyint(h/.302));
    for(int i=0;i<rungs;i++){
        double y=.257+i*(h-.234)/double(rungs-1);
        V a0=p(-width*.5,y),b0=p(width*.5,y);
        pipe(a0,b0,.03,C(0xb89b65));
        if(!shadow&&k>53.){
            c.pen(a0+Y*.015,b0+Y*.015,.56,C(0xffe6a4,.82),.15);
            c.pen(a0-Y*.013,b0-Y*.013,.91,C(0x6e5746,.76),.27);
        }
    }
    if(!cage)return;
    int widthRes=k>25?16:10;
    auto hoop=[&](double x,double y){
        return p(sin(x)*.387,y,.198+cos(x)*.361);
    };
    double low=std::min(h-.46,1.773);
    for(double h0:{low,mix(low,h+.836,.53),h+.836}){
        V prev=hoop(-2.13,h0);
        for(int i=1;i<=widthRes;i++){
            V q=hoop(mix(-2.13,2.13,double(i)/widthRes),h0);
            if(shadow)s.relief->quad(prev-Y*.026,q-Y*.026,q+Y*.026,prev+Y*.026);
            else{
                C line=s.shade(C(0xa38a6b),norm(cross(q-prev,Y)));
                c.quad(prev-Y*.026,q-Y*.026,q+Y*.026,prev+Y*.026,line);
                c.line(prev+Y*.026,q+Y*.026,.009,bleach(line,.451),.148);
            }
            prev=q;
        }
    }
    for(int i=-2;i<=2;i++){
        double x=i*.724;
        pipe(hoop(x,low),hoop(x,h+.844),.023,zinc);
    }
}
inline void Roofer::door(Basis a)const{
    double t0=t.northward?time:0.;
    double swing=1.435*action(t0,81.486,82.226,85.812,87.19)
                +.025*cusp(t0,87.238,.108)+.016*sin(t0*4.91)*action(t0,82.213,82.792,85.409,85.796);
    constexpr double span=1.052;
    auto h=a.off(-span*.5,.049,.057).spun(swing);
    auto pt=[&](double x,double y,double z=.032){return h.p(x,y,z);};
    box(a,{0.,.021,.061},{1.226,.049,.212},0x77706b,.63,.52);
    for(int j:{-1,1}){
        box(a,{j*.557,1.069,.047},{.057,2.146,.116},0x484950,.76,.6);
        box(a,{j*.588,1.077,.012},{.023,2.156,.057},0xb4ae99,.8,.29);
    }
    box(a,{0.,2.164,.062},{1.234,.086,.142},C(0x484c57),.71,.56);
    box(a,{0.,2.245,.122},{1.379,.041,.287},C(0x9f927b),.84,.64);
    box(h,{span*.5,1.031,.0},{span,2.066,.055},t.northward?C(0x52616a):C(0x704f43),.67,.61);
    if(shadow)return;
    s.rect(a,-span*.5,.031,span*.5,2.126,.016,C(0x282b36));
    c.line(a.p(-.509,.064,.021),a.p(.517,.064,.021),.026,C(0x704e43),.167);
    c.line(a.p(-.51,2.072,.022),a.p(.518,2.072,.022),.031,C(0x5e504a),.191);
    // Old upper sash in the leaf. The wire glass carries a little sky
    // and a narrow amber reflection of the stairwell light.
    box(h,{.515,1.525,.039},{.637,.59,.027},C(0x373b42),.39,.5,false);
    box(h,{.515,1.525,.058},{.589,.547,.017},C(0xa9987b),.43,.39,false);
    C glass=t.northward?C(0x445564):C(0x4e4b51);
    V P=pt(.24,1.273,.069),Q=pt(.792,1.273,.069),U=pt(.792,1.775,.069),W=pt(.24,1.775,.069);
    c.quad(P,Q,U,W,ink,ink,glass,mix(glass,C(0x92a2a3),.38));
    c.tri(P,pt(.289,1.773,.072),pt(.72,1.771,.072),C(0xb2a181,.15));
    c.nib(pt(.684,1.334,.073),pt(.756,1.604,.073),.31,1.37,C(0xffc979,.69));
    for(int j=0;j<=12;j++){
        double a=j/12.;
        c.pen(mix(P,W,a),mix(Q,U,a),.34,C(0xc19f71,.53),.27);
        c.pen(mix(P,Q,a),mix(W,U,a),.427,C(0x292f36,.66),.27);
    }
    c.line(W,U,.009,C(0xffdaa3,.69),.14);
    // Kick, jamb, handle and return spring, all moving with the leaf.
    box(h,{.525,.162,.039},{.937,.235,.024},C(0x8e816e),.56,.48,false);
    box(h,{.936,.938,.045},{.082,.218,.032},C(0x454044),.58,.57,false);
    pipe(pt(.934,.966,.053),pt(.934,.966,.115),.047,C(0xd8b46c),false);
    pipe(pt(.934,.966,.111),pt(.817,.969,.111),.031,C(0xd7ad6a),false);
    c.line(pt(.934,.978,.132),pt(.819,.978,.132),.007,cream,.268);
    bolt(pt(.933,.893,.066),.023,.67);
    box(h,{.311,1.986,.06},{.311,.057,.07},C(0x353740),.62,.43,false);
    auto A=a.p(-.023,2.145,.146),B=pt(.442,2.016,.137);
    V C0=mix(A,B,.51)+h.w*.176-h.u*.035;
    c.line(A,C0,.017,ink);c.line(C0,B,.018,oil);c.dot(C0,.019,nickel);
    for(double y:{.166,.939,1.838}){
        box(h,{.029,y,.056},{.074,.11,.027},C(0x74644f),.74,.39,false);
        pipe(pt(.0,y-.074,.065),pt(.0,y+.074,.065),.026,C(0x87785e),false);
        bolt(pt(.047,y+.031,.079),.011);
        bolt(pt(.047,y-.031,.079),.011);
    }
    for(double y:{.071,.252})for(double x:{.081,.501,.973})bolt(pt(x,y,.064),.0096);
    R r(t.seed,368);
    for(int i=0;i<43;i++){
        double x=r(.067,.977),y=r(.052,.277),v=r(.014,.127);
        c.taper(pt(x,y,.065),pt(min(.978,x+v),y+r(-.017,.026),.066),.0038,.0008,
                (i&1?ink:white).alpha(.46),.23);
    }
    c.nib(pt(.843,1.099,.051),pt(.992,1.208,.053),.21,.96,pewter.alpha(.71));
}
inline void Roofer::gallery()const{
    Basis centre=b.off(12.69,0,-3.68);
    if(!shadow&&!window(s.f,centre.p(0,1.765,0),b.u*3.71,Y*2.019,Z*3.103))return;
    double d=3.9,w=4.038,h=2.731;
    C paint=t.northward?C(0xbdb09a):C(0xa6a097);
    shell(centre,d,h,w,paint,1,t.seed+15);
    Basis front{centre.p(-.5*d-.009,0,0),Z,Y,-b.u};
    Basis right{centre.p(0,0,.5*w+.011),b.u,Y,Z};
    auto p=[&](double x,double y,double z){return front.p(x,y,z);};
    door(front.off(.195,0,0));
    lamp(front.off(.217,2.464,0),t.northward);
    // Small vent on the return and electrical boxes beside the door.
    vent(right.off(.571,1.752,.016),1.271,.845,greyPaint,11);
    vent(right.off(.536,.641,.018),1.34,.46,zinc,6);
    ladder(right.off(-.987,0,0),.566,h+.079,.227,true);
    box(front,{1.34,1.287,.093},{.375,.496,.151},C(0x767775),.73,.66);
    box(front,{1.34,1.305,.186},{.34,.441,.044},C(0x8f8a7d),.78,.42);
    pipe(p(1.307,.118,.106),p(1.307,1.089,.106),.036,oil);
    pipe(p(1.394,.127,.109),p(1.394,1.082,.109),.031,slate);
    pipe(p(1.298,1.508,.113),p(1.298,2.437,.113),.032,oil);
    pipe(p(1.298,2.437,.113),p(.254,2.439,.112),.031,oil);
    pipe(p(-1.796,.166,.047),p(-1.796,2.647,.047),.079,basecoat);
    pipe(p(-1.796,.174,.047),p(-1.805,.057,.207),.082,basecoat);
    for(int j:{-1,1}){
        double x=.75*j;
        box(centre,{.865+x*.477,h+.151,-.723},{.487,.129,.563},C(0x605654));
        pipe(centre.p(.865+x*.477,h+.179,-.723),centre.p(.865+x*.477,h+.47,-.723),.194,basecoat);
        box(centre,{.865+x*.477,h+.484,-.723},{.33,.045,.343},zinc,.91,.59);
    }
    if(shadow)return;
    for(double y:{.258,.977,1.878,2.376}){
        c.line(p(-1.851,y,.091),p(-1.732,y,.084),.036,oil,.21);
        c.line(p(-1.86,y+.011,.094),p(-1.735,y+.011,.091),.007,nickel,.27);
        bolt(p(-1.85,y,.095),.014,.56);
    }
    c.path({p(1.204,1.506,.214),p(1.475,1.506,.214),
            p(1.478,1.086,.214),p(1.199,1.086,.214),p(1.204,1.506,.214)},.007,C(0x595154));
    c.line(p(1.367,1.289,.222),p(1.388,1.303,.222),.023,C(0x332e35));
    c.line(p(1.367,1.291,.23),p(1.385,1.302,.23),.009,C(0xd9a660));
    s.rect(front,1.242,1.395,1.41,1.434,.216,C(0xd5bd98));
    s.rect(front,1.256,1.403,1.386,1.422,.222,C(0x84695d));
    for(double y:{1.12,1.419})for(double x:{1.228,1.455})bolt(p(x,y,.229),.0083);
    // Under the lip of the eaves a hand has wiped a fan of grime.
    R r(t.seed+308);
    for(int i=0;i<21;i++){
        double x=r(-1.741,-.667);
        c.nib(p(x,.222,.016),p(x+r(-.073,.055),r(.269,.503),.016),
              r(.34,1.029),.181,ink.alpha(.34),.21);
    }
}
} // namespace wire::twins
