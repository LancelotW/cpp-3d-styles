#pragma once
// Small local avalanches under the heel of a falling shell. The seed belongs
// to the patch of sand. Its grains are present before contact, displaced along
// the measured roll and finally bed down again after a damped second bounce.
// Y(t) uses 981 cm/s^2. There is no running simulation to rewind on a seek.
namespace coast {
struct Scuff {
    float t,x,z;
    float u,v,radius,speed,damp;
    int count;
};
inline void displacedGrains(Stage&g){
    // Rim contacts from the shells' lowermost vertices, in world centimetres.
    // A second patch marks the returning lip of the large, rocking conches.
    constexpr Scuff edge[]={
        {3.105f,-10.39f,1.756f, -.39f,-.64f,.53f, .53f,.67f,23},
        {3.178f,-9.191f,2.031f, .67f,-.51f,.27f, .41f,.53f,14},
        {18.073f,11.31f,.611f, .53f,-.74f,.521f,.89f,.80f,38},
        {18.208f,7.55f,1.552f, -.36f,-.25f,.314f,.591f,.76f,15},
        {46.098f,4.48f,.361f, .44f,-.712f,.537f,.97f,.25f,39},
        {46.211f,1.696f,.685f, -.61f,-.41f,.273f,.72f,.30f,21},
        {50.635f,-1.313f,-.123f, .27f,-.599f,.618f,.87f,.23f,32},
        {50.723f,-2.442f,.136f, -.60f,-.587f,.423f,.537f,.29f,16},
        {53.863f,-6.049f,-.827f, .19f,-.884f,.343f,.72f,.27f,24},
        {53.951f,-7.591f,-.64f, -.89f,-.331f,.181f,.66f,.28f,13},
        {56.133f,-9.503f,-.813f, .29f,-.776f,.328f,.64f,.27f,28},
        {56.216f,-10.71f,-.437f, -.585f,-.504f,.211f,.57f,.31f,16},
        {63.168f,-12.815f,-.621f, .52f,-.69f,.297f,.781f,.19f,22},
        {63.220f,-13.647f,-1.093f, -.19f,-.73f,.341f,.853f,.19f,18},
        {63.242f,-14.762f,-.321f, -.75f,-.39f,.46f,.725f,.19f,16},
    };
    int serial=0;
    for(auto&stroke:edge){
        ++serial;
        float time=g.s-stroke.t;
        if(time< -2.3f||time>9.51f)continue;
        V mid(stroke.x,0,stroke.z);
        if(!g.visible(mid,2.09f))continue;
        V direction=un(V(stroke.u,0,stroke.v)),side=cross(direction,Y);
        float buried=ss(-2.27f,-1.83f,time)*ss(9.41f,7.38f,time);
        for(int i=0;i<stroke.count;i++){
            RNG random(key(i,serial,260723));
            float lag=random(-.016f,.037f);
            float mass=random();
            float size=(.0091f+.0391f*sq(mass))*(.7f+.28f*stroke.speed);
            float age=max(0.f,time-lag);
            V p=mid+(side*random(-1.f,1.f)+direction*random(-.31f,.27f))*stroke.radius;
            V towards=un(direction*random(.413f,1.17f)+side*random(-.817f,.817f));
            float lift=random(5.5f,27.f)*stroke.speed*(1.07f-.42f*mass);
            float speed=random(1.03f,11.37f)*stroke.speed*(1.15f-.316f*mass);
            float dt=lift*(2.f/981.f),air=min(age,dt);
            float y=(lift-490.5f*air)*air;
            float motion=air;
            float loss=.286f-.112f*stroke.damp;
            float next=clip(age-dt,0,dt*loss);
            y+=next*(lift*loss-490.5f*next);
            motion+=next*.463f+.0103f*(1-expf(-32.f*max(0.f,age-dt-next)));
            p+=towards*speed*motion;
            float spin=random(-3.14f,3.14f)+motion*random(-59.f,72.f);
            p.y=ground(p.x,p.z)+max(.0f,y)+size*(ss(.0005f,.006f,y)*.68f-.513f-.91f*(1-buried));
            V albedo=limestone(random(.039f,.992f),random(.13f,.89f));
            M dirt(albedo*(1-.263f*stroke.damp),SAND,4169+serial*293+i,random(.347f,.66f),stroke.damp);
            grain(g,p,horizon(spin),size,size*random(.44f,.76f),size*random(.74f,1.3f),dirt,random,5,true);
        }
    }
}
}
