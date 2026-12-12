#pragma once
#include "rail.h"

namespace gazette::beat {
// Moving a radial frame by the shortest arc preserves the sleeve seam
// from a hanging arm, through a reach, to the hand raised to quiet them.
inline V carry(V from,V to,V p){
    V h=cross(from,to);double c=dot(from,to);
    return p+cross(h,p)+cross(h,cross(h,p))*(1./max(.000001,1.+c));
}
struct Member:Litho{
    const Hand& h;int i;double sign,bulk;
    V shoulder,elbow,wrist,upper,lower,outward,tangent;
    bool ledge;
    Member(const Litho& d,int k):Litho(d),h(o.hand[k]),i(k),sign(i?1.:-1.),
      bulk(!pg.roofDetail()? (wireless?1.09:call?.924:1.) : (wireless?1.123:call?.968:1.043)),shoulder(h.anchor),elbow(h.elbow),wrist(h.wrist),
      upper(norm(elbow-shoulder)),lower(norm(wrist-elbow)){
        V sl=norm(cross(o.A,o.B))*sign;
        outward=norm(carry(-o.B,upper,sl));
        tangent=norm(carry(-o.B,upper,norm(o.A)));
        ledge=sergeant&&i;
    }
    V clear(V p)const{return ledge?cope(p):p;}
    double skin(V p,V normal,double light=0.,double edge=1.)const{
        // One side of each small form belongs to the cut blue shadow,
        // the other to sunlight. A narrow line of reflected sky follows
        // the ulna. Never wash the fingers out to a single white mitten.
        V view=norm(eye-p);
        V k=norm(key*.831+view*.084-X*.103+Y*.116);
        double rim=dot(normal,view);
        double slant=dot(normal,k);
        double cool=sin(58.*dot(p-o.hip,lower)+.71+2.17*dot(o.A,normal));
        double depth=slant+light+.021*cool;
        if(ledge)depth-=.123*smooth(.095,.006,p.y-northRise);
        if(pg.shot==Reach||pg.shot==Return)depth-=.581*smooth(.449,-.461,normal.y);
        // Cool sky off the zinc flashing lights the underside of
        // his hand during the turn, just as the palm rolls into shade.
        if(sergeant&&!i&&pg.shot==Hush){
            double bounce=.281*smooth(.109,.837,rim)*smooth(.047,.789,-normal.y);
            double turn=pulse(48.283,48.524,48.648,48.839,t)
                        +pulse(51.004,51.296,51.487,51.828,t);
            double sky=.456*turn*smooth(.06,.947,rim)*(.819-.17*normal.y);
            depth=max(depth,-.47+bounce+.14*rim+.087*dot(o.F,normal)+sky);
        }
        if(wireless&&!i)depth+=.233*smooth(.32,-.47,normal.z)*smooth(49.14,50.03,t);
        double v=14.+64.*smooth(-.421,.007,depth);
        v+=39.*smooth(.145,.437,depth)+72.*smooth(.459,.758,depth);
        if(call)v=(!pg.roofDetail()?9.+.73*v:12.+.785*v)-.037*depth;
        v=mix(11.,v,smooth(-.041,.229*edge,rim));
        return clamp(v,9.,192.);
    }
};
struct Arm:Member {
    using Member::Member;
    struct Knit{double q,width,depth,off;};
    static constexpr Knit armhole[]={
        {-55.,12.,18.,-7.},{-49.,34.,35.,-4.},{-35.,58.,58.,-.5},
        {-18.,69.,73.,4.},{5.,76.,80.,5.},{25.,79.,82.,2.5},
        {55.,79.,83.,1.},{89.,76.,81.,1.},{126.,74.,76.,-.3},
        {153.,73.,76.,.0},{171.,71.,73.,.0},{187.,69.,73.,.0},
        {192.,72.,76.,.0},{201.,73.,76.,.0},{210.,72.,74.,.0},
        {218.,70.,74.,.0},{219.,62.,64.,.0}
    };
    Knit measures(double q)const{
        int k=0;while(k<int(std::size(armhole))-2&&armhole[k+1].q<q)++k;
        auto a=armhole[k],b=armhole[k+1];double t=sat((q-a.q)/(b.q-a.q));
        return {q,mix(a.width,b.width,t),mix(a.depth,b.depth,t),mix(a.off,b.off,t)};
    }
    V cuff(double r,double q,double lift=0.)const{
        auto l=measures(q);
        double a=cos(r),b=sin(r);
        double w=(2.47*sin(5.*r+.005*q)+2.7*cos(8.*r-.017*q)+1.93*sin(11.*r+.0017*q))*(.53+.47*smooth(50.,139.,q));
        double arc=3.7*a+3.61*b+1.04*cos(9.*r);
        double hitch=(!pg.roofDetail())?0.:smooth(.82,-.15,dot(upper,lower))*smooth(103.,206.,q);
        V p=shoulder+upper*((q+arc*smooth(93.,186.,q)-hitch*(9.7+3.1*a))*.001*o.scale);
        p+=outward*((l.off+a*(l.width*bulk+lift+w))*.001);
        p+=tangent*(b*(l.depth*bulk+lift+w)*.001);
        return clear(p);
    }
    void sleeve()const{
        auto N=int(std::size(armhole));
        turn([&](int j,double r){
            double q=armhole[j].q;
            V n=norm(outward*cos(r)+tangent*sin(r)+upper*(.1-.977*smooth(21.,-54.,q)));
            V p=cuff(r,q);
            double pitch=dot(n,key),alt=dot(n,Y);
            double fold=sin(5.3*r+.0063*q)+.74*cos(8.*r-.016*q);
            double measure=.021+.69*pitch+.262*alt+.046*fold+.15*dot(n,norm(eye-p));
            double t=14.+65.*smooth(-.577,.011,measure)+33.*smooth(.43,.901,measure);
            if(j==11)t-=17.;
            if(j==16)t=10.;
            if(j>12&&j<16)t+=9.;
            if(call)t+=14.;
            return Daub{p,grey(t)};
        },far?12:34,N-1,far?0.:1.29,true);
        if(far)return;
        for(double z:{191.5,214.})trace([&](double ang){return cuff(ang,z,1.24);},-pi,pi,.00243,.00229,K,.57,39);
        trace([&](double ang){return cuff(ang,209.,1.42);},-.67,1.74,.00219,.00028,T,.66,23);
        for(int j:{-1,1}){
            double slit=1.24*j;
            trace([&](double d){return cuff(slit+.13*cos(.015*d),d,1.83);},23.,179.,.00187,.00028,K,.71);
            for(int k=0;k<3;k++){
                double a=(.57+.133*k)*j;
                V w=cuff(a,172.+5.*k,1.42),u=cuff(a+.171*j,147.-5.*k,1.84),v=cuff(a+.37*j,119.-9.*k,1.29);
                wedge(w,u,v,.00054,k==1?.00356:.00167,.00031,k==0?T:K,.47,8);
            }
        }
        // Canted cloth patch and the sergeant's three stitched chevrons.
        // Their plane travels with the deltoid, not with the camera.
        auto pass=[&](double x,double y){return cuff(x/80.+.092,81.+y,2.66);};
        auto patch=[&](double t,double drop){
            return pass(t*42.,drop+10.*t*t-4.84*cos(1.37*t));
        };
        for(int j=0;j<18;j++){
            double a=(j-9)/9.,b=(j-8)/9.;
            auto dot=[&](double x,double y){return pass(x*42.,y);};
            auto roof=[&](double x){return -39.+10.*pow(abs(x),1.51);};
            auto low=[&](double x){return 50.-29.*pow(abs(x),1.61);};
            quad(dot(a,roof(a)),dot(b,roof(b)),dot(b,low(b)),dot(a,low(a)),K,.68);
            ribbon(dot(a,roof(a)+3.1),dot(b,roof(b)+3.1),.00243,.00243,T,.82);
            ribbon(dot(a,low(a)-3.4),dot(b,low(b)-3.4),.00288,.00288,T,.82);
        }
        for(int j:{-1,1})ribbon(pass(39.*j,-25.),pass(39.*j,20.),.00231,.00226,T,.92);
        for(int j:{-1,1}){
            quad(pass(2.*j,-18.3),pass(12.*j,-18.3),pass(12.*j,12.2),pass(2.*j,12.2),T,.98);
            ribbon(pass(j*9.,-14.1),pass(j*9.,8.),.00292,.00171,K,1.16);
            ribbon(pass(j*25.,12.7),pass(0.,23.8),.00311,.00383,W,1.02);
        }
        if(sergeant)for(int passInk=0;passInk<2;passInk++)for(int j:{-1,1})for(int k=0;k<3;k++){
            double h=65.+12.1*k;
            for(int s=0;s<7;s++){
                auto stripe=[&](double u,double v){
                    return cuff(u*j*44./80.+.092,81.+h-20.34*u+v,passInk?5.3:3.6);
                };
                double a=s/7.,b=(s+1.)/7.,w=passInk?2.89:6.78;
                quad(stripe(a,-w),stripe(b,-w),stripe(b,w),stripe(a,w),passInk?W:K,passInk?.76:.45);
            }
        }
    }
    void skinArm()const{
        V edge=norm(cross(upper,lower));
        V flow=norm(cross(upper,edge)),arc=norm(cross(lower,edge));
        V line=norm(h.tip-wrist);
        V dorsal=plane(h.up,line),radial=norm(cross(line,dorsal))*(-sign);
        const double size=o.scale*(wireless?1.034:call?.978:1.);
        const double press=ledge?pressed(o,pg):0.;
        struct Bone{double y,bend,left,top,bump,ao;};
        constexpr Bone radius[]={
            {-152.,0.,54.,57.,-.5,-.23},{-121.,0.,53.,56.,-.3,-.23},{-102.,0.,53.,56.,-1.,-.14},
            {-81.,.0,52.,55.,-3.,-.08},{-59.,.0,50.,52.,-.5,.0},{-38.,.09,45.,45.,.0,.0},
            {-23.,.29,44.,41.,1.,-.061},{-11.,.38,45.,40.,3.,-.103},
            {0.,.5,44.5,40.,4.,-.07},{10.,.63,44.,41.,3.7,-.04},
            {21.,.78,45.,43.,3.,0.},{39.,.96,48.,46.,1.,0.},
            {58.,1.,48.7,47.,.4,.0},{76.,1.,48.,46.,.2,.054},
            {102.,1.,44.4,44.,-.7,.067},{130.,1.,40.,42.,-2.,.0},
            {163.,1.,36.5,38.,-2.,.0},{194.,1.,34.5,33.,-2.,.0},
            {220.,1.,31.5,29.,-1.,.03},{241.,1.,30.,26.,.0,-.01},
            {260.,1.,31.,25.,.5,.0},{273.,1.,31.5,24.,.5,.0},
            {285.,1.,31.3,24.,.0,.0},{293.5,1.,30.43,23.,.0,.0},{298.,1.,28.,20.,.0,.0}
        };
        constexpr int n=std::size(radius);
        auto atJoint=[&](Bone m,double angle,double dr=0.){
            V axis=norm(mix(upper,lower,m.bend));
            V spur=norm(cross(axis,edge));
            double a=sin(angle),b=cos(angle);
            V p=elbow+(m.y<0?upper:lower)*(m.y*.001*o.scale);
            // Roll over the point of the elbow, keeping a tight inside
            // crease. A straight miter reads as two tubes cut at 45 degrees.
            double corner=(!pg.roofDetail())?0.:fall(m.y/32.)*smooth(.828,-.11,dot(upper,lower));
            p+=(lower-upper)*(.0057*corner);
            V R=edge*((m.left+1.72*corner)*bulk*.001),Q=spur*((m.top+1.26*corner)*bulk*.001);
            V normal=norm(edge*a+spur*b);
            double k=smooth(219.,306.,m.y);
            if(k>0.){
                // Centre the carpus on the wrist joint. As the forearm
                // turns into the hand each cross section is measured in
                // the final palm frame, then laid in the curving elbow-to-
                // wrist frame. The styloids sit just behind the crease.
                double roll=smooth(241.,298.,m.y);
                V dir=norm(mix(lower,line,roll)),full=carry(lower,line,normal);
                V shape=carry(lower,dir,normal);
                double x=dot(full,radial),z=dot(full,dorsal);
                double unit=size;
                double slender=smooth(292.,305.,m.y);
                double radius=unit/sqrt(sq(x/.0311)+sq(z/.0211)+1.);
                radius*=1.-.096*slender;
                double flex=.001*(m.y-293.)*o.scale;
                if(m.y>251.)p+=((line-lower)*flex)*(m.y>=293.?1.:.81*smooth(251.,297.,m.y));
                V disc=mix(R*a+Q*b,shape*radius,k);
                p+=disc;
                if(m.y>269.){
                    double tuck=m.y>294.?.868:1.;
                    V base=radial*(.0309*power(x,.812))+dorsal*(.0208*power(z,.778));
                    V meet=wrist+(line*((m.y-293.)*.001)-dorsal*(.0003+.0011*press)+base*tuck)*size;
                    p=mix(p,meet,smooth(270.,293.5,m.y));
                }
            }else p+=R*a+Q*b;
            // At the point of the elbow the outside folds around the
            // olecranon. The inside bends more sharply beneath the line
            // of the biceps. The two sides keep different radii.
            if(abs(m.y)<57.){
                double angle=smooth(.874,-.372,dot(upper,lower));
                double along=fall(m.y/27.)*smooth(57.,39.,abs(m.y));
                double side=smooth(.01,.94,b);
                double spot=smooth(.62,.08,abs(a-.228))*fall((m.y+6.)/21.);
                p+=spur*((.00298*side*along+.00117*spot)*angle);
                p-=(m.y<0.?upper:lower)*(.00046*m.y*angle*along*side);
                p+=edge*(.00165*a*along);
            }
            double bulge=2.17*fall((a-.36)/.56)*fall((m.y-91.)/47.)-1.48*fall((m.y-38.)/14.)*fall((a+.54)/.44);
            p+=spur*(.001*m.bump)+normal*((dr+bulge)*.001);
            return clear(p);
        };
        turn([&](int j,double r){
            Bone m=radius[j];
            V p=atJoint(m,r);
            V normal=norm(edge*sin(r)+norm(mix(flow,arc,m.bend))*cos(r));
            double groove=-.366*fall((sin(r)+.23)/.267)*fall((m.y-122.)/58.);
            groove-=.298*fall((cos(r)+.224)/.243)*fall((m.y-63.)/78.);
            groove-=.109*fall((m.y-205.)/59.);
            groove-=.178*fall((m.y-12.)/12.)*smooth(-.45,-.919,cos(r));
            groove+=.112*fall((m.y+9.)/26.)*smooth(.41,.933,cos(r));
            // Take the soft light off the inside of the open palm back
            // across the paired tendons so they share one cut of paper.
            double light=m.ao+groove,outline=1.;
            if(m.y>221.){
                double roll=smooth(227.,293.,m.y);
                V handN=carry(lower,line,normal);
                double value=-.073+.137*press;
                if(wireless&&!i)value+=.087;
                if(sergeant&&!i&&pg.shot==Beckon)value+=.623*smooth(.21,.79,-dot(handN,dorsal));
                normal=norm(mix(normal,handN,roll));
                light=mix(light,value,roll);
                outline=1.+.12*roll;
            }
            double colour=skin(p,normal,light,outline);
            return Daub{p,grey(colour)};
        },far?12:34,n-1,far?.0:1.34,true);
        if(far)return;
        auto crease=[&](int a,int b,double r,double q,double thick,C color){
            for(int j=a;j<b;j++){
                double u=(j-a)/double(b-a);
                double v=(j+1-a)/double(b-a);
                V x=atJoint(radius[j],mix(r,q,u),.69),y=atJoint(radius[j+1],mix(r,q,v),.71);
                double wa=thick*pow(max(0.,sin(pi*u)),.67),wb=thick*pow(max(0.,sin(pi*v)),.67);
                ribbon(x,y,max(wa,.00016),max(wb,.00016),color,.67);
            }
        };
        crease(6,10,2.3,3.73,.00273,K);
        crease(8,13,2.45,3.51,.00152,B);
        crease(7,15,1.21,1.44,.00215,B);
        crease(8,15,1.54,1.903,.0024,W);
        crease(12,19,-1.01,-1.303,.00138,B);
        crease(14,21,-.529,-.242,.00158,B);
        crease(17,21,.123,.73,.0012,K);
    }
    void draw()const{sleeve();skinArm();}
};
}
