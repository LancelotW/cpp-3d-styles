#pragma once
#include "performance.h"
#include "cues.h"
namespace gazette::beat {
// Hands solve to the marks, shoulders move with the rib cage. A braced
// elbow has a completely different plane from the one making a request.
inline void fitArm(Officer& o,int i,V shoulder,V target,V tip,V back,V bend){
    Hand& h=o.hand[i];
    h.anchor=shoulder;
    V d=norm(tip);
    double limit=.5978*o.scale;
    if(len2(target-shoulder)>limit*limit)target=shoulder+norm(target-shoulder)*limit;
    h.wrist=target;h.palm=target+d*(.073*o.scale);h.tip=target+d*(.175*o.scale);
    h.up=plane(back,d);
    h.elbow=hinge(shoulder,target,bend,.311*o.scale,.293*o.scale);
}
// The heavier man has one thumb hooked at his belt. The younger man
// behind him is already on his forward foot, bent at the waist to call.
inline void menBehind(Officer& o,const Page& p,int who){
    if(!who)return;
    double t=p.time;
    bool radio=who==1;
    double retreat=radio?smooth(49.19,50.18,t):smooth(49.244,50.632,t);
    double listen=p.shot==Hush?pulse(48.99,49.63,50.32,51.47,t):0.;
    double breath=sin(3.416*t+(radio?1.57:0.));
    V X0=o.F,R=o.Rt;
    V weight=R*(radio?-.036+.066*retreat:.016-.055*retreat)+X0*(radio?.014-.027*retreat:.045-.075*retreat);
    weight.y=-.007-.018*listen+(radio?0.:-.022*(1.-retreat));
    V step=radio?X0*.091:X0*(-.097);
    o.hip+=weight;
    for(int i=0;i<2;i++){
        Leg& f=o.leg[i];int j=i?1:-1;
        V foot=step*j+R*(j*(radio?.023:.044));
        f.step.print+=foot;f.ankle+=foot;f.heel+=foot;f.toe+=foot;
    }
    // Permit the pelvis to sink just far enough to keep the opposite
    // leg from locking as his weight moves from one heel to the other.
    for(int i=0;i<2;i++){
        auto& f=o.leg[i];int j=i?1:-1;
        V hip=o.hip+R*(j*(radio?.115:.096)*o.scale);
        double y=f.ankle.y+sqrt(max(.006,sq(.874*o.scale)-len2(hori(hip-f.ankle))));
        if(y<o.hip.y)o.hip.y=y;
    }
    for(int i=0;i<2;i++){
        auto& f=o.leg[i];int j=i?1:-1;
        f.hip=o.hip+R*(j*(radio?.115:.096)*o.scale);
        f.knee=hinge(f.hip,f.ankle,X0+R*(j*.253),.443*o.scale,.437*o.scale);
    }
    double rot=radio?.223*listen+.138:-.14+.172*listen;
    V front=X0*cos(rot)+R*sin(rot);
    o.B=norm(Y+front*((radio?.061:.232)*(1.-retreat)+(radio?.017:.044)*retreat)+R*((radio?-.04:.064)+listen*.06));
    o.A=plane(front,o.B);o.S=norm(cross(o.A,o.B));o.neck=o.hip+o.B*((radio?.568:.582)*o.scale+breath*.0026)+o.A*.008;
}
inline void posture(Officer& o,const Page& p,int id){
    double t=p.time;
    V side=norm(cross(o.A,o.B));
    for(int i=0;i<2;i++){
        int j=i?1:-1;
        Hand& h=o.hand[i];V a=h.anchor,w=h.wrist,d=norm(h.tip-w),back=h.up;
        V hint=plane(h.elbow-a,norm(w-a));
        auto& g=o.head;
        if(id==0){
            double beck=pulse(21.784,22.678,25.19,25.972,t);
            double crook=pulse(22.664,23.01,23.108,23.514,t)+pulse(23.65,23.974,24.08,24.55,t);
            double reach=p.shot==Reach?o.reach:0.;
            V move=side*(.005*j)+o.B*.004;
            if(!i){
                move+=o.A*(.023*reach+.013*beck)+Y*(.016*beck-.007*crook);
                move+=side*(-.014);
                if(p.shot==Beckon){
                    hint=norm(hint-o.S*.163*beck);
                    w-=Y*(.034+.047*crook)*beck;
                    w+=o.F*(.011*beck+.032*crook);
                    h.spread=mix(h.spread,.54-.467*crook,beck);
                    h.fold=mix(h.fold,.12+.594*crook,beck);
                    d=norm(d-o.S*.123*beck+Y*.083*beck);
                    back=norm(back-o.S*.18*beck+Y*.058*beck);
                }
                if(p.shot==Reach||p.shot==Return){
                    // Lead the reach with the scapula. Each attempt to
                    // take his hand loads the far shoulder a little more.
                    double test=pulse(27.43,27.943,28.059,28.578,t);
                    double tryAgain=pulse(28.967,29.542,29.798,30.573,t);
                    double ready=pulse(26.006,26.951,30.322,31.826,t);
                    move+=o.A*(.025*ready+.023*test+.041*tryAgain)
                         -o.B*(.013*ready+.008*tryAgain)+side*(.012*ready);
                    w+=o.F*(.013*ready+.042*test+.059*tryAgain)+Y*(.023*test+.041*tryAgain);
                    double early=pulse(25.139,25.98,26.376,27.196,t);
                    double push=pulse(26.249,27.192,30.517,31.546,t);
                    // He gives way almost imperceptibly as it dawns on him
                    // there is no bridge to the other man's outstretched pole.
                    double under=pulse(27.628,29.132,30.582,31.403,t);
                    double empty=pulse(28.836,30.365,30.942,31.709,t);
                    w+=o.F*(.027*reach)-Y*(.054*push+.032*under+.153*empty)-o.Rt*(.024*push);
                    double collect=pulse(30.991,32.014,34.627,35.53,t);
                    V retreat=o.hip+o.A*.174-side*.116+o.B*.286;
                    w=mix(w,retreat,collect);
                    hint=norm(mix(hint,-Y*.27-o.F*.767-o.Rt*.651,collect));
                    d=norm(d+Y*(.034*reach+.248*early));
                    h.spread=mix(h.spread,.31+.16*o.reach,push);
                    h.fold=mix(h.fold,.107+.072*sin(t*4.),push);
                    // Offer the unprotected palm. A late turn of the
                    // thumb keeps its silhouette clear of the forefinger.
                    back=norm(mix(back,-o.S*.91+Y*.26+o.F*.241,pulse(25.63,26.43,30.863,31.89,t)));
                }
            }else{
                double land=seat(o,p);
                move+=o.A*(.021*o.brace);
                if(p.shot==Reach||p.shot==Return||p.shot==Beckon){
                    // The arm goes forward before the hand bears down.
                    // Release once the hips have begun to take the weight.
                    V mark={span+.269,northRise+.042,-.784};
                    double extension=land+.237*land*(1.-land);
                    w+=(planted-mark)*extension;
                    w+=Y*(.046*sin(pi*land));
                    if(p.shot==Beckon)w+=Y*(.017*pulse(24.721,24.971,25.293,25.969,t));
                    double load=smooth(.17,.992,land);
                    double tilt=smooth(.14,.873,land);
                    V loose=-Y+o.F*.213-o.Rt*.108;
                    d=norm(mix(norm(loose),handaxis,tilt));
                    back=norm(mix(o.Rt+o.F*.282,handback,tilt));
                    if(land>=.9999999&&len(w-planted)<.00003)w=planted;
                    V brace=norm(o.Rt*.931-o.F*.223-Y*.141);
                    hint=norm(mix(hint,brace,smooth(.08,.961,land)));
                    h.spread=mix(.17,.52,load);h.fold=mix(.389,.10,load);
                    move+=o.F*(.016*land);
                    if(p.shot==Return){
                        // The fingers peel over the trim. Keep the wrist
                        // near it until the heel of the hand has cleared.
                        double q=smooth(roofcue::letGo,35.209,t);
                        V rest=o.hip+o.Rt*.251+o.F*.061+Y*.027;
                        w=cubicPoint(planted,{41.354,2.02,-.851},{41.948,2.034,-.916},rest,q);
                        w+=Y*(.055*pulse(34.174,34.473,34.811,35.218,t));
                        w=mix(w,rest,smooth(35.187,35.324,t));
                        double relax=smooth(34.601,35.181,t);
                        d=norm(mix(handaxis,-Y+.28*o.F,relax));
                        back=norm(mix(handback,o.Rt+o.F*.271,relax));
                        hint=norm(o.Rt*(.939+.198*sin(pi*q))-o.F*(.216+.526*q)-Y*(.147+.807*sin(pi*q)));
                        h.fold=.088+.278*relax;h.spread=.427-.295*relax;
                    }
                }
            }
            a+=move;
            if(len(w-a)>.5965*o.scale){
                auto delta=w-a;double f=len(delta);
                a+=norm(delta)*(f-.5965*o.scale);
            }
        }else if(id==1){
            double seat=smooth(roofcue::switchOff,roofcue::radioDown,t);
            if(p.shot!=Hush)seat=1.-o.radio;
            double shifting=sin(seat*pi);
            a=o.neck-o.B*(i?.056:.067)+side*(j*.209)+o.A*.011;
            if(i==0){
                V head=g.p(-.165,-.141,.142);
                V belt=o.hip-side*.16+o.A*.229+Y*.191;
                w=mix(head,belt,seat)+o.F*(.117*shifting);
                d=norm(o.F*(1.-.12*shifting)+Y*(.243+.033*seat)+side*.178);
                back=norm(-side+o.F*.206-Y*.061);
                hint=norm(-Y+o.A*.48-side*(.651-.10*seat));
                h.fold=.76;h.spread=.053;h.style=Handset;
            }else{
                w=o.hip+side*(.18+.018*seat)+o.A*(.162-.024*seat)+o.B*(.197-.025*seat);
                d=norm(-Y+o.A*.189-side*(.774-.162*seat));
                back=norm(side*.65+o.A*.92);
                hint=norm(-o.A+side*.74-Y*.14);
                h.fold=.367;h.spread=.116;h.style=Waist;
            }
        }else{
            double k=smooth(roofcue::callEnds+(i?.022:-.236),50.571+(i?.181:0.),t);
            if(p.shot==Air)k=1.;
            double travel=sin(k*pi);
            double facing=smooth(.017,.942,k);
            a=o.neck+side*(j*.182)-o.B*(.041+.026*k)+o.F*(.033*(1.-k));
            V box=g.p(.097*j,-.168-.004*j,.106+.003*j);
            V hip=o.hip+side*(j*(i?.216:.173))+o.F*(i?.101:.204)+Y*(i?-.027:.112);
            w=mix(box,hip,k)+o.F*(.204*travel)+o.S*(.027*travel*j);
            V start=norm(g.v*.813+g.w*.517-g.u*.158*j);
            V hold=norm(-Y*(i?.96:.796)-side*(j*(i?.08:.31))+o.F*(i?.121:.41));
            d=norm(mix(start,hold,facing)+o.F*(.777*sin(pi*facing)));
            back=norm(mix(g.u*j-g.w*.216+g.v*.191,o.S*j+o.F*(i?.22:.72),k));
            hint=norm(-Y+o.S*((.598-.098*k)*j)-o.F*(.466+.616*k));
            h.spread=.31+.039*travel-.21*k;
            h.fold=.146+.262*smooth(.23,1.,k);
            h.style=Relaxed;
        }
        fitArm(o,i,a,w,d,back,hint);
        finishArm(o,p,id,i);
    }
}
}
