#pragma once
#include "crew.h"

namespace wire::twins {
// On the occupied landings the glass is a wash over a shallow room.
// The eyes follow the man rather than the travelling camera.
enum Tenant { Empty,Bookkeeper,Typist,Porter,Fitter };
inline Tenant tenantAt(bool north,int row,int col){
    if(north){
        if(!row){
            if(col==-29)return Bookkeeper;
            if(col==-27)return Fitter;
            if(col==-19||col==11)return Porter;
            if(col==-18||col==-3)return Typist;
        }
        if(row==3&&col==-24)return Porter;
        if(row==3&&col==-25)return Typist;
        if(row==4&&col==-19)return Fitter;
    }else{
        if(!row){
            if(col==28||col==3)return Typist;
            if(col==26||col==-14)return Fitter;
            if(col==20)return Bookkeeper;
        }
        if(row==3&&col==24)return Bookkeeper;
        if(row==3&&col==23)return Porter;
        if(row==4&&col==11)return Fitter;
    }
    return Empty;
}
struct Watcher {
    Studio& s;
    const Tower& tower;
    const Basis pane;  // origin at the glass, y=0 at the top of the opening
    const Tenant role;
    const double grain;
    const int seed;
    Canvas& c;
    const bool near;
    Watcher(Studio& frame,const Tower& t,Basis p,Tenant who,int key):
        s(frame),tower(t),pane(p),role(who),grain(s.scale(pane.p(0,-1.167,-.18))),seed(key),
        c(s.c),near(grain>42.){}
    void interior()const{
        C darkness=role==Fitter?C(0x2b343e):C(0x2b2a34);
        auto p=[&](double x,double y,double z){return pane.p(x,y,z);};
        constexpr double w=.505;
        C light=role==Typist?C(0xaa6746):C(0xd29e65);
        s.rect(pane,-w,-2.62,w,.09,-1.87,0x473e40);
        s.slab(pane,-w,w,-1.88,.0,-2.612,C(0x75665b));
        s.slab(pane,-w,w,-1.88,.0,.079,C(0x5c514d));
        for(int j:{-1,1}){
            double x=w*j;
            c.quad(p(x,-2.616,.004),p(x,-2.616,-1.881),p(x,.087,-1.881),p(x,.087,.004),
                   darkness,mix(darkness,light,.44),mix(darkness,light,.63),darkness);
            s.rect(pane,min(.241*j,.299*j),-2.47,max(.241*j,.299*j),.03,-.032,C(0x282d3b));
            c.line(p(.237*j,-2.473,-.022),p(.237*j,.028,-.022),.011,C(0x91816f),.065);
        }
        s.rect(pane,-.442,-.72,.463,-.557,-1.866,C(0xffd58f));
        s.rect(pane,-.434,-.49,.409,-.42,-1.862,C(0xceb587));
        s.slab(pane,-.466,.498,-1.716,-.747,-1.716,C(0x936e59));
        s.rect(pane,-.49,-2.22,.499,-1.712,-.744,C(0x66534a));
        if(near){
            for(int i=0;i<5;i++){
                double x=-.33+.098*i,h=hash(seed,i,899);
                s.rect(pane,x,-1.715,x+.078,-1.444-.126*h,-1.19,
                       mix(C(0x40565e),C(0x97644a),h));
                s.rect(pane,x+.009,-1.653,x+.058,-1.614,-1.176,0xcdb386);
            }
        }
        // Keep the slats well above his eyes. Their tape moves a little on
        // the convection current from a warm crack in the frame.
        int blades=role==Bookkeeper?4:role==Typist?5:6;
        for(int i=0;i<blades;i++){
            double y=-.048-.057*i;
            s.rect(pane,-.283,y-.037,.286,y,-.072,mix(C(0xb29874),C(0x846d56),i/double(blades)));
            c.line(p(-.288,y-.037,-.056),p(.285,y-.037,-.056),.012,C(0x514746));
        }
        for(int j:{-1,1}){
            V q=p(j*.196,.007,-.049);
            V d=q-Y*(.065*blades+.011);
            c.line(q,d,.009,C(0x665850));
            if(j<0&&near){
                V end=d+pane.u*(.007*sin(s.f.t*2.16))-.37*Y;
                c.line(d,end,.0053,C(0xf0ce94));
                c.dot(end,.011,C(0xb7874c));
            }
        }
    }
    void witness()const{
        double t=s.f.t;
        bool north=tower.northward;
        double sign=north?1.:-1.;
        bool woman=role==Typist,uniform=role==Fitter,older=role==Bookkeeper;
        Roofer r(s,tower);
        Study set(r);
        double h=hash(seed,133),phase=t*(1.18+.31*h)+h*5.97;
        double breath=.009*sin(phase);
        double rise=north?action(t,84.,90.,103.66,110.):action(t,18.56,20.81,28.9,34.2);
        double crane=north?action(t,92.24,94.23,95.31,98.11):action(t,23.6,24.92,26.1,27.87);
        double alarm=north?action(t,111.06,112.74,114.87,116.78):action(t,62.8,65.76,70.3,76.3);
        double goBack=action(t,119.16,121.23,135.,142.8);
        double lean=.026*rise+.019*alarm;
        double eyeHeight=-(older?1.198:woman?1.281:1.326)+.116*rise+.039*crane+breath;
        V hip=pane.p(.091*sign,-2.036,-.409),shoulder=pane.p((north?.118:-.074),eyeHeight-.224,-.281+lean);
        V face=pane.p((north?.186:-.086)+.013*sin(phase*.441),eyeHeight,-.192+lean);
        V focus=cable(s.f.load.x,s.f)+Y*(1.36-.536*action(t,63.,66.,71.,75.));
        V f=norm(focus-face);
        f=norm(f+pane.u*(.098*sin(.92*phase)-sign*.186*goBack)+Y*(.062*crane+.04*alarm));
        V side=norm(cross(f,Y)),up=norm(cross(side,f));
        double bank=.024*sin(phase*.671)+sign*(.154*crane+.064*goBack);
        side=norm(side*cos(bank)+up*sin(bank));up=norm(cross(side,f));
        Basis head{face,side,up,f};
        V spine=norm(shoulder-hip),across=norm(cross(norm(hori(f)*.54+pane.w*.46),Y));
        V chest=norm(cross(spine,across));
        if(dot(chest,pane.w)<0.)chest=-chest;
        Basis body{hip,across,spine,chest};
        C flesh=woman?C(0xd98b61):uniform?C(0xad694e):older?C(0xc78660):C(0x915940);
        C hair=woman?C(0x493340):older?C(0x5f5149):C(0x302837);
        C coat=uniform?C(0x506377):woman?C(0x8a4948):older?C(0xaeaa9a):C(0x636766);
        C bright=mix(coat,cream,.36);
        double h0=len(shoulder-hip);
        set.shape(body,{.0,h0*.256,0.},{.161,.319,.102},coat,10,5);
        set.shape(body,{0,h0*.695,.0},{.206,h0*.367,.143},coat,12,7);
        set.limb(shoulder-Y*.047,face-up*.058,.062,.059,flesh);
        V knot=shoulder+chest*.133-Y*.086;
        for(int j:{-1,1}){
            V outer=shoulder+across*(j*.087)+chest*.062+Y*.013;
            c.tri(outer,knot+across*(j*.059)-Y*.029,knot,bright,.33);
        }
        if(!woman){
            c.taper(knot,knot-spine*.262+chest*.007,.021,.049,older?C(0x6f3c3b):C(0x2c303d),.37);
        }else{
            c.path({knot+across*.067+Y*.039,knot-Y*.059,knot-across*.072+Y*.037},.011,0xd4b076,.46);
        }
        // A broken dark silhouette of the hair, then the lit cheek inside.
        set.shape(head,{0,.018,-.028},{.087,.112,.084},hair,12,6);
        set.shape(head,{.0,-.007,.016},{.079,.106,.091},flesh,15,8);
        set.shape(head,{.0,.073,-.011},{.086,.059,.098},hair,12,6);
        if(woman){
            set.shape(head,{.0,-.013,-.071},{.103,.138,.081},hair,11,7);
            set.shape(head,{-.003,.077,.047},{.082,.042,.056},hair,12,5);
        }
        auto H=[&](double x,double y,double z){return head.p(x,y,z);};
        for(int j:{-1,1}){
            if(woman){
                set.shape(head,{.075*j,-.028,.003},{.026,.104,.07},hair,8,5);
                c.nib(H(j*.091,.06,-.01),H(j*.103,-.044,.053),1.31,.25,C(0xa6654b,.74));
            }
            V ear=H(.079*j,-.014,.001);
            c.dot(ear,.019,flesh,.22);
            if(woman)c.dot(ear-Y*.017,.009,0xffd883,.41);
            V A=H(.012*j,.036,.097),B=H(.058*j,.031,.076);
            c.nib(A,B,1.14,.51,ink,.44);
            V eye=H(.034*j,.016,.1);
            c.nib(H(.016*j,.014,.099),H(.047*j,.016,.091),.75,.47,ink,.66);
            c.dot(eye,.0056,C(0x322738),.81);
            if(older&&near){
                s.arc(head,j*.034,.017,.109,.026,.019,.02,tau,.0054,C(0x433735),11);
                c.line(H(.056*j,.027,.109),ear+Y*.016,.005,ink,.45);
                c.nib(H(.025*j,.034,.115),H(.048*j,.03,.115),.74,.21,cream,.71);
            }
            c.tri(H(.003,.034,.1),H(.014*j,-.022,.106),H(.0,-.018,.129),
                  j>0?mix(flesh,cream,.31):mix(flesh,ink,.2),.55);
            c.nib(H(.0,-.046,.107),H(.023*j,-.045+.003*goBack,.101),.93,.46,ink,.73);
        }
        if(older)c.line(H(-.011,.024,.111),H(.011,.024,.111),.0067,ink,.4);
        if(near)for(int j=-4;j<=4;j++){
            double x=j*.017;
            c.taper(H(x,.061,.081-.17*abs(x)),H(x-.012,.107,.051),.008,.003,
                      j%3?hair:C(0x98816b),.32);
        }
        // The first hand is shading an eye. At the other opening, a palm
        // is flat on the pane. The second hand has not put down its coffee.
        for(int j:{-1,1}){
            V cap=shoulder+across*(j*.168)-Y*.028;
            V target=pane.p(j*.102,-1.642,-.139);
            double wave=action(t,24.,25.1,26.61,29.)+action(t,116.02,119.31,123.47,125.58);
            bool high=older?j<0:j>0;
            if(high){
                V touch=pane.p(sign*.183,eyeHeight+.065+.063*wave,-.039);
                V temple=H(j*.101,.034,.098);
                if(older)target=mix(H(j*.11,.041,.082),H(j*.065,.078,.105),rise*.881+.105);
                else if(woman||uniform)target=touch;
                else target=mix(temple,touch,crane);
            }else target=knot+across*(.077*j)+chest*.048-Y*(.166-.036*rise);
            double safe=dot(target-pane.o,pane.w)+(high?.047:.069);
            if(safe>0.)target=target-pane.w*safe;
            V elbow=hinge(cap,target,-Y+across*(j*.4)-pane.w*.151,.282,.258);
            auto behind=[&](V p,double clearance){
                return p-pane.w*max(.0,dot(p-pane.o,pane.w)+clearance);
            };
            elbow=behind(elbow,.089);
            cap=behind(cap,.091);
            set.limb(cap,elbow,.072,.061,coat);
            set.limb(elbow,target,.063,.035,coat);
            set.limb(mix(elbow,target,.862),target,.044,.041,bright);
            c.dot(target,.038,flesh,.29);
            if(high){
                V finger=older?head.u*(-j):Y;
                V spread=older?head.v:pane.u;
                for(int k=0;k<4;k++){
                    double dx=(k-1.5)*.016;
                    V a=target+spread*dx,b=a+finger*(.082-.004*sq(k-1.29))+spread*dx*.43;
                    a=behind(a,.019);b=behind(b,.016);
                    c.taper(a,b,.0171,.0117,flesh,.38);
                    c.taper(b,b-finger*.022,.006,.004,mix(flesh,cream,.36),.41);
                }
            }else if(older||uniform){
                V cup=target+Y*.008+pane.w*.012;
                s.tube(cup-Y*.038,cup+Y*.057,.042,0xabc0bd,9);
                s.plate(cup+Y*.058,pane.u*.038,pane.w*.038,0x47393a,10,.043);
            }
        }
    }
    void paint()const{interior();witness();}
};
} // namespace wire::twins
