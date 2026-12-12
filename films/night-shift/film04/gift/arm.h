#pragma once
// Shore sculpt, with a loaded metacarpus and slipping hinge at the blue seal.
// Technical basis in ../shore/hermit_claw.h by the animal unit.
namespace gift {
using namespace coenobita;

inline void Animal::chela(int side) {
    bool big=side==1;
    float j=side;
    int seed=big?513:687;
    float k=big?(1.f+.015f*c.id):(.635f-.007f*c.id);
    float t=time+.351f*j;
    float grip=big?c.bigWeight:c.smallWeight;
    V target=to(big?c.tipBig:c.tipSmall);
    V shoulder=face(.089f*j,-.041f,-.029f);
    // A low, guarded walk. The shorter claw is constantly sifting, the
    // violet shield steadies the shell and counter-swings under the face.
    float half=sin(TAU*phase+.14f*j);
    float stride=(big?-.75f:1.f)*half*gait;
    float tap=(big?.006f:.014f)*sin(5.92f*t+.85f*sin(8.11f*t));
    float bob=.010f*stride+.005f*gait+tap-.019f*twist;
    V carriage(big?.024f:-.076f,big?.101f+bob:.078f+bob,big?.397f:.379f);
    carriage.x+=lean*.72f+j*(.008f*sinf(3.80f*t)+.037f*twist);
    carriage.z+=stride*(big?.025f:.037f)+.009f*sinf(5.6f*t);
    if(small&&cap&&big)
        carriage+=V(-.061f,-.043f,.023f)*hitch(s)+V(.047f,.028f,-.025f)*recover(s);
    if(!big)carriage+=V(-.021f,.009f,.030f)*ask;
    if(big&&c.id==4&&S>27.f&&S<31.6f){
        // A defensive step into the little animal's field of view.
        float set=gaussian((S-28.874f)*4.3f)+.74f*gaussian((S-30.101f)*5.3f);
        carriage+=V(.043f,-.082f,.067f)*set;
    }
    V aim=shoulder+limit(target-shoulder,big?.624f:.575f);
    V active=mix(carriage,aim,grip);
    V normalDir=un(V(big?-.68f:.535f,big?-.29f:-.389f,big?.739f:.87f));
    // The pad meets the little undercut below the tamper strip. Rotate
    // around its moulded curvature while the shoulder bears the load.
    float under=!small&&big?grip:0;
    V knuckle=un(aim-shoulder+V(-.032f*j,-.021f,.004f));
    if(under>0){
        V p=c.tipBig-blue.p;
        V radial=localDir(un(p-blue.f()*dot(p,blue.f())));
        float gain=ss(74.338f,74.611f,s);
        V face=un(-radial-Y*(.026f+.12f*gain));
        knuckle=un(mix(knuckle,face,.398f+.162f*gain));
    }
    V direction=un(mix(normalDir,knuckle,grip));
    if(len2(direction)<.50f)direction=normalDir;
    V tucked=A+L*(big?-.103f:.032f)+T*(big?-.053f:-.092f)-E*(big?.046f:.075f);
    if(cap)tucked+=T*(.106f*feel+.085f*legs)-E*(.092f*(1-ss(.05f,.98f,legs)));
    V collapsed=un(-j*L*.92f-T*.29f+E*.038f);
    float lift=ss(big?.105f:.175f,.925f,out);
    V point=mix(tucked,active,lift);
    V along=un(mix(collapsed,direction,lift));
    // When making himself small the heavy hand becomes a living door.
    // Keep it in front of, and below, the soft folded face. The youngster
    // opens by taking each wrist out to the side before reaching down.
    float liftAxis=lift;
    if(small&&cap){
        float load=lift*(1-lift)*4;
        point+=V(big?.166f:-.129f,big?-.100f:-.083f,big?.013f:-.024f)*load;
        point+=V(.024f,-.006f,.023f)*(big?hitch(s):0.f);
    }else if(!small&&lift<1.f) {
        V guard=big?V(-.041f,-.138f,.263f):V(-.109f,-.135f,.156f);
        V curl=un(big?V(-.81f,-.131f,.618f):V(.737f,-.186f,.702f));
        point=mix(H+guard,active,lift);
        along=un(mix(curl,direction,lift));
        liftAxis=1;
    }
    if(!small&&big){
        // With the grip lost, the wrist breaks outward. On the final heave
        // it keeps moving past the seal before it comes back to the face.
        float free=pulse(s,72.729f,72.782f,72.817f,72.949f)
                  +pulse(s,74.594f,74.683f,74.828f,74.989f);
        point+=V(.073f,-.005f,.023f)*free;
        along=un(along+V(-.038f,.014f,0)*free);
    }
    V up=perp(mix(T,Y,liftAxis),along);
    V outer=un(cross(up,along))*j;
    float twistHand=(big?.194f:.080f)+.057f*sinf(t*4.22f)+.032f*stride;
    up=un(up+outer*twistHand);outer=un(cross(up,along))*j;
    auto P=[&](float u,float v=0,float w=0){return point+(along*u+up*v+outer*w)*k;};
    V wrist=P(-.241f,.009f,0);
    V joint=bend(shoulder,wrist,V(.81f*j,.31f,-.72f),big?.148f:.155f,big?.168f:.168f);
    V activeElbow=mix(shoulder,wrist,.49f)+limit(joint-mix(shoulder,wrist,.49f),.106f);
    if(!small&&grip>0){
        // Keep the wrist forward through the effort and behind the shoulder
        // in the recovery. The pressure cannot reverse the elbow joint.
        activeElbow+=un(V(.87f*j,.42f,-.09f))*(.013f*grip);
    }
    V elbow=mix(A+L*(.140f*j)-E*.115f-T*.024f,activeElbow,lift);
    // At each hinge the exposed arthrodial membrane separates two chitin
    // plates. Muscle and socket intersect behind that crease.
    V a=shoulder,b=elbow,d=un(b-a),v=perp(Y,d);
    float w=big?.048f:.031f;
    V arc=perp(X*j,d)*.014f;
    M flex=skin(mix(ink.red,ink.joint,.39f),JOINT,seed+1,.35f,.34f);
    M arm=skin(mix(ink.red,ink.purple,big?.21f:.08f),RUSSET,seed+2,.32f,.40f);
    Hide base=sweep({{a-d*.018f,w*.60f,w*.56f},{a,w*.80f,w*.79f},
              {mix(a,b,.27f)+arc*.61f,w*1.05f,w*.98f},{mix(a,b,.50f)+arc,w*1.11f,w},
              {mix(a,b,.77f)+arc*.62f,w*.92f,w*.85f},{b-d*.005f,w*.77f,w*.76f},
              {b+d*.009f,w*.56f,w*.48f}},v,arm,17,3,.019f,.162f);
    berry(elbow,v*(w*.77f),d*(w*.66f),cross(d,v)*(.73f*w),flex,13,8);
    spines(base,seed+5,16,.14f,.88f,.19f,.87f,.0041f,1.40f,ink.red);
    a=elbow;b=wrist;d=un(b-a);v=perp(up,d);
    arc=perp(Y+X*(j*.86f),d)*.012f;
    M carpal=skin(mix(ink.red,ink.purple,big?.54f:.19f),RUSSET,seed+4,.32f,.40f);
    Hide carpus=sweep({{a-d*.006f,w*.38f,w*.52f},{a+d*.006f,w*.72f,w*.85f},
           {mix(a,b,.18f)+arc*.44f,w*.99f,w*1.07f},{mix(a,b,.55f)+arc,w*1.23f,w*1.18f},
           {mix(a,b,.79f)+arc*.72f,w*1.11f,w*1.13f},{b-d*.008f,w*.92f,w*.91f},
           {b+d*.011f,w*.67f,w*.68f}},v,carpal,20,3,.025f,.162f);
    berry(wrist,up*(w*.86f),along*(w*.62f),outer*(w*.73f),flex,15,9);
    spines(carpus,seed+7,17,.00f,.34f,.17f,.79f,.0056f*k,2.01f,ink.red);
    spines(carpus,seed+9,29,.00f,2.24f,.17f,.85f,.0041f*k,1.15f,ink.purple);
    comb(carpus,seed+11,35,0,2.48f,.12f,.86f,.019f,.00103f,.39f,.49f);

    V violet=big?ink.purple:mix(ink.red,ink.flame,.26f);
    M palmCoat=skin(violet,big?SHIELD:RUSSET,seed+12,.327f,.40f);
    M chisel=skin(mix(violet,ink.dark,.10f),PINCER,seed+17,.257f,.42f);
    M cutter=skin(mix(violet,ink.red,big?.19f:.51f),PINCER,seed+23,.273f,.47f);
    float depth=big?1.f:.82f;
    float ht=big?1.f:.85f;
    auto Q=[&](float r,float y,float z,float h,float w){return Node(P(r,y,z),h*k*ht,w*k*depth);};
    // The inflated manus changes section from a small, oval cuff to a deep
    // convex shield. Its inner face narrows sharply at the dactyl socket.
    Hide hand=sweep({Q(-.256f,.012f,-.007f,.019f,.023f),Q(-.234f,.010f,-.004f,.041f,.046f),
                Q(-.211f,.008f,.000f,.065f,.057f),Q(-.177f,.010f,.003f,.081f,.068f),
                Q(-.138f,.008f,.006f,.088f,.071f),Q(-.112f,.004f,.004f,.077f,.066f),
                Q(-.090f,-.002f,.001f,.060f,.055f),Q(-.075f,-.005f,-.003f,.040f,.039f),
                Q(-.064f,-.012f,-.003f,.010f,.010f)},
                up,palmCoat,30,3,.019f,.194f*k);
    // The fixed pollex curls up against the tooth of the moving finger.
    Hide lower=sweep({Q(-.131f,-.030f,-.004f,.028f,.044f),Q(-.102f,-.030f,-.003f,.041f,.055f),
                Q(-.077f,-.034f,.000f,.035f,.047f),Q(-.055f,-.035f,.000f,.028f,.038f),
                Q(-.033f,-.031f,.001f,.022f,.029f),Q(-.014f,-.021f,.002f,.017f,.022f),
                Q(-.002f,-.010f,.002f,.010f,.013f),Q(.001f,-.001f,.001f,.0042f,.0052f)},
                up,chisel,24,3,.016f,.148f*k);
    // Opening is a real rotation at the condyle. On a grip it closes to a
    // particular point on the shell lip, with both fingers still legible.
    float open=big?.093f+.039f*sinf(t*4.82f):.151f+.088f*sinf(7.60f*t+.33f*sinf(t*4.1f));
    open+=(big?.066f:.148f)*ask+.12f*twist;
    open=mix(open,.031f+.058f*(.5f+.5f*sinf(t*16.94f)),grip);
    if(!small&&big){
        float openNow=pulse(s,71.622f,71.897f,72.046f,grip>0?gift::grip+.015f:72.18f)
                     +pulse(s,72.687f,72.872f,73.14f,second+.003f)
                     +pulse(s,74.581f,74.727f,74.811f,75.143f);
        float hold=.124f+.021f*sinf(13.79f*s)+.057f*effort(s);
        open=mix(open,hold,under)+.424f*openNow;
    }
    open*=.18f+.82f*lift;
    float sn=sinf(open),cs=cosf(open);
    auto J=[&](float r,float y,float z=0.f){
        float h=r+.113f,l=y-.050f;
        return P(-.113f+cs*h-sn*l,.050f+sn*h+cs*l,z);
    };
    if(big){pollex=world(P(0.f,-.001f,.001f));upper=world(J(-.006f,.004f,0.f));}
    auto tooth=[&](float x,float y,float z,float a,float b){return Node(J(x,y,z),a*k*ht,b*k*depth);};
    berry(P(-.108f,.048f,.009f),along*(.034f*k),up*(.028f*k),outer*(.049f*k),
          skin(ink.dark,JOINT,seed+39,.29f,.57f),18,12);
    Hide upper=sweep({tooth(-.139f,.040f,.006f,.018f,.021f),tooth(-.120f,.053f,.005f,.028f,.038f),
                     tooth(-.099f,.059f,.003f,.034f,.043f),tooth(-.080f,.057f,.001f,.034f,.043f),
                     tooth(-.052f,.048f,.001f,.029f,.038f),tooth(-.031f,.035f,0,.023f,.031f),
                     tooth(-.015f,.021f,.001f,.016f,.022f),tooth(-.008f,.011f,.001f,.012f,.015f),
                     tooth(-.006f,.004f,.000f,.005f,.006f)},up,cutter,24,3,.016f,.167f*k);
    dew(hand,seed+124,9,.0057f*k,violet,.21f,.78f);
    dew(upper,seed+131,4,.0048f*k,violet,.23f,.78f);
    float faceAngle=-j*PI*.5f;
    // Rasp ridges, salt-pale capillaries of wear and clusters of very fine
    // sensory hairs around the gape. Density differs between the two hands.
    spines(hand,seed+31,big?112:37,faceAngle,1.22f,.16f,.82f,.0041f*k,.91f,violet,false);
    spines(hand,seed+33,big?35:14,.022f,.26f,.19f,.77f,.0051f*k,1.29f,violet);
    spines(hand,seed+35,big?43:17,PI,.48f,.22f,.83f,.0039f*k,1.19f,violet);
    spines(upper,seed+37,big?34:13,faceAngle,1.16f,.10f,.69f,.0034f*k,.86f,violet);
    spines(lower,seed+41,big?29:11,faceAngle,.95f,.19f,.69f,.0036f*k,.90f,violet);
    comb(hand,seed+43,big?37:24,.00f,.50f,.22f,.79f,.014f,.00081f,.51f,.32f);
    comb(hand,seed+45,27,PI,.49f,.18f,.83f,.019f,.00087f,.51f,.35f);
    comb(upper,seed+47,23,0,.90f,.25f,.72f,.014f,.00086f,.65f,.45f);
    comb(upper,seed+49,22,PI,.39f,.48f,.82f,.012f,.00077f,.61f,.38f);
    comb(lower,seed+53,21,0,.63f,.39f,.76f,.013f,.00086f,.65f,.53f);
    if(lod>0) {
        // Irregular paired molar teeth. The outermost one on the pollex is
        // chipped. They belong to the two separate moving armatures.
        for(int i=0;i<5;i++) {
            float at=.394f+i*.083f,rad=(i==0?.0081f:i==2?.0073f:.0049f)*k;
            V enamel=big?rgb(180,135,88):rgb(204,148,93);
            M molar(mix(ink.horn,enamel,.28f+.26f*h(seed,i)),CHITIN,code+i,.24f,.54f);
            for(int j=0;j<2;j++){
                auto &finger=j?upper:lower;
                float u=at+(j?.007f:-.020f),angle=j?PI:0.f;
                V n=finger.n(u,angle),f=finger.tangent(u);
                V root=finger.p(u,angle)-n*rad*.44f;
                V side=un(cross(n,f));
                V tip=root+n*rad*(j?1.31f:1.47f)+f*rad*.28f;
                sweep({{root-n*rad*.48f,rad*.88f,rad*1.39f},{root,rad,rad*1.32f},
                       {mix(root,tip,.67f),rad*.78f,rad*1.11f},{tip,rad*.28f,rad*.47f},
                       {tip+n*rad*.092f,rad*.04f,rad*.041f}},f,molar,8,1,.019f,.014f*k);
            }
        }
    }
    if(big&&lod>=2){
        // Longitudinal rows of rubbed granulation, interrupted by old chips.
        RNG rng(key(835,code,7));
        for(int row=0;row<3;row++){
            for(int i=0;i<13;i++){
                float u=.223f+i*.040f+rng(-.009f,.009f);
                float a=faceAngle-.70f+.29f*row+.17f*sinf(5.f*u+.22f*row)+rng(-.06f,.06f);
                V p=hand.p(u,a),N=hand.n(u,a),f=hand.tangent(u);
                V w=un(cross(N,f));float rad=rng(.0019f,.0038f);
                if(rng()<.19f)continue;
                V col=mix(ink.edge,ink.bone,rng(.01f,.23f));
                berry(p-N*.00071f,w*rad,N*(rad*.72f),f*(rad*1.69f),M(col,CHITIN,code,.32f,.37f),7,4);
            }
        }
    }
}
} // namespace gift
