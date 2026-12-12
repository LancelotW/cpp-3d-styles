#pragma once
#include "atelier.hpp"
namespace crowns::atelier {
// The rolling water is on another level. This part stays in the weave.
// A drop first flattens across the thread and then spreads, much more
// slowly, out along its length. The edge changes with each little ridge
// in the cotton. Coordinates on entry are those of the gathered cloth.
inline void inkblot(const Act& p,P source,P end,double radius,C shade,int id,double amt=1.){
    if(p.wet<=.005||!visible(mix(source,end,.5),.5*(source-end).len()+radius*2.1))return;
    double since=p.t-(p.red?163.38:152.08)-.115*rnd(12,id);
    if(since<=0.)return;
    P seam=end-source,u=seam.unit(),across=u.perp();
    double run=step(.0,.37+.29*rnd(47,id),since),held=step(.08,1.351,since);
    double stain=step(.087,8.313,since);
    double wick=.267+.536*run+.148*held+.071*stain;
    double width=radius*(.52+.396*held+.241*stain);
    double height=seam.len()*wick;
    double intensity=(.396+.258*rnd(id,190))*amt*p.wet*step(0.,.225,since);
    auto centre=[&](double q){
        double swish=.079*sin(6*q+id)+.101*sin(11*q+2*id)+.098*q;
        return source+u*height*q+across*width*swish;
    };
    auto angle=[&](double q,int side){
        double flare=.851-.577*q+.184*sin(q*9.37+1.318*id+side)+.106*sin(15.917*q+id);
        return max(.087,flare)*(1.+.054*sin(q*40.13+side*id)+.052*sin(q*93.4+.314*id));
    };
    auto rim=[&](double q,int side,double spread){
        return centre(q)+across*((angle(q,side)+spread)*side*width);
    };
    {
       Opacity wash(intensity);
       for(int j=0;j<2;j++){
          double spread=j?.0:.122;
          Stroke bleed(rim(0,-1,spread));
          int n=16;
          for(int i=1;i<n;i++)bleed.L(rim(i/double(n),-1,spread));
          bleed.Q(centre(1.)+u*(width*.353),rim(.978,1,spread),6);
          for(int i=n-1;i>=0;i--)bleed.L(rim(i/double(n),1,spread));
          bleed.Q(source-u*(width*1.268),rim(0,-1,spread),8);
          Opacity lake(j?.51:.23);
          paint(bleed,shade);
       }
    }
    double magnify=step(1.85,4.68,screen(1.));
    if(magnify<.004)return;
    Opacity fine(magnify);
    // Mingled cool threads. Only the unabsorbed bead facing the light
    // takes bright opaque white. The other side is left in half-tone.
    double glisten=1.-.62*step(1.923,20.869,since);
    C ice=p.red?0xd9e5cc:0x94d3ca;
    {
        Opacity lake(.73*intensity*glisten);
        for(int i=0;i<3;i++){
           double a=rnd(id,i)*.236+.246*i,b=a+.062+.153*rnd(id,99+i);
           vein(rim(a,-1,-.04),rim(mix(a,b,.36),-1,-.166),rim(mix(a,b,.68),-1,.018),
              rim(b,-1,-.111),ice,.056+.117*rnd(id,229+i),.013);
        }
    }
    for(int j=0;j<4;j++){
        double spot=rnd(id+12,j)*.759;
        int hand=j%2?1:-1;
        double radiusP=.059+.162*rnd(41+j,id);
        P point=rim(spot,hand,.107+.513*rnd(342+j,id));
        Opacity damp(intensity*.748);
        slanted(point,.809*radiusP,1.594*radiusP,.09,shade);
        if(j!=1)blade(point-across*.67*radiusP,point-u*.922*radiusP,point+across*.42*radiusP,.381*radiusP,ice);
    }
    if(id%3==0){
        Opacity pearl(.768*intensity*glisten);
        sap(centre(.563),min(.331,width*.318),.046,run);
        if(width>1.22)sap(centre(.354)-across*width*.314,.181,.146,run);
    }
}
}
