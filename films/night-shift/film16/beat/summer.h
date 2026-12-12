#pragma once
#include "arm.h"
namespace gazette::beat {
// August on the roof. Poplin hangs from the yoke, with the lower folds
// gathered in a heavy Sam Browne belt. The collar turns with the neck.
struct Shirt:Litho{
    V D,U,S,change;
    double width,weight,height,slant;
    Shirt(const Litho& l):Litho(l){
        D=norm(o.A);U=norm(o.B);S=norm(cross(D,U));
        change=o.neck-o.hip-U*.576;
        width=wireless?1.11:call?.956:1.;
        weight=wireless?1.21:call?.90:1.;
        height=len(o.neck-o.hip);slant=dot(o.hand[1].anchor-o.hand[0].anchor,U)*.5;
    }
    struct Fit{double y,radius,thick,fore;};
    static constexpr Fit paperPattern[]={
        {-70,151,111,0},{-38,167,125,-6},{-12,171,126,-5},{27,167,118,-2},
        {74,158,112,3},{88,156,112,4},{100,162,121,4},{108,167,127,3},
        {119,170,127,5},{128,167,124,6},{141,169,126,7},{175,164,124,8},
        {216,160,119,4},{261,157,118,1},{317,167,120,-3},{362,182,124,-3},
        {406,189,129,-3},{449,194,129,-1},{481,200,120,-4},
        {507,203,109,-5},{534,202,102,-7},{549,195,94,-7},{560,177,89,-8},
        {572,149,83,-9},{584,108,78,-9},{593,83,73,-7},{604,72,67,-6}
    };
    Fit cutting(double y)const{
        int j=0,m=int(std::size(paperPattern));while(j+2<m&&y>paperPattern[j+1].y)j++;
        auto a=paperPattern[j],b=paperPattern[j+1];
        double u=sat((y-a.y)/(b.y-a.y));
        double x=mix(a.radius,b.radius,u)*(1.+(width-1.)*(1.-.53*smooth(416.,573.,y)));
        double z=mix(a.thick,b.thick,u)*(1.+(weight-1.)*(1.-.81*smooth(213.,593.,y)));
        double d=mix(a.fore,b.fore,u)+(wireless?18.:2.)*fall((y-216.)/108.);
        return {y,x,z,d};
    }
    V centre(double y)const{
        double k=y/576.;
        return o.hip+U*(y*.001)+change*(k<0.?0.:smooth(.08,1.,k));
    }
    V ring(double r,double y,double extra=0.)const{
        auto g=cutting(y);
        double x=sin(r),z=cos(r),q=sin(r*6.3+.0096*y+1.71);
        double crease=(3.21*sin(14.*r-.0041*y)+2.57*sin(19.*r+.019*y)+2.92*q)*fall((y-159.)/91.);
        crease+=2.87*sin(10.*r-.0102*y)*fall((y-251.)/124.);
        double roll=slant*x*smooth(356.,537.,y)*smooth(650.,554.,y);
        double turn=x*(.0041*sin(3.*r+.017*y)+.0033*sin(6.*r-.006*y))*smooth(100.,143.,y);
        double pos=g.fore+(g.thick+extra+crease)*power(z,.844);
        return centre(y)+S*(x*(g.radius+extra+crease)*.001)+D*(.001*pos)+U*(roll+turn);
    }
    V chest(double x,double y,double extra=1.5)const{
        auto f=cutting(y);return ring(asin(clamp(x*width/f.radius,-.994,.994)),y,extra);
    }
    double exposure(double r,double y)const{
        double x=sin(r),z=cos(r);
        double v=.47+.47*dot(S*x+D*z,key)-.12*x;
        v+=.185*smooth(471.,569.,y);
        v-=.141*fall((y-280.)/246.)*abs(x);
        v-=.43*lake((abs(r)-1.56)/.34,(y-421.)/67.);
        double crease=sin(10.*r+.006*y+1.07)+.52*sin(17.*r-.019*y)+.18*cos(24.*r+.021*y);
        v+=.173*crease*fall((y-166.)/80.);
        v+=.052*sin(16.*r-.009*y)*fall((y-418.)/136.);
        double k=16.+69.*smooth(.05,.55,v)+28.*smooth(.746,.957,v);
        // The crossed arm and the cap throw simple, sharp shadow shapes
        // over the nearer pocket. Folds carry the same plane into the back.
        k-=18.*smooth(.73,.94,z)*smooth(-.27,.37,x)*smooth(316.,561.,y);
        if(!sergeant)k-=4.;
        if(call)k+=28.;
        if(y<92.)k=16.+40.*smooth(.0,.9,v);
        if(y>=91.&&y<110.)k=17.;
        return clamp(k,10.,169.);
    }
    // The sleeve cap is measured in the fore-and-aft plane. A curved
    // saddle carries the poplin over it, keeping each epaulet on the
    // cloth even with the arm raised.
    void shoulder(int j)const{
        Arm ar(*this,j>0);
        V v=ar.shoulder-o.neck;
        double width0=j*dot(v,S),fore=dot(v,D);
        double ysum=0.,zsum=0.,xsum=0.,w=0.;
        // Sample only the crown, never the shaft of the sleeve.
        for(double q:{-54.,-47.,-39.,-27.,-9.,12.,28.})for(int n=0;n<16;n++){
            V v=ar.cuff(tau*n/16.,q)-o.neck;
            double h=dot(v,U);
            double z=std::exp(166.*h);
            ysum+=z*h;zsum+=z*dot(v,D);xsum+=z*j*dot(v,S);w+=z;
        }
        double crest=ysum/w+.0063;
        double end=clamp(.66*width0+.34*xsum/w,width0-.019,width0+.021);
        double start=wireless?.051:(call?.039:.043);
        double back=mix(fore,zsum/w,.47);
        auto pattern=[&](double k,double a,double extra=0.){
            double t=sat(k),run=.213*t+.787*smooth(-.15,1.09,t);
            double x=mix(start,end,t);
            double cy=mix(-.061,dot(v,U)-.017,run);
            double z=mix(-.008,back,run);
            double top=mix(.031,crest+.0031,run)-(.004+.052*abs(crest))*sin(pi*t);
            if(!pg.roofDetail())top=mix(.0345,crest+.0031,run)-(.010+.084*abs(crest))*sin(pi*t);
            double depth=mix(.089*(wireless?1.09:1.),.067*ar.bulk,run);
            double u=cos(a),b=sin(a);
            double fold=.0018*sin(6.*a+1.74*t)+.0012*sin(9.*a-2.13*t);
            double join=smooth(.92,1.02,t);
            double h=top-cy-.014*join;
            double y=cy+power(u,.846)*(h+extra+fold);
            double off=z+power(b,.941)*(depth+extra+fold);
            return o.neck+S*(x*j)+D*off+U*y;
        };
        turn([&](int row,double ang){
            double k=row/13.;
            double b=sin(ang),u=cos(ang);
            V hv=norm(D*b+U*u+S*(j*(.19+.443*k)));
            double a=dot(hv,key),brim=.15*dot(hv,norm(eye-o.neck));
            double colour=16.+59.*smooth(-.49,.023,a+brim)+33.*smooth(.31,.914,a+.11*u);
            colour-=17.*smooth(-.027,-.63,u);
            if(call)colour+=16.;
            return Daub{pattern(k,ang),grey(colour)};
        },far?14:36,13,0.,true);
        if(far)return;
        // Shoulder strap. The end rolls over into the sleeve seam and
        // the folded button end faces the neck.
        auto edge=[&](double t,double side,double height){
            double flare=.159+.105*smooth(.01,.3,t);
            return pattern(mix(.178,.986,t),flare*side-.132,height);
        };
        for(int i=0;i<15;++i){
            double a=i/15.,b=(i+1.)/15.;
            for(int s:{-1,1}){
                quad(edge(a,s,.0027),edge(b,s,.0027),edge(b,0.,.00319),edge(a,0.,.00319),j>0?N:B,.41);
                ribbon(edge(a,s,.0037),edge(b,s,.0037),.0023,.00213,K,.48);
            }
        }
        trace([&](double a){return edge(a,-.729,.0041);},.24,.93,.00143,.00041,j<0?W:T,.54,14);
        V mark=edge(.112,.0,.0045);
        boss(mark,plane(S,U)*.0072,D*.0076,K,T);
        // The yoke changes grain at the armhole and makes two short
        // radiating creases away from the end of the strap.
        for(int side:{-1,1}){
            trace([&](double a){return pattern(.841+.064*cos(2.*a),a*side,.0011);},.34,2.2,.00214,.00034,K,.52,17);
            trace([&](double a){return pattern(.786-.246*sin(a),a*side,.0011);},.68,1.92,.00117,.00011,side>0?B:N,.51,13);
        }
    }
    void mass()const{
        int rows=int(std::size(paperPattern))-1;
        turn([&](int i,double r){
            if(r>pi)r-=tau;
            double y=paperPattern[i].y;
            return Daub{ring(r,y),grey(exposure(r,y))};
        },far?14:52,rows,far?0.:1.67,true);
        if(far)return;
        // Set-in back panel and the two short pleats from the shoulder.
        for(int j:{-1,1}){
            auto seam=[&](double r){return ring(r*j,467.-21.*sq((r-2.272)/1.194),1.93);};
            trace(seam,1.42,pi,.00162,.00194,K,.69);
            trace([&](double r){return seam(r)+U*.0037;},1.741,3.092,.00155,.00028,B);
            for(int k=0;k<3;k++){
                double q=(2.321+.039*k)*j;
                V a=ring(q,465.,1.87),b=ring(q+.133*j,368.,.93),d=ring(q+.19*j,283.,1.32);
                wedge(a,b,d,.00117,k?.0021:.0051,.00004,k==1?N:K,.63,7);
            }
            for(int k=0;k<7;k++){
                double r=(.87+.167*k)*j;
                V a=ring(r,107.,1.68),b=ring(r+.073*j,143.+3.*k,3.8),d=ring(r-.147*j,200.+29.*sin(3.88*k),2.1);
                wedge(a,b,d,.00211,.00247+.00319*(k%3==1),.00011,k==2||k==5?T:K,.6,9);
            }
            auto along=[&](double y){return ring(1.394*j-.039*cos(.015*y),y,1.3);};
            trace(along,108.,388.,.0027,.00071,K,.48);
            shoulder(j);
        }
    }
    void neck()const{
        // The atlas sits behind the chin. The edge of the trapezius
        // reaches down and out over both clavicles, especially in a lean.
        V p0=o.neck-D*.009-U*.059,p1=o.head.p(0,-.038,-.019);
        V axis=norm(p1-p0),u=plane(S,axis),v=norm(cross(axis,u));
        if(dot(v,D)<0)v=-v;
        auto muscle=[&](double a,double k,double lift){
            V p=mix(p0,p1,k)+D*(.004*sin(pi*k));
            double radial=mix(wireless?.097:.089,wireless?.077:.0656,smooth(.016,.634,k));
            radial+=.0083*smooth(.589,.936,k);
            double deep=.067+.0123*fall((k-.09)/.28)+.0031*smooth(.61,1.,k);
            double cord=.0047*fall((abs(a)-(.48+.856*k))/.193);
            return p+(radial+cord+lift)*u*sin(a)+v*((deep+lift+cord)*cos(a))+U*(.013*k*(1.-cos(a)));
        };
        turn([&](int i,double a){
            double k=i/10.;if(a>pi)a-=tau;
            V n=u*sin(a)+v*cos(a);
            double shade=.59*dot(n,key)+.09*cos(a)-.29*k;
            double clay=9.+69.*smooth(-.544,.13,shade)+89.*smooth(.206,.441,shade);
            clay-=33.*smooth(.58,.83,k)*smooth(-.31,.73,cos(a));
            if(call)clay*=.76;
            return Daub{muscle(a,k,0.),grey(clay)};
        },far?12:42,10,far?0.:1.3,true);
        if(far)return;
        for(int j:{-1,1}){
            trace([&](double k){return muscle((.229+1.116*k)*j,k,.00164);},.241,.885,.00081,.00435,j<0?K:B,.54,12);
            trace([&](double k){return muscle((.304+1.116*k)*j,k,.0021);},.31,.817,.00441,.00147,j<0?T:N,.54,12);
        }
        // One button open on a hot August morning. The cloth folds over
        // a narrow band and lies down against the shirt.
        auto binding=[&](double a,double t,double h=0.) {
            double c=cos(a),s=sin(a);
            double radius=wireless?.081:call?.069:.0737;
            double cx=.009+.007*smooth(-.19,.83,c);
            double top=.022-.019*c-.018*smooth(.32,.974,c);
            double low=top-.038-.018*smooth(.16,.81,c);
            double y=mix(low,top,t);
            double w=radius+.008*(1.-t)+h;
            return o.neck+S*(w*s)+D*(cx+(w+.0006)*c)+U*y;
        };
        for(int j:{-1,1}){
            for(int i=0;i<28;i++){
                double a=mix(.624,pi,i/28.)*j,b=mix(.624,pi,(i+1.)/28.)*j;
                quad(binding(a,0.),binding(b,0.),binding(b,1.),binding(a,1.),K,.4);
                auto turn=[&](double x){
                    double along=cos(x);
                    V root=binding(x,.974,.0023);
                    return root+(S*(sin(x)*.0216)+D*(along*.026))-U*(.0299+.012*along)+U*(.00039*sin(5.*x));
                };
                V p=binding(a,.985,.0031),q=binding(b,.985,.0031),r=turn(b),v=turn(a);
                quad(p,q,r,v,j<0?B:N,.41);
                ribbon(v,r,.00278,.00252,K,.6);
            }
            trace([&](double r){return binding(j*r,1.015,.00357);},.624,pi,.00217,.00116,j>0?B:T,.63);
        }
        auto front=[&](double x,double y,double z=6.24){return chest(x,y,z);};
        auto aperture=[&](double u,double v,double h=.0){
            double y=mix(462.,565.,v);
            double opening=.22*v+.78*smooth(-.28,.954,v);
            double x=u*(3.+42.*opening);
            double sag=3.*(1.-sq(u))*sin(v*pi);
            V top=muscle(asin(u*.63),.597,.0004+h*.001);
            return mix(front(x,y-sag,4.6+h),top,smooth(.64,1.,v));
        };
        // A thin flash of undershirt. The rest of the V is the plane
        // below the larynx, shaded by the head and the turned cloth.
        for(int i=0;i<14;i++){
            double a=i/7.-1.,b=(i+1.)/7.-1.;
            auto chestmark=[&](double u,double v){
                double tee=.282+.154*sq(u)+u*.002;
                return aperture(u,v<1.?v*tee:tee+(v-1.)*(1.-tee));
            };
            quad(chestmark(a,.0),chestmark(b,.0),chestmark(b,1.),chestmark(a,1.),W,.5);
            for(int row=0;row<9;row++){
                double v=1.+row/9.,w=1.+(row+1.)/9.;
                auto tone=[&](double u,double r){
                    double cl=58.+66.*smooth(.08,-.706,u)-19.*smooth(1.12,1.84,r);
                    cl+=49.*smooth(.42,.92,-u)*smooth(1.413,1.97,r);
                    cl-=41.*smooth(.27,.87,u);
                    cl+=18.*fall((u+.2)/.44)-9.*fall(u/.11);
                    if(call)cl-=18.;
                    return grey(clamp(cl,12.,145.));
                };
                c.quad(chestmark(a,v),chestmark(b,v),chestmark(b,w),chestmark(a,w),tone(a,v),tone(b,v),tone(b,w),tone(a,w),.53);
            }
            ribbon(chestmark(a,1.),chestmark(b,1.),.00174,.00193,K,.65);
        }
        // The crease rising from the collar point sets the near and far
        // planes of the lapel. Stitching continues into the placket.
        for(int j:{-1,1}){
            V roll=binding(.625*j,.966,.005);
            V outer=binding(1.603*j,.931,.003);
            V heel=front(45.53*j,537.,11.46);
            V break1=front(65.37*j,495.,11.3);
            V crest=front(79.*j,552.,8.1);
            V point=front((99.+(j<0?2.7:-2.1))*j,464.+j*4.1,9.8);
            auto wing=[&](double u,double v){
                V a=curve(roll,roll+D*.024-U*.015,heel,v);
                V b=curve(outer,crest+U*.033,point,v);
                V middle=curve(roll+S*(.022*j),crest,break1,v);
                return curve(a,middle,b,u)+D*(.0073*sin(v*pi)*sin(pi*u));
            };
            for(int i=0;i<10;i++)for(int k=0;k<9;k++){
                double u=i*.1,uu=u+.1,v=k/9.,vv=(k+1.)/9.;
                C fill=j>0?(i<=2?N:B):(i<=2?T:B);
                quad(wing(u,v),wing(uu,v),wing(uu,vv),wing(u,vv),fill,.51);
            }
            auto tongue=[&](double u,double v){
                V q=wing(u,1.);
                V a=front((4.+44.*u)*j,462.+40.*u+9.*sin(pi*u),7.63);
                return mix(q,a,v)+D*(.0053*sin(v*pi));
            };
            for(int i=0;i<11;i++)for(int k=0;k<9;k++){
                double u=i/11.,uu=(i+1.)/11.,v=k/9.,vv=(k+1.)/9.;
                C fill=j>0?N:B;
                if(i<3)fill=j>0?B:T;
                quad(tongue(u,v),tongue(uu,v),tongue(uu,vv),tongue(u,vv),fill,.46);
            }
            trace([&](double k){return wing(1.,k);},0.,1.,.00262,.00227,K,.69,15);
            trace([&](double k){return wing(k,1.);},0.,1.,.00141,.00232,K,.73,16);
            trace([&](double k){return wing(.022,k);},.03,.94,.00269,.00091,K,.72,14);
            trace([&](double k){return wing(.813,k);},.37,.925,.00037,.00116,j>0?B:T,.69);
            trace([&](double k){return wing(k,.948);},.45,.931,.0005,.00139,T,.73,8);
            trace([&](double k){return tongue(.0,k);},0.,1.,.00293,.00243,K,.77,10);
            trace([&](double k){return tongue(.073,k);},0.,1.,.0016,.00011,j>0?B:T,.79,10);
        }
    }
    void front()const{
        if(far)return;
        // The left breast bears the die. On the right are a narrow
        // name bar and two pens disappearing under a scalloped flap.
        for(int side:{-1,1}){
            auto surface=[&](double x,double y){return chest((96.+x)*side,351.+y,4.84);};
            auto pad=[&](double x,double y){return chest((96.+x)*side,351.+y,8.51);};
            for(int j=-5;j<5;j++){
                double x=j*11.,u=x+11.;
                double b=-73.+.156*abs(x),d=-73.+.156*abs(u);
                quad(surface(x,b),surface(u,d),surface(u,31.),surface(x,31.),side>0?N:B,.31);
                quad(pad(x,25.),pad(u,25.),pad(u,-7.+.186*abs(u)),pad(x,-7.+.186*abs(x)),side>0?B:T,.43);
            }
            pencil(surface,{{-55.,23.,1.41},{-55.,-62.,1.36},{-37.,-69.,1.6},{33.,-69.,1.51},{55.,-64.,1.36},{55.,21.,1.42}},K,1.,.74,6);
            pencil(pad,{{-53.,-.71,1.03},{-22.,-7.8,2.36},{0.,-11.6,2.98},{28.,-5.37,2.25},{55.,2.,1.12}},K,1.,.62,5);
            pencil(pad,{{-53.,26.,1.66},{0.,25.,2.15},{51.,24.,1.21}},K,1.,.66);
            pencil(pad,{{-48.,23.,.31},{-16.,21.8,1.96},{39.,21.7,.21}},side>0?T:W,1.,.74);
            boss(pad(0.,1.),S*.0078,U*.0073);
            if(side<0){
                V o=chest(-97.,427.,.014*1000.),r=norm(S+D*.411),u=U;
                auto P=[&](double x,double y){return o+(r*x+u*y)*.001;};
                area(P,{{-27.,17.,0},{-17.,21.,0},{0.,25.,0},{17.,21.,0},{27.,17.,0},{23.,-11.,0},{18.,-22.,0},{0.,-32.,0},{-18.,-22.,0},{-23.,-11.,0}},K,.46);
                area(P,{{-23.,15.,0},{-12.,17.,0},{0.,21.,0},{12.,17.,0},{23.,15.,0},{19.,-11.,0},{14.,-19.,0},{0.,-28.,0},{-14.,-19.,0},{-19.,-11.,0}},W,.71);
                spot(P(0.,2.),r*.0152,u*.0165,B,.84,19);
                spot(P(0.,2.),r*.011,u*.011,W,1.1,18);
                for(int j:{-1,1}){
                    ribbon(P(3.67*j,8.),P(3.67*j,-3.9),.0037,.0037,K,1.23);
                    ribbon(P(2.*j,19.),P(23.*j,24.),.0059,.00191,W,.94);
                }
                ribbon(P(-12.2,-14.),P(12.,-14.),.00292,.00256,K,1.11);
            }else{
                for(double k:{21.,10.}){
                    V a=surface(k,26.),b=surface(k,k==21.?59.:53.);
                    ribbon(a,b,.0064,.0061,K,.72);
                    ribbon(mix(a,b,.31),b,.00175,.0037,W,1.);
                }
                V bar=chest(87.,403.,13.),q=norm(S-D*.38)*.033;
                quad(bar-q-U*.007,bar+q-U*.007,bar+q+U*.007,bar-q+U*.007,K,.81);
                ribbon(bar-q+U*.003,bar+q+U*.003,.00272,.0037,T,1.);
            }
        }
        trace([&](double y){return chest(-9.4,y,3.37);},112.,452.,.0028,.0021,K,.44,24);
        trace([&](double y){return chest(11.9,y,3.2);},112.,452.,.00088,.00141,T,.43,24);
        for(int i=0;i<5;i++)boss(chest(0.,156.+71.*i,4.1),S*.0067,U*.0067);
        for(int i:{-1,1}){
            auto front=[&](double x,double y){return chest(x*i,y,4.41);};
            for(int j=0;j<5;j++){
                double ax=72.+17.*j;
                wedge(front(ax,117.),front(ax-20.+5.*j,154.+5.*j),front(ax-25.,229.+18.*sin(j*2.4)),.00139,.00434,.00018,j%3==1?T:K,.52,9);
            }
        }
    }
    void belt()const{
        auto ring=[&](double r,double k,double out=.0){
            double x=(wireless?.19:call?.152:.173)+.0064*sin(k*pi)+out;
            double z=(wireless?.158:call?.119:.134)+.0031*sin(k*pi)+out;
            return centre(mix(35.,93.,k))+S*(x*sin(r))+D*(z*cos(r)+.008)+U*(.005*cos(2.*r));
        };
        turn([&](int i,double r){return Daub{ring(r,i/3.),i==3?N:K};},far?16:44,3,1.,true);
        if(far)return;
        trace([&](double r){return ring(r,1.,.00261);},-pi,pi,.0024,.002,B,.53,42);
        for(int j:{-1,1}){
            for(double a:{.343,.896,1.862,2.51}){
                V u=ring(a*j,1.,.008);
                V v=ring(a*j,0.,.008);
                ribbon(u,v,.018,.017,K,.61);
                c.dot(u-U*.01,.0037,T,.78);
            }
            V pt=ring(j*1.171,.53,.018);
            Basis pouch{pt,D*(-j*.85)+S*.526,U,S*(j*.85)+D*.526};
            s.block(pouch,{0.,-.006,.0},{.087,.113,.061},K,.14,.41);
            s.block(pouch,{0.,.025,.029},{.086,.059,.021},N,.14,.29);
            boss(pouch.p(0,.012,.04),pouch.u*.008,U*.008);
        }
        V a=ring(0.,.5,.014);double w=.039;
        quad(a-S*w-U*.019,a+S*w-U*.019,a+S*w+U*.019,a-S*w+U*.019,T,.61);
        ribbon(a-S*.028+U*.003,a+S*.029+U*.003,.016,.017,K,.87);
        ribbon(a-U*.003,a+U*.019,.0047,.0051,W,.99);
    }
    void draw()const{mass();neck();front();belt();}
};
}
