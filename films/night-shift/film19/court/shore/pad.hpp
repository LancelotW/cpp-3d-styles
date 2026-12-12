#pragma once
#include "petal.hpp"
namespace shore::nymphaea {
// Waxy leaves, painted from the petiole outward. The left and right lips of
// the notch need not be level. Edge scars persist as the pad rocks.
struct Pad {
    int seed;
    double ratio,split,opening;
    C shadeColor,tone,glow;
    double crest(double a)const{
        double h=seed*.7942;
        return .982+.036*cos(a*3.+h)+.016*sin(7.*a-h)+.008*cos(11.*a+h*2.23)+
            .0081*cos(a*23.+.93*cos(a*4.)+h)+.0035*cos(a*47.+.82*sin(a*6.)-h)+.0039*sin(a*62.+h*.34);
    }
    double notch(double a)const{
        double z=0;
        for(int j=0;j<4;j++) {
            double target=rnd(seed,31,j)*tau;
            double d=abs(a-target);d=min(d,abs(tau-d));
            double h=rnd(seed,32,j);
            z+=step(.012+.059*h,.001,d)*(.019+.104*h);
        }
        return z;
    }
    P spoke(double angle,double r,double add=0)const{
        double phase=.6483*seed;
        double a=angle+(.067*sin(3.*angle+phase)+.058*cos(4.*angle+phase))*(1.-r)+add;
        double t=crest(a)-notch(a)*sq(r*r);
        double x=r*t*cos(a),y=r*ratio*t*sin(a);
        x+=.107*cos(phase)*(1.-r);
        y+=.057*sin(phase)*(1.-r);
        y+=.012*sin(6.*a-phase)*sq(r)+.007*cos(16*a-phase)*sq(r*r);
        y-=.023*sq(r*r)*(1.+cos(3.*a+phase));
        return {x,y};
    }
    P point(double u,double r=1)const{
        double angle=split+u*(tau-opening);
        double eased=(1.-r)*r;
        return spoke(angle,r,eased*(.19*sin(angle+seed)-.49*step(.23,.01,u)+.36*step(.81,.99,u)));
    }
    Stroke outline(int n=152)const{
        Stroke s;
        for(int i=0;i<=10;i++)s.L(point(0,i/10.));
        for(int j=1;j<=n;j++)s.L(point(j/double(n)));
        for(int i=9;i>=0;i--)s.L(point(1,i/10.));
        return s;
    }
    void shadow(const Stroke& edge)const{
        // Soft umbra and the heavier dark bead where the skin touches water.
        {Opacity shadow(.31);paint(offset(edge,{.073,.049}),0x1b474b);}
        {Opacity shadow(.55);paint(offset(edge,{.018,.019}),0x1e4b46);}
        {Opacity shadow(.73);pen(offset(edge,{.009,.013}),0x185552,.0145);}
        {Opacity gleam(.73);
             for(int i=0;i<33;i++){
                 double q=rnd(seed,i,2);
                 if(point(q).y<=-.04)continue;
                 double w=.009+.016*rnd(seed,i,1);
                 P a=point(q)+P{.013,.0175+(.042*rnd(seed,i,4))};
                 blade(a-P{w,0},a+P{0,.002},a+P{w*2.,-.0002},.0029+.0021*rnd(seed,i,8),i%4?0xb2dcb3:glisterWhite);
             }
        }
    }
    void net(int n,C veinColor,int i)const{
        Dice D(417+seed*5+i*318);double x=(i+.31+rnd(seed*119,i)*.36)/n;
        double r0=D.f(.04,.117),stop=D.f(.88,.986),b=D.f(-.007,.007);
        auto trace=[&](double t,double dx=0.){return point(x+dx+b*4.*t*(1.-t),t);};
        Stroke path;
        for(int q=0;q<=15;q++)path.L(trace(mix(r0,stop,q/15.)));
        taper(offset(path,{.0018,.0024}),tint(shadeColor,tone,.64),.008,.001);
        taper(path,veinColor,.0064,.0013);
        if(screen(1.)<20)return;
        for(int k=0;k<4;k++){
            double h=D.f(.175,.258)+.164*k;
            for(int s:{-1,1}){
                double l=mix(.16,.07,h),d=s*D.f(.28,.52)/n;
                double ta=min(.963,h+l*D.f(.42,.89));
                double end=min(.977,h+l*1.35);
                P a=trace(h),x=trace(ta,d*.43),z=trace(end,d),y=trace(mix(ta,end,.55),d*.72);
                Stroke g(a);g.Q(x,z,5);taper(g,tint(tone,veinColor,.693),.0039,.0009);
                if(screen(1.)>93){
                    P q=trace(min(.974,end+.069),d*.71);
                    filigree(y,trace(min(.965,end+.03),d*.88),q,tint(tone,veinColor,.573),.00244);
                }
            }
        }
    }
    void paintSkin(const Stroke& curb,double wax)const{
        // A thin translucency to the raised margins and scattered brown stipple.
        C dark=tint(shadeColor,0x252323,.62),yellow=tint(glow,0xf5ce72,.41);
        paint(offset(curb,{.0017,.0099}),0xa45134,dark,.0058);
        paint(curb,tone,dark,.0081);
        if(screen(1.)<10)return;
        {
            Clip clip(curb);
            Dice D(seed*7+3477);
            constexpr int n=54;
            P prev[7];
            double rings[]={0.,.31,.61,.806,.919,.971,1.026};
            for(int j=0;j<=6;j++)prev[j]=point(0,rings[j]);
            for(int k=1;k<=n;k++){
                double u=k/double(n);
                P first=point(u,0.);
                for(int j=1;j<=6;j++){
                    double a=split+(u-.5/n)*(tau-opening),r=(rings[j-1]+rings[j])*.5;
                    P next=point(u,rings[j]);
                    double w=.48+.18*cos(a+1.64)+.13*sin(a*3.-seed)+.057*cos(a*11.-seed*.83)+.033*sin(a*21.+seed);
                    C c=col3(shadeColor,tone,glow,sat(w-.15+.25*r+.034*sin(r*11.+a)));
                    if(j==6)c=tint(c,yellow,.26+.16*cos(a*4.-seed));
                    paint({prev[j-1],prev[j],next,first},c);
                    prev[j-1]=first;first=next;
                }
                prev[6]=first;
            }
            // The old leaves stain violet in the folds.
            for(int i=0;i<64;i++){
                double u=D.f(),r=sqrt(D.f(.089,1.));
                P a=point(u,r);double rad=D.f(.012,.092);
                double dir=D.f(-.57,.41);
                C c=D.p(.66)?tint(tone,shadeColor,D.f(.41,.914)):tint(tone,0xa65238,D.f(.62,.95));
                {Opacity o(D.f(.08,.29));ellipse(a,rad,rad*ratio*.78,c,0,.01,dir);}
                if(i%2)continue;
                double span=D.f(.15,.32);
                for(int k=0;k<6;k++){
                    P y=a+el(D.f(0.,tau),D.f(.07,1.)*rad,ratio);
                    {Opacity o(D.f(.3,.68));ellipse(y,rad*span,rad*span*D.f(.31,.63),c);}
                }
            }
            if(screen(1.)>47){
                Opacity details(fadeDetail(1.,47.,128.));
                for(int j=0;j<177;j++){
                    double u=D.f(),r=D.f(.15,1.);
                    P p=point(u,r);double length=D.f(.002,.022);
                    C c=D.p(.45)?tint(tone,yellow,D.f(.22,.61)):tint(tone,shadeColor,D.f(.39,.79));
                    line(p,p+P{length,length*.23},c,D.f(.0013,.0046));
                }
            }
            int rays=16+seed%5;
            for(int i=0;i<rays;i++)net(rays,tint(tone,yellow,.69+.25*D.f()),i);
            // Central disc, little folds with each primary rib.
            P h=point(0,0);
            ellipse(h,.082,.038,tint(tone,shadeColor,.6),tint(tone,glow,.382),.005);
            for(int k=0;k<rays;k++){
                double u=(k+.5)/rays;
                nib(h,point(u,.077),.012,tint(tone,yellow,.54));
            }
            ellipse(h+P{-.004,-.002},.025,.012,glow,shadeColor,.003);
            disk(h+P{-.011,-.003},.0055,yellow);
            for(int j=0;j<14;j++){
                double u=D.f(.02,.98),e=min(.998,u+D.f(.008,.051));
                Stroke line,wet;
                for(int k=0;k<12;k++){
                    double t=mix(u,e,k/11.);
                    line.L(point(t,.993));
                    wet.L(point(t,.983));
                }
                pen(line,shade(yellow,1.13),.0045);
                if(D.p(.6))pen(wet,glow,.0016);
            }
            // High spots and beads. The largest ones cluster near the cleft or a hollow rib.
            Dice spots(seed*12+2410);
            if(screen(1.)>35){
                Opacity waxy(.86*wax);
                for(int j=0;j<11;j++){
                    double u=spots.f(.12,.94),r=spots.f(.12,.85);
                    double high=spots.f(.005,.026);
                    P x=point(u,r);
                    tear(x,high,tone,spots.f(-.24,.13));
                    if(spots.p(.34))tear(x+P{.035,.012},high*.43,tone,.09);
                }
                tear(h+P{.025,-.039},.034,tone,.04);
            }
        }
        // The two lips of the cleft show reddish where the water curls them under.
        for(int k:{0,1}){
           Stroke lip;
           for(int j=1;j<=21;j++)lip.L(point(k,j/21.));
           pen(lip,k?0x65392c:0x303f29,.0088);
           taper(offset(lip,{k?.002:-.002,-.0041}),yellow,.002,.0061);
        }
    }
};
inline void leafPad(P c,double w,double ratio,double tilt,double split,double opening,int seed,C shadow,C body,C light,double wax=1.){
    if(!visible(c,w*1.32))return;
    Place floating(c,w,tilt);
    Pad p{seed,ratio,split,opening,shadow,body,light};
    Stroke s=p.outline(screen(1.)>50?170:57);
    p.shadow(s);p.paintSkin(s,wax);
}
}
