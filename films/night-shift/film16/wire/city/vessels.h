#pragma once
#include "river.h"
namespace wire::town {

// A line of discoloured water streams from each boat. The hull has been
// pushing water out here for a few seconds before we see the surface.
// Marks are attached to old parcels of water and grow apart as they age.
inline void wake(Brush& s,const Patch& boat,double length,double beam,double speed,U id,double calm=1.){
    double t=s.f.t;
    double k=s.ppm(boat.p,water);
    double tail=length*.81+speed*24.3;
    if(k<.095||!s.see(boat.b(-tail*.35,0.),tail*.77+length*.82))return;
    int n=clamp(int(tail/3.),18,92);
    for(int side:{-1,1}){
        auto bow=[&](double a){
            double u=a*tail,x=length*.441-u;
            double y=side*(beam*(.122+.43*smooth(0.,length*.372,u))+.148*u+.063*std::sqrt(u)
                 +.27*std::sin(.284*u-.674*t+id));
            return boat.b(x,y);
        };
        for(int j=0;j<n;j++){
            double a=double(j)/n,b=double(j+1)/n;
            P c=bow(a),d=bow(b);
            double scale=(1.-a)*calm;
            double w=beam*(.044+.08*a);
            s.p.quad(W(c,water+.014),W(d,water+.014),W(d-boat.v*(side*w*2.5),water+.014),W(c-boat.v*(side*w*2.55),water+.014),
                     C(0xe5ead5,.6*scale),C(0xf2eacb,.6*scale),C(0xb7d7c9,.031*scale),C(0xb7d7c9,.033*scale));
        }
        for(int j=0;j<n;j++){
            double a=double(j)/n,b=double(j+1)/n;
            P c=bow(a),d=bow(b);double scale=(1.-a)*calm;
            double w=beam*(.049+.06*a);
            s.pen(c,d,water+.024,.92,C(0xfff5d3,.7*scale),.043);
            s.pen(c+boat.v*(side*w),d+boat.v*(side*w),water+.031,.55,C(0x365369,.29*scale),.044);
        }
        int streams=clamp(int(length*1.36),17,96);
        for(int q=0;q<streams;q++){
            Dice r(id,q+(side>0?77:0));
            double a=fract(q*1./streams+speed*(t+1.7*r())/tail);
            double w=std::sqrt(a)*r(-1.8,2.01)*(.311*beam+1.03);
            P c=bow(a)+boat.v*w;
            double r0=r(.42,.79)*calm*(1.-a)*smooth(0.,.031,a);
            s.p.taper(W(c,water+.035),W(c-boat.u*r(.64,5.51)+boat.v*(side*r(.09,1.71)),water+.035),
                 r(.25,.98),r(.05,.35),C(0xffffdc,r0),.068);
        }
    }
    // Screw disturbance, broken into dirty grey-blue and paper.
    for(int j=0;j<2;j++){
        double v=beam*(.108*(j?1:-1));
        for(int u=0;u<72;u++){
            double a=fract((u+nrand(id,u,j))/72.+t*speed/tail);
            double x=-length*.42-tail*a*.79;
            double d=v*(1.+a*1.48)+.553*std::sin(8.*a+id);
            double z=.078*(1.-a)*speed;
            s.line(boat.b(x,d),boat.b(x-5.4,d+.7*std::sin(a*21.)),water+.033,beam*(.115+.63*a),C(0xdaebe0,.38*z*calm),.079);
        }
    }
    for(int j=0;j<320;j++){
        Dice r(id,j*228);double a=fract(t*speed/tail+r());
        double x=-length*.398-tail*a*.68;
        double y=r(-1.,1.)*(.054+std::sqrt(a)*.842)*beam;
        P c=boat.b(x,y);
        C col=(j%4==0)?C(0x386477,.51):C(0xfff8d8,.94);
        s.line(c,c+boat.u*r(.31,3.07)+boat.v*r(-.54,.51),water+.058,r(.22,1.369)*(.4+.84*a),col.alpha(calm*(1.-a)*(1.-a)),.083);
    }
}
inline void smoke(Brush& s,V from,double drift,U seed,C tone,double weight=1.,P velocity={}){
    double t=s.f.t;
    V wind=norm(axis(P{-.94,.296}));V side=axis({.296,.94});
    // The same puff is followed in time right up to dilution.
    for(int j=0;j<41;j++){
        int q=(int)std::floor(t/.497)-j;
        double age=t-q*.497;
        Dice r(seed,q);double u=age/20.38;
        double r0=(.62+std::sqrt(age)*1.134)*weight;
        V p=from+(wind*drift-axis(velocity))*age+side*((1.1+age*.045)*std::sin(.461*age-.654*t))+
             Y*(std::sqrt(age)*3.16+.64*age+.646*std::sin(.872*age+.43*t));
        p+=Y*r(-.48,.52)*r0+side*r(-.48,.48)*r0;
        C ink=tint(tone,r(-8.,12.));
        double a=smooth(0.,.31,age)*(1.-sat(u))*(1.-sat(u))*weight;
        s.p.dot(p,r0*r(.54,1.039),ink.alpha(min(.093,.087*a)));
        for(int i=0;i<3;i++){
            V c=p+Y*r(-.61,.62)*r0+side*r(-.75,.71)*r0;
            s.p.dot(c,r0*r(.25,.67),ink.alpha(min(.086,.071*a)));
        }
    }
}
inline void pennant(Brush& s,V from,double length,C red,U key,bool stars=false,P velocity={}){
    P wind=P{-3.39,.851}-velocity;
    double breeze=size(wind);
    P tail=wind/std::max(.2,breeze);
    double t=s.f.t*(4.19+.309*breeze)+key;
    V a=from,b=a-Y*(length*.431);
    for(int j=1;j<=5;j++){
        double u=j/5.;
        V r=from+axis(tail)*(length*u)-axis(tail.turn())*(.174*length*u*std::sin(t-7.*u))+
            Y*(length*u*(.18*std::cos(.41*t)-.136+.053*std::sin(t-5.*u)));
        V v=r-Y*(length*(stars?.467:.431*(1.-u)));
        s.p.quad(a,b,v,r,tint(red,13.*std::sin(4.*u-t)));
        if(stars){
            s.p.pen(mix(a,b,.613),mix(r,v,.613),.49,0xffdfb2);
            if(j<3)s.p.quad(a,mix(a,b,.49),mix(r,v,.49),r,0x31526a,.35);
        }
        a=r;b=v;
    }
}

struct Ship {
    Brush& s;
    Patch deck;
    U key;
    double k;
    C dye;
    double shade;
    P velocity;
    V fore,flank,up;
    Ship(Brush& s,P c,P d,U key,C dye):s(s),deck{c,d,d.turn(),water+.028+.045*std::sin(key+s.f.t*.781)},
        key(key),k(s.ppm(c,water)),dye(dye),shade(s.light.query(c,water+4.)*.56),
        fore(axis(d)),flank(axis(d.turn())),up(Y){}
    void underway(double speed,double length,double beam,double list=0.){
        // Heave, roll and pitch see the same wave train at different
        // phases. A long displacement hull filters the shorter chop.
        velocity=deck.u*speed;
        double t=s.f.t;
        double phase=.0723*deck.p.x+.0293*deck.p.y+1.156*t;
        double crossWave=-.0513*deck.p.x+.0731*deck.p.y+.917*t;
        double head=.239*std::sin(phase)+.069*std::cos(crossWave);
        double sway=.144*std::sin(crossWave-.167)+.052*std::cos(phase-.231);
        double damping=1./(1.+.0086*length);
        deck.h=water+.057+(.113*std::cos(phase)+.09*std::cos(crossWave))*damping;
        fore=norm(axis(deck.u)+Y*(head/length));
        flank=axis(deck.v)+Y*(list+sway/beam);
        flank=norm(flank-fore*dot(fore,flank));
        up=cross(fore,flank);
    }
    V q(double x,double y,double z)const{return W(deck.p,deck.h)+fore*x+flank*y+up*z;}
    C tinting(C c)const{return darken(c,shade);}
    void box(double x,double y,double w,double b,double bottom,double top,C roof,C wall,C shade=0x364455){
        double a=x-w*.5,r=x+w*.5,l=y-b*.5,d=y+b*.5;
        V p=q(a,l,top),t=q(r,l,top),v=q(r,d,top),j=q(a,d,top);
        V near=s.f.cam.eye-q(x,y,bottom),base=up*(bottom-top);
        auto face=[&](V a,V b,V n,double e){
            if(dot(near,n)<=e)return;
            C colour=dot(s.f.sun,n)>0?wall:shade;
            s.p.quad(a+base,b+base,b,a,tinting(colour));
        };
        s.p.quad(p,t,v,j,tinting(roof));
        face(p,t,-flank,b*.5);face(t,v,fore,w*.5);face(v,j,flank,b*.5);face(j,p,-fore,w*.5);
    }
    void yard(double x,double y,double z,double a,double b,double h,double w,C c,double bias=.29){
        s.p.line(q(x,y,z),q(a,b,h),w,tinting(c),bias);
    }
    void hull(double l,double b,double top,C roof,C wall,int ends=1){
        // Stations of a long displacement hull and a darker boot-topping.
        constexpr double d[]={-1.,-.974,-.915,-.765,-.511,-.32,.32,.511,.765,.915,.974,1.};
        constexpr double w[]={0.,.404,.715,.91,.997,1.,1.,.997,.91,.561,.228,0.};
        for(int side:{-1,1}){
            auto half=[&](int j){
                if(j<4&&ends==0){constexpr double p[]={.75,.91,.98,.99};return p[j];}
                if(j<4&&ends==2)return w[11-j];
                if(j>=8&&ends==2)return w[11-j];
                return w[j];
            };
            for(int i=0;i<11;i++){
                double x0=d[i]*l*.5,x1=d[i+1]*l*.5,y0=half(i)*b*.5*side,y1=half(i+1)*b*.5*side;
                double a=.24*sq(sq(d[i])),c=.24*sq(sq(d[i+1]));
                V p=q(x0,y0,top+a),r=q(x1,y1,top+c),t=q(x0*.978,y0*.87,-.178),u=q(x1*.978,y1*.87,-.178);
                C tone=tinting(tint(wall,(side==-1?9.:-14.)-6*a));
                s.p.quad(t,u,r,p,tone);
                // Keep the lower bends submerged through the full range of
                // heel and pitch. The dark stripe stays fixed to the hull.
                s.p.quad(t-up*.73,u-up*.73,mix(u,r,.24),mix(t,p,.24),tinting(0x312e3d),.14);
                s.p.quad(p,r,q(x1,0,top+c),q(x0,0,top+a),tinting(roof));
                s.p.pen(p,r,.818,tinting(foil),.233);
                s.p.pen(t,u,.831,C(0x2d3541,.789),.312);
            }
        }
        if(ends==0){
            V a=q(-l*.489,b*.32625,-.178),z=q(-l*.489,-b*.32625,-.178);
            s.p.quad(q(-l*.5,-b*.375,top+.24),q(-l*.5,b*.375,top+.24),a,z,tinting(ink));
            s.p.quad(z,a,a-up*.73,z-up*.73,tinting(ink));
        }
    }
    void ghost(double length,double beam,double z){
        double a=s.light.query(deck.p,water)*.46;
        P p=deck.p;
        // The narrowing displacement shadow has a cobalt rim, scattered
        // wherever a wavelet turns away from the low morning light.
        double t=s.f.t;
        double shade=.48-.67*a;
        P offset=-s.light.reach*(z*.387);
        const Current& tide=current();
        auto spread=[&](double x,double edge,double softness){
            double width=beam*(.538+.047*softness)*std::sqrt(std::max(.0,1.-sq(sq(x))));
            P b=p+offset+deck.u*(x*length*(.506+.009*softness))+deck.v*(edge*width);
            double curl=tide.at(.991*b.x+.58*t,.767*b.y+.317*t);
            return W(b+deck.v*(edge*curl*1.1),water+.055);
        };
        int n=std::clamp(int(length*.417),8,43);
        for(int i=0;i<n;i++){
            double u=i*(2./n)-1.,v=(i+1)*(2./n)-1.;
            V a=spread(u,-1.,0),b=spread(v,-1.,0),c=spread(v,1.,0),d=spread(u,1.,0);
            C dark(0x223b53,shade),rim(0x284762,.019);
            s.p.quad(a,b,c,d,dark,.069);
            s.p.quad(a,b,spread(v,-1.,2.),spread(u,-1.,2.),dark,dark,rim,rim,.079);
            s.p.quad(c,d,spread(u,1.,2.),spread(v,1.,2.),dark,dark,rim,rim,.079);
        }
        Dice w(key,54);
        for(int i=0;i<66;i++){
            double u=w(-.48,.48);
            P f=p+deck.u*(u*length)-deck.v*(w(-.581,.59)*beam)-s.light.reach*(w(.17,.684)*z);
            f+=deck.v*(.539*std::sin(.96*t+i+key));
            double width=w(.27,1.708);
            s.line(f,f+deck.u*w(.34,length*.083),water+.071,width,C(0x2e465c,w(.09,.179)),.091);
        }
        s.line(p-deck.u*length*.343,p+deck.u*length*.342,water+.079,beam*1.039,C(0x25384b,.54),.094);
    }
    void funnel(double x,double y,double z,double diameter,double height,C coat,bool trail=true){
        V a=q(x,y,z),b=q(x-.75,y,z+height);
        s.p.taper(a,b,diameter*1.1,diameter,tinting(coat));
        s.p.line(mix(a,b,.726),b,diameter+.132,tinting(0x333240));
        s.p.line(mix(a,b,.655),mix(a,b,.717),diameter+.139,tinting(foil),.366);
        s.p.line(a+deck.u.x*X*.1,b,.309,tinting(C(0x4b3541,.63)),.41);
        if(trail)smoke(s,b,2.77,key,0x574857,.89,velocity);
    }
    void wheelhouse(double x,double w,double b,double z,double h,C colour){
        box(x,0,w,b,z,z+h,colour,colour);
        box(x,0,w+.2,b+.173,z+h*.35,z+h*.824,0x455969,0x2e4859);
        for(int side:{-1,1}){
            for(int i=-2;i<=2;i++){
                double v=i*.22*b;
                yard(x+side*w*.514,v,z+h*.336,x+side*w*.516,v,z+h*.84,.133,foil);
                yard(x+i*w*.221,side*b*.515,z+h*.35,x+i*w*.221,side*b*.515,z+h*.84,.142,foil);
            }
        }
        box(x,0,w+.9,b+.87,z+h-.18,z+h+.22,0xffedc2,0x6b4540);
    }
    void flag(double x,double y,double bottom,double top,double l,bool stars=true){
        yard(x,y,bottom,x,y,top,.145,ink);pennant(s,q(x,y,top-.23),l,0xb0382b,key,stars,velocity);
    }
    // A summer morning aboard the old boat. The little knots of people
    // gather in the open ends of the lower deck where they can see up.
    void promenade(){
        auto& c=s.p;
        auto floor=[](double x){return 2.308+.24*sq(sq(x/34.));};
        for(double end:{-1.,1.}){
            for(double side:{-1.,1.}){
                constexpr P edge[]={{24.71,7.43},{26.01,7.267},{28.31,6.481},{31.11,5.64},{32.19,4.31},{33.116,3.084},{33.71,.0}};
                V last{};
                for(int i=0;i<int(std::size(edge));i++){
                    P a=edge[i];
                    V post=q(end*a.x,side*a.y,floor(a.x));
                    c.line(post,post+up*.993,.089,tinting(0xffdfae));
                    if(i){
                        c.pen(last+up*.993,post+up*.993,.574,tinting(0xf6dcb0),.119);
                        c.pen(last+up*.31,post+up*.31,.447,tinting(0x49363d),.12);
                    }
                    last=post;
                }
                for(double x:{29.576,30.166}){
                    V stem=q(x*end,side*3.631,floor(x));
                    c.line(stem,stem+up*.481,.366,tinting(0x332d39));
                    c.dot(stem+up*.485,.239,tinting(0x56424a),.19);
                }
                double u=end*27.164;
                c.line(q(u,side*4.613,2.451),q(u,side*4.613,4.92),.192,foil);
            }
        }
        double t=s.f.t-(key==634?42.56:121.04);
        P watch=unit(-deck.p);
        V towards=fore*dot2(watch,deck.u)+flank*dot2(watch,deck.v);
        V along=norm(cross(up,towards));
        auto rider=[&](double x,double y,double height,C coat,double cue,bool cap,int i){
            V foot=q(x,y,floor(x));
            double rise=smooth(cue,cue+.87,t),lift=rise*(1.-smooth(cue+4.12,cue+6.,t));
            double lean=.053*std::sin(s.f.t*1.18+i*.689)+.093*rise;
            auto at=[&](double a,double b,double h){return foot+(along*a+towards*(b+lean*h)+up*h)*height;};
            V hip=at(0.,0.,.534),collar=at(.0,.0,.836);
            for(double j:{-1.,1.}){
                c.line(at(j*.067,j*.037,.036),hip,.118*height,tinting(0x303241));
                double point=j<0?0.:lift;
                V arm=at(j*.227,.087,.587+.293*point),hand=at(j*.209,.139+.225*point,.478+.536*point);
                c.line(collar,arm,.081*height,tinting(coat));c.line(arm,hand,.064*height,tinting(0xd99a63));
            }
            c.taper(hip,collar,.187*height,.261*height,tinting(coat));
            V head=at(.0,.038,.923);
            c.dot(head,.094*height,tinting(0xaa6648),.113);
            c.dot(head+up*.081-towards*.064,.091*height,tinting(cap?C(0xffeabe):C(0x3d2d38)),.133);
            if(cap)c.line(at(-.128,.036,.971),at(.128,.036,.971),.134,tinting(0xffecbd),.188);
        };
        rider(28.681,-5.073,1.697,0xdba25e,.52,false,1);
        rider(29.665,-5.312,1.24,0xc54631,1.27,false,2);
        rider(30.711,-4.839,1.823,0x364e63,1.19,true,3);
        rider(32.204,.917,1.746,0x483240,7.06,true,4);
        rider(-30.466,-4.742,1.824,0x313446,2.71,false,5);
        rider(-29.148,-5.211,1.621,0xffdf97,1.52,true,6);
        rider(-31.307,2.461,1.713,0xb34531,8.03,false,7);
    }
    void steamer(double speed){
        constexpr double l=68.,beam=16.32;
        underway(speed,l,beam);
        wake(s,deck,l,beam,speed,key,.94);
        ghost(l,beam,5.91);
        hull(l,beam,2.29,0x995435,0x283743,2);
        promenade();
        for(int side:{-1,1}){
            yard(-25.,side*7.59,1.88,25.,side*7.59,1.88,1.016,0xae4433);
            yard(-21.8,side*8.11,2.164,21.8,side*8.11,2.164,.329,0xffbe67);
        }
        // Black rubbing strake, long clerestories, two full open promenades.
        for(int n=0;n<2;n++){
            double z=2.28+2.758*n,l=n?44.1:50.9,b=n?11.16:12.612;
            box(0,0,l,b,z,z+2.25,dye,0xffe3ac);
            for(int side:{-1,1}){
                yard(-l*.48,side*b*.511,z+1.43,l*.48,side*b*.511,z+1.43,1.079,0x384e60);
                yard(-l*.48,side*b*.515,z+.799,l*.48,side*b*.515,z+.799,.191,0xb34e33);
                for(int i=-10;i<=10;i++){
                    double x=i*l*.0476;
                    yard(x,b*.526*side,z+.81,x,b*.526*side,z+2.28,.255,foil);
                    if(i%2==0)yard(x,(b*.5+.911)*side,z,x,(b*.5+.911)*side,z+2.63,.134,foil);
                }
                double outer=(b*.5+1.13)*side;
                yard(-l*.492,outer,z+.97,l*.492,outer,z+.97,.123,0xffeac1);
                yard(-l*.492,outer,z+.21,l*.492,outer,z+.21,.217,0x3c4654);
                for(int i=0;i<42;i++){
                    Dice r(552+side*374,i+307*n);
                    double offset=r(-.48,.48)*l;
                    if(r.chance(.5))continue;
                    s.p.dot(q(offset,outer*.972,z+1.27),r(.13,.27),r.chance(.387)?ink:C(0xb97555));
                }
            }
            box(0,0,l+3.65,b+3.05,z+2.37,z+2.816,n?C(0xffdf9b):C(0xead9a7),0xa25738,ink);
        }
        // Awning slats and stowed double-ended lifeboats.
        for(int j=-8;j<=8;j++)yard(j*2.32,-6.99,7.874,j*2.32,6.99,7.874,.089,C(0x835c4b,.92));
        box(-3.1,0,19.91,5.65,7.85,8.84,0xe7b368,0x996346);
        for(int side:{-1,1}){
            for(double x:{-12.26,-3.17,7.32}){
                yard(x-2.811,4.85*side,8.428,x+2.811,4.85*side,8.428,1.73,0xc14f32);
                yard(x-2.65,4.85*side,8.688,x+2.65,4.85*side,8.688,1.197,0xffebba);
                for(int u:{-1,1})yard(x+u*1.99,side*3.91,8.41,x+u*1.99,side*5.761,8.68,.195,ink);
            }
        }
        wheelhouse(17.71,6.883,8.848,7.919,3.1,0xffd697);
        wheelhouse(-18.22,5.576,8.184,7.893,2.914,0xffd697);
        funnel(-4.8,0.,8.81,2.91,6.997,0xc04d35);
        flag(23.366,0,7.68,15.66,2.975);
        flag(-29.45,0,2.19,11.44,3.45);
        s.p.pen(q(23.366,0,15.41),q(-4.8,0,14.39),.517,C(0x302b36,.91));
        s.p.pen(q(-4.8,0,14.39),q(-29.45,0,11.37),.61,ink);
        s.p.pen(q(-29.45,0,11.26),q(-33.1,0,2.74),.607,ink);
        for(int side:{-1,1}){
            s.p.pen(q(23.36,0,15.28),q(32.39,side*2.71,2.81),.562,ink);
            for(int j=0;j<2;j++)yard(5.37+j*4.,side*1.381,8.,5.37+j*4.,side*1.381,9.59,.912,0xf4e5c9);
        }
    }
    void barge(double l,double b,bool stone){
        ghost(l,b,2.11);
        hull(l,b,1.611,0x986952,0x41313b,0);
        box(-.82,0,l*.78,b*.82,1.49,1.9,0x60464a,ink);
        auto& p=s.p;
        if(stone){
            Dice r(key,72);
            for(int j=0;j<9;j++){
                double x=(j-4)*l*.084;
                V a=q(x,0,4.13+r(-.42,.73)),d=q(x+l*.09,0,3.5);
                for(int side:{-1,1}){
                    C stone=side==-1?C(0xb78062):C(0x674d50);
                    p.quad(a,d,q(x+l*.09,side*b*.389,1.84),q(x,side*b*.389,1.84),stone);
                }
                for(int g=0;g<38;g++){
                    double y=r(-.35,.35);
                    p.dot(q(x+r(-.054,.043)*l,y*b,3.792-std::abs(y)*4.41),r(.25,1.475),r.chance(.2)?C(0x52424a):tint(C(0xae7b55),r(-35.,37.)));
                }
            }
        }else{
            for(int i=0;i<4;i++){
                double x=(i-1.56)*l*.196;
                box(x,0,l*.172,b*.712,1.84,2.38,tint(dye,i%2?-18.:4.),0x5a4241);
                for(int j=-2;j<=2;j++)yard(x+j*l*.031,-.32*b,2.46,x+j*l*.031,.32*b,2.46,.091,ink);
            }
        }
        for(int side:{-1,1}){
            yard(-l*.465,side*b*.472,2.05,l*.389,side*b*.472,2.05,.52,0x403339);
            for(int i=-3;i<4;i++)p.dot(q(i*l*.128,side*b*.51,1.417),.93,0x2a2f37);
        }
    }
    void tug(double speed,bool scow,bool moving=true){
        if(moving)underway(speed,24.8,8.7);
        if(moving)wake(s,deck,24.,8.7,speed,key);
        ghost(24.3,8.7,5.11);
        hull(24.8,8.7,2.26,0x98533e,0x3b3541);
        box(-1.,0,12.6,6.1,2.26,4.46,0xb66a3e,0xb7412c);
        wheelhouse(2.83,5.11,5.41,4.49,3.21,dye);
        funnel(-4.58,.0,4.31,1.88,4.35,0xb84232,moving);
        flag(1.9,0,7.74,11.78,2.63);
        for(int side:{-1,1}){
            yard(-8.81,3.71*side,1.91,8.43,3.71*side,1.91,.475,0x39323c);
            for(double x:{-7.33,-4.72,-2.2,1.4,3.9,7.18})s.p.dot(q(x,side*4.16,1.73),.84,ink);
        }
        if(scow){
            P c=deck.b(44.89,.14);
            Ship load(s,c,deck.u,key+4,0xa08063);
            load.underway(speed,63.,14.63);
            wake(s,load.deck,63.,14.63,speed,key+7,.69);
            load.barge(63.,14.63,true);
            for(int side:{-1,1})yard(8.2,side*2.44,2.2,14.1,side*5.07,1.97,.176,ink);
        }
    }
    void coaster(double l,double b,bool moving,double speed=2.7){
        double k=l/145.;
        if(moving)underway(speed,l,b);
        if(moving)wake(s,deck,l,b,speed,key,.79);
        ghost(l,b,6.1*k);
        hull(l,b,5.01*k,0x9d6955,0x5d4345,0);
        for(int side:{-1,1}){
            yard(l*-.413,b*side*.48,4.27*k,l*.29,b*side*.48,4.27*k,1.18*k,0xb0553e);
            yard(l*-.414,b*side*.48,5.54*k,l*.29,b*side*.48,5.54*k,.246*k,0xffce87);
        }
        for(int i=0;i<4;i++){
            double x=(i*20.-17.42)*k;
            box(x,0,16.54*k,b*.712,4.997*k,6.424*k,dye,0x97604c);
            for(int j=-3;j<=3;j++)yard(x+j*2.11*k,-b*.334,6.46*k,x+j*2.11*k,b*.334,6.46*k,.144,0x503942);
            for(int side:{-1,1})yard(x-8.*k,side*b*.356,6.42*k,x+8.*k,side*b*.356,6.42*k,.412,0xe8ab75);
        }
        box(-44.1*k,0,26.*k,b*.92,k*5.,k*9.,0xead7b1,0xffdfa1);
        wheelhouse(-41.11*k,16.1*k,b*.846,k*9.,k*4.21,0xf5e0b1);
        funnel(-54.*k,0.,9.*k,k*4.02,7.76*k,0xa64935,moving);
        for(double x:{-27.,12.63,53.}){
            yard(x*k,0,4.8*k,x*k,0,20.84*k,.721*k,0xbd7c4b);
            yard(x*k,-b*.27,18.*k,x*k,b*.27,18.*k,.561*k,0xb4774d);
            for(int side:{-1,1}){
                V p=q(x*k,0,19.1*k),a=q(x*k,.82*side,7.81*k),v=q((x+15.49*side)*k,side*.19*b,12.98*k);
                s.p.line(a,v,1.082*k,0xc49160);s.p.pen(a,v,.64,ink);
                s.p.pen(p,v,.732,ink);s.p.pen(p,q((x+18.*side)*k,side*.313*b,5.38*k),.643,ink);
            }
        }
        flag(-64.*k,0,5.*k,13.*k,4.54*k);
    }
    void launch(double speed,int sail=0){
        double l=sail?12.69:13.63;
        underway(speed,l,3.82,sail?.068:0.);
        wake(s,deck,l,3.82,speed,key,sail?.48:.86);
        ghost(l,3.87,1.34);
        hull(l,3.82,1.218,dye,0x354c58);
        box(-.62,0,6.,2.7,1.2,1.847,0xe9e0bf,0x476373);
        if(sail){
            yard(1.4,0,1.72,1.4,0,16.,.177,ink);
            V p=q(1.42,0.,15.961),v=q(-5.63,-1.79,3.48),a=q(1.42,0,3.43),m=q(-.983,-1.2,8.9);
            s.p.tri(p,v,m,0xf8e4c3);s.p.tri(v,a,m,dye);s.p.tri(p,m,a,0xffefce);
            s.p.tri(q(1.74,0,14.14),q(2.27,0,3.228),q(6.11,.24,1.967),0xf0cd94);
            s.p.pen(p,v,.55,C(0x333e50,.75));s.p.pen(v,a,.74,ink);
            pennant(s,p,1.85,0xc54c3c,key,false,velocity);
        }else{
            wheelhouse(1.28,3.24,2.478,1.83,1.761,dye);
            flag(-5.54,0,1.24,4.81,1.943);
        }
    }
};
template<class F> inline void boatPaths(F pass){
    pass(geo(40.6066,-74.0456),{.179,5.894},77.35,33751,0xa64f3b,3,164.12);
    pass({-704,-241},{-.614,5.31},42.2,634,0xffd781,0,68.);
    pass({-747,-801},{-.362,3.11},131.3,834,0xd69e49,2,101.);
    pass({-1314,341},{.765,-2.09},44.,1256,0xb36a54,3,132.);
    pass({-984,155.},{-1.322,-5.94},42.,748,0xf3d2a4,4);
    pass({-1036,-423.},{.274,2.71},43.,430,0xf1ddae,5);
    pass({-1181,-603.},{.25,3.13},44.,7021,0xf4e1b5,5);
    pass({-857.,-618.},{.624,-3.54},49.,471,0xd55541,1);
    pass({-912.,-1314.},{-.51,-3.71},42.,736,0xc58468,3,174.);
    pass({-47.4,-1731.},{2.36,5.41},129.,5731,0xe49a45,0);
    pass({-412.,-1081.},{3.33,-6.89},124.,682,0xf9e4bf,4);
    pass({-423.1,-2330.},{-2.72,1.19},114.,619,0xbf6843,3,162.);
    pass({-1338.,-2123.},{1.7,-.73},128.,161,0xe5c896,2,94.);
    pass({-1159.,-2478.},{-5.16,-1.97},134.,877,0xfbe1a2,4);
    pass({-661.,-1466.},{1.61,-2.04},130.,716,0xf0dab7,5);
    pass({-639.,-1591.},{1.33,-1.76},130.,624,0xfcc67b,5);
    pass({-954.,-1924.},{1.28,-1.53},130.,531,0xf1e6c2,5);
    pass({-612.,-2867.},{.161,2.67},45.,814,0xba5337,3,133.);
    for(int j=0;j<29;j++){
        Dice r(738,j);
        P p{r(-1461.,-889.),(j+1)*245.+r(-81.,62.)};
        if(j==23)p.x+=174.;
        pass(p,{r(-.197,.24),r(1.72,3.68)*r.sign()},80.,16567+j,0xdda769,r.chance(.38)?2:3,r(106.,184.));
    }
    for(int j=0;j<35;j++){
        Dice r(126,j);
        P p{r(-1614.,513.),-3562.-j*108.-r(38.,72.)};
        if(j==26||j==20)p.x+=111.;
        if(j==15)p.x-=55.;
        pass(p,{r(-.68,.626),r(1.45,3.38)*r.sign()},80.,642+j,0xbd6d53,r.chance(.297)?2:3,r(81.,166.));
    }
}
inline void riverTraffic(Brush& s){
    double t=s.f.t;
    auto pass=[&](P at,P speed,double when,U id,C trim,int type,double length=21.){
        P p=at+speed*(t-when);P d=unit(speed);
        double w=size(speed);
        if(!s.see(p,max(154.,length*1.2)+w*26.,5.))return;
        Ship vessel(s,p,d,id,trim);
        if(type==0)vessel.steamer(w);
        if(type==1)vessel.tug(w,false);
        if(type==2)vessel.tug(w,true);
        if(type==3)vessel.coaster(length,length*.154,true,w);
        if(type==4||type==5)vessel.launch(w,type==5);
    };
    boatPaths(pass);
}
}
