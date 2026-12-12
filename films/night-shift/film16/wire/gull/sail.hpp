#pragma once
#include "rig.hpp"
namespace wire::gull {
struct Wing {
    const Brush& b;
    WingRig r;
    int side;
    explicit Wing(const Brush& B,int s):b(B),r(b.a,s),side(s){}

    C colour(int j,double frac,double u,V n,int face)const{
        // The cap is pearl, the primaries almost black, the tips of the
        // secondaries joined in a long white reserve. Two white mirrors
        // interrupt the last two dark feathers. Seen from below, even
        // the dark parts transmit the colour of the sunrise.
        bool upper=face>0;
        double l=dot(n,b.sun),top=upper?1.:.06;
        double light=sat(.33+.39*l+.36*n.y);
        double s=j+frac,p=s-WingRig::primaries;
        double outer=smooth(2.,10.,p);
        double seam=std::pow(std::abs(2*frac-1.),3.8)*smooth(.36,.86,u);
        double edge=pulse(.0,.2,.6,.9,u);
        double shadeArm=.21*pulse(-2,1,2.3,5.1,s)*smooth(.68,.19,u);
        double turn=smooth(.09,.38,u);
        double grey=top*mix(.86,1.,turn);
        double band=smooth(.807+outer*.127,.847+outer*.127,u-.021*std::cos(frac*5.38+.71)-.013*std::sin(3.76*j));
        grey=mix(grey,.018,band);
        double backlight=sat(-l+.09)*smooth(.48,.95,u);
        double dry=.045*edge+.064*seam+.032*smooth(.46,.26,frac)*turn;
        C base=b.down(n,grey,dry+shadeArm,.17*backlight);
        C rim=mix(C(0xB9C5C8),C(0xFFF9DE),sat(.38+light+.28*backlight));
        base=mix(base,rim,band*.84);
        base=mix(base,C(0xFFEDC9),.43*backlight);
        // A warm line at the windward edge, a second reserve along
        // the trailing comb. The light scatters through the thin vanes.
        double rimLight=(1.-smooth(.001,.067,u))*(.19+.81*smooth(-.34,.74,l));
        base=mix(base,C(0xFFF1CA),.82*rimLight);
        base=mix(base,C(0xFFE3A9),.25*smooth(.92,.993,u)*sat(.65+l)*band);
        base=shade(base,4.1*std::sin(1.73*s-7.2*u)+3.4*std::sin(.83*s+3.2*u)
                      +6.*dice(j+2135)*smooth(.32,.74,u));
        if(j>=19){
            double white=smooth(.835,.962,u+.016*std::cos(2*pi*frac));
            static constexpr double mark[]{.884,.809,.713,.629,.499,.316,.17};
            double cut=mark[j-19]+(.18-.013*(j-19))*(.52-frac)
                       +.073*std::sin(pi*frac)+.064*sq(1.-frac);
            double black=smooth(cut-.025,cut+.018,u);
            if(j==19)black*=.47;
            double tip=smooth(.95-.027*outer,.982-.012*outer,u+.017*std::sin(pi*frac));
            black*=1.-tip;
            if(j>=24){
                double x0=j==25?.817:.852;
                double size=j==25?.066:.038;
                double sig=length2d((u-x0+.036*(frac-.5))/size,(frac-.51)/(j==25?.74:.51));
                double mirror=smooth(1.14,.81,sig);
                black*=1-mirror;white=std::max(white,mirror);
            }
            double shine=sat(.23+.22*l+.35*n.y+.13*(1.-frac)+.095*std::sin(8.71*u-2.9*s));
            C ink=mix(C(0x182333),C(0x4D5662),shine);
            if(!upper)ink=mix(ink,C(0x8C7E73),.39+.21*backlight);
            ink=mix(ink,C(0x151F29),seam*.51);
            base=mix(base,rim,white*.92);
            base=mix(base,ink,black);
        }
        return fix(base);
    }
    void airfoil(int face)const{
        // denser sampling at the rolled front edge and cut end of each
        // vane. Adjacent feathers retain a common seam right to the cut.
        static constexpr double full[]{0,.003,.012,.03,.058,.105,.17,.23,.287,.34,.395,.45,
            .512,.57,.624,.69,.739,.772,.798,.819,.839,.86,.882,.9,.921,.939,.955,.968,.98,.99,.997,1};
        static constexpr double half[]{0,.015,.073,.17,.31,.46,.59,.72,.795,.84,.89,.934,.964,.991,1};
        static constexpr double far[]{0,.09,.3,.58,.795,.879,.953,1};
        const double* w=b.k<66?far:b.k<265?half:full;
        int m=b.k<66?int(std::size(far)):b.k<265?int(std::size(half)):int(std::size(full));
        int n=b.k<66?2:b.k<265?3:6;
        Point grid[32][7]{};
        for(int j=0;j<WingRig::count;++j){
            for(int k=0;k<m;++k)for(int i=0;i<=n;++i)
                grid[k][i].p=r.point(j,i/double(n),w[k],face);
            for(int k=0;k<m;++k){
                for(int i=0;i<=n;++i){
                    int a=std::min(k,m-2);
                    V ds=grid[a][std::min(n,i+1)].p-grid[a][std::max(0,i-1)].p;
                    V du=grid[std::min(m-1,k+1)][i].p-grid[std::max(0,k-1)][i].p;
                    V normal=norm(cross(du,ds))*double(face*side);
                    grid[k][i].c=b.cast(colour(j,i/double(n),w[k],normal,face),grid[k][i].p,normal);
                    if(i&&k)b.tile(grid[k-1][i-1],grid[k][i-1],grid[k][i],grid[k-1][i]);
                }
            }
            // Close the rolled edges of the two vanes at each free cut.
            // Without this return the fan would show a hair of sky through
            // its rim when the arm is high and we see it from behind.
            if(face>0)for(int i : {0,n}){
                for(int k=1;k<m;++k){
                    if(w[k]<.82&&j>0)continue;
                    double f=i/double(n);
                    V v=r.point(j,f,w[k-1],-1),q=r.point(j,f,w[k],-1);
                    Point a=grid[k-1][i],d=grid[k][i];
                    b.c.quad(a.p,d.p,q,v,a.c,d.c,d.c*.87,a.c*.87,.02);
                }
            }
        }
    }
    void ribs(int face)const{
        if(b.k<43)return;
        for(int j=0;j<WingRig::count;++j){
            double primary=smooth(14,24,j);
            double v0=.38-.12*primary;
            auto pen=[&](double eta,double u0,double u1,double width,C q,int n,double z=.22,double offset=.05){
                auto fn=[&](double v){return r.point(j,eta,mix(u0,u1,v),face,offset);};
                b.pen(fn,n,width,q,z);
            };
            double alpha=b.fine*(.55+.31*primary);
            pen(.002,v0,.994,.92+.19*primary,C(0x233C4F,alpha),12,.25);
            pen(.045,.44,.987,.66,C(paper,alpha*.66),11,.23);
            pen(.48,.42,.976,.9+.3*primary,C(0x3F4D57,alpha*.72),12,.27);
            pen(.515,.42,.944,.75,C(0xFFF6DE,alpha*.90),10,.28);
            if(j>17)pen(.81,.55,.985,.63,C(lineDark,alpha*.68),13,.30);
            pen(.949,.59,.984,.65,C(0xFFF8DF,alpha*.50),11,.28);
            if(b.k>139){
                int count=j>16?9:6;
                for(int i=0;i<count;++i){
                    int seed=i*181+j*593+(face+2)*791+side*119;
                    double u=.51+.416*hash(seed+71);
                    int sign=hash(seed+37)>.48?1:-1;
                    double end=.49+sign*mix(.31,.51,hash(seed+42));
                    auto feather=[&](double p){
                        return r.point(j,mix(.49,end,p),u+(.047+.009*std::sin(4.3*j))*(p+.3*p*p),face,.065);
                    };
                    double value=b.film*mix(.13,.52,hash(seed+47));
                    b.pen(feather,4,.54,C(hash(seed+79)>.59?ivory:lineDark,value),.27);
                }
            }
        }
    }
    // Fine, paired knife marks appear in the blue-black tips. Most are
    // left uninked, especially beneath the wing where the light gets in.
    void comb(int face)const{
        if(b.close<.02)return;
        for(int j=16;j<26;++j){
            double power=smooth(15.,24.,j)*b.close;
            for(int i=0;i<34;++i){
                int seed=66373+side*389+j*1693+i*83+face*293;
                double u=.421+.514*hash(seed+9);
                double v=.43+.147*hash(seed+72);
                bool dark=hash(seed+21)<.49;
                double tip=hash(seed+22)<.63?.015:.975;
                double range=(.071+.026*dice(seed+133))*(1.-.55*smooth(.79,.96,u));
                auto point=[&](double f,double d){
                    double q=mix(v,tip,f);
                    return r.point(j,q,u+range*(.65*f+.35*f*f)+d,face,.11);
                };
                double opacity=(.15+.29*hash(seed+84))*power;
                C ink(dark?0x091520:0xD1DBD5,opacity);
                b.pen([&](double f){return point(f,.0);},4,.47+.28*hash(seed+17),ink,.49,.13,.05);
                if(i%3==0)b.pen([&](double f){return point(.14+.86*f,.007);},4,.46,ink.alpha(.73),.47);
            }
            // A few small nicks interrupt the white terminal paint.
            for(int i=0;i<4;++i){
                int seed=j*617+i*947+side*17;
                double off=.17+.059*dice(seed),te=.94+.053*hash(seed+83);
                b.pen([&](double f){return r.point(j,.88-(.41+.21*dice(seed+4))*f,
                    te-off*.12*(1.-f),face,.14);},4,.88,C(0x2E3741,.31*power),.43);
            }
        }
    }
    void edge(int face)const{
        double t=b.fine;
        if(t<.01)return;
        for(int j=0;j<WingRig::count;++j){
            auto lead=[&](double f){return r.point(j,f,0.,face);};
            // The arm is lost softly in the shoulder. A stronger
            // treble line takes over at the wrist and outer primaries.
            double pressure=.17+.61*smooth(4.,18.,j);
            b.pen(lead,4,.84+.16*dice(511+side*31+j),C(lineDark,t*pressure),.28,.75,.81);
            auto cut=[&](double f){return f<.5?r.point(j,0,mix(.933,1.,2*f),face):r.point(j,1.,mix(1.,.931,2*f-1.),face);};
            b.pen(cut,8,.85,C(lineBlue,t*.82),.29,.02,.27);
        }
        b.pen([&](double f){return r.point(WingRig::count-1,1.,f,face);},26,1.03,C(lineDark,.91*t),.27,.57,.23);
    }
    void volume()const{airfoil(+1);airfoil(-1);}
    void draw()const{
        volume();
        for(int f:{-1,1}){ribs(f);comb(f);edge(f);}
    }
};
}
