#pragma once
#include "light/water.h"

namespace blue {
// A particle belongs to a parcel of water. The parcel index remains fixed
// in the current, not relative to the travelling lens. This permits jumps
// to any frame without re-seeding the snow.
struct Drift {
    Camera a,b;
    float interval=.0143f;
    Drift(const Stage& g){
        if(g.shot==MARKINGS)interval=.0115f;
        float half=.5f*interval*24/(frames[g.shot]-1);
        a=stage(g.shot,g.w,g.h,g.t-half).cam;
        b=stage(g.shot,g.w,g.h,g.t+half).cam;
    }
    V velocity(V p,V v)const{
        float half=.5f*interval;
        return b.project(p+v*half)-a.project(p-v*half);
    }
};
inline float divergence(const Camera& c,float depth){
    return .5f*c.iris*c.F*abs(1/max(.02f,depth)-1/c.focus);
}
struct Aperture {
    Frame& f;
    const Stage& g;
    const Camera& c;
    Drift drift;
    Aperture(Frame& f,const Stage& g):f(f),g(g),c(g.cam),drift(g){}
    // Disc of confusion swept through a finite exposure. The projected
    // cross-section, not the area of the streak, determines its energy.
    void fleck(V p,V dv,float r,float defocus,V color,float amount,float opacity=1,float anamorph=1)const{
        float d2=dv.x*dv.x+dv.y*dv.y;
        float r2=r*r;
        float b2=r2+defocus*defocus+.398f;
        float B=sqrtf(b2);
        float length=sqrtf(d2);
        float width=B*anamorph;
        float extent=B+width*.25f+.6f;
        int lo=max(0,int(floorf(p.x-extent-.5f*abs(dv.x))));
        int hi=min(f.w-1,int(floorf(p.x+extent+.5f*abs(dv.x))));
        int top=max(0,int(floorf(p.y-extent-.5f*abs(dv.y))));
        int bottom=min(f.h-1,int(floorf(p.y+extent+.5f*abs(dv.y))));
        if(hi<lo||bottom<top)return;
        float a=sat(amount*r2/max(.01f,width*(B+.608f*length))*(1.255f+.48f/(1+3*r)));
        if(a*max(1.f,peak(color))<.00034f)return;
        if(defocus>1.05f)a/=1+.16f*(defocus-1.05f)*max(1.f,peak(color));
        float inv=1/(1.0001f*b2),q=1/max(.001f,d2);
        float round=ss(.86f,3.61f,B);
        for(int j=top;j<=bottom;j++)for(int i=lo;i<=hi;i++){
            float x=i+.5f-p.x,y=j+.5f-p.y;
            float h=clip(q*(x*dv.x+y*dv.y),-.5f,.5f);
            x-=h*dv.x;y-=h*dv.y;
            float t=(x*x+y*y)*inv;
            if(t>1.56f||f.z(i,j)<p.z)continue;
            float k=mix(sq(1-.64f*t),ss(1.26f,.61f,t)*(.65f+.154f*t+.17f*t*t),round*.75f);
            k*=1-.39f*ss(.26f,.5f,abs(h))*ss(.86f*B,2.53f*B,length);
            V& dst=f.color(i,j);
            dst+=(color-dst*opacity)*(k*a);
        }
    }
};
struct Seston: Aperture {
    const Light& l;
    float dt,visibility;
    Seston(Frame& f,const Stage& g,const Light& l):Aperture(f,g),l(l),dt(g.s-begins[g.shot]){
        constexpr float load[]={1.29f,.736f,.902f,1.56f,1.175f,.61f};
        visibility=load[g.shot];
    }
    void waterMass(int level)const{
        float side=level==0?.613f:level==1?1.61f:4.22f;
        float far=side*(l.deep?3.29f:4.67f);
        float near=level==0?.081f:level==1?.515f:1.14f;
        if(l.deep&&level==2)return;
        float d=dt;
        V flow=(l.deep?V(-.014f,-.017f,.016f):V(.086f,-.024f,.053f));
        float tumble=(l.deep?.018f:.031f)*sqrtf(side);
        V run=flow*d;
        V center=(c.p-run)/side;
        int count=level==0?96:level==1?115:146;
        float radius=side*1.021f+.12f;
        const int span=int(ceilf(far/side+1));
        int cx=floorf(center.x),cy=floorf(center.y),cz=floorf(center.z);
        float far2=far*far;
        for(int bz=cz-span;bz<=cz+span;bz++)
        for(int by=cy-span;by<=cy+span;by++)
        for(int bx=cx-span;bx<=cx+span;bx++){
            V org=V(bx,by,bz)*side+run;
            V cell=org+V(.5f*side);
            if(len2(cell-c.p)>sq(far+radius)||!g.visible(cell,radius))continue;
            float cloud=fb(.73f*bx+.416f*by,.685f*bz+.211f*by,6715+level*49);
            float living=.36f+1.25f*ss(.274f,.73f,cloud);
            int n=int(count*living);
            RNG rng(mixhash(key(bx,by,bz)^U(72011383+418271*level)));
            for(int k=0;k<n;k++){
                float u=rng(),v=rng(),w=rng();
                U id=rng.word();
                V origin=org+V(u,v,w)*side;
                if(len2(origin-c.p)>sq(far+.158f))continue;
                float phase=TAU*hash(id+13)+d*(.67f+.337f*hash(id+781));
                V wobble(cosf(phase+.86f),sinf(.82f*phase),sinf(phase-.81f));
                V pos=origin+wobble*tumble;
                V rel=pos-c.p;float range2=len2(rel);
                if(range2>=far2||range2<sq(near)||(!l.deep&&pos.y>-.007f))continue;
                float z=dot(rel,c.f);if(z<.042f)continue;
                V pt=c.project(pos);
                if(pt.x< -36||pt.x>f.w+36||pt.y< -36||pt.y>f.h+36)continue;
                if(f.z.at(int(pt.x),int(pt.y))<z)continue;
                float dist=sqrtf(range2);
                float fade=ss(far,.721f*far,dist)*ss(near,near*1.91f,dist);
                V dir=rel/dist;
                float size=level==0?.000618f:level==1?.001624f:.00317f;
                if(l.deep||g.shot==WEIGHT)size*=1.47f;
                float large=q4(hash(id+73));
                float r=size*(.326f+1.436f*large)*c.F/z;
                float coc=divergence(c,z);
                float opacity=.39f+.52f*hash(id+234);
                float kind=hash(id+997),spec=hash(id+143);
                float angle=phase*(.92f+.58f*spec)+.961f*U(id&11);
                float rot=abs(cosf(angle));
                float shine=q8(q4(rot));
                float flicker=.127f+.519f*rot*rot+shine*(.41f+3.56f*q4(spec));
                V color;
                if(l.deep){
                    V beam=l.lamp(pos);
                    float b=sat(dot(dir,c.f));
                    float nearLight=ss(.2f,1.1f,dist);
                    color=V(.0019f,.0054f,.0095f)+V(.106f,.148f,.193f)*flicker*nearLight*beam*(.22f+.78f*b*b);
                    color+=V(.018f,.028f,.033f)*flicker*ss(.093f,.42f,dist);
                    color*=exp3(-l.extinction*dist);
                }else{
                    float ali=sat(dot(dir,l.sun));
                    float forward=.463f+.115f/(.095f+1-ali);
                    float vis=l.shadow.visibility(pos);
                    float beam=min(4.57f,l.flux.lookup(pos));
                    V albedo=mix(V(.947f,.758f,.489f),V(.734f,.943f,1.037f),ss(.025f,.581f,kind));
                    V ir=V(.023f,.062f,.103f)+V(1.49f,1.48f,1.35f)*(vis*beam*flicker*forward);
                    color=ir*albedo*l.illumination(pos)*exp3(-l.extinction*dist);
                    if(kind<.08f)color*=.091f;
                }
                V vel=flow+V(-sinf(phase+.86f),.82f*cosf(.82f*phase),cosf(phase-.81f))*tumble;
                V dv=drift.velocity(pos,vel);
                if(abs(dv.x)+abs(dv.y)>132)continue;
                float density=fade*visibility*opacity*ss(43.f,14.f,coc);
                if(kind>.948f&&r>.39f){
                    // The largest flocs are delicate irregular aggregates.
                    V axis(cosf(angle),sinf(angle),0);
                    for(int m=-2;m<=2;m++){
                        float frac=m*.61f;
                        float f0=r*(.256f+.49f*hash(id+25+m));
                        V q=pt+axis*(r*frac)+V(axis.y,-axis.x,0)*((hash(id+310+m)-.5f)*r);
                        fleck(q,dv,f0,coc,color,density*.56f,.91f);
                    }
                }else fleck(pt,dv,r,coc,color,density,.84f);
            }
        }
    }
    void nearWing()const{
        if(g.shot!=MARKINGS&&g.shot!=STILL)return;
        auto& body=g.whales.front();
        V b=body.fin(-1,.68f,.12f),start=body.eye();
        const int n=g.shot==MARKINGS?5230:1315;
        for(int i=0;i<n;i++){
            RNG random(mixhash(16349+37*i));
            float a=random(),u=random(),z=random(),v=random(),k=random(),m=random();
            float time=dt*.675f+TAU*random();
            V side(cosf(time+a),sinf(time+.61f),cosf(.73f*time));
            V p=(g.shot==MARKINGS?b:start)+V(-.46f+.65f*(2*a-1),.13f+1.54f*(u-.585f),3.71f*(z-.55f))+side*(.039f+.094f*v);
            p+=V(.017f*dt,.066f*dt,-.066f*dt);
            if(g.shot==STILL)p+=V(-1.04f,0,-.24f);
            float dist=len(p-c.p);V q=c.project(p);
            if(q.z<.092f||q.x< -14||q.y< -14||q.x>f.w+14||q.y>f.h+14||f.z.at(int(q.x),int(q.y))<q.z)continue;
            float r=(.00026f+.001086f*v*v)*c.F/q.z;
            float intensity=q8(q4(sinf(1.27f*time+m*3)));
            V dust=mix(V(.279f,.388f,.493f),V(1.98f,1.744f,1.276f),k);
            float scatter=.136f+.316f*m+1.18f*intensity*(.41f+2.86f*sq(k));
            V glow=dust*scatter*(l.energy(p)*l.shadow.visibility(p)+.022f)*exp3(-l.extinction*dist);
            V vel=V(.019f,.068f,-.066f)+V(-sinf(time+a),cosf(time+.61f),-.81f*sinf(.73f*time))*(.029f+.058f*v);
            fleck(q,drift.velocity(p,vel),r,divergence(c,q.z),glow,.88f*ss(.142f,.28f,dist)*ss(37.f,14.f,divergence(c,q.z))*(1-.817f*ss(.347f,.781f,g.t)),.74f);
        }
    }
    void drifting()const{
        if(g.shot!=BREATH||g.s<171.28f)return;
        // Dispersed floc, briefly seen as the operator drops back from
        // the wake. The particles settle in the current.
        const Camera met=stage(BREATH,g.w,g.h,.981f).cam;
        float time=g.s-177.67f;
        V current=V(.052f,-.034f,.031f);
        for(int i=0;i<625;i++){
            U id=mixhash(743318U+i*417U);
            RNG rng(id);
            float u=rng(),v=rng(),d=rng(),q=rng(),z=rng(),kind=rng(),a=rng(),phase=rng()*TAU;
            float x=.353f+.626f*(u+v-1);
            float y=.764f+.389f*(q-.5f)+.583f*(z-.5f)+.321f*(x-.39f);
            float distance=.231f+5.49f*d;
            V p0=met.p+met.ray(x*met.w,y*met.h)*distance;
            float phi=phase+g.s*(.461f+1.043f*a);
            V sway=V(sinf(phi),cosf(phi*.683f),sinf(phi*.81f+.69f));
            V p=p0+current*time+sway*(.026f+.029f*a);
            float rel=len(p-c.p);
            V pt=c.project(p);
            if(pt.z<.19f||pt.x< -30||pt.x>g.w+30||pt.y< -30||pt.y>g.h+30||rel>7.92f)continue;
            float b=.00034f+.00144f*sq(kind);
            float radius=c.F*b/pt.z;
            float spec=q8(q4(cosf(phi)));
            V dye=mix(V(.441f,.693f,.857f),V(.947f,.873f,.648f),z);
            float light=min(4.51f,l.energy(p))*(.113f+.887f*l.shadow.visibility(p));
            float glint=.142f+.377f*sq(cosf(phi))+.87f*spec;
            V illumination=l.illumination(p)*exp3(-l.extinction*rel);
            V spark=dye*illumination*(.097f+2.691f*glint*light);
            V vel=current+V(cosf(phi),-.683f*sinf(phi*.683f),.81f*cosf(phi*.81f+.69f))*(.026f+.029f*a);
            V move=drift.velocity(p,vel);
            float alpha=.59f*ss(.183f,.447f,rel)*ss(7.916f,3.181f,rel)*ss(172.17f,175.86f,g.s);
            if(kind<.131f)spark*=.13f;
            fleck(pt,move,radius,divergence(c,pt.z),spark,alpha,.774f);
        }
    }
    void scatter()const{
        for(int k=2;k>=0;k--)waterMass(k);
        nearWing();drifting();
    }
};
}
