#pragma once
#include "suspension.h"
namespace blue {
struct Bubbles: Aperture {
    const Light& l;
    mutable Pic scenery;
    Bubbles(Frame& f,const Stage& s,const Light& l):Aperture(f,s),l(l){}
    void bead(V p,V vel,float radius,float alpha,U seed)const{
        V q=c.project(p);
        if(q.z<=.093f||alpha<=.002f||q.x< -31||q.y< -31||q.x>f.w+31||q.y>f.h+31)return;
        if(f.z.at(int(q.x),int(q.y))<q.z-.1f)return;
        float r=radius*c.F/q.z;
        if(r<.062f)return;
        float blur=divergence(c,q.z);
        V motion=drift.velocity(p,vel);
        float speed=sqrtf(sq(motion.x)+sq(motion.y));
        if(speed>88)return;
        V d=un(p-c.p);
        float dist=len(p-c.p);
        float phase=hash(seed+471)*TAU+g.s*(1.534f+1.748f*hash(seed+8));
        float spec=hash(seed+17)*.55f+.45f*q8(sinf(phase*.96f));
        float lighting=l.shadow.visibility(p)*l.flux.lookup(p);
        float aligned=sat(dot(l.sun,d));
        float sun=.14f+.29f*lighting+.29f/(1.124f-aligned);
        V T=exp3(-l.extinction*dist)*l.illumination(p);
        V haze=V(.008f,.093f,.174f)*(V(1)-exp3(-l.extinction*dist));
        V glint=V(1.595f,1.688f,1.751f)*(.197f+.904f*spec+.91f*q4(spec))*sun;
        if(g.shot==BELOW)glint*=2.96f;
        float resolve=ss(.873f,1.894f,r)*ss(1.612f,.81f,blur/r);
        if(resolve<1){
            float flash=.14f+.77f*spec;
            V col=haze+glint*T*flash;
            fleck(q,motion,r,blur,col,.773f*alpha*(1-resolve),.93f);
            if(resolve<.001f)return;
            alpha*=resolve;
        }
        if(r>2.41f&&scenery.w==0){
            // The centre of a bubble is a small negative lens. Look into
            // the surrounding scene through both air/water boundaries.
            scenery=Pic((f.w+2)/3,(f.h+2)/3);
            for(int y=0;y<scenery.h;y++)for(int x=0;x<scenery.w;x++)
                scenery(x,y)=f.color.at(3*x+1,3*y+1);
        }
        float fuzz=sqrtf(.52f+blur*blur);
        float range=r+fuzz+1;
        int x0=max(0,int(q.x-range-speed*.51f)),x1=min(f.w-1,int(q.x+range+speed*.51f));
        int y0=max(0,int(q.y-range-speed*.51f)),y1=min(f.h-1,int(q.y+range+speed*.51f));
        float compression=.26f*ss(.003f,.016f,radius);
        float ratio=1-compression*(.79f+.18f*cosf(phase*1.31f));
        float tip=.17f*sinf(2.77f*phase);
        V grav=un(V(dot(c.r,Y)+tip,-dot(c.u,Y)+.041f,0));
        V side(grav.y,-grav.x,0);
        float w=fuzz/r;
        int steps=std::clamp(1+int(1.24f*speed/fuzz),1,9);
        for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
            if(f.z(i,j)<q.z-radius)continue;
            V dst=f.color(i,j),delta=0;
            for(int n=0;n<steps;n++){
                float time=(n+.5f)/steps-.5f;
                V local=V(i+.5f-q.x-motion.x*time,j+.5f-q.y-motion.y*time,0)/r;
                float a=dot(local,side),b=dot(local,grav)/ratio;
                float rr=sqrtf(a*a+b*b);
                float cover=ss(1+.86f*w,1-.66f*w,rr);
                if(cover<.001f)continue;
                float critical=ss(.746f-.493f*w,.766f+.337f*w,rr);
                float face=sqrtf(max(0.f,1-rr*rr));
                V nrm=un(c.r*local.x-c.u*local.y-d*face);
                V out=d+nrm*(2*face);
                float sky=ss(.181f,.793f,out.y);
                float glare=sat(dot(l.sun,out));
                float arc=ss(.015f,.844f,abs(a))*ss(.3f,.924f,rr)*(b*.33f+.49f);
                V light=mix(V(.002f,.012f,.024f),V(.664f,.934f,1.326f),sky*sky);
                light+=V(4.1f,3.72f,3.32f)*lighting*powf(glare,38);
                light+=glint*(.18f*arc+.394f*ss(1-.71f*w,1.f,rr));
                V edge=light*T+haze;
                float caustic=gaussian((rr-.725f)/max(.035f,.53f*w));
                V behind=dst;
                if(rr<nAir&&r>2.41f){
                    float ct=sat(-dot(d,nrm));
                    V inner=nWater*d+nrm*(nWater*ct-sqrtf(max(.0f,1-nWater*nWater*(1-ct*ct))));
                    V exit=un(nrm-inner*(2*dot(nrm,inner)));
                    float c2=sat(dot(exit,inner));
                    V outside=nAir*inner+exit*(sqrtf(1-nAir*nAir*(1-c2*c2))-nAir*c2);
                    float z=dot(outside,c.f);
                    float du=c.F*dot(outside,c.r),dv=c.F*dot(outside,c.u);
                    float x=c.cx+du/max(.016f,z),y=c.cy-dv/max(.016f,z);
                    float mixin=ss(-2.f,.021f*g.w,min({x,y,g.w-x,g.h-y}))*ss(.33f,.52f,z);
                    V sky=mix(V(.0021f,.017f,.038f),V(.516f,.829f,1.042f),
                                sq(ss(-.33f,.873f,outside.y)));
                    V view=mixin<=0?sky:mix(sky,scenery.sample((x-1.5f)/3,(y-1.5f)/3),mixin);
                    behind=mix(dst,view,ss(2.41f,5.471f,r)*.891f);
                }
                V body=behind*.772f+glint*T*(caustic*.344f+.028f);
                V final=mix(body,edge,critical);
                delta+=(final-dst)*cover;
            }
            f.color(i,j)+=delta*(alpha/steps);
        }
    }
    void flukes()const{
        // A little entrained air works loose from the warped trailing edges.
        // No emission at the head. New motes remain briefly in the downwash.
        struct Vein{float time,span,width;int side,n;};
        static constexpr Vein release[]={
            {18.23f,.566f,.204f,1,63},{19.21f,.786f,.153f,-1,50},
            {21.41f,.375f,.144f,1,74},{22.83f,.456f,.166f,-1,93},
            {23.49f,.228f,.081f,-1,89},{23.958f,.691f,.055f,-1,171},
            {24.483f,.571f,.067f,-1,100},{24.853f,.302f,.171f,1,138},
            {25.31f,.722f,.086f,-1,199},{26.08f,.836f,.114f,1,76},
            {26.91f,.449f,.105f,-1,41},{27.96f,.619f,.079f,1,47}
        };
        for(int j=0;j<int(sizeof(release)/sizeof(release[0]));j++){
            const Vein& r=release[j];
            if(g.s<r.time-.5f||g.s>r.time+5.51f)continue;
            for(int k=0;k<r.n;k++){
                U id=mixhash(key(j,k,418));
                RNG random(id);
                float a=random(),b=random(),u=random(),v=random(),z=random(),w=random(),x=random();
                float birth=r.time+(a+b-1)*.497f+u*.13f;
                float age=g.s-birth;
                if(age<=0||age>4.99f)continue;
                auto p=drifter(BELOW,(birth-17.f)/12.f,birth);
                float station=clip(r.span+(u+v-1)*r.width,.01f,.983f);
                V root=p.fluke(r.side,station,.982f+.056f*z,-.935f);
                float size=.001656f+.00559f*z+.0105f*q8(w);
                float omega=3.19f+u*3.61f;
                float t=TAU*v+omega*age;
                float swell=.037f+.059f*age;
                V drift(.325f+.27f*(x-.32f),.142f+.214f*w,.108f+.216f*(z-.5f));
                V eddy(cosf(t),.29f*sinf(t),sinf(t));
                float entrained=.76f*expf(-age*2.97f);
                V loc=root+drift*age+eddy*swell-Y*((.76f-entrained)/2.97f)+X*(.079f*ss(0,.19f,age));
                V vel=drift+V(-sinf(t),.29f*cosf(t),cosf(t))*(omega*swell)-Y*entrained;
                float amount=ss(.02f,.158f,age)*ss(4.99f,3.24f,age)*ss(.04f,-.199f,loc.y);
                bead(loc,vel,size,amount*.812f,id);
            }
        }
    }
    void exhalation(bool calf)const{
        float start=calf?175.41f:174.52f;
        if(g.s<start-.84f)return;
        float scale=calf?.59f:1.f;
        for(int i=0;i<(calf?1753:3297);i++){
            U id=mixhash(key(i,15819,calf));
            RNG random(id);
            float u=random(),v=random(),w=random(),z=random(),a=random(),b=random();
            bool stream=u<.427f;
            float birth=start+(stream?mix(-.68f,2.95f,z):(z+b-1)*.409f-.071f);
            float age=g.s-birth;
            if(age<0||age>3.4f)continue;
            auto p=swimmer(birth,calf);
            int side=v<.5f?-1:1;
            float lat=(stream?.813f+.419f*a:.167f+.619f*w)*side;
            V source=p.blow(side);
            V aft=horizon(p.yaw),lateral=cross(aft,Y);
            source+=lateral*(lat*scale)+aft*(scale*(stream?1.938f*a-.527f:b-.364f));
            if(source.y<-.797f)continue;
            float phi=TAU*v;
            float speed=(.12f+.11f*a)*scale;
            float depth=(.013f+.16f*w+.248f*q8(b))*scale;
            float wave=phi+3.68f*age;
            V vel=lateral*(side*speed)+aft*(.22f+.158f*w);
            V point=source+vel*age+V(cosf(wave),0,sinf(wave))*(scale*.054f);
            float sea=l.ocean->swell.height(point.x,point.z)+l.ocean->bow.sample(point.x,point.z).z;
            point.y=sea-depth-.073f*sinf(4.26f*age+b*TAU)+(.139f+.038f*cosf(phi))*age;
            float size=(.00151f+.0076f*sq(w)+.0147f*q8(a))*scale;
            float alpha=ss(.009f,.094f,age)*ss(0,.057f,sea-point.y)*ss(3.4f,2.38f,age);
            bead(point,vel+Y*.139f,size,.79f*alpha,id);
        }
    }
    void wash()const{
        if(g.shot!=BREATH||g.s<173.2f)return;
        for(int group=0;group<22;group++){
            float birth=173.361f+.217f*group;
            float age=g.s-birth;
            if(age<0||age>1.72f)continue;
            for(bool young:{false,true})for(int side:{-1,1})for(bool tail:{false,true}){
                auto p=swimmer(birth,young);
                auto fin=[&](float u){return tail?p.fluke(side,u,.427f):p.fin(side,u,.43f);};
                float scale=young?.682f:1;
                V tip=fin(.975f);
                float spray=ss(-.247f*scale,.102f*scale,tip.y);
                if(spray<=.001f)continue;
                float lo=.341f,hi=.981f;
                if(tip.y>0)for(int i=0;i<7;i++){
                    float k=.5f*(lo+hi);
                    if(fin(k).y>0)hi=k;else lo=k;
                }
                V start=fin(hi),axis=horizon(p.yaw),lateral=cross(axis,Y);
                for(int i=0;i<67;i++){
                    U id=mixhash(key(group*71+i,4581+side,tail+2*young));
                    RNG r(id);
                    float a=age-r()*.171f;if(a<0)continue;
                    float u=r(-.26f,.29f),v=r(-.211f,.211f),w=r(),m=r(),z=r();
                    float h=.09f+.11f*m;
                    V velocity=axis*(.17f+.26f*w)+lateral*(.538f*v)+Y*h;
                    V point=start+(axis*u+lateral*v)*scale+velocity*a;
                    float surface=l.ocean->surface(point.x,point.z).z;
                    float depth=scale*(.018f+.187f*w+.084f*z*z)-h*a;
                    if(depth<=0)continue;
                    point.y=surface-depth;
                    float size=scale*(.0014f+.0087f*sq(m)+.0091f*q8(z));
                    float opacity=spray*ss(.0f,.093f,a)*ss(1.49f,.907f,a)*ss(.0f,.051f,depth);
                    bead(point,velocity,size,opacity*.871f,id);
                }
            }
        }
    }
    void ambient()const{
        if(g.shot!=MARKINGS&&g.shot!=STILL)return;
        auto& p=g.whales[0];
        V center=g.shot==MARKINGS?p.fin(-1,.766f):p.eye();
        float t=g.s-begins[g.shot];
        for(int i=0;i<163;i++){
            U id=mixhash(key(i,g.shot,7911));
            RNG r(id);
            float u=r(),v=r(),w=r(),z=r(),b=r();
            float speed=.113f+.128f*w;
            V a=center+V(-.677f+1.95f*(u-.46f),4.3f*(v-.57f),4.47f*(z-.542f));
            a+=V(.106f,speed,.058f)*t+V(.075f*cosf(3.1f*t+TAU*z),0,.121f*sinf(1.941f*t+TAU*b));
            if(a.y>0)continue;
            float radius=.00077f+.0032f*q4(b)+.0017f*sq(w);
            bead(a,V(.106f,speed,.058f),radius,.77f*ss(0,-.196f,a.y)*ss(.13f,.44f,len(a-c.p)),id);
        }
    }
    void pearls()const{
        // A broken tongue of air passes the operator on the final drift.
        // Smaller bubbles lag the leading ones and rise more slowly.
        if(g.shot!=BREATH||g.s<172.27f)return;
        auto gate=stage(BREATH,g.w,g.h,1).cam;
        float time=g.s-177.958333f;
        for(int k=0;k<161;k++){
            U id=mixhash(key(k,18749,4211));RNG rng(id);
            float u=rng(),v=rng(),z=rng(),t=rng(),a=rng(),b=rng(),m=rng(),phase=TAU*rng();
            float y=.891f+.413f*(u+v-1);
            float band=.201f+.138f*sinf(4.94f*y-.916f)+.169f*(z+t-1);
            float x=band+.112f*sinf(phase*.7f)+.081f*(a-.5f);
            float distance=1.27f+3.928f*b+.819f*(1-y);
            float r=.00087f+.0051f*sq(m)+.0103f*q8(a);
            V p=gate.p+gate.ray(gate.w*x,gate.h*y)*distance;
            V drift(-.484f+.137f*z,.068f+.233f*ss(.0003f,.0053f,r),-.796f+.117f*u);
            float freq=1.75f+3.347f*v,w=phase+freq*time;
            V sway(cosf(w),.143f*sinf(w),sinf(w));
            V dp(-sinf(w),.143f*cosf(w),cosf(w));
            float dist=.0087f+.014f*z;
            p+=drift*time+sway*dist;
            float spread=len(c.p-p);
            float alpha=ss(.43f,1.85f,spread)*ss(8.31f,4.41f,spread)*ss(172.381f,174.871f,g.s);
            bead(p,drift+dp*(freq*dist),r,.872f*alpha,id);
        }
    }
    void draw()const{
        if(g.shot==BELOW)flukes();
        if(g.shot==BREATH){exhalation(false);exhalation(true);wash();pearls();}
        ambient();
    }
};
}
