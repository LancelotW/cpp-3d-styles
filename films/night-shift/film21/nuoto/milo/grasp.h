#pragma once
namespace milo {
inline void takeHand(Pose&p,const Duo&d){
    const auto&m=p.m();auto&a=p.arm[1];auto&j=d.milo;
    float t=p.t,join=d.take*d.hold;
    if(join<=0 && (t<98.37f||t>=98.781f))return;
    a.root=mix(a.root,j.arm,join);
    V to=j.hand.wrist;
    V wrist=mix(a.wrist,to,join);
    // Most of the lift has happened when the lens finds the two
    // palms. The last handbreadth takes as long as the first two.
    float lift=t+.088f*ramp(91.603f,91.94f,91.999f,92.336f,t);
    float turn=step(91.60f,92.352f,lift)*d.hold;
    V pole=-j.hand.F+p.chest.v(-.352f,-.704f,.24f);
    float seesaw=ramp(96.858f,97.201f,97.883f,98.267f,t);
    pole=mix(pole,-j.hand.F+p.chest.v(-.214f,-.302f,.22f),seesaw);
    if(t<92.375f){
        // The upper arm sweeps forward and only then brings the elbow
        // round. Lay these arcs out in the ribcage, so that the hinge
        // can never turn through his chest as he turns his palm up.
        V upper=p.chest.v(
            score(lift,{{91.6f,.048f},{91.766f,.049f},{91.939f,-.008f,-.47f},
                     {92.129f,-.087f,-.278f},{92.291f,-.113f}}),
            score(lift,{{91.6f,-.209f},{91.766f,-.190f,.191f},{91.944f,-.136f,.386f},
                     {92.141f,-.093f,.133f},{92.291f,-.080f}}),
            score(lift,{{91.6f,.029f},{91.772f,.084f,.53f},{91.977f,.173f,.174f},
                     {92.124f,.178f},{92.291f,.165f}}));
        V lower=p.chest.v(
            score(lift,{{91.6f,.028f},{91.742f,.042f,.206f},{91.919f,.097f,.406f},
                     {92.065f,.158f,.278f},{92.2f,.182f,.04f},{92.328f,.186f}}),
            score(lift,{{91.6f,-.146f},{91.782f,-.166f},{91.927f,-.163f,.155f},
                     {92.084f,-.104f,.474f},{92.204f,-.027f,.672f},{92.335f,.049f,.119f}}),
            score(lift,{{91.6f,.124f},{91.782f,.088f,-.344f},{91.973f,.013f,-.35f},
                     {92.169f,-.037f},{92.33f,.012f,.147f}}));
        float start=step(91.6f,91.757f,t),finish=step(92.148f,92.375f,lift);
        V U=mix(safe(a.elbow-a.root),safe(upper),start);
        lower+=p.chest.v(.030f,-.003f,-.016f)*gauss(lift,91.795f,.083f);
        V F=mix(safe(a.wrist-a.elbow),safe(lower),start);
        V hinge0=hinge(j.arm,to,pole,m.upper,m.lower);
        V e=a.root+safe(mix(U,safe(hinge0-j.arm),finish))*m.upper;
        wrist=e+safe(mix(F,safe(to-hinge0),finish))*m.lower;
        a.elbow=e;
    }
    V fingers=mix(a.dir,j.hand.F,turn)+p.chest.v(.22f,-.221f,-.112f)*hump(turn);
    V palm=mix(a.palm,j.hand.I,turn)+p.chest.v(.033f,.46f,.068f)*hump(turn);
    if(lift<92.251f){
        V fore=safe(wrist-a.elbow);
        float line=ramp(91.611f,91.835f,92.031f,92.251f,lift);
        fingers=safe(mix(safe(fingers),fore,.713f*line));
        palm=mix(palm,p.chest.v(-.43f,.321f,.83f),.259f*line);
    }
    if(t>98.37f){
        // First uncouple the fingers. Carry the palm around the
        // changing finger axis, then let the forearm slowly unwind.
        // At the pool the back of his hand still faces out a little.
        V axis=safe(cross(j.hand.F,a.dir),j.hand.I);
        float swing=acosf(std::clamp(dot(j.hand.F,a.dir),-1.f,1.f))/rad;
        V carried=rot(j.hand.I,axis,swing);
        float roll=atan2f(dot(cross(carried,a.palm),a.dir),dot(carried,a.palm))/rad;
        float bend=step(98.405f,98.585f,t);
        fingers=rot(j.hand.F,axis,bend*swing);
        palm=rot(rot(j.hand.I,axis,bend*swing),fingers,roll*step(98.377f,98.781f,t));
    }
    if(t>98.37f){
        // Continue the elbow's arc on the outside of his rib cage.
        // The forearm follows a fraction later, the hand uncurls last.
        V elbow0=hinge(j.arm,to,pole,m.upper,m.lower);
        float fall=step(98.37f,98.568f,t),follow=step(98.371f,98.584f,t);
        V upper=mix(safe(elbow0-j.arm),safe(a.elbow-a.root),fall);
        V lower=mix(safe(to-elbow0),safe(a.wrist-a.elbow),follow);
        V guide=safe(upper+p.chest.r*(.246f*hump(fall)))*m.upper;
        V free=a.root+guide+safe(lower-p.chest.f*(.188f*hump(follow)))*m.lower;
        // Slip backwards out of the adult fingers before the two
        // forearms can accelerate past one another.
        auto dad=d.dad.hand;
        V slip=wrist+(dad.I*.071f+dad.A*.031f-dad.F*.091f)*hump(join);
        float draw=score(t,{{98.370f,.176f},{98.392f,.166f},{98.398f,.177f,3.879f},
            {98.411f,.264f,4.83f},{98.422f,.302f,4.73f},{98.428f,.346f,9.31f},
            {98.442f,.524f,10.3f},{98.483f,.829f,6.11f},{98.531f,1}});
        a.wrist=mix(to,mix(slip,free,step(98.412f,98.534f,t)),draw);
        a.elbow=hinge(a.root,a.wrist,guide,m.upper,m.lower);
        freeHand(a,fingers,palm,blend(a.curl,.086f,join),blend(a.spread,.31f,join));
        // Clear the waist with the elbow but draw the fingertips in
        // before crossing the water. Leave a little daylight at the hip.
        float flare=ramp(98.479f,98.551f,98.566f,98.674f,t);
        V e=a.root+rot(a.elbow-a.root,-p.chest.f,6.39f*flare);
        a.wrist=e+rot(a.wrist-a.elbow,p.chest.f,4.11f*flare);
        a.elbow=e;
    }else{
        if(t>=92.375f)a.elbow=hinge(a.root,wrist,pole,m.upper,m.lower);
        a.wrist=wrist;
        freeHand(a,fingers,palm,blend(a.curl,.086f,join),blend(a.spread,.31f,join));
    }
    a.linked=d.close*step(98.451f,98.37f,t);a.pressure=d.squeeze;
    a.brush=ramp(91.667f,92.016f,92.16f,92.392f,t);
    a.thumb=blend(.27f+.51f*join,a.thumb,step(98.446f,98.748f,t));
}
} // namespace milo
