#pragma once
// Included in dog::action, after the common two-bone solver.
// In the portrait the camera has already eased the action clock. Counting
// out steps on the eased clock a second time makes a whole stride fit into
// just one exposure at the middle of a turn.
inline double clockAt(double u){
    return u<=0.?0.:u>=1.?1.:.5-std::sin(std::asin(1.-2.*u)/3.);
}
// Rounded toe-off and catch with a constant-speed passage between them.
// This profile gives the crossing feet most of the available screen time.
inline double passage(double start,double end,double t,double coast=.22){
    double q=clamp((t-start)/(end-start));
    if(q<coast)return .5*q*q/(coast*(1.-coast));
    if(q>1.-coast)return 1.-.5*sq(1.-q)/(coast*(1.-coast));
    return (q-.5*coast)/(1.-coast);
}
inline void getUp(Rig&m,const Cue&c){
    double q=clockAt(c.u);
    if(q<=0.||q>=1.)return;
    // Near hock sets first, then the far. As he presses away from the
    // carpet the far white paw comes underneath him before the near one.
    // The return move follows the very same floor marks in reverse.
    constexpr P flat[]={{.759,0},{.882,-.014},{-.404,0},{-.555,-.013}};
    constexpr P heel[]={{.569,-.051},{.700,-.072},{-.609,-.055},{-.739,-.077}};
    constexpr P up[]={{.102,0},{-.152,0},{-1.183,0},{-.819,0}};
    constexpr P pastern[]={{-.066,-.169},{-.049,-.169},{-.054,-.237},{-.078,-.237}};
    constexpr double from[]={.425,.081,.003,.435},to[]={.971,.699,.418,.752};
    constexpr double peak[]={.126,.115,.078,.086};
    bool home=c.t>86.;
    for(int i=0;i<4;++i){
        bool rear=i>1,far=i&1;Leg&l=m.leg[i];
        double swing=passage(from[i],to[i],q,.212);
        double lift=4.*swing*(1.-swing);
        double hump=lift*(1.+.23*(1.-2.*swing));
        P step=mix(flat[i],up[i],swing);
        if(home)step.x+=(c.x-mix(1462.,1290.,swing))/c.g;
        step.y-=peak[i]*hump;
        l.paw=step;
        P offset=mix(heel[i]-flat[i],pastern[i],swing);
        l.ankle=step+offset+P{(rear?.013:.027)*hump,-.012*lift};
        l.planted=lift<.001;
        l.toe=(rear?.36:.51)*lift*(home?.72:1.);
        l.weight=1.-ease(0.,.197,lift);
        // Guide a grounded elbow through the fold. Its rotation now
        // starts at the wrist instead of snapping in as the hips rise.
        P sleep=rear?P{-.572-far*.122,-.139}:P{.051-far*.119,-.089};
        P pivot=hinge(l.root,l.ankle,rear?.338:.278,rear?.411:.376,rear?-1.:1.);
        pivot.y=std::min(pivot.y,rear?-.103:-.074);
        if(rear){
            double a=home&&!far?ease(.271,.567,q):ease(.044,.626,q);
            P bent=mix(sleep,{far?-.748:home?-.525:-.702,-.136},ease(.014,.413,q));
            l.elbow=mix(bent,pivot,a);
        }else{
            P bent=mix(sleep,{far?-.057:.128,-.094},ease(.027,.397,q));
            double a=ease(far?.257:.393,far?.766:.872,q);
            l.elbow=mix(bent,pivot,a);
            // The hidden elbow comes up under the breast. Its tip is
            // just visible where the two wrists trade depth.
            if(far)l.elbow=l.elbow+P{.047,-.054}*arc(q,.063,.288,.544,.721);
        }
        // Preserve the thickness of the curled upper arm even where
        // the wrist is passing almost directly behind its root.
        P radial=l.elbow-l.root;
        double span=radial.len();
        if(span<.158&&span>1.e-8)
            l.elbow=l.elbow+radial*(sq(.158-span)/(.284*span));
    }
}
inline void pivotFeet(Rig&m,const Cue&c){
    double q=clockAt(c.u);
    if(q<=0.||q>=1.)return;
    double direction=q<.5?1.:-1.;
    // x is measured in the original carpet frame, so the same foot can
    // be followed through the instant its arm becomes the far arm.
    constexpr double start[]={.102,-.152,-1.183,-.819};
    // The whites change their grip one at a time, only when a rear
    // foot has taken the weight. Both brace during each lateral hop.
    constexpr double cross[]={.152,-.152,.253,-.269};
    constexpr double place[]={.342,.342,.065,.022};
    constexpr double arrive[]={.458,.458,.534,.338};
    constexpr double depart[]={.541,.541,.664,.465};
    constexpr double finish[]={.656,.656,.976,.934};
    double f=m.front,k=m.profile;
    for(int i=0;i<4;++i){
        int d=q<.5?i:i^1;
        bool rear=i>=2,far=i&1;
        auto&l=m.leg[i];
        double a=d==1?0.:passage(place[d],arrive[d],q,rear?.249:.303);
        double b=d==0?0.:passage(depart[d],finish[d],q,rear?.249:.303);
        double up=4.*a*(1.-a),down=4.*b*(1.-b),lift=up+down;
        double x=mix(mix(start[d],cross[d],a),-start[d^1],b);
        x+=(8./368.)*(c.u-(rear?.5:1.)*(a+b));
        double height=rear?((d==2?.181:.089)*up+(d==3?.183:.086)*down):
                              (.045*up+.050*down);
        double side=far?-1.:1.;
        l.root=(rear?m.h:m.s)+P{side*f*(rear?.129:.11)+(far?-.028:.029)*k,.004*lift};
        l.paw={direction*x,-height};
        double heel=rear?(far?.078:.054):(far?.049:.066);
        l.ankle=l.paw+P{-heel*k+side*f*.014-.04*lift*direction,-(rear?.237:.169)+.025*lift};
        l.planted=lift<1.e-5;l.weight=1.-ease(0.,.24,lift);
        l.toe=(rear?.56:.55)*lift*(1.-.84*f*f);
    }
}
// The two play bows launch from different paintings. In each case the
// new hind plant is the fixed mark at .644 of the incoming gallop. One
// paw supports him while the other comes through under the shoulder.
inline void pushOff(Rig&m,const Cue&c,double advance,double phase){
    bool portrait=c.t<18.;
    double t=c.t-(portrait?14.50:56.46);
    double end=portrait?.26:.49;
    if(t<(portrait?-.082:0.)||t>=end)return;
    double q=clamp(t/end);
    // The tucked paw travels in front of the supporting one. The far
    // wrist is already on its way up as the nearer one clears the silk.
    if(q>0.){
        double s=arc(q,.005,.41,.59,.997);
        for(int i=0;i<2;++i){
            P shift=(i?P{.016,-.157}:P{.095,-.002})*s;
            auto& l=m.leg[i];l.paw=l.paw+shift;l.ankle=l.ankle+shift;
            if(s>0.01)l.planted=false;
        }
    }
    const double start=portrait?.63125:.525;
    for(int i=2;i<4;++i){
        bool lead=i==2;
        auto&l=m.leg[i];
        double first=portrait?-.082:(lead?.171:.002);
        double contact=portrait?.157:(lead?.397:.169);
        double u=passage(first,contact,t,.226);
        if(portrait&&!lead)u=0.;
        double lift=4*u*(1.-u);
        double target=lead?-.319+4.25*(.644-start):-.241;
        double heel=lead?-.054:-.078;
        double x=mix(lead?-1.183:-.819,target,u);
        double up=lead?(portrait?.142:.188):.124;
        P foot={x-advance,-up*lift};
        // Match the incoming toe roll as soon as the weight comes on.
        auto next=sprint(phase,i);
        P rest={heel,-.237},loaded=unit(next.direction)*(-.235);
        P offset=mix(rest,loaded,u)+P{-.061,-.007}*lift;
        double leave=portrait&&!lead?ease(.168,.249,t):0.;
        if(leave>0.){
            foot=mix(foot,l.paw,leave);
            offset=mix(offset,l.ankle-l.paw,leave);
        }
        // Once the pad bears weight it stays on that mark through
        // the incoming running support. Only the toes roll off.
        double clear=0.;
        if(!portrait&&!lead&&phase>.697)clear=ease(.697,.741,phase);
        l.ankle=mix(foot+offset,l.ankle,clear);
        l.paw=mix(foot,l.paw,clear);
        l.toe=mix(.62*lift,l.toe,std::max(clear,leave));
        double release=std::max(std::max(clear,leave),ease(.812,1.,q));
        l.weight=mix(1.-ease(.0,.219,lift),l.weight,release);
        l.planted=lift<1.e-5&&std::abs(l.paw.y)<.001;
        if(!lead&&phase>.697)l.planted=false;
    }
}
