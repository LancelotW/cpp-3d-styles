#pragma once
#include "study.h"

// The plane of the pupils is zero, all measurements here are in millimetres.
// The head is a closed stack of sections. Brow, ala, hollow of the cheek,
// planes beside the mouth and chin are cut into the same continuous surface.
namespace gazette::beat {
struct Head: Litho {
    Intent a;
    Basis b;
    double broad,deep,stretch,life;
    explicit Head(const Litho& d):Litho(d),a(o,pg,id),b(o.head),broad(wireless?1.081:(call?.964:1.)),deep(wireless?.971:1.),stretch(call?1.038:(wireless?.965:1.)),life(.92+.12*sin(3.49*t)){}
    struct Template{double y,breadth,forward,aft;};
    static constexpr Template form[]={
        {-114.,4.,62.,51.},{-112.9,17.7,73.,35.},{-110.,27.3,80.,21.},{-105.,36.1,85.4,7.},
        {-97.,43.5,87.,-14.},{-87.,53.5,83.,-32.},{-78.,59.5,84.,-44.},
        {-69.,62.,86.5,-58.},{-56.,63.5,87.,-68.},{-43.,66.,87.5,-77.},
        {-28.,70.,85.5,-87.},{-14.,73.,82.,-95.},{-3.,73.,81.,-101.},
        { 12.,74.,85.,-105.},{27.,75.,87.,-106.},{44.,76.,86.,-104.},
        {62.,76.,82.,-99.},{80.,70.,74.,-90.},{99.,57.,59.,-73.},
        {114.,36.,34.,-49.},{121.,17.,13.,-29.},{123.,1.,-4.,-8.}
    };
    Template skull(double y)const{
        constexpr int n=std::size(form);int k=0;while(k+2<n&&form[k+1].y<y)k++;
        auto l=form[max(0,k-1)],r=form[k],s=form[k+1],h=form[min(k+2,n-1)];
        double u=sat((y-r.y)/(s.y-r.y));
        auto blend=[&](auto v){return cubicNum(l.*v,r.*v,s.*v,h.*v,u);};
        double width=blend(&Template::breadth);
        width*=1.+(wireless?.116:call?-.081:.012)*fall((y+73.)/24.);
        double front=blend(&Template::forward);
        if(wireless)width+=4.4*fall((y+94.)/19.);
        front+=1.34*fall((y+63.)/15.);
        front+=(sergeant?2.:call?4.5:-.5)*fall((y+91.)/28.);
        return {y,width,front,blend(&Template::aft)};
    }
    static double ridge(double y){
        constexpr double r[][2]={{-53,0},{-47,1.73},{-43,5.8},{-40,11.87},{-38,18.8},{-35,24.13},{-31,26.78},{-28,26.12},{-17,21.78},{-7,15.3},{2,9.64},{13,4.62},{23,1.66},{33,0.}};
        int j=0,n=int(std::size(r));while(j<n-2&&r[j+1][0]<y)j++;
        return cubicNum(r[max(0,j-1)][1],r[j][1],r[j+1][1],r[min(j+2,n-1)][1],sat((y-r[j][0])/(r[j+1][0]-r[j][0])));
    }
    double offset(double y)const{return 1.05*sin(.019*y-.123)+.57*cos(.051*y);}
    double lip(double x)const{
        double q=x/29.,r=q*q;
        return -63.2-1.87*r+.805*q-.93*fall((x-.9)/4.)+.83*fall((abs(x)-6.5)/4.7)+a.happy*(7.3*r-1.53*q+.44)-a.listen*1.46*q;
    }
    double carve(double x,double y)const{
        double ax=abs(x),s=x>0?1.:-1.,lens=ax-(32.3-s*.75),z=0;
        // One temple sits a fraction lower, the near cheek rides higher.
        z-=8.3*lake(lens/21.,(y-.81*s)/12.7);
        z+=6.5*lake((lens+3.5)/23.,(y-15.6-.121*lens-s*1.22)/8.44);
        z-=3.15*lake((ax-62.)/8.3,(y-8.)/20.);
        z+=8.4*lake((ax-42.6)/22.,(y+20.7+.046*lens-.8*s)/17.4);
        z-=(wireless?1.5:5.8)*lake((ax-50.)/13.,(y+54.)/21.);
        z+=2.9*lake((ax-56.)/13.,(y+70)/18.);
        z+=3.*lake((ax-7.)/8.,(y+99.)/11.);
        z-=1.53*lake((x-.2)/3.7,(y+99.)/8.4);
        double root=11.11+3.61*fall((y+32.)/10.)+2.49*fall((y-21.)/13.);
        double nose=1.+.83*sin(.072*y),x0=(x-nose)/(root*(call?1.29:1.));
        z+=ridge(y)*(sergeant?.982:wireless?.842:.771)*fall(x0*1.13);
        z+=(call?10.:8.6)*lake((ax-(call?17.5:14.8))/(call?8.1:6.6),(y+35.4+.49*s)/6.9);
        z-=1.56*lake((ax-23.6)/3.6,(y+39.4)/6.1);
        double mouth=y-lip(x);
        double height=call?1.29:1.;
        z+=1.7*lake((ax-4.8)/3.47,(y+52.)/6.1);
        z+=height*(4.93*lake(x/21.,(mouth-3.26)/3.04)+6.16*lake(x/19.,(mouth+4.11)/4.37));
        z-=2.65*lake((ax-29.6)/4.3,(mouth+1.2)/5.7);
        z-=3.47*lake((ax-(21.2-.419*(y+40.)))/3.9,(y+52.5)/16.);
        z-=3.74*lake(x/22.,(mouth+13.7)/4.4);
        return z;
    }
    double deform(double x,double y,double sn,double cs,const Template& g)const{
        double pct=.5+.5*(cs>0?power(cs,.84+.08*smooth(-50.,10.,y)):cs);
        double z=mix(g.aft,g.forward,pct);
        if(cs>.004)z+=carve(x,y)*smooth(.019,.57,cs);
        return z;
    }
    V local(double x,double y,double z)const{
        double drop=smooth(-54.,-76.,y)*smooth(-58.,32.,z);
        return b.p(x*.001*broad,(stretch*y-a.jaw*drop)*.001,(z*deep-.21*a.jaw*drop)*.001);
    }
    V surface(double x,double y,double dz=.32)const{
        auto g=skull(y);double u=clamp((x-offset(y))/g.breadth,-.99999,.99999);
        return local(x,y,deform(x,y,u,sqrt(1-u*u),g)+dz);
    }
    V polar(double ang,double y,double out=0.)const{
        auto g=skull(y);double sn=sin(ang),cs=cos(ang),x=g.breadth*sn+offset(y);
        return local(x+sn*out,y,deform(x,y,sn,cs,g)+cs*out);
    }
    // A single daylight cheek, a narrow cut under the nose, a shadow
    // under the peak. Darker planes continue around the side of the skull.
    double value(double x,double y,double r)const{
        double ax=abs(x),behind=abs(r),s=x>0?1.:-1.;
        double rim=1.12-.12*s+.25*fall((y+20.)/15.)-.068*fall((y+54.)/17.);
        double shelf=10.43+.143*x-.067*ax-1.73*sin(.053*x+.51)-1.6*s+1.3*a.lift;
        double v=call?94.:183.;
        double angle=.873-.109*s+.177*fall((y+20.2+3.*s)/14.)-.19*fall((y+56.3)/19.5)+.152*fall((y+91.)/9.);
        double relief=behind-angle;
        if(!call){
            v-=49.*smooth(-.12,.025,relief)+55.*smooth(.036,.096,relief);
            v-=15.*smooth(.135,.22,relief);
            v-=54.*smooth(1.51-.14*s,1.68-.14*s,behind);
            double cheek=1.-smooth(.08,.62,x*.026-1.2);
            double side=1.-smooth(.0,1.,abs(y+53+.27*x)/17.);
            v-=11.*side*cheek;
        }else{
            v+=81.*lake((x+20.)/30.,(y+21.7+.44*(x+20.))/16.87)+30.*lake((x-42.)/24.,(y+17.-.21*(x-37.))/11.41);
            v+=31.*lake((x+18.)/23.,(y+91.-.172*x)/7.94);
            v-=81.*smooth(.47,1.27,behind);
        }

        if(behind<1.57){

            double shade=smooth(shelf-.9,shelf+2.3,y);
            shade=max(shade,.68*lake((ax-32.)/20.,(y-2.8-.118*(ax-32.))/10.));
            v=mix(v,75.-11.*s-18.*smooth(28.,50.,ax),shade);
            if(y>20.)v-=45.*smooth(20.,23.,y);
            if(ax<24.){
                double from=y+40.+4.*smooth(4.,18.,ax);
                double wing=smooth(21.,9.,ax)*smooth(-6.,-.1,from)*smooth(5.,.7,from);
                v-=91.*wing;
                double shadow=smooth(1.,7.,x)*smooth(19.,11.,x)*smooth(14.,2.,y)*smooth(-36.,-28.,y);
                v-=73.*shadow;
                if(call)v+=83.*lake((x+3.)/5.,(y+23.)/19.);
            }
            double chin=y+80.-.0071*x*x;
            v-=58.*lake(x/21.,chin/3.9);
            if(ax>26.)v-=13.*lake((ax-34)/8.,(y+62)/14.);
        }
        double low=-109.3+19.5*smooth(.14,1.1,behind)+19.*smooth(1.,1.43,behind);
        v=mix(v,19.,smooth(low+4.,low-1.,y));
        return clamp(v,10.,197.);
    }
    void block()const{
        int n=far?26:(call?84:120);
        static constexpr double y[]={
            -114,-113,-111.5,-109,-106,-103,-100,-97,-93,-89,-85,-82,-79,-76,-74,-72,
            -70,-68,-66,-64,-62,-60,-58,-56,-54,-52,-50,-48,-46,-44,-42,-40,-39,-38,-37,-35,
            -33,-31,-29,-26,-23,-20,-17,-15,-13,-11,-9,-7,-5,-3,-1,1,3,5,7,9,11,13,15,17,20,22,25,29,33,39,46,55,67,80,99,114,123};
        int high=int(std::size(y))-1,rows=far?18:high;
        turn([&](int i,double z){
            double r=z-.53*sin(z);if(r>pi)r-=tau;
            double q=y[(i*high+rows/2)/rows];
            auto g=skull(q);double sn=sin(r),cs=cos(r),x=g.breadth*sn+offset(q);
            V p=local(x,q,deform(x,q,sn,cs,g));
            return Daub{p,grey(value(x,q,r))};
        },n,rows,far?.0:1.4,true);
    }
    void eyeCut(int sign)const;
    void expression()const;
    void earAndHair(int sgn)const;
    void back()const;
    void cap()const;
    void print()const{
        if(!alive(o.face,.394))return;
        block();back();
        if(!far){
            earAndHair(-1);earAndHair(1);
            eyeCut(-1);eyeCut(1);expression();
        }
        cap();
    }
};
}
#include "regard.h"
#include "cap.h"
