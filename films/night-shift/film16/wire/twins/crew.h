#pragma once
#include "hoist.h"
namespace wire::twins {
struct Study {
    const Roofer& r;
    Studio& s;
    Canvas& c;
    bool cast;
    Study(const Roofer& roof):r(roof),s(r.s),c(r.c),cast(r.shadow){}
    // Modest, jointed silhouettes intended to reward a second look.
    void shape(Basis b,V m,V radii,C k,int count=10,int bands=6)const{
        auto centre=b.p(m.x,m.y,m.z);
        if(cast){
            r.s.relief->pipe(centre-b.v*(radii.y*.76),centre+b.v*(radii.y*.76),
                           radii.x*.96,radii.x*.92);
            return;
        }
        auto loc=[&](double y,double a){
            double d=sqrt(max(.000003,1.-y*y));
            return centre+b.u*(cos(a)*d*radii.x)+b.v*(y*radii.y)+b.w*(sin(a)*d*radii.z);
        };
        for(int j=0;j<bands;j++){
            double y0=-cos(j*pi/bands),y1=-cos((j+1.)*pi/bands);
            V u=loc(y0,0.),v=loc(y1,0.);
            for(int i=1;i<=count;i++){
                double x=i*tau/count;
                V p=loc(y0,x),q=loc(y1,x);
                V normal=norm((u+p+q+v)*.25-centre);
                if(dot(normal,s.eye-centre)>-.017){
                    C colour=s.shade(k,normal,.82);
                    c.quad(u,v,q,p,colour);
                }
                u=p;v=q;
            }
        }
    }
    void limb(V p,V q,double a,double b,C k)const{
        if(cast){r.s.relief->pipe(p,q,a,b);return;}
        V f=norm(q-p),across=norm(cross(f,abs(f.y)<.895?Y:X)),up=cross(f,across);
        V prev=across;
        for(int i=1;i<=9;i++){
            V d=across*cos(tau*i/9)+up*sin(tau*i/9);
            V n=norm(prev+d);
            double view=dot(s.eye-p,n);
            if(view>-.002)c.quad(p+prev*a,p+d*a,q+d*b,q+prev*b,s.shade(k,n));
            if(std::abs(dot(norm(s.eye-p),n))<.213)
                c.nib(p+prev*a,q+prev*b,.53,.417,ink.alpha(.63),.24);
            prev=d;
        }
        s.plate(q,across*b,up*b,s.shade(k,f),9);
        s.plate(p,across*a,up*a,s.shade(k,-f),9);
    }
    void photographer()const{
        V foot=r.b.p(5.053,.0,3.139);
        if(!cast&&!s.seen(foot+Y*.61,1.392))return;
        double t=r.time;
        double hold=action(t,14.1,19.3,29.63,31.08)+action(t,35.,36.9,44.61,46.04)+
                    action(t,63.46,64.91,71.56,73.116)+action(t,106.18,107.44,122.71,125.276)+
                    action(t,130.31,131.89,147.817,149.633);
        double arch=sin(1.941*t+.371)*.008;
        double roll=sin(.713*t)*.031;
        double knob=cusp(t,26.47,.417)+cusp(t,132.651,.45);
        double swap=smooth(129.4,132.3,t);
        V subject=cable(s.f.load.x,s.f)+Y*(1.28-.529*action(t,65.,67.,71.,75.));
        V F=norm(V{1,0,-.127+.069*swap}),A=cross(F,Y);
        Basis a{foot,A,Y,F};
        auto pt=[&](double x,double y,double z){return a.p(x,y,z);};
        C jacket=0x776f59,trouser=0x37404e,boot=0x493937,hair=0x453333,palm=0xae7253;
        // Right heel flat, left knee tucked on the tar, elbows braced.
        V hip=pt(-.018,.503,-.079);
        for(int j:{-1,1}){
            V seat=hip+A*(j*.08);
            V knee=j>0?pt(.164,.498,.402):pt(-.174,.102,-.012);
            V ankle=j>0?pt(.197,.085,.366):pt(-.158,.117,-.449);
            limb(seat,knee,.097,.086,trouser);
            limb(knee,ankle,.082,.069,trouser);
            shape(a,a.inverted(knee),{.085,.089,.084},trouser,8,5);
            shape(a,a.inverted(ankle+F*.054-Y*.031),{.067,.061,.139},boot,8,5);
            if(!cast){
                c.nib(knee+A*(.076*j),ankle+A*(.063*j),.81,.36,C(0xb9aca1,.73),.31);
                c.nib(knee+Y*.081,seat+Y*.091,.94,.24,pewter.alpha(.77),.34);
                c.line(ankle+F*.113+Y*.017-A*.056,ankle+F*.097+Y*.013+A*.054,.009,nickel.alpha(.61));
            }
        }
        V shoulder=pt(.019+roll,.975+arch-.027*hold,.126+.076*hold);
        V spine=norm(shoulder-hip),front=norm(cross(spine,A));
        if(dot(front,F)<0)front=-front;
        Basis body{hip,A,spine,front};
        shape(body,{0,.257,.006},{.203,.339,.16},jacket,12,7);
        V face=shoulder+Y*.192+F*(.093+.024*hold);
        V gaze=norm(subject-face+Y*(.216-.263*hold));
        V across=norm(cross(gaze,Y)),up=norm(cross(across,gaze));
        Basis head{face,across,up,gaze};
        limb(shoulder,face,.063,.072,palm);
        shape(head,{0,0,.018},{.087,.106,.096},palm);
        shape(head,{.002,.052,-.017},{.111,.098,.107},hair,14,6);
        shape(head,{0,-.012,-.062},{.092,.093,.07},hair,10,6);
        V watch=face+gaze*.161+across*.017+up*.016;
        V hanging=shoulder+F*.213-Y*.157+A*.071;
        V cam=mix(hanging,watch,hold);
        V view=norm(mix(F+Y*(-.35),gaze,hold)),axis=norm(cross(view,Y));
        Basis camera{cam,axis,norm(cross(axis,view)),view};
        auto lens=[&](double x,double y,double z){return camera.p(x,y,z);};
        for(int j:{-1,1}){
            V cap=shoulder+A*(j*.177);
            V wrist=j<0?lens(-.046,-.053,.098):lens(.091,.018+.031*knob,.007-.041*knob);
            V high=hinge(cap,wrist,-Y+A*(j*.545)+F*.139,.295,.258);
            limb(cap,high,.083,.076,jacket);
            shape(body,body.inverted(cap),{.081,.086,.091},jacket,9,5);
            shape(body,body.inverted(high),{.067,.071,.076},jacket,8,4);
            V cuff=mix(high,wrist,.534);
            limb(high,cuff,.071,.06,jacket);
            limb(cuff,wrist,.047,.033,palm);
            shape(camera,camera.inverted(wrist),{.046,.052,.041},palm,8,5);
            limb(mix(high,wrist,.497),cuff,.068,.066,C(0xa3997a));
            if(!cast){
                if(j<0)c.line(mix(cuff,wrist,.68),mix(cuff,wrist,.83),.081,C(0x57413a));
                c.nib(high+A*(j*.072),cap+A*(j*.073),1.23,.29,ink.alpha(.69));
                c.nib(cuff+A*(j*.056),high+A*(j*.066),.74,.22,nickel.alpha(.82));
                V shoulderLine=shoulder+A*(j*.109)+Y*.043;
                V shackle=lens(j*.088,-.01,-.018);
                V loop=mix(shoulderLine,shackle,.63)-Y*(.21-.091*(1.-hold))+A*(.013*sin(1.17*t));
                c.path({shoulderLine,loop,shackle},.012,C(0x3c3435),.29);
            }
        }
        // Black pebbled leather and a tiny nickel pentaprism. No flash.
        r.box(camera,{0,0,0},{.178,.107,.093},C(0x272933),.57,.41);
        r.box(camera,{0,.059,.003},{.181,.016,.093},C(0xa5a6a0),.72,.39);
        r.box(camera,{-.014,.078,.01},{.061,.033,.064},C(0x928a78),.81,.4);
        r.pipe(lens(.0,.0,.027),lens(.0,.0,.182),.097,C(0x34303a));
        r.pipe(lens(.0,.0,.081),lens(.0,.0,.093),.104,C(0x928b81));
        r.pipe(lens(.0,.0,.144),lens(.0,.0,.19),.105,C(0x302d31));
        if(cast){
            auto bag=a.off(-.53,0,-.312).spun(-.391);
            r.box(bag,{0,.118,0},{.409,.236,.287},oil);
            return;
        }
        r.bolt(lens(.068,.071,-.007),.011,.75);
        c.nib(lens(-.073,.069,.038),lens(.06,.069,.038),.52,1.42,cream,.42);
        c.nib(lens(.052,.077,.017),lens(.078,.082-.011*knob,-.018),.59,.91,ink,.31);
        for(int i=0;i<11;i++){
            double phi=i*.631;
            V n=across*cos(phi)+gaze*sin(phi);
            V root=face+n*.081+up*.095;
            V tip=face+n*.093+up*.042-F*(.022+.017*sin(t*3.11+i));
            c.taper(root,tip,.027,.009,i%4?hair:C(0x6e4131),.35);
        }
        for(int i=0;i<9;i++){
            double y=.072+i*.042;
            c.nib(body.p(.092,y,-.126),body.p(-.035,y+.025,-.153),.82,.19,ink.alpha(.73));
        }
        // A folded olive bag with two ochre leather straps and a spare lens.
        Basis bag=a.off(-.53,0,-.312).spun(-.391);
        r.box(bag,{0,.112,0},{.389,.216,.263},C(0x655040),.63,.57);
        r.box(bag,{0,.224,.017},{.409,.039,.291},C(0x7f6043),.74,.34);
        for(int j:{-1,1})r.box(bag,{j*.109,.243,.007},{.031,.021,.291},C(0xb58756),.83,.58);
        c.path({bag.p(.12,.26,-.077),bag.p(.034,.297,-.081),bag.p(-.128,.266,-.077)},
               .021,oil,.41);
    }
};
inline void Roofer::crew()const{
    if(!t.northward)Study(*this).photographer();
}
} // namespace wire::twins
