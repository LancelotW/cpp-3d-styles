#pragma once
#include "atelier.h"

namespace wire::twins {
// The first man is the one who nearly gets there. His partner arrives
// carrying the radio. Each contact lists a time, an ankle print along
// the deck and the side of the body (+1 anatomical right).
struct Print {double t,x,z;int sign;};
inline constexpr Print captainWalk[]={
    {82.68,51.782,-3.42, 1},{83.14,51.19,-3.23,-1},
    {83.61,50.541,-3.071,1},{84.09,49.943,-2.92,-1},
    {84.59,49.284,-2.734,1},{85.08,48.637,-2.541,-1},
    {85.57,48.04,-2.395,1},{86.077,47.448,-2.253,-1},
    {86.603,46.856,-2.113,1},{87.14,46.308,-1.921,-1},
    {87.734,45.751,-1.768,1},{88.339,45.363,-1.616,-1},
    {88.994,45.552,-1.674,1},
    // Little testing steps once the wire walker is within speaking range.
    {103.47,45.049,-1.49,1},{104.15,44.552,-1.358,-1},
    {104.79,44.084,-1.162,1},{105.41,43.603,-1.026,-1},
    {106.05,43.177,-.875,1},{106.71,42.768,-.749,-1},
    {107.44,42.337,-.656,1},{108.27,42.037,-.581,-1},
    {109.11,41.887,-.623,1},
    {122.17,42.308,-.704,1},{122.909,42.197,-.612,-1},
    {129.415,42.591,-.892,1},{130.109,42.343,-.801,-1}
};
inline constexpr Print partnerWalk[]={
    {85.36,51.742,-3.42,-1},{85.87,51.064,-3.101,1},
    {86.39,50.401,-2.799,-1},{86.921,49.80,-2.381,1},
    {87.462,49.205,-1.884,-1},{88.019,48.682,-1.413,1},
    {88.594,48.171,-.892,-1},{89.17,47.67,-.326,1},
    {89.754,47.18,.22,-1},{90.337,46.66,.727,1},
    {90.912,46.199,1.211,-1},{91.482,45.644,1.309,1},
    {92.037,45.173,1.228,-1},{92.596,44.721,1.153,1},
    {93.163,44.283,.997,-1},{93.786,43.986,.916,1},
    {94.52,44.181,1.051,-1},
    {124.482,44.379,1.253,-1},{125.156,44.297,1.161,1}
};
inline double action(double t,double a,double b,double c,double d){
    return smooth(a,b,t)*smooth(d,c,t);
}
inline double cusp(double t,double centre,double duration){
    double u=(t-centre)/duration;return bump(u);
}
inline V footPoint(Print a,bool leader){
    V forward=norm(V{-1,0,leader?.206:-.173});
    double gap=leader?.121:.152;
    return {a.x+cross(forward,Y).x*gap*a.sign,northDeck,a.z+cross(forward,Y).z*gap*a.sign};
}
struct Step {
    V print,dir;
    double toe=0.,rise=0.,gain=0.,wave=0.,strike=0.,carry=0.;
};
inline Step gait(const Print* sequence,int n,bool lead,int j,double t){
    auto trial=[&](Print p){
        V point=footPoint(p,lead);
        double swivel=lead?.237:-.179;
        if(lead&&p.t>=108.)swivel=.093;
        if(lead&&p.t>=122.)swivel=.18;
        if(!lead&&p.t<91.5)swivel=.726;
        if(lead&&p.t<85.4)swivel=.296;
        V dir=norm(V{-1,0,swivel-j*(lead?.117:.165)});
        return Step{point,dir};
    };
    Step old=trial({-916.,51.969,-3.427,j});
    for(int i=0;i<n;i++){
        auto a=sequence[i];
        if(a.sign!=j)continue;
        auto land=trial(a);
        double interval=i?std::min(.809,a.t-sequence[i-1].t):.662;
        double start=a.t-.862*interval;
        if(t>=a.t){
            old=land;
            old.strike=cusp(t,a.t,.187);
            old.toe=.064*smooth(a.t+.117,a.t,t);
        }else if(start<t+.137){
            double k=sat((t-start)/(.862*interval));
            double h=cubic(k),l=cubic(sin(k*pi));
            double stride=len(old.print-land.print);
            double breath=sat(stride/.864);
            double push=smooth(start-.123,start+.013,t)*smooth(.436,.031,k);
            V point=mix(old.print,land.print,h);
            point+=cross(old.dir,Y)*(.018*j*l*breath);
            V dir=norm(mix(old.dir,land.dir,h));
            double backward=dot(land.print-old.print,dir)<0?-1.:1.;
            double pitch=backward*(-.387*push-.349*cusp(k,.305,.344)+.204*cusp(k,.893,.267))*breath;
            pitch=mix(pitch,.064,smooth(.845,1.,k));
            double sole=.094*l*l*breath+.0049*l;
            return {point,dir,pitch,sole,l*breath,backward*breath*l,cusp(t,a.t,.187),k};
        }else return old;
    }
    return old;
}

// Inverse kinematics, choosing the plane in which the point of the elbow
// or the patella should be carried. The limb never bends through the chest.
inline V hinge(V base,V tip,V hint,double l,double r){
    V d=tip-base;
    double span=max(.001,len(d));
    V axis=d/span;
    double x=clamp((sq(span)+sq(l)-sq(r))/(2*span),0.,l);
    double height=sqrt(max(.0006,sq(l)-sq(x)));
    V off=norm(hint-axis*dot(hint,axis));
    return base+axis*x+off*height;
}
enum Hold {Relaxed,Extend,Rail,Handset,Waist};
struct Hand {
    V anchor,elbow,wrist,palm,tip,up;
    double spread=0.,fold=0.;
    Hold style=Relaxed;
};
struct Leg {
    Step step;
    V hip,knee,ankle,heel,toe;
    V axis,across,up;
};
// Coordinates for a posed figure use his anatomical right, up and forward.
struct Officer {
    bool captain;
    double t,scale;
    V aim;
    V F,Rt,B,A,S;
    V foot,hip,neck,chin,face,top;
    Basis head;
    Leg leg[2];
    Hand hand[2];
    double load,shift,breath,lean,duck,reach,brace,radio,blink,anger,walk,turn;
    double mass;
    Officer(bool primary,const Frame& f):captain(primary),t(f.t){
        scale=primary?1.:.974;
        mass=primary?1.:1.228;
        auto sequence=primary?captainWalk:partnerWalk;
        int n=primary?int(std::size(captainWalk)):int(std::size(partnerWalk));
        auto lhs=gait(sequence,n,primary,-1,t),rhs=gait(sequence,n,primary,1,t);
        leg[0].step=lhs;leg[1].step=rhs;
        V centre=(lhs.print+rhs.print)*.5;
        // The sternum travels between strides even while both feet are
        // down. The toes and heels themselves remain at their prints.
        foot=centre*8.;
        int total=8;
        for(int d=1;d<7;d++)for(int j:{-1,1}){
           double time=t+j*d*.051;
           V a=gait(sequence,n,primary,-1,time).print,b=gait(sequence,n,primary,1,time).print;
           foot+=(a+b)*(.5*(7-d));
           total+=7-d;
        }
        foot/=double(total);
        auto artist=cable(f.load.x,f);
        aim=artist+Y*(1.504-.622*action(t,63.,67.,71.3,75.8));
        double support=lhs.gain-rhs.gain;
        double stride=lhs.gain+rhs.gain;
        double moving=primary?action(t,82.,82.3,87.8,89.2)+action(t,102.41,103.16,108.41,109.56):
                              action(t,84.39,85.3,93.61,94.94);
        double aside=primary?action(t,95.88,96.431,96.884,97.28):
                         action(t,96.01,97.04,99.6,100.69)+action(t,115.61,116.71,117.24,118.33);
        double take=primary?.0:action(t,105.15,106.27,107.71,108.87);
        double laugh=primary?smooth(121.34,123.,t):smooth(120.9,122.43,t);
        double look=primary?action(t,118.015,118.547,118.982,119.831):
                         action(t,117.27,117.94,119.116,119.81);
        double direction=primary?mix(.16,.302,moving):mix(-.224,.741,moving);
        if(primary)direction+=.042*smooth(107.,109.,t)-.286*aside-.115*laugh;
        else direction+=.183*aside-.072*take;
        F=norm(V{-1.,0.,direction});Rt=cross(F,Y);
        walk=moving*std::tanh(dot(rhs.print-lhs.print,F)*(primary?2.17:1.826));
        double side=primary?1.:-1.;
        double rate=primary?1.741:1.526;
        breath=sin(rate*t+side*1.712);
        double waiting=primary?action(t,90.4,92.09,100.4,102.52):
                         action(t,93.31,94.4,112.9,113.9);
        brace=primary?action(t,110.39,111.487,119.86,121.46):0.;
        reach=primary?action(t,111.212,112.406,115.57,116.877):0.;
        duck=primary?cusp(t,118.18,.628):.34*cusp(t,118.634,.532);
        radio=primary?0.:action(t,94.33,95.65,101.69,103.061)+action(t,113.71,115.21,120.02,121.8);
        shift=.012*sin(t*1.26)+.023*waiting*side+.035*support+.029*reach;
        load=(primary?.922:.91)*scale+.012*stride-.009*(lhs.strike+rhs.strike)+.004*breath;
        load-=.021*brace+.088*duck+.014*look;
        double drift=.017*sin(t*1.219+1.09*side)+.052*waiting;
        double carry=primary?.013-.087*brace+.011*reach:.0;
        hip=foot+Y*load+Rt*shift+F*(carry+drift);
        double advance=primary?action(t,108.181,110.783,115.61,117.762):.5*take;
        lean=(primary?.034:.077)+.048*moving+.009*breath+.105*advance+
             .167*brace+.142*reach+.016*waiting-.034*laugh+.24*duck;
        turn=.12*walk+.018*sin(t*1.047)+.082*reach-.081*radio;
        V centreDir=norm(F*cos(turn)+Rt*sin(turn));
        A=norm(centreDir*cos(lean)-Y*sin(lean)); // forward across vest
        B=norm(Y*cos(lean)+centreDir*sin(lean)); // upright along spine
        S=norm(cross(centreDir,Y));
        // Attain both planted heels without a sliding shoe or a locked knee.
        for(int j:{-1,1}){
            auto& foot=leg[j>0].step;
            double rise=max(.0,-sin(foot.toe)*.189)+max(.0,sin(foot.toe)*.074);
            V seat=hip+S*(j*(primary?.092:.117)*scale)+F*(.018*walk*j);
            V delta=hori(seat-foot.print);
            double length=.878*scale;
            double limit=northDeck+(.087+rise+foot.rise)*scale+
                         sqrt(max(.09,sq(length)-len2(delta)));
            double sag=seat.y-limit;
            hip=hip-Y*(.5*(sag+sqrt(sag*sag+.000037)));
        }
        double torsoLength=(primary?.576:.571)*scale;
        double shoulderDrop=(primary?.041:.054)*scale;
        neck=hip+B*torsoLength;
        if(primary)neck+=F*(reach*.041+.064*brace);
        V throat=neck+F*.029+B*.048;
        V target=norm(aim-throat);
        double tilt=primary?.046+.19*aside+.475*look:.116-.019*radio;
        tilt+=.033*breath-.112*stride;
        if(primary)tilt-=.141*brace+.236*duck;
        V sight=norm(target+Rt*(aside*(primary?-.872:.481))+
                     Y*tilt+F*.008);
        V ear=norm(cross(sight,Y));
        V vertical=norm(cross(ear,sight));
        double bank=(primary?.014:-.042)+.09*aside+.069*look+.013*breath+.072*radio;
        ear=norm(ear*cos(bank)+vertical*sin(bank));vertical=norm(cross(ear,sight));
        face=throat+vertical*(.113*scale)+sight*(.036*scale);
        head={face,ear*scale,vertical*scale,sight*scale};
        chin=head.p(0,-.099,.079);top=head.p(0,.197,.031);
        blink=smooth(.025,.006,abs(centred(t*(primary?.243:.287)+.342*side)));
        anger=primary?.38+.38*reach-.36*laugh:.11+.42*radio;
        for(int j:{-1,1}){
            int i=j>0;
            auto& l=leg[i];auto& step=l.step;
            double q=step.toe;
            double lift=max(.0,-sin(q)*.189)+max(.0,sin(q)*.074);
            V pivot=step.print+Y*((.087+lift+step.rise)*scale);
            l.axis=step.dir*cos(q)+Y*sin(q);
            l.up=Y*cos(q)-step.dir*sin(q);
            l.across=cross(step.dir,Y);
            l.hip=hip+S*(j*(primary?.092:.117)*scale)+F*(.018*walk*j);
            l.ankle=pivot;
            l.heel=pivot+(-.066*l.axis-.083*l.up)*scale;
            l.toe=pivot+(.187*l.axis-.073*l.up)*scale;
            l.knee=hinge(l.hip,l.ankle,F+Rt*(.082*j),.443*scale,.437*scale);
        }
        for(int j:{-1,1}){
            int i=j>0;
            auto& h=hand[i];
            V shoulder=neck-B*shoulderDrop+S*(j*(primary?.189:.214)*scale);
            shoulder+=Y*(.019*reach*(-j));
            double stroll=-.232*j*walk;
            V q=shoulder+F*((.066+stroll)*scale)-Y*(.534*scale)+S*(.052*scale*j);
            V hint=-F+Y*.181+S*(.36*j);
            V dir=norm(-Y+F*(.33+.94*stroll));
            V up=norm(S*(-j)+F*.133);
            h.fold=.461-.103*moving;
            if(primary&&j>0){
                // The far hand braces on the closed part of the parapet.
                double seat=action(t,109.9,111.47,119.97,121.46);
                double rest=action(t,90.27,91.59,100.3,102.41);
                q=mix(q,hip+S*.179+F*.107+Y*.151,rest);
                q=mix(q,V{span+.269,northRise+.042,-.784},seat);
                q+=Y*(1.288*seat*(1.-seat));
                hint=mix(hint,-Y-F*.147+S*.69,seat);
                dir=norm(mix(dir,-X-Y*.126,seat));
                up=norm(mix(up,Y,seat));
                h.spread=.49*seat;h.fold*=1.-seat;
                if(seat>.5)h.style=Rail;
            }else if(primary){
                double pinch=action(t,95.4,96.27,97.44,98.64);
                double hover=action(t,108.42,109.63,116.35,117.327);
                double abandon=action(t,119.137,119.891,120.576,121.737);
                q=mix(q,hip+F*.218-S*.097+Y*.101,pinch);
                q=mix(q,shoulder+F*.245-Y*.159-S*.084,hover);
                q+=Y*(.131*action(t,116.061,116.688,116.942,117.332));
                double bob=(.0038*sin(7.12*t)+.0088*breath)*reach;
                double signal=action(t,112.107,112.924,113.705,114.535);
                double settle=action(t,114.511,115.291,115.761,116.397);
                V call=shoulder+F*(.557+.022*signal-.016*settle)+
                    (Y*(.116+bob+.026*signal-.042*settle))-S*.036;
                q=mix(q,call,reach);
                q=mix(q,shoulder+F*.274-Y*.241-S*.101,abandon);
                hint=mix(hint,-Y-S*.535,hover*.76+.24*reach);
                // In drawing back, clear the cribbing behind his knee.
                double avoid=smooth(44.,43.5,q.x)*smooth(2.135,1.932,q.y);
                double t0=q.z+.333;
                q.z-=avoid*.5*(t0+sqrt(t0*t0+.0004));
                dir=norm(mix(dir,F-Y*.283+S*.113,.729*hover));
                dir=norm(mix(dir,F+Y*(.258+.233*signal-.084*settle)+S*.046,reach));
                up=norm(mix(up,Y*.52-S*(.76+.11*signal),reach));
                h.spread=.78*reach+.426*abandon;
                h.fold=(.42-.315*reach-.25*abandon+.191*signal+.084*settle);
                if(reach>.42)h.style=Extend;
            }else if(j<0){
                // His colleague never abandons the radio to the wind.
                V waist=hip+S*(-.139)+F*.221+Y*.194;
                V mouth=head.p(-.074,-.159,.162);
                q=mix(q,mix(waist,mouth,radio),.99-.52*moving);
                dir=norm(mix(dir,Y+F*.174,.993-.681*moving));
                hint=-Y*.854-S*.678;
                up=F*.226-S;
                h.fold=.89;h.style=Handset;
            }else{
                double atBelt=smooth(92.6,94.1,t);
                q=mix(q,hip+S*.135+F*.151+Y*.152,atBelt);
                dir=norm(mix(dir,-S*.65+F*.446-Y*.82,atBelt));
                h.fold=.514+.129*atBelt;
                hint=-F+S*.93;
                h.style=Waist;
            }
            V delta=q-shoulder;
            double scaleArm=.599*scale;
            if(len(delta)>scaleArm)q=shoulder+norm(delta)*scaleArm;
            h.anchor=shoulder;h.wrist=q;
            h.elbow=hinge(shoulder,q,hint,.311*scale,.293*scale);
            h.palm=q+dir*(.067*scale);
            h.tip=q+dir*(.166*scale);
            h.up=norm(up-dir*dot(up,dir));
        }
    }
};
} // namespace wire::twins
