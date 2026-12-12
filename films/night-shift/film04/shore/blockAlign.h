#pragma once
// Place the pincer on the actual rolled surface of the lip.
inline V lipAt(const ShellPose&s,float theta){
    shellwork::Ring lip(s.id,0);
    V p=lip.point(theta,.018f,.0213f);
    return s.at(p*s.D);
}
inline float readyToProbe(int i,float t){
    float ready=ss(reach[i]-.49f,reach[i]-.013f,t);
    if(i==4)ready=max(pulse(t,31.419f,32.096f,33.616f,34.616f),ss(39.791f,40.55f,t));
    if(!i)ready=ss(58.717f,59.789f,t);
    return ready;
}
inline void lineUp(CrabPose&c,const ShellPose&from,const ShellPose&to,float t){
    int i=c.id;
    float h=join(i,t),ready=readyToProbe(i,t);
    float f=ready*ss(.556f,.131f,h);
    if(ready>0&&h<.943f){
        V midpoint=mix(c.tipBig,c.tipSmall,.522f),delta=flat(midpoint-from.p);
        V contact=un(delta);
        float turn=atan2f(contact.x,-contact.z);
        float correction=yawDelta(turn,from.yaw);
        float limit=.982f;
        turn=from.yaw+clip(correction,-limit,limit);
        float offset=clip(len(delta)/c.D-.424f,.116f,.268f);
        // Approach far enough to grip with the short working claw while
        // leaving room to unfold the shield outside the rim.
        float clearance=mix(i?.080f:.091f,.047f,ss(.2f,1.f,c.bigWeight));
        offset-=clearance;
        V edge=flat(from.p)+facing(turn)*(c.D*offset);
        V base=flat(from.p)+facing(from.yaw)*(.1f*c.D);
        c.p+=(edge-base)*f;
        c.yaw+=clip(correction,-limit,limit)*(ready*ss(.943f,.046f,h));
        c.aim=midpoint;
    }
}
