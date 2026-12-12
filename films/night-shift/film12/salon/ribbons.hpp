// Work from a dozen of the actual reversals of the ear, shoulder,
// and loin. A thrown skein of water forks and contracts into lenses.
// Each bead flies freely; once the necks between them break, no ray
// is emitted back toward the whippet.
struct Stream {
 float born;
 int region;
 V cast;
 float size;
};
void castOff(Air& air,float t){
 constexpr int ear=0,poll=1,blade=2,hip=3;
 const Stream flow[]={
   {88.454f,ear,{-1380,-1012,675},.84f},
   {88.766f,hip,{1235,-1479,428},1.13f},
   {89.127f,poll,{-2076,-1211,785},1.14f},
   {89.320f,blade,{1179,-1521,320},.75f},
   {89.434f,ear,{-1199,-846,810},.65f},
   {89.552f,hip,{1232,-1111,551},1.06f},
   {89.722f,ear,{-1950,-1749,472},1.18f},
   {89.892f,blade,{1103,-1408,644},.75f},
   {89.994f,poll,{-2135,-909,573},.99f},
   {90.099f,hip,{1397,-1893,441},1.13f},
   {90.252f,ear,{-2076,-1481,531},1.11f},
   {90.406f,blade,{1478,-1655,738},1.01f},
   {90.499f,poll,{-2358,-1026,913},1.17f},
   {90.595f,hip,{1310,-1289,622},1.11f},
   {90.738f,ear,{-2139,-1265,734},1.24f},
   {90.882f,blade,{1238,-1002,681},1.13f},
   {90.970f,poll,{-1753,-808,649},.8f},
   {91.061f,hip,{930,-616,642},.72f}
 };
 int index=0;
 for(auto& stream:flow){
   index++;
   float age=t-stream.born;
   if(age<.003f||age>1.87f)continue;
   Rng r(41045+index*3333);
   dog::Pose a=moment(stream.born);
   V root=asPos(a.ear[index&1]);
   if(stream.region==poll)root=mix(asPos(a.ear[0]),asPos(a.eye),.45f);
   if(stream.region==blade)root=asPos(a.shoulder)+V(-17,-28);
   if(stream.region==hip)root=asPos(a.hip)+V(17,-41);
   V v=stream.cast;
   float power=stream.size;
   float apex=ss(.036f,.19f,age);
   float fade=ss(.005f,.105f,age)*ss(1.78f,1.25f,age);
   float sgn=v.x<0?-1.f:1.f;
   int arms=int(r(2,4.48f));
   for(int arm=0;arm<arms;arm++){
    float phi=arm==0?0:r(-.19f,.19f);
    float beta=r(.146f,.347f)*sgn;
    V fling=v.rot(phi)*r(.893f,1.191f);
    float rad=power*(arm==0?3.22f:r(1.51f,2.83f));
    float key=r(0,435);
    float wind=r(-47,47);
    float roll=r(.007f,.029f);
    float birthSlip=r(.035f,.113f);
    float distance=r(.27f,.53f);
    float radius0=r(1.42f,2.35f);
    int lumps=arm==0?int(r(16,27)):int(r(9,23));
    // The variation in curl and breakup is fixed to the little column
    // of water. The extent of the cleared gaps grows as it stretches.
    auto parts=[&](float u){
       float shift=.124f*noise(key+u*10.41f,74.f)+.047f*noise(key+u*34.5f,48);
       float angle=beta*(sinf(pi*u*.97f)*.213f+sq(u)*.57f)+roll*sinf(9.9f*u+key);
       V speed=fling.rot(angle)*(1-distance*u);
       speed.z+=wind*u+u*(shift*231);
       speed.y+=shift*126;
       float dt=max(0.f,age-birthSlip*u);
       float q=dt*(1-.076f*dt);
       V point=root+speed*q+V(5*sgn*u,1690*dt*dt+9*u,-6*u+19);
       V velocity=speed*(1.f-.152f*dt)+V(0,3380.f*dt);
       return std::pair<V,V>(point,velocity);
    };
    float u0=0;
    V last=parts(0.f).first;
    for(int j=0;j<=lumps;j++){
     float u=(j==0?0.f:(j+r(-.41f,.35f))/(lumps+.37f));
     auto [point,velocity]=parts(u);
     float thick=(j==0?radius0:r(.38f,1.42f))*(1.f-.34f*u)*rad;
     float timeFromStretch=age-u*birthSlip;
     float strain=ss(.012f,.098f,timeFromStretch)*fade;
     bool on=r()<.91f;
     float breakOff=r(.187f,.945f)*(.71f+.44f*power);
     float tension=ss(breakOff,breakOff*.39f,age);
     V eject(r(-38,38),r(-31,31),r(-18,18));
     V scatter=eject*max(0.f,age-breakOff*.42f);
     V landing=point+scatter;
     float s=r(.92f,1.21f);
     if(landing.y<floorY&&strain>.025f){
       if(tension>.031f&&j>0&&on){
         // The throat is pinched between successive Rayleigh beads.
         V curl=parts((u+u0)*.5f).first+scatter*.42f;
         float crest=.5f*tension*strain;
         float throat=rad*(.24f+.22f*tension)*s;
         float motion=.47f+.39f*apex;
         air.filament(last,curl,throat,crest,motion);
         air.filament(curl,landing,throat*.789f,crest*.92f,motion);
       }
       if(j==0||on)air.droplet(landing,thick,velocity,strain,.0048f);
     }
     if(j%3==1){
       V extra=landing+V(r(-51,55),r(-65,65),r(-35,35))*min(.79f,age);
       if(extra.y<floorY)air.droplet(extra,thick*.55f,velocity,strain*.916f,.0056f);
     }
     last=landing;u0=u;
    }
   }
 }
}
