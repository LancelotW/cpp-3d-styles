// Inside Current. Dense fragments pass through three regimes. In the
// air they follow individual paths. During the brief horizontal shear
// they are advected along the free surface. Small specks finally come to
// rest in the lee of an obstruction while other layers flow past them.
struct Marker {
    float x,z,u,w,speed,yaw,spin,visibility;
    unsigned seed;
    int birth;
};
vector<Marker> floating;
void saltate(){
    int out=0;
    for(Marker m:floating){
        int k=Bed::index(m.x,m.z);
        if(k<0)continue;
        auto&c=bed.live[k];
        float age=(tick-m.birth)*dt;
        if(age>1.17f||c.h<.009f)continue;
        float vx=c.x/(c.h+.003f),vz=c.z/(c.h+.003f);
        // The larger flakes take longer to turn.
        float drag=.276f+.278f*m.speed;
        m.u=lerp(m.u,vx*m.speed,drag);
        m.w=lerp(m.w,vz*m.speed,drag);
        float x=m.x+m.u*dt,z=m.z+m.w*dt;
        int n=Bed::index(x,z);
        if(n<0)continue;
        if(bed.surface[n]-bed.surface[k]>.44f||bed.live[n].h<.011f){
            V nn=norm(V(bed.surface[k-1]-bed.surface[k+1],.27f,bed.surface[k-Bed::W]-bed.surface[k+Bed::W]));
            V v(m.u,0,m.w);
            v-=nn*(1.39f*min(0.f,dot(v,nn)));
            m.u=.57f*v.x;m.w=.57f*v.z;
            m.x+=m.u*dt;m.z+=m.w*dt;
        }else{m.x=x;m.z=z;}
        float shear=sat(.0063f*(abs(m.u)+abs(m.w)));
        float mass=smooth(.014f,.096f,c.h);
        float target=mass*smooth(1.17f,.96f,age);
        m.visibility=lerp(m.visibility,target,.354f);
        m.yaw+=dt*m.spin*shear;
        floating[out++]=m;
    }
    floating.resize(out);
    Rand g{hash(1647314u+tick*7741u)};
    // Sample a uniform number of exposed grains per unit area. Additional
    // markers ride the entering rows before the flow becomes deep.
    for(int i=0;i<338;i++){
        int iz=2+g.pick(Bed::D-4),ix=2+g.pick(Bed::W-4);
        if(i<65)ix=3+g.pick(14);
        else if(i<117)iz=3+g.pick(16);
        int k=iz*Bed::W+ix;
        auto&c=bed.live[k];
        if(c.h<.029f)continue;
        float wet=smooth(.013f,.372f,c.h);
        if(g()>wet*.437f+.516f)continue;
        V p=Bed::point(ix,iz);
        float speed=g(.581f,1.082f);
        unsigned seed=hash(g.a);
        floating.push_back({p.x+g(-.203f,.203f),p.z+g(-.203f,.203f),
            speed*c.x/c.h,speed*c.z/c.h,speed,g(-pi,pi),g(-19.4f,18.7f),0,seed,tick});
    }
}
