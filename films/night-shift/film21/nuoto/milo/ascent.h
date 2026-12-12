#pragma once
// A young swimmer has little inertia. The knees come up sharply at
// the bottom of the plunge, the feet wheel outwards, and only then do
// they knock together. A smaller kick feeds the hand-over-hand scull.
namespace milo {
inline void undercurrent(Jumper&j,float q){
    if(q<.094f)return;
    const float slant=ramp(.104f,.648f,2.41f,3.19f,q);
    const float load=step(.096f,.598f,q);
    const float curl=ramp(.186f,.898f,1.057f,1.584f,q);
    const float reach=gauss(q,1.402f,.258f);
    const float pull=gauss(q,1.922f,.208f);
    const float sideWind=ramp(.741f,1.381f,2.27f,2.961f,q);
    const float air=step(2.481f,3.396f,q);
    const float gill=step(3.f,3.779f,q);
    float up=score(q,{{.18f,0},{.737f,-.037f},{1.123f,-.0697f},{1.611f,.059f,.23f},
        {1.811f,.082f},{2.19f,-.023f},{2.411f,-.048f},{2.879f,.035f},{3.18f,0}});
    float ahead=score(q,{{.165f,0},{.786f,-.102f},{1.307f,-.042f,.227f},
        {1.729f,.068f},{2.136f,-.021f},{2.621f,.024f},{3.081f,0}});
    float twist=score(q,{{.22f,0},{.908f,-12.41f},{1.47f,-2.88f,39.8f},
        {1.749f,10.123f},{2.132f,-9.72f},{2.389f,-7.16f,26.4f},
        {2.662f,4.94f},{3.168f,0}});
    float roll=score(q,{{.17f,0},{.747f,-4.24f},{1.137f,4.2f,38.6f},
        {1.419f,11.45f},{1.891f,-12.916f},{2.115f,-7.117f,35.8f},
        {2.428f,10.212f},{2.897f,-4.92f},{3.158f,0}});
    // The ribcage folds beyond the spine's mean inclination. The pelvis
    // rolls against it, so his toes go on turning while he looks upwards.
    float front=j.turn+twist;
    float tilt=j.lean+16.14f*curl+6.71f*reach-4.3f*pull;
    V travel{ahead,up,-.062f*slant-.034f*sideWind};
    j.hip+=travel;j.shoulder+=travel;
    Basis spine=place(j.hip,j.turn+.43f*twist,-j.lean-9.51f*curl-2.41f*reach+3.48f*pull,.57f*roll);
    Basis ribs=place({},front,-tilt,roll);
    float squeeze=1.f-.0186f*curl+.0101f*reach-.0111f*pull;
    j.shoulder=mix(j.shoulder,spine(0,.379f*squeeze,0),slant);
    Basis old={j.shoulder,j.right,j.up,j.front};
    ribs=between(old,ribs,slant);
    j.right=ribs.r;j.up=ribs.u;j.front=ribs.f;
    j.turn=blend(j.turn,front,slant);
    j.lean=blend(j.lean,tilt,slant);
    j.arm=j.shoulder+j.right*.118f;
    // The water and puppet use the same sternum and joint clock. The
    // cap trajectory after the turn is exactly the prearranged breach.
    Basis waist=between(place(j.hip,j.turn*.354f,-j.lean*.317f),ribs.at(j.hip),step(.178f,.713f,q));
    float tap=10.67f*q+.366f*sinf(q*3.133f);
    waist=waist.turn(-18.17f*slant-.81f*twist+4.17f*air*sinf(tap-.22f))
               .pitch(28.14f*curl+7.53f*reach-3.47f*pull-5.14f*gill)
               .roll(-1.48f*roll+4.43f*air*sinf(tap+.12f));
    j.waist=waist;
    const auto&m=size(2);
    for(int i=0;i<2;i++){
        float s=side(i);
        // The outside knee comes in first. At extension the instep
        // whips round from a flat catching foot to an almost straight line.
        float v=q-.0241f*s;
        float come=score(v,{{.094f,3},{.282f,4.63f},{.734f,55.74f,103.7f},{1.003f,78.44f},
            {1.188f,69.48f,-82.32f},{1.48f,10.13f,-143.7f},{1.728f,-14.67f},
            {1.939f,-7.91f,72.71f},{2.244f,34.82f},{2.548f,-4.31f,-96.f},
            {2.742f,-11.13f},{3.623f,11.3f},{4.041f,4.17f}});
        float bend=score(v,{{.109f,7},{.271f,14.14f},{.698f,81.11f,145.f},
            {1.06f,117.48f},{1.213f,106.2f,-128.53f},{1.49f,25.8f,-229.41f},
            {1.72f,8.32f},{2.055f,49.13f,127.74f},{2.214f,63.59f},
            {2.541f,11.84f},{2.726f,17.71f},{3.487f,34.61f},{3.837f,26.f}});
        float wing=score(v,{{.104f,2.7f},{.821f,17.318f},{1.161f,20.73f},
            {1.493f,13.15f,-56.11f},{1.711f,.361f},{2.291f,9.381f},{2.703f,1.1f},{3.81f,6.443f}});
        float shin=score(v,{{.107f,3.8f},{.867f,2.34f},{1.098f,9.86f},
            {1.351f,27.81f},{1.669f,1.41f},{1.952f,2.22f},{2.315f,10.91f},
            {2.548f,2.81f},{2.991f,5.36f}});
        float flick=score(v,{{.09f,43},{.518f,24.9f},{.86f,8.6f},{1.14f,-10.21f},
            {1.311f,3.14f,147.f},{1.628f,41.7f},{1.94f,35.71f},{2.27f,12.39f},
            {2.638f,45.72f},{3.46f,36.5f}});
        float open=ramp(.671f,1.094f,1.365f,1.662f,v);
        float beats=step(1.61f,2.249f,v);
        float wave=sin(tap+.217f*s)*s,late=sin(tap-.781f+.217f*s)*s;
        come+=beats*(23.83f-8.87f*gill)*wave;
        bend+=beats*((9.17f+4.11f*gill)*late+12.3f*max(0.f,wave));
        bend=max(7.67f,bend);
        float rollOut=wing*(1.f-.241f*i)+2.73f*beats*wave;
        float az=atan2f(waist.f.z,waist.f.x)/rad+s*(2.21f+5.11f*open);
        Basis a=place({},az,come,rollOut*s);
        Basis b=place({},az,come-bend,s*shin*(1-.317f*i));
        Basis foot=b.pitch(-flick+6.8f*beats*late).turn(s*(2.16f+29.87f*open)).roll(s*(6.7f+12.11f*open));
        V root=waist(m.halfHip*s,0,0);
        V knee=root-a.u*m.upperLeg();
        V want=knee-b.u*m.lowerLeg();
        V d=mix(j.ankle[i],want,load)-root;
        j.ankle[i]=root+limit(d,m.leg-.00036f);
        Basis sole=between(j.foot[i],foot,load);
        sole.o=j.ankle[i]-sole.u*m.ankle;
        j.foot[i]=sole;
        j.sole[i]=mix(j.sole[i],sole(-.0261f*s,.0096f,.142f),load);
        V pole=project(knee-root,safe(want-root));
        j.legPole[i]=safe(mix(waist.f+waist.r*(.08f*s),pole,load));
    }
    j.feet=mix(j.feet,(j.sole[0]+j.sole[1])*.5f,load);
    j.thrashing=true;
}
} // namespace milo
