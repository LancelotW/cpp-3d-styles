#pragma once
#include "portrait.h"

namespace crowd { namespace gallery {

inline void legs(Ink& b,const Pose& p,const Dress& d,const Motion& m,Seed a,bool fine) {
    const bool skirt=p.skirt;
    const bool mini=skirt && a%4!=3;
    const double h=m.rise;
    const Pigment stocking=mix(d.face,d.shade,.32);
    const Pigment shoe=(a%7==2 || p.child || (a&255)==33)?d.edge:d.hair;
    for(int j=0;j<2;++j) {
        const V H=p.root[j], K=p.knee[j], A=p.ankle[j];
        const double side=j?1.:-1.;
        const Pigment cloth=(j||!fine)?d.pants:mix(d.pants,d.shadow,.62);
        const Pigment leg=skirt?stocking:cloth;
        const double cuff=skirt?1.90:3.38, knee=skirt?2.76:3.94;
        if(!fine) {
            b.cut(leg,{{H.x-4.86,H.y+2.6},{H.x+4.93,H.y+2.6},
                        {K.x+knee,K.y},{A.x+cuff,A.y-.6},{A.x-cuff,A.y-.8},{K.x-knee,K.y}});
            continue;
        }
        if(!skirt)
            b.cut(cloth,{{H.x-5.,H.y+3.2},{H.x+4.75,H.y+3.14},{K.x+4.27,K.y+1.31},
                         {K.x+3.58,K.y-3.65},{K.x-3.94,K.y-4.42},{K.x-4.87,K.y+1.32}});
        b.cut(leg,{{K.x-knee,K.y+1.84},{K.x+knee,K.y+2.09},
                   {K.x+knee+.34,K.y-5.91},{A.x+cuff-.37,A.y+4.84},
                   {A.x+cuff+.17,A.y+.1},{A.x-cuff-.19,A.y-.6},{A.x-cuff,A.y+3.17},
                   {K.x-knee-.33,K.y-6.81}});
        b.cut(mix(leg,d.edge,skirt?.45:.26),{{K.x+knee-1.51,K.y-1.03},{K.x+knee,K.y+1.88},
                   {K.x+knee+.36,K.y-6.24},{A.x+cuff-.61,A.y+6.32}});
        if(!skirt) {
            b.cut(mix(cloth,d.edge,.21),{{H.x+.51,H.y+1.63},{H.x+3.42,H.y},
                       {K.x+3.51,K.y+1.61},{K.x+.22,K.y+6.94}});
            b.cut(d.shadow,{{K.x-2.82,K.y+1.11},{K.x+2.85,K.y+2.83},
                             {K.x+4.,K.y+1.45},{K.x+.94,K.y+.12},{K.x+2.04,K.y-1.9}});
        }
        b.cut(shoe,{{A.x-cuff,A.y+.66},{A.x+cuff,A.y+.88},{A.x+cuff+1.78,A.y-.58},
                   {A.x+cuff+1.54+side*.67,A.y-2.25},{A.x+side*1.51,A.y-3.07},
                   {A.x-cuff-.84,A.y-2.64},{A.x-cuff-.52,A.y-.16}});
        if(a%3==2) b.taper(d.edge,{A.x-cuff-.18,A.y-2.52},{A.x+cuff+.93,A.y-2.26},.46,.59);
    }
    if(skirt) {
        const Pigment cloth=(a&8)?d.cloth:d.pants;
        const double hem=lerp(22.9,mini?27.5:19.8,h);
        double spread=lerp(11.75,mini?11.32:14.47,h);
        b.cut(cloth,{{p.hip.x-8.29,p.hip.y+6.14},{p.hip.x+8.36,p.hip.y+6.23},
                    {p.hip.x+10.64,p.hip.y-2.2},{p.hip.x+spread,hem+.64},
                    {p.hip.x+3.5,hem-.82},{p.hip.x-spread,hem+.21},{p.hip.x-10.56,p.hip.y-.4}});
        if(fine) {
            b.cut(mix(cloth,d.shadow,.5),{{p.hip.x-7.64,p.hip.y+4.83},
                       {p.hip.x-2.53,p.hip.y+3.17},{p.hip.x-.17,hem-.46},
                       {p.hip.x-4.8,hem+.3},{p.hip.x-5.95,hem+6.2},{p.hip.x-7.44,hem+.11},
                       {p.hip.x-spread,hem+.21}});
            b.cut(mix(cloth,d.edge,.45),{{p.hip.x+6.4,p.hip.y+3.7},{p.hip.x+8.25,p.hip.y+3.21},
                       {p.hip.x+spread,hem+.91},{p.hip.x+spread-2.51,hem+.32}});
        }
    }
}

inline void torso(Ink& b,const Pose& p,const Dress& d,const Motion& m,Seed a,bool fine) {
    V C=p.collar, H=p.hip;
    double w=p.width, hem=H.y-(p.coat?6.11:1.28), narrow=p.sex?.83:1.;
    const double left=C.x-10.86*w, right=C.x+10.83*w;
    if(p.longhair&&fine)
        b.cut(d.hair,p.skull,{{-6.95,3.58},{3.09,6.06},{5.55,4.02},{6.92,-8.49},
                     {7.9,-12.74},{2.06,-12.55},{-4.11,-15.27},{-8.26,-11.32}});
    b.cut(d.cloth,{{left,C.y-1.83},{C.x-4.4,C.y+1.77},{C.x+3.82,C.y+1.25},{right,C.y-.87},
                   {right+.37,C.y-8.11},{H.x+9.02*w*narrow,H.y+8.93},
                   {H.x+10.58*w,hem+1.22},{H.x+2.25,hem-.12},
                   {H.x-8.94*w,hem-.88},{H.x-10.36*w,hem+1.41},
                   {H.x-8.91*w*narrow,H.y+9.71},{left-.59,C.y-9.26}});
    if(!fine) {
        if (m.rear) {
            b.cut((a&4)?d.accent:d.edge,{{left,C.y-3.02},{C.x-3.28,C.y+1.39},
                  {C.x+5.91,C.y+.45},{C.x+4.67,C.y-2.74},{C.x-4.3,C.y-3.56},{left,C.y-6.22}});
        } else {
            b.cut(d.seam,{{left,C.y-4.42},{C.x-4.77,C.y-8.51},{H.x-4.12,H.y+11.52},
                   {H.x-.06,hem+1.71},{H.x-9.53*w,hem+.08},{H.x-8.94*w,H.y+8.86}});
        }
        return;
    }
    b.cut(d.seam,{{left,C.y-2.6},{C.x-5.88*w,C.y-5.3},{C.x-6.3*w,C.y-10.95},
                   {C.x-3.72*w,C.y-15.78},{H.x-4.81*w,H.y+9.53},{H.x-.64,hem+3.68},
                   {H.x-3.75,hem+.02},{H.x-9.01*w,hem+.04},{H.x-10.42*w,hem+1.27},
                   {H.x-8.86*w*narrow,H.y+9.71},{left-.63,C.y-9.22}});
    const Pigment sun=mix(d.cloth,d.edge,.60);
    b.cut(sun,{{C.x+1.66,C.y+.53},{C.x+4.1,C.y+1.33},{right,C.y-.81},
               {right+.47,C.y-5.82},{C.x+8.93*w,C.y-4.16},{C.x+7.52,C.y-2.6}});
    b.cut(sun,{{H.x+6.04,H.y+8.87},{C.x+8.87*w,C.y-8.01},
                {C.x+9.43*w,C.y-6.38},{H.x+8.71*w*narrow,H.y+7.79},
                {H.x+9.37*w,hem+2.97},{H.x+6.27,H.y+4.97}});
    b.cut(d.seam,{{H.x-5.21,H.y+6.55},{H.x+.46,H.y+5.07},{H.x+7.91,H.y+6.45},
                    {H.x+2.39,H.y+3.87},{H.x+5.86,H.y+2.53},{H.x-2.26,H.y+3.67}});
    if(p.coat) {
        b.cut(mix(d.edge,d.cloth,.23),{{C.x-3.6,C.y+1.28},{C.x+4.13,C.y+1.44},
                   {H.x+.12,H.y+8.35},{C.x-2.05,C.y-8.41}});
        b.cut(d.seam,{{C.x-3.27,C.y+.51},{C.x-7.53,C.y-3.35},{C.x-5.66,C.y-4.14},
                   {C.x-7.52,C.y-5.33},{H.x-.21,H.y+8.18},{H.x+.31,H.y+12.11}});
        b.cut(mix(d.cloth,d.edge,.39),{{C.x+3.37,C.y+1.52},{C.x+7.02,C.y-3.01},
                    {C.x+5.57,C.y-4.35},{C.x+6.63,C.y-5.63},{H.x+.31,H.y+9.08}});
        b.taper(d.seam,{H.x+.56,H.y+10.71},{H.x+.02,hem+.25},.47,.77);
        if((a&16)&&!p.sex)
            b.cut(d.accent,{{C.x-.09,C.y-1.08},{C.x+2.04,C.y-3.4},{C.x+1.23,C.y-4.68},
                    {H.x+.89,H.y+13.3},{H.x-.16,H.y+10.46},{C.x-1.04,C.y-5.18}});
        b.cut(d.edge,{{C.x+4.11,C.y-8.61},{C.x+6.84,C.y-7.14},
                         {C.x+8.46,C.y-8.22},{C.x+7.31,C.y-8.77}});
    } else if (a%10==4 || a%10==1) {
        for(int k=1;k<=3;++k) {
            V line=lerp(C,H,.14+.164*k);
            double half=8.25*w;
            b.cut(k==1?d.edge:d.accent,{{line.x-half,line.y-.16},{line.x+half,line.y+1.53},
                   {line.x+half-.25,line.y-.06},{line.x+.55,line.y-.93},{line.x-half,line.y-1.77}});
        }
    } else if (a%8==3||a%8==4) {
        b.taper(d.seam,C+V{.17,-5.74},H+V{.47,3.43},.46,.79);
        b.cut(d.seam,{{C.x+2.93,C.y-8.62},{C.x+7.84,C.y-8.12},
                        {C.x+7.63,C.y-12.71},{C.x+5.49,C.y-13.63},{C.x+2.81,C.y-12.71}});
    }
    if(!p.coat) {
        if(p.skirt||a%3==1) {
            b.cut(d.shadow,{{H.x-9.11*w,H.y+4.33},{H.x+8.94*w,H.y+4.66},
                      {H.x+9.21*w,H.y+2.41},{H.x-.62,H.y+1.67},{H.x-9.51*w,H.y+2.05}});
            b.cut(d.edge,{{H.x+.05,H.y+4.28},{H.x+2.14,H.y+4.41},
                         {H.x+2.18,H.y+2.08},{H.x-.06,H.y+2.09}});
        }
    }
    V N=p.skull;
    b.cut(d.shade,{{C.x-3.9,C.y+1.36},{N.x-3.84,N.y-3.38},{N.x+3.75,N.y-3.2},
                   {C.x+3.36,C.y+.07},{C.x+.47,C.y-3.19},{C.x-2.81,C.y-.82}});
    b.cut(d.face,{{N.x-.51,N.y-4.2},{N.x+3.51,N.y-4.9},{C.x+3.15,C.y+.63},
                   {C.x+.79,C.y-2.06},{C.x-.37,C.y+.12}});
    if((a&16)||p.coat) {
        b.cut(mix(d.cloth,d.edge,.69),{{C.x-3.97,C.y+2.18},{C.x+.48,C.y-2.37},
                  {C.x-2.61,C.y-5.09},{C.x-4.93,C.y+.63}});
        b.cut(mix(d.cloth,d.edge,.82),{{C.x+3.97,C.y+1.78},{C.x+.51,C.y-2.53},
                                    {C.x+3.75,C.y-4.53},{C.x+5.17,C.y+.72}});
    }
}

inline void limb(Ink& b,const Arm& u,const Pose& p,const Dress& d,const Motion& m,
                 Seed a,int j,bool fine) {
    V S=u.shoulder,E=u.elbow,W=u.wrist,F=u.knuckles;
    double width=p.width*(p.sex?.93:1.);
    double sleeve=p.coat?1.0:rand(a,27)<.17?.02:rand(a,52)<.24?.99:.53;
    bool coat=p.coat||sleeve>.95;
    Pigment under=j?d.cloth:d.seam;
    Pigment tan=j?d.face:mix(d.face,d.shade,.25);
    if(!fine) {
        b.taper((sleeve<.12)?tan:under,S,E,3.31*width,2.17*width);
        b.taper(coat?under:tan,E,W,2.32*width,1.61*width);
        if(m.energy>.1)
            b.taper(d.edge,W,F,1.65,1.87);
        return;
    }
    V pad=normal(E-S), ref=normal(W-E), direction=normal(F-W);
    V seam=lerp(S,E,sleeve);
    if(sleeve<.89) {
        V low=lerp(S,E,sleeve*.64);
        b.cut(tan,{low+pad*(2.86*width),E+pad*(2.19*width),E-pad*(2.32*width),low-pad*(2.81*width)});
        b.taper(mix(tan,d.edge,.56),low+pad*1.36,E+pad*1.47,.46,.58);
    }
    b.oval(coat?under:tan,E,2.51*width,2.37*width);
    if(sleeve>.04) {
        b.cut(under,{S+pad*(3.67*width),lerp(S,seam,.54)+pad*(3.36*width),
                     seam+pad*(3.09*width),seam-pad*(2.87*width),
                     lerp(S,seam,.44)-pad*(3.45*width),S-pad*(3.36*width)});
        b.oval(under,S,3.58*width,3.36*width);
        b.cut(mix(under,d.edge,.49),{S+pad*3.17,S+pad*1.28,
                          lerp(S,seam,.85)+pad*2.3,seam+pad*3.07});
        if(!coat) b.taper((a%4==2)?d.accent:d.seam,seam-pad*2.96,seam+pad*3.03,.66,.92);
    }
    const V cuff=lerp(E,W,.84);
    const Pigment fore=coat?under:tan;
    const double thick=coat?2.93:2.15;
    b.cut(fore,{E+ref*thick,lerp(E,W,.32)+ref*(thick+.29),W+ref*(coat?2.1:1.36),
                        W-ref*(coat?2.01:1.42),E-ref*(thick-.08)});
    b.cut(mix(fore,d.edge,.62),{E+ref*(thick+.02),lerp(E,W,.42)+ref*1.16,
                      W+ref*.73,W+ref*(coat?2.03:1.38),lerp(E,W,.31)+ref*(thick+.27)});
    if(coat) b.taper(mix(d.cloth,d.edge,.62),cuff,W,2.16,1.98);
    if(!j && (a%3==0 || (a>>4)%3==1)) {
        b.taper(d.hair,cuff-ref*2.13,cuff+ref*2.09,.8,.98);
        b.oval(d.edge,cuff+ref*.54,1.16,1.29);
        b.oval(d.seam,cuff+ref*.5,.69,.83);
    }
    bool fist=m.gesture==Salute||m.gesture==Flag||m.gesture==Hat;
    V knuckle=lerp(W,F,fist?.72:1.);
    b.cut(tan,{W+direction*1.21,lerp(W,knuckle,.7)+direction*1.67,knuckle+direction*1.41,
               knuckle-direction*1.41,lerp(W,knuckle,.52)-direction*1.82,W-direction*1.29});
    b.cut(d.edge,{W+direction*1.08,knuckle+direction*1.47,
                        knuckle-direction*.41,lerp(W,knuckle,.39)+direction*.23});
    if(m.energy>.15) {
        b.cut(tan,{lerp(W,knuckle,.16)-direction*.86,
                   lerp(W,knuckle,.49)-direction*2.39,
                   lerp(W,knuckle,.78)-direction*2.35,lerp(W,knuckle,.52)-direction*.36});
        if(!fist && b.h>1.) {
            V end=lerp(W,knuckle,1.23);
            b.taper(tan,knuckle-direction*.82,end-direction*.76,.65,.45);
            b.taper(d.edge,knuckle+direction*.74,end+direction*.77,.62,.42);
        }
    }
}

} } // namespace crowd::gallery
