#pragma once
#include "body.hpp"

namespace wire::gull {
struct Head {
    const Plumage& skin;
    const Brush& b;
    const Actor& a;
    explicit Head(const Plumage& p):skin(p),b(p.b),a(b.a){}

    // The little hooked upper bill overlaps the lower one. The bend of
    // the gonys is where the vermilion spot swells into view.
    static constexpr Band upper[]{
      {24,10,-6.2,13.7},{41,14.4,-5.5,15.6},{50,15.7,-4.6,15.5},
      {58,14.4,-4.1,14.65},{65,12.4,-3.9,13.1},{75,10.7,-3.84,11.9},
      {88,9.86,-3.9,10.7},{98,10,-3.81,9.9},{106,9.76,-4.15,9.4},
      {113,8.23,-4.89,8.55},{119,4.92,-6.77,7.31},{123.5,.84,-9.6,5.2},
      {126.8,-4.31,-11.74,3.16},{128.1,-8.55,-12.1,1.38},{128.94,-11.7,-11.7,.0}
    };
    static constexpr Band lower[]{
      {24,-5.54,-13.1,13.4},{41,-5.00,-15.6,14.9},{53,-3.75,-15.2,14.1},
      {64,-3.65,-14.5,12.84},{74,-3.70,-13.93,11.7},{85,-3.67,-14.05,10.9},
      {95,-3.71,-16.1,10.1},{102,-3.78,-18.3,9.7},{106,-4,-18.9,9.34},
      {112,-4.64,-17.87,8.5},{118,-6.01,-15.05,6.97},{122.5,-8.2,-12.62,4.6},
      {125.3,-10.1,-11.9,2.0},{126.2,-11.1,-11.1,0}
    };
    static V mandible(double u,int jaw){return jaw?loft(lower,u):loft(upper,u);}
    double open()const{
        // One half-heard cry on the way in, before he looks up.
        return .215*a.call;
    }
    V beak(double u,double k,int s,int jaw,double extra=0)const{
        V h=mandible(u,jaw);
        // Rounded ridge above and a wider lip along the seam.
        double y=mix(h.y,h.x,k);
        double v=jaw?1.-k:k;
        double z=h.z*std::sqrt(sat(1.-sq(std::pow(v,1.08))))+extra;
        if(jaw&&a.call>0){
            double t=open(),x=u-24.,v=y+6.;
            u=24.+x*std::cos(t)+v*std::sin(t);
            y=-6.+v*std::cos(t)-x*std::sin(t);
        }
        return mm(a.skull,u,y,s*z);
    }
    C hue(double u,double k,int s,int jaw)const{
        double v=jaw?1.-k:k;
        V n=norm(a.skull.dir({.08+.6*smooth(108,129,u),(jaw?-1:1)*v*.98,
                        s*std::sqrt(sat(1.-v*v))}));
        double l=dot(n,b.sun);
        C q=mix(C(0x9A4A2B),C(0xFABB38),smooth(-.7,.69,l));
        q=mix(q,C(0xFFE497),smooth(.41,1.,v)*(jaw?.04:.70));
        q=mix(q,C(0xFCE6A6),.51*smooth(114,128,u));
        if(jaw){
            double red=length2d((u-106.0-1.7*(.7-k))/9.42,(k-.441)/.585);
            C pigment=mix(C(0x8C281E),C(0xED3C1B),smooth(-.71,.45,l));
            pigment=mix(pigment,C(0xFF7B28),smooth(.47,.97,k)*.62);
            q=mix(q,pigment,smooth(1.05,.815,red+.057*std::sin(2.83*u+v)));
        }
        q=mix(q,C(0x864022),.30*smooth(.22,.0,v));
        q=mix(q,C(0x96572B),.26*smooth(63,32,u));
        return q;
    }
    void bill()const{
        if(b.k<23&&a.call==0){
            b.c.taper(mm(a.skull,44,0,0),mm(a.skull,127,-8,0),.027,.006,C(0xE8AC2C),.035);
            return;
        }
        int ny=b.k<150?3:b.k<410?5:10;
        for(int side:{-1,1})for(int jaw=0;jaw<2;++jaw){
            Point row[2][11];int n=0;double previous=0;
            const Band* v=jaw?lower:upper;
            int count=jaw?int(std::size(lower)):int(std::size(upper));
            for(int j=0;j<count;++j){
                int m=j>0&&(b.k>475)?3:1;
                for(int i=1;i<=m;++i){
                    double u=j>0?mix(v[j-1].x,v[j].x,i/double(m)):v[0].x;
                    Point *prev=row[(n+1)%2],*next=row[n%2];
                    for(int l=0;l<=ny;++l){
                        double w=std::sin(.5*pi*l/ny),k=jaw?1-w:w;
                        next[l]={beak(u,k,side,jaw),hue(u,k,side,jaw)};
                        if(n&&l)b.tile(prev[l-1],prev[l],next[l],next[l-1]);
                    }
                    if(n&&open()>.0001&&side==1)
                        b.c.quad(prev[0].p,next[0].p,beak(u,jaw?1:0,-side,jaw),
                                 beak(previous,jaw?1:0,-side,jaw),C(jaw?0xA45644:0x743329));
                    previous=u;n++;
                }
            }
        }
        if(a.call>.001){
            auto tongue=[&](double v,double f){
                double u=mix(35.,99.,v),width=10.6*std::pow(1.-v,.62)*(.96+.084*std::sin(2*pi*v));
                double lift=(3.7+1.94*std::sin(pi*v)-2.83*v)*(1.-.65*f*f);
                V q=beak(u,1,1,1),r=beak(u,1,-1,1);
                return mix(q,r,.5)+a.skull.u*(lift*a.call*.001)+a.skull.r*(width*f*.001);
            };
            for(int j=0;j<10;++j)for(int i=-2;i<2;++i){
                double u=j*.1,v=(j+1)*.1,w=i*.5,h=(i+1)*.5;
                C pink=mix(C(0x74312F),C(0xDF8E74),smooth(.04,.77,u));
                C left=shade(pink,-14.*std::abs(w)),right=shade(pink,-14.*std::abs(h));
                b.c.quad(tongue(u,w),tongue(v,w),tongue(v,h),tongue(u,h),left,left,right,right,.002);
            }
        }
        if(b.k<96)return;
        for(int s:{-1,1}){
            if(dot(a.skull.r*s,b.facing(a.skull.p))<-.15)continue;
            // The incision of the gape is continuous from the cheek
            // beneath the eye around the tip of the bill.
            auto line=[&](double f){return beak(mix(48,126.9,f),.007,s,0,.11);};
            b.pen(line,23,1.31,C(0x4E3428,.95),.53,1.05,.48);
            b.pen([&](double f){return beak(mix(61,117.9,f),.118,s,0,.16);},
                13,.94,C(0xFFE492,.81),.50,.22,.1);
            b.pen([&](double f){return beak(mix(53,124.,f),.98,s,1,.24);},
                16,.74,C(0x673727,.77),.41);
            b.pen([&](double f){return beak(mix(57,126.,f),.997,s,0,.17);},
                17,.91,C(ivory,.91),.41);
            b.pen([&](double f){return beak(mix(59,113.,f),.946-.18*std::sin(pi*f),s,0,.11);},
                13,.71,C(0xFFE9AE,.83),.31);
            for(int i=0;i<11;++i){
                double u=mix(67.,112.,hash(i+931));
                b.pen([&](double f){return beak(u+9.5*f,.22+.52*hash(i+633)-.13*std::sin(pi*f),s,0,.2);},
                    4,.51,C(i%2?ivory:0x954D2C,.35),.32);
            }
            // Nostril beneath a tiny chipped rim of horn.
            for(int layer=0;layer<3;++layer){
                double r=layer==0?1.23:layer==1?1:.68;
                double mid=layer==0?.625:layer==1?.56:.57;
                V p=beak(78.,mid,s,0,.2);
                auto P=[&](double f){double t=tau*f;return beak(78.+7.62*r*std::cos(t),mid+r*(.121*std::sin(t)-.068*std::cos(t)),s,0,.29);};
                for(int i=0;i<22;++i)b.c.tri(p,P(i/22.),P((i+1)/22.),C(layer==0?0xFFE198:layer==1?0x894821:0x462F28),
                    .38+.17*layer);
            }
            // Tapered corner of the mouth, drawn along the skin.
            b.pen([&](double f){
                double u=mix(25.,54.,f),v=curve(-8.1,-7.3,-5.2,-4.,f);
                return skin.cheek(u,v,s,.14);},13,1.37,C(0x574137,.88),.60,.13,.89);
            b.pen([&](double f){return skin.cheek(mix(33.,53.,f),-8.5+3.20*f,s,.24);},10,1.33,C(0xC28A46,.74),.36);
            // The upper jaw carries a few dry lengthwise scrapes, then
            // the rough, more heavily inked root below the nostril.
            for(int i=0;i<22;++i){
                double p=hash(53*i+6),v=.06+.78*hash(31*i+11);
                double x=50+8.6*p;
                b.pen([&](double f){
                    return beak(x+(.66+hash(i+42))*5.7*f,v+.085*std::sin(pi*f),s,0,.21);
                },5,.58+hash(i+36)*.31,C(i%3==0?0x934F2C:0xFFE9B2,.45*b.film),.39);
            }
            b.pen([&](double f){return beak(98.+19.*f,.38-.21*std::sin(pi*f),s,1,.07);},
                9,.89,C(0xF3823A,.79),.36);
            b.pen([&](double f){return beak(104.+12.*f,.067+.11*std::sin(pi*f),s,1,.08);},
                8,1.04,C(0x8B3825,.77),.34);
            for(int i=0;i<6;++i)b.nib(beak(98.+3.2*i,.11,s,1,.09),
                beak(101.+3.1*i,.32,s,1,.09),.69,.03,C(0x7C3529,.35*b.film),.49);
            b.pen([&](double u){return beak(64.+29.*u,.695+.105*std::sin(pi*u),s,0,.2);},
                12,.82,C(0x9E5C36,.66),.36);
            b.pen([&](double u){return beak(65.+25.*u,.699+.127*std::sin(pi*u),s,0,.26);},
                12,.94,C(0xFFE5A1,.74),.44);
        }
    }
    // An exposed, corrugated orbit, iris, the dark ring at the lens and
    // the small white reflection all ride on the actual cheek surface.
    void eye(int s)const{
        V e=a.eye(s);
        if(dot(s*a.skull.r,b.facing(e))<-.31)return;
        if(b.k<98){b.c.dot(e,.0072,C(lineDark),.16);return;}
        double nict=pulse(81.442,81.504,81.515,81.607,a.t);
        double gaze=a.search();
        auto rim=[&](double r,double rad){
            double x=std::cos(rad),y=std::sin(rad),f=smooth(.46,1.,r);
            double spread=1.+.22*f*sq(x)+.10*f*std::pow(std::max(-x,0.),3);
            double z= .49+2.94*sat(1.-r*r)+.74*bell(r,.814,.138);
            double dx=x*r*9.23*spread+(.72-.425*gaze)*(1.-f);
            double dy=y*r*8.97*(1-.18*f*sq(y))-.094*dx*f-.63*gaze*(1-f);
            return skin.cheek(13.+dx,10.+dy,s,z);
        };
        auto coloured=[&](double r,double angle){
            double x=std::cos(angle),y=std::sin(angle),k=sat(.58-.39*y+.15*x);
            double grain=std::sin(27*angle+1.2)+.5*std::sin(41*angle+.77);
            C q;
            if(r<=.331)q=mix(C(0x120F19),C(0x273542),.33+.32*y);
            else if(r<=.359)q=C(0x462F22);
            else if(r<=.595){
                q=mix(C(0x936235),C(0xFFF199),k);
                q=shade(q,12*grain-15*bell(r,.55,.035));}
            else if(r<=.684)q=mix(C(0x261C20),C(0x543020),k*.52);
            else if(r<=.94){
                q=mix(C(0x9A261C),C(0xF34425),sat(.09+1.21*k));
                q=shade(q,5*grain);
                if(r>.83)q=mix(q,C(0xFA8A43),.58*smooth(.38,.72,k));
            }
            else q=mix(C(0x52302D),C(0xA46443),k);
            if(r<.642){
                double membrane=smooth(1.33,.74,1.95-1.9*nict-x*r);
                q=mix(q,C(0xAAC1BF),membrane*.78);
            }
            return fix(q);
        };
        static constexpr double rings[]{0,.257,.329,.341,.358,.374,.475,.58,.61,.676,.701,.788,.888,.923,.955,1.};
        int n=b.k>430?50:27;
        Point strip[2][51];
        for(int j=0;j<int(std::size(rings));++j){
            double r=rings[j];auto prev=strip[(j+1)%2],next=strip[j%2];
            for(int i=0;i<=n;++i){
                double v=tau*i/n;
                next[i]={rim(r,v),coloured(r,v)};
                if(j&&i)b.tile(prev[i-1],prev[i],next[i],next[i-1],.36);
            }
        }
        // The white lid almost buries the upper rim. Leave a dry notch
        // in its middle, followed by two short damp cuts at the back.
        auto track=[&](double r,double a0,double a1,double w,C q,int n=15,double push=.55){
            b.pen([&](double f){return rim(r,mix(a0,a1,f));},n,w,q,push);};
        track(1.028,.06,3.04,1.84,C(0x3E3131,.91));
        track(1.176,.73,2.91,1.85,C(ivory,.92));
        track(1.17,3.44,5.88,1.05,C(0xBA8E77,.65));
        track(.923,3.44,5.23,.79,C(0xFFBC68,.94));
        track(.683,1.2,3.7,1.1,C(0x2F181B,.84));
        for(int i=0;i<23;++i){
            double v=1.7+i*.133+.093*dice(i+111),r=1.22+.28*hash(i+822);
            b.nib(rim(r,v),rim(r+.39*hash(i+714),v+.203*dice(i+61)),.7,.02,
                C(i%3?lineBlue:ivory,i%3?.37:.72),.39);
        }
        // A lean upper orbital ridge shields the iris. It belongs to the
        // head, so the eyebrow never turns with the movement of the eye.
        auto hood=[&](double u,double v){
            double x=curve(-5.,7.,20.7,32.,u);
            double y=curve(15.2,19.9,19.4,12.2,u)+v*(3.2+3.9*std::sin(pi*u));
            double lift=.47+(1.91+1.2*std::sin(pi*v))*std::sin(pi*u);
            return skin.cheek(x,y,s,lift);
        };
        for(int i=0;i<18;++i){
            double u=i/18.,v=(i+1)/18.;
            for(int j=0;j<3;++j){
                C lower(j==0?0x675348:0xFFF9E6,j==0?.64:j==1?.97:.60);
                C upper(0xFFF9E6,j==0?.79:j==1?.83:.0);
                auto shade=[&](C q,double x){return q.alpha(b.film*std::sin(pi*x));};
                b.c.quad(hood(u,j/3.),hood(v,j/3.),hood(v,(j+1)/3.),hood(u,(j+1)/3.),
                    shade(lower,u),shade(lower,v),shade(upper,v),shade(upper,u),.36);
            }
        }
        b.pen([&](double f){return hood(.12+.78*f,.018);},15,1.27,C(0x483A34,.69*b.film),.51,.1,.09);
        b.pen([&](double f){return hood(.02+.78*f,.527);},13,1.39,C(ivory,.95*b.film),.54,.04,.1);
        for(int i=0;i<23;++i){
            double u=hash(491*i+2),v=.35+.73*hash(89*i+61);
            b.nib(hood(u,v),skin.cheek(mix(-4.,31.,u)-5.6*hash(22*i+39),22.7+4.7*hash(i+16),s,.4),
                .51*hash(193*i+41),.06,C(i%2?0x537689:0xA08B68,.31*b.film),.55);
        }
        // The first spark runs around the curved cornea as the head
        // inclines. A little blue from the harbour stays below it.
        V h=norm(b.sun+b.facing(e));
        double x=.804*dot(h,a.skull.f)-.049,y=.833*dot(h,a.skull.u)+.036;
        double dr=std::min(.327,length2d(x,y)+.021),angle=std::atan2(y,x);
        double sparkle=smooth(.28,.99,dot(h,s*a.skull.r))*(1.-.71*nict);
        V p=rim(dr,angle);
        b.c.dot(p,.00115,C(0xFFFFEA,sparkle),.69);
        b.c.dot(rim(dr+.066,angle+.74),.00047,C(0xFFFCE5,.85*sparkle),.68);
        b.nib(rim(.243,4.16+.47*x),rim(.262,5.16+.36*x),.53,.23,C(0xA3C1CD,.61),.65);
    }
    void face()const{
        bill();
        eye(-1);eye(+1);
    }
};
}
