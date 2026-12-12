#pragma once
// Within crowns::mime, just after the shoulder, cuff and knuckle types.
// The two men have both learned a command signal. They make rather
// different uses of the pause at its summit.
inline void orderHand(Act& p,double centre,int stage){
    bool r=p.red,last=stage==2,repeat=stage==1;
    double u=(p.t-centre)*(last?1.25:repeat?.96:1.);
    if(u< -1.74||u>2.281)return;
    auto f=[&](double a,double b,double c,double d){return phrase(u,a,b,c,d);};
    auto h=[&](double a,double b,double c){return lobe(u,a,b,c);};
    auto& q=p.knuckles;
    double shoulder=step(r?-1.387:-1.496,r?-.56:-.636,u);
    double finish=step(repeat?.91:last?.82:1.037,repeat?1.753:last?1.817:2.021,u);
    double gift=shoulder*(1.-finish);
    if(gift<=0)return;
    double set=step(-.43+(r?0.:.024),.014,u);
    double lead=step(-.396,.041,u);
    double tremor=spring(u,11.02,4.37,-.002);
    double load=f(-.759,-.553,-.411,-.174);
    double stab=f(-.192,.02,.118,.471);
    double again=repeat?f(.418,.643,.676,.999):0.;
    double doubt=repeat?h(.295,.453,.627):0.;
    double tired=repeat?f(.741,1.059,1.374,1.62):0.;
    double stiff=last?f(-.832,-.684,-.447,-.138):0.;
    // The elbow gets there sooner than the sword edge of the hand.
    // This shortens the silhouette on the way up and fans it at the apex.
    // Sapphire keeps his order contained in a closed fist until
    // the fraction of a second before the downstroke.
    double grip=r||repeat ? 0. : f(-1.388,-.887,last?-.445:-.487,last?-.158:-.141);
    P over={r?23.463:26.138,r?-36.33:-34.97};
    over+=P{-5.331,-3.427}*grip;
    if(repeat)over={26.759,-33.68};
    if(last)over+=P{-4.18,-4.23};
    over+=P{-1.32,-.763}*load;
    P aim={r?49.46:49.047,r?-10.734:-9.867};
    if(repeat)aim={48.771,-3.836};
    if(last)aim={49.369,-7.73};
    aim+=P{1.154,-.978}*stab+P{-.764,2.363}*tremor;
    aim+=P{1.096,-3.346}*again+P{-3.987,-5.991}*doubt+P{-5.278,6.292}*tired;
    P wrist=mix(over,aim,set)+P{4.27,-2.924}*(sin(pi*set));
    P ideal=p.shoulder+wrist;
    double arc=sin(pi*shoulder)*(1.-finish);
    // Loose sleeve and adducted thumb a little behind the arm.
    p.hand=mix(p.hand,ideal,gift)+P{3.47,-3.75}*arc+P{-4.28,-3.31}*sin(pi*finish);
    double apex=r?-1.715:-1.651;
    double final=repeat?-.055:last?-.22:r?-.374:-.266;
    apex+=-.115*load-.097*stiff+(repeat?.15:0.);
    final+=.144*tremor-.039*stab-.124*again+.079*doubt+.316*tired;
    q.angle=mix(q.angle,mix(apex,final,lead),gift)+.53*sin(pi*finish)+.154*arc;
    q.tension=mix(q.tension,sat(.753+.221*load+.246*stab-.391*tired),gift);
    double blade=(!r&&!repeat)?1.:.74;
    if(repeat)blade=.03;
    if(last)blade=r?.09:.716;
    // A second attempt is headed by the one accusing finger. First time
    // round he has the whole hand at his disposal.
    double appoint=repeat?.998:last?(r?.94:.31):(r?.164:.052);
    q.flat=gift*blade;
    q.point=gift*appoint;
    q.curl=mix(q.curl,.019+.126*(1.-set)+.117*stiff+.16*tired-.022*again,gift);
    q.spread=mix(q.spread,repeat?.069:.218+.27*load+.084*set+.306*(1.-r)+.137*tremor,gift);
    q.cock=gift*(-.068*load-.086*tremor+.168*tired-.061*again);
    q.salute=gift*(repeat?0.:(last&&r?.03:r?.896:1.));
    q.fist=grip*gift;
    q.thrust=set*gift;
    q.tremble=gift*(.227*tremor+.185*doubt+.409*tired);
    q.splay=gift*(.72*load+.181+.221*set);
    p.rise=gift;
}
inline P blueCollar(const Act& p){
    // The right-hand end of the raised piping. The cloth has an actual
    // gather under the finger, then settles when the hand lets go.
    return {6.224+.435*p.tug,-64.723-1.155*p.tug};
}
inline P blueTouch(const Act& p){
    P q=blueCollar(p);
    return spin({q.x,q.y*(1.-p.heave/55.)},p.lean);
}
inline void lostFace(Act& p){
    double t=p.t;bool r=p.red;
    auto line=[&](double a,double b,double c,double d){return phrase(t,a,b,c,d);};
    auto beat=[&](double a,double b,double c){return lobe(t,a,b,c);};
    auto& f=p.knuckles;
    if(r&&t>60.264&&t<62.723){
        // He has to inspect the sign itself, an inexplicably disobedient
        // index. Then tuck it out of sight before the other man sees.
        double up=step(60.421,61.043,t),fold=step(61.737,62.491,t);
        double show=up*(1.-fold),claim=line(60.658,60.945,61.157,61.414);
        double test=line(61.226,61.449,61.515,61.759);
        double loose=line(61.488,61.641,61.784,62.103);
        double wince=beat(61.812,62.011,62.319);
        P ready={28.826,-1.33};
        ready+=P{1.64,-2.359}*claim+P{-3.131,-1.23}*test+P{3.316,2.799}*loose;
        P target=p.shoulder+ready;
        p.hand=mix(p.hand,target,show)
                +P{1.889,-1.381}*sin(pi*up)+P{-2.47,.563}*sin(pi*fold);
        f.angle=mix(f.angle,-1.076-.235*claim-.36*test+.321*loose+.523*wince,show);
        f.curl=mix(f.curl,.144+.18*test+.429*loose+.311*wince,show);
        f.point=show*(.33+.507*claim-.229*test-.253*loose);
        f.flat=show*(.086+.37*test);
        f.spread=mix(f.spread,.17+.56*test+.27*loose,show);
        f.tension=mix(f.tension,.613-.317*loose+.113*test,show);
        f.splay=show*(.26+.59*test);
        f.suspense=show;
        f.tremble=show*(.126*spring(t-61.14,16.82,2.109)+.12*test);
        p.rise=show;
    }
    if(!r&&t>62.281&&t<64.387){
        // He makes the great show of straightening a collar that was
        // perfectly straight before he touched it.
        double arrive=step(62.449,63.056,t),down=step(63.423,64.192,t);
        double show=arrive*(1.-down);
        double take=line(62.852,63.05,63.529,63.777);
        double turn=line(62.707,63.009,63.484,63.783);
        double pull=line(63.102,63.296,63.357,63.562);
        p.tug=pull-.213*beat(63.465,63.606,63.812);
        f.tension=mix(f.tension,.495+.431*pull,show);
        f.angle=mix(f.angle,-1.588-.678*turn-.047*pull,show);
        f.curl=mix(f.curl,.366-.337*take+.017*pull,show);
        f.spread=mix(f.spread,.092+.116*(1.-turn),show);
        f.point=(.781+.196*take)*show;
        f.cock=show*(.087-.048*take-.014*pull);
        f.splay=.21*show;
        P truth=blueTouch(p)-f.contact();
        P beside=p.shoulder+P{25.19,2.63};
        double align=line(62.615,63.036,63.482,63.818);
        P goal=mix(beside,truth,align);
        p.hand=mix(p.hand,goal,show)+P{3.71,-.616}*sin(pi*arrive)+P{3.793,-.786}*sin(pi*down);
        // The held tangent moves the piping by 1.2 cm as the cuff lifts.
        p.hand=mix(p.hand,truth,line(62.941,63.052,63.5,63.656));
        p.rise=show;
    }
}
