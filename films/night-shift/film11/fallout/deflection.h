// Methods of Current. The table is set across the path from the court.
// Ejecta carried obliquely through the near side of the aperture run in
// along the left edge. The lintel and frame break the inflow into ribs.
void underflow(float sec){
    struct Stream {float t,width,z,y,vx,vy,vz,dz,power;int count;};
    static constexpr Stream intake[]={
        {.336,.211,-26, 9,235, 9,91, 4.3,.0029,63},
        {.417,.292,-16, 6,207, 3,74, 6.2,.0063,78},
        {.482,.304,-18,13,179,13,59, 6.1,.0081,74},
        {.553,.209, -9, 6,249,22,94, 5.6,.0131,103},
        {.624,.192,-22,10,231, 6,77, 5.1,.0177,122},
        {.689,.211,-12, 8,247,23,56,11.1,.0221,168},
        {.729,.158, -1, 8,207,14,94, 6.2,.0361,71},
        {.814,.277,-18,12,271,46,83, 8.6,.0238,184},
        {.922,.291, -9,11,227,23,88, 6.4,.0583,151},
        {.974,.312,-21,19,224,17,91,10.6,.0793,157},
        {1.03,.227, -7, 5,242,35,71, 6.3,.0831,191},
        {1.14,.348,-15,13,258,24,63, 8.3,.1288,184},
        {1.26,.411,-14,14,231,17,73,11.1,.1861,121},
        {1.31,.212, -2,11,223,39,72,11.7,.1613,143},
        {1.39,.333,-17,14,243,24,62, 8.3,.1471,117},
        {1.47,.334,-11,18,278,32,67,11.4,.1861,125},
        {1.56,.337, -2,13,224,27,48, 9.1,.2341,176},
        {1.61,.391,-18,21,226,19,66, 8.8,.2361,177}
    };
    int ix=0;
    for(const auto& jet:intake){
        int j=ix++;
        float age=(sec-jet.t)/jet.width;
        if(age<0||age>=1)continue;
        Rand g{hash(9871334u+tick*1387u+j*77303u)};
        float swing=sinf(age*6.331f+j*2.79f);
        float rate=4*age*(1-age);
        int n=int(jet.count*rate*(1+.278f*swing)+g());
        for(int i=0;i<n;i++){
            auto key=hash(g.a);
            float u=g(-1,1),w=g(-1,1),spin=g(-1,1);
            float size=g();
            int type=size<.481f?VEIL:size<.917f?DUST:size<.995f?PUMICE:SPLINTER;
            float r=type==PUMICE?g(.036f,.134f):type==SPLINTER?g(.113f,.373f):g(.009f,.048f);
            float mass=jet.power*g(.578f,1.186f);
            float az=jet.z+w*jet.dz+3.84f*swing;
            float lift=jet.y+u*(2.91f+.217f*jet.y)+1.71f*spin+swing*2.27f;
            V v{jet.vx*(1+.11f*u+.12f*spin)+18.1f*swing,
                jet.vy+g(-26.f,19.f)+14.1f*spin+w*21.f+swing*9.7f,
                jet.vz+g(-29.f,28.f)+w*43.f};
            v.y+=type==VEIL?-16.66f:42.71f;
            V p=V(-46.77f,lift,az)+v*g(-.0027f,.0027f);
            flying.push_back({p,v,r,mass,key,0,(unsigned char)type,0});
        }
        launched+=n;
    }
}
// A dry collision can suspend a fan of small fragments for a few inches.
// Select launch points from the places where the current is actually
// meeting the handles, cutting around the loaf or breaking on a berm.
void splash(int tick){
    Rand g{hash(53018871u+tick*498135u)};
    for(int i=0;i<587;i++){
        int x=14+g.pick(194),z=13+g.pick(121);
        int k=x+z*Bed::W;
        const auto& c=bed.live[k];
        if(c.h<.016f)continue;
        float dx=bed.surface[k-1]-bed.surface[k+1];
        float dz=bed.surface[k-Bed::W]-bed.surface[k+Bed::W];
        float edge=std::min(1.f,.561f*(abs(dx)+abs(dz)));
        float speed=std::sqrt(c.x*c.x+c.z*c.z)/c.h;
        float hit=bed.impact[k];
        float score=edge*(.264f+.81f*hit)+.316f*hit+.336f*sat(speed*.011f);
        if(g(.0f,1.17f)>score)continue;
        V p=bed.point(x,z)+Y*bed.surface[k];
        V n=norm(V(dx,.86f,dz));
        float momentum=sat(.13f+.62f*hit+.39f*edge);
        float dxv=.61f*c.x/c.h+48.f;
        float dzv=.62f*c.z/c.h+22.f;
        int count=1+g.pick(3);
        for(int j=0;j<count;j++){
            unsigned seed=hash(g.a);
            V position=p+V(g(-.27f,.27f),g(.07f,.32f),g(-.27f,.27f));
            float scatter=g(16.f,91.f)*momentum;
            V velocity=V(dxv+g(-32,48),g(17,73)*momentum,dzv+g(-39,39))+n*scatter;
            bool stone=g()>.937f;
            float r=stone?g(.036f,.137f):g(.014f,.069f);
            bool chip=stone&&momentum>.42f&&((seed>>15)&7u)==0;
            if(chip){
                // A shallow-angle fracture can push a heavier clast off
                // the top while it is still overtaking a standing bank.
                r*=2.138f;
                velocity.y+=16.41f+13.81f*momentum;
                velocity.x+=18.67f*(float(seed&255u)/255.f);
            }
            flying.push_back({position,velocity,r,.018f*momentum,seed,0,
                          (unsigned char)(chip?SPLINTER:stone?PUMICE:SALT),1});
            launched++;
        }
    }
}
