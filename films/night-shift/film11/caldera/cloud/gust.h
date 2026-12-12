#pragma once
// The thin outrider. Ground and water are seen from inside this layer.
// The denser current behind it is on a separate, coarser mesh.
struct Outrider:Grid{
    V eye;
    const Day& day;
    float age,front;
    bool asleep=false;
    Outrider(const Stage&g,const Day&d):
        Grid(Close::nx,Close::ny,Close::nz,Close::margin,Close::step),day(d),age(g.s-71),front(origin(g.s)){
        asleep=g.shot!=SURGE||getenv("CALDERA_A")||getenv("CALDERA_DRY")||getenv("CALDERA_FAR");
        if(asleep)return;
        base.z+=front;
        eye=(swath(g.cam.p)-base)*inv;
        static Drifts file(SKIRT_FILE);
        resample(file);
        shadows(un(V(-.82f,.73f,-.212f)));
        shade(g);
    }
    void resample(const Drifts& file){
        int index=std::clamp(int(age/Close::interval),0,Close::nsteps-2);
        vector<vec>a,b;file.read(a,index);file.read(b,index+1);
        float dt=sat(age/Close::interval-index);
        for(int y=0;y<ny;y++)for(int k=0;k<nz;k++){
            for(int x=0;x<nx;x++){
                int i=ix(x,y,k);
                vec start=a[i],end=b[i];
                if(start.w+end.w<.000147f)continue;
                float q0=(1-dt)*start.w,q1=dt*end.w;
                V v=v3(start*q0+end*q1)*(1.f/max(.0001f,q0+q1));
                V p(x,y,k),d=v*inv*Close::interval;
                float ahead=Close::field(a.data(),Close::clamp(p-d*dt)).w;
                float behind=Close::field(b.data(),Close::clamp(p+d*(1-dt))).w;
                float mass=mix(ahead,behind,dt);
                float amount=.51f*(q0+q1)+.49f*mass;
                float fade=ss(0,11,x)*ss(nx-1,nx-16,x)*ss(0,7,k)*ss(nz-1,nz-8,k);
                float cool=ss(4.f,18.f,v.y)+.39f*ss(-12,-42,v.z);
                dust[i]=vec{.0f,amount,cool,amount*3.261f*fade};
            }
        }
    }
    void shade(const Stage&g){
        for(const Fixture& l:g.lights){
            V pos=(swath(l.p)-base)*inv;
            if(pos.z< -9||pos.z>=nz+9)continue;
            for(int y=max(1,int(pos.y)-10);y<=min(ny-1,int(pos.y)+10);y++)
            for(int z=max(1,int(pos.z)-6);z<=min(nz-1,int(pos.z)+6);z++)
            for(int x=max(1,int(pos.x)-6);x<=min(nx-1,int(pos.x)+6);x++){
                float k=len2((V(x,y,z)-pos)*delta);
                int i=ix(x,y,z);
                dust[i].x+=l.c.x*.382f*max(.0f,1-k*.0064f)/(1.f+.281f*k);
            }
        }
        for(int y=0;y<ny;y++)for(int z=0;z<nz;z++)for(int x=0;x<nx;x++){
            int k=ix(x,y,z);vec p=dust[k];
            if(p.w<.00007f){dust[k]=vec{};continue;}
            V b=at(x,y,z),where=world(b);
            float skin=ss(0,.019f,p.y),open=1.f/(1.f+2.17f*direct[k]);
            float forward=.67f+.33f*ss(.0f,-51.f,b.z-front);
            float dark=.215f+.785f*open;
            float surface=ss(1.48f,.09f,b.y);
            float spray=ss(8.61f,-1.38f,where.z)*ss(9.37f,1.36f,b.y);
            float run=ss(-.64f,.691f,eddy().field(V(b.x*.0612f,b.y*.0742f,b.z*.035f+age*2.18f)).w);
            V iron=V(.00701f,.0047f,.0041f);
            V soot=mix(V(.119f,.091f,.062f),V(.068f,.096f,.137f),sat(p.z*.461f+spray*.78f));
            V src=iron+soot*(dark*forward*(.76f-.48f*skin)*(.51f+.57f*p.z));
            src+=V(.058f,.072f,.080f)*(spray*surface*.471f);
            src*=.543f+.949f*run;
            src+=V(.041f,.057f,.077f)*(day.flash+day.second)*dark*(.32f+.87f*run);
            src+=V(1.284f,.426f,.107f)*p.x*(.781f+.39f*run);
            dust[k]=v4(src*p.w,p.w);
        }
    }
    float clear(V p)const{
        V b=(swath(p)-base)*inv;
        if(asleep)return 1;
        return 1.f/(1.f+6.4f*sample(Close::clamp(b)).w);
    }
    inline vec integrate(V dir,float depth,float jitter)const{
        vec clear{0,0,0,1};
        if(asleep)return clear;
        V d=swath(dir)*inv;
        float t0=0,t1=depth;
        if(!window(eye,d,t0,t1))return clear;
        float trans=1.f;V light=0;
        float ds=1.773f;
        for(float t=t0;t<t1&&trans>.018f;t+=ds){
            float step=min(ds,t1-t);
            V p=eye+d*(t+step*(.34f+.32f*jitter));
            vec m=sample(p);if(m.w<.00015f)continue;
            V a=p*delta+Close::margin;
            auto f=grit().at(a*V(3.63f,5.14f,1.761f)+V(7.01f,-3.75f,14.7f)*age);
            float tau=m.w*step*(.27f+.74f*f.x);
            float through=1.f/(1.f+tau*(1.f+.53f*tau));
            float weight=trans*(1.f-through);
            light+=v3(m)*(weight*(.473f+.518f*max(.0f,f.y))/m.w);
            trans*=through;
        }
        return v4(light,trans);
    }
};
