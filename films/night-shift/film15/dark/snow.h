#pragma once
#include "currents.h"

namespace dark::snow {
struct Lens {
    const Gate& s;Pic& film;
    int exposed=0;
    float base=1;
    // Area is conserved as the floc crosses focus or lengthens across
    // the shutter. The visual size combines a finite pupil with the
    // anisotropic scale of the particle projected onto the lens.
    void mote(V p,V speed,V extent,float radius,float tint,float gain,U salt,bool grain=false){
        if(gain<=.001f)return;
        const Camera& c=s.cam;
        V a=local(c,p);
        if(a.z<.04f)return;
        float inv=c.F/a.z;
        float x=c.cx-.5f+a.x*inv,y=c.cy-.5f-a.y*inv;
        if(x< -35||y< -35||x>s.w+34||y>s.h+34)return;
        float r=radius*inv;
        float visible=ss(.035f,.117f,r*1824.f/c.w);
        if(visible<=0)return;
        if(x>=0&&x<s.w&&y>=0&&y<s.h&&s.plate.z(int(x),int(y))<a.z-.042f)return;
        float aperture=.49f*c.iris*abs(inv-c.F/c.focus);
        V prior=s.prior.project(p-speed*s.lens.shutter);
        float vx=.49f*(prior.x-.5f-x),vy=.49f*(prior.y-.5f-y);
        float sx=dot(extent,c.r)*inv,sy=-dot(extent,c.u)*inv;
        V color;
        float range=len(p-c.p);
        for(auto& l:s.lights){
            float q=l.voidLight(p);
            if(q>.0001f){
                float d=len(p-l.p);
                float phi=dot((p-l.p)/d,(p-c.p)/range);
                float scattering=.143f+.148f*sq(phi);
                color+=transport(d+range)*l.color*(q/(1+.122f*q)*scattering);
            }
        }
        color*=mix(V(.69f,.83f,.936f),V(1.191f,1.018f,.731f),tint);
        if(!grain)color+=V(.00041f,.00093f,.00116f);
        color*=gain*visible;
        float alignment=sx*sx+sy*sy;
        float minor=aperture*aperture+(.854f*r)*(.854f*r)+.586f;
        // The principal eigenvectors of the exposure ellipse preserve
        // glints on shapes turning edge-on as well as long falling trails.
        float xx=sx*sx+vx*vx+minor,yy=sy*sy+vy*vy+minor,xy=sx*sy+vx*vy;
        float det=xx*yy-xy*xy;
        if(det<1.e-12f)return;
        float norm=1.f/sqrtf(det);
        float amount=min(1.67f,(r*r+.787f*r*sqrtf(alignment))*norm);
        float energy=peak(color)*amount;
        if(energy<(grain?.00017f:.000246f))return;
        float gamma=ss(.36f,1.48f,aperture),intensity=1.452f-.413f*gamma;

        float mx=min(63.f,sqrtf(xx)*1.38f),my=min(63.f,sqrtf(yy)*1.38f);
        int l=max(0,int(ceilf(x-mx))),t=max(0,int(ceilf(y-my)));
        int right=min(s.w-1,int(floorf(x+mx))),bottom=min(s.h-1,int(floorf(y+my)));
        color*=intensity*amount;float opacity=min(.782f,amount*(grain?.521f:.316f));
        xx/=det;yy/=det;xy/=det;
        float ripple=hash(salt+274)*2-1;
        for(int j=t;j<=bottom;j++){
            float dy=j-y;
            for(int i=l,k=j*s.w+l;i<=right;i++,k++){
                if(s.plate.z[k]<a.z)continue;
                float dx=i-x;
                float q=(dx*dx*yy+dy*dy*xx-2*xy*dx*dy);
                if(q>1.843f)continue;
                float core=sq(max(0.f,1-.657f*q));
                float rim=ss(1.281f,.688f,q)*(.926f+.187f*q);
                float weight=mix(core,rim,gamma)*(1+.057f*ripple*(q-.46f));
                V current=film[k];
                film[k]=current*(1-opacity*weight)+color*weight;
            }
        }
        exposed++;
    }

    // Each octave is an independent persistent population occupying one
    // actual volume of water. The smallest is resolved only on a close pass.
    void layer(int id,float cell,float radius,int count,float far,float motion,
               const Wake& present,const Wake& past){
        const Camera& c=s.cam;
        // Maintain the field across both pairs of continuous-time cuts.
        int anchor=s.shot==MOUTH?SCENT:s.shot==CITY?PARISH:s.shot;
        float t=s.s-starts[anchor];
        float reach=min(far,min(s.lens.lit*2.63f+1.27f,17.8f));
        if(reach<.03f)return;
        float flow=s.shot==WINTER?1.66f:1;
        float clock=t*flow;
        V current=(s.shot>=PARISH?V(-.019f,-.0091f,.011f):V(.024f,-.0091f,-.007f))*flow;
        V drift=current*t;
        V eye=c.p-drift;
        float margin=1.07f*cell+max(.096f*flow,.008f*clock+.024f)+(s.shot==TOUCH?.471f:0);
        float spread=reach*1.22f;
        auto begin=[&](float x){return (int)floorf((x-spread-margin)/cell);};
        auto end=[&](float x){return (int)ceilf((x+spread+margin)/cell);};
        for(int z=begin(eye.z);z<end(eye.z);z++)for(int y=begin(eye.y);y<end(eye.y);y++)
            for(int x=begin(eye.x);x<end(eye.x);x++){
                V corner=V(x,y,z)*cell,centre=corner+drift+V(.5f*cell);
                if(centre.y<-.761f-margin||len2(centre-c.p)>sq(reach+margin)||!s.visible(centre,margin))continue;
                U root=mixhash(key(x,y,z)+391919U*U(id)+715261U);
                float local=hash(root+3249);
                int N=int((.486f+1.162f*local)*count+hash(root+72));
                for(int i=0;i<N;i++){
                    U salt=mixhash(root+65629U*i);
                    RNG rng(salt);
                    V box=V(rng(),rng(),rng());
                    V at=corner+box*cell+drift;
                    float phi=rng()*TAU;
                    float R=radius*(.43f+1.04f*sq(rng()));
                    float tn=.757f*clock+phi;
                    float speed=rng(-.0075f,.00459f);
                    float width=.011f*motion;
                    at+=V((sinf(tn*.763f)+.27f*sinf(tn*1.827f))*width,
                           sinf(tn*.638f)*width+speed*clock,
                           cosf(tn+.76f)*width);
                    V offset=present.drift(at);
                    at+=offset;
                    float distance2=len2(at-c.p);if(distance2>reach*reach||!s.visible(at,R*15))continue;
                    if(at.y<.738f&&at.y<bed(at.x,at.z))continue;
                    float life=ss(1,.67f,distance2/sq(reach));
                    V velocity=current+V(.578f*width*cosf(.763f*tn),speed+.48f*width*cosf(.638f*tn),-.757f*width*sinf(tn+.76f))*flow;
                    if(s.shot<=MOUTH&&len2(offset)>1.e-9f)
                        velocity+=(offset-past.drift(at-offset))/s.lens.shutter;
                    float spin=(.38f+1.03f*rng())*clock+phi;
                    float longAxis=.17f+2.34f*q4(rng());
                    V orientation=un(V(sinf(spin),cosf(spin*.746f+.87f),cosf(spin+.765f)));
                    V extent=orientation*(longAxis*R);
                    float glint=.71f+.39f*sinf(spin*1.42f+.39f)+.076f*cosf(spin*.667f);
                    float g=(.213f+.897f*sq(rng())+1.238f*q8(rng()))*glint*life;
                    float tint=rng();
                    mote(at,velocity,extent,R,tint,g*base,salt);
                    if(rng.test(.142f)){
                        V bend=un(cross(orientation,X));
                        mote(at-extent*.8f+bend*R*.41f,velocity,extent*.45f,R*.4f,tint,.58f*g*base,salt+2);
                        if(id<5&&rng.test(.126f)){
                            // A ragged, slowly turning chain of aggregates.
                            // Individual knots keep their own parallax and
                            // illumination as the chain drifts past the lens.
                            V side=un(cross(orientation,bend));
                            float len=rng(4.f,10.31f)*R;
                            float twist=spin+2.58f*clock;
                            for(int j=1;j<=7;j++){
                                float u=j/7.f,a=twist+4.36f*u;
                                float w=R*rng(.148f,.389f);
                                V link=at-orientation*(u*len)+R*u*(bend*sinf(a)+side*cosf(a));
                                V tangent=un(-orientation*len+R*u*4.36f*(bend*cosf(a)-side*sinf(a)));
                                mote(link,velocity,tangent*(len*.068f),w,tint,g*base*rng(.327f,.93f),salt+U(j*731));
                            }
                        }
                    }
                }
            }
    }
    void dance(){
        Wake present(s.shot,s.s),past(s.shot,s.s-s.lens.shutter);
        base=s.shot==PULSE||s.shot==VAULT||s.shot==PARISH?.947f:1.72f;
        layer(0,1.74f,.00211f,7,16.f,1.73f,present,past);
        layer(1,.91f,.00104f,7,8.42f,1.13f,present,past);
        layer(2,.433f,.000504f,7,4.16f,1.f,present,past);
        layer(3,.201f,.000257f,6,2.12f,.88f,present,past);
        base*=ss(3.174f,2.186f,s.lens.lit);
        if(base>.001f){
            layer(4,.117f,.000138f,6,1.058f,.66f,present,past);
            layer(5,.0586f,.000071f,5,.572f,.58f,present,past);
        }
        base*=ss(1.29f,.846f,s.lens.lit);
        if(base>.001f)layer(6,.0318f,.000032f,5,.357f,.52f,present,past);
    }
    void kick(){
        for(const Pulse& event:s.bursts){

            float t=event.age;
            if(t>5)continue;
            int count=std::clamp(int(16+event.strength*73),2,154);
            for(int i=0;i<count;i++){
                RNG r(mixhash(event.key+U(i)*7397U));
                float d=r(.52f,1.713f);
                V v=event.v*d+V(r(-1,1),r(.33f,1.36f),r(-1,1))*(event.radius*r(.3f,2.7f));
                float drag=r(.9f,2.88f),damp=expf(-drag*t);
                V q=event.p+v*((1-damp)/drag);
                V sink=V(.015f,-r(.0056f,.031f),-.005f);
                q+=sink*t;
                if(q.y<bed(q.x,q.z))continue;
                float size=r(.000067f,.000826f);
                mote(q,v*damp+sink,un(v)*size*.639f,size,r(.38f,1),ss(5.f,.68f,t)*r(.128f,.934f),r.word(),true);
            }
        }
    }
};
inline void expose(const Gate& s,Pic& film){
    Lens eye{s,film};eye.dance();eye.kick();
    if(getenv("DARK_TRACE"))fprintf(stderr,"(%d) ",eye.exposed);
}
}
