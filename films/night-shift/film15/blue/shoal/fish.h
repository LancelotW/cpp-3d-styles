#pragma once
#include "school.h"
#include "../suspension.h"
namespace blue::shoal {

struct Speck {
    V c=0;
    float z=FAR,coverage=0;
};
struct Merge {
    V color=0;float a=0;
    void add(V c,float alpha,float weight){color+=c*weight;a+=alpha*weight;}
};
struct Vertex {V xyz,color;};
struct Patch {
    Frame& f;
    const Camera& cam;
    vector<Speck> buffer;
    vector<Merge> shutter;
    int x0,y0,w,h,n,sw,sh;
    Patch(Frame& f,const Camera& c):f(f),cam(c){}
    void clear(V center,float projectedLength,int aa){
        float r=.643f*projectedLength+1.147f;
        x0=int(floorf(center.x-r));y0=int(floorf(center.y-r));
        w=int(ceilf(center.x+r))-x0;h=int(ceilf(center.y+r))-y0;
        n=aa;sw=w*n;sh=h*n;
        buffer.clear();buffer.resize(size_t(sw)*sh);
    }
    Vertex at(V p,V col)const{
        V q=cam.project(p);q.x=(q.x-x0)*n;q.y=(q.y-y0)*n;return {q,col};
    }
    void face(const Vertex& a,const Vertex& b,const Vertex& d,float opacity=1){
        V low=vmin(a.xyz,vmin(b.xyz,d.xyz)),high=vmax(a.xyz,vmax(b.xyz,d.xyz));
        int i0=max(0,int(ceilf(low.x-.5f))),i1=min(sw-1,int(floorf(high.x-.5f)));
        int j0=max(0,int(ceilf(low.y-.5f))),j1=min(sh-1,int(floorf(high.y-.5f)));
        if(i1<i0||j1<j0)return;
        V u=b.xyz-a.xyz,v=d.xyz-a.xyz;
        float det=u.x*v.y-v.x*u.y;if(abs(det)<1.e-6f)return;
        float dx=v.y/det,dy=-v.x/det,ex=-u.y/det,ey=u.x/det;
        V c=b.color-a.color,k=d.color-a.color;
        for(int j=j0;j<=j1;j++){
            float x=(i0+.5f-a.xyz.x),y=(j+.5f-a.xyz.y);
            float s=x*dx+y*dy,t=x*ex+y*ey;
            for(int i=i0;i<=i1;i++){
                if(s>=-.00001f&&t>=-.00001f&&s+t<1.00001f){
                    Speck& out=buffer[j*sw+i];
                    float z=a.xyz.z+s*u.z+t*v.z;
                    if(z<out.z){out.z=z;out.c=a.color+c*s+k*t;out.coverage=opacity;}
                }
                s+=dx;t+=ex;
            }
        }
    }
    void resolve(float depth,V dv,float blur){
        float travel=sqrtf(sq(dv.x)+sq(dv.y));
        float alpha=1.f/(n*n);
        int xx=int(ceilf(abs(dv.x)*.5f+blur))+1,yy=int(ceilf(abs(dv.y)*.5f+blur))+1;
        int W=w+2*xx,H=h+2*yy;
        shutter.clear();shutter.resize(size_t(W)*H);
        int m=std::clamp(int(1+travel*1.124f+blur*4.2f),1,49);
        Merge* base=shutter.data()+xx+yy*W;
        struct Tap{int j;float a,b,c,d;};
        Tap taps[49];
        for(int s=0;s<m;s++){
            float t=(s+.5f)/m-.5f;
            float x=dv.x*t,y=dv.y*t;
            if(blur>.55f&&m>3){
                float angle=2.399963f*s,r=blur*sqrtf(fr(.4267f*s+.32f));
                x+=r*cosf(angle);y+=r*sinf(angle);
            }
            int i=floorf(x),j=floorf(y);float u=x-i,v=y-j;
            taps[s]={i+j*W,(1-u)*(1-v)/m,u*(1-v)/m,(1-u)*v/m,u*v/m};
        }
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            V color;float a=0;
            const Speck* start=buffer.data()+i*n+j*n*sw;
            for(int y=0;y<n;y++)for(int x=0;x<n;x++){
                const auto& hit=start[x+y*sw];
                a+=hit.coverage;color+=hit.c*hit.coverage;
            }
            if(a<=.002f)continue;
            a*=alpha;color*=alpha;
            Merge* p=base+i+j*W;
            for(int s=0;s<m;s++){
                auto& t=taps[s];Merge* q=p+t.j;
                q[0].add(color,a,t.a);q[1].add(color,a,t.b);q[W].add(color,a,t.c);q[W+1].add(color,a,t.d);
            }
        }
        for(int j=max(0,yy-y0);j<min(H,f.h+yy-y0);j++){
            int y=j+y0-yy;
            for(int i=max(0,xx-x0);i<min(W,f.w+xx-x0);i++){
                auto& item=shutter[j*W+i];
                if(item.a<.0002f)continue;
                int x=i+x0-xx,k=y*f.w+x;
                if(f.z[k]<depth)continue;
                f.color[k]=f.color[k]*(1-item.a)+item.color;
                if(item.a>.543f)f.z[k]=depth;
            }
        }
    }
};
struct Animal {
    State state;
    Member m;
    float depth;
    int id;
};
struct Passage {
    const Stage& g;
    const Camera& c;
    Frame& f;
    const Water& water;
    const Light& light;
    Patch canvas;
    Drift drift;
    vector<Animal> visible;
    float local;
    Passage(Frame& f,const Stage& g,const Water& water):g(g),c(g.cam),f(f),water(water),light(water.l),canvas(f,c),drift(g),local(g.s-begins[g.shot]){}
    void add(State a,Member m,int id){
        V q=c.project(a.p);
        if(q.z<.43f)return;
        float r=m.length*c.F/q.z*.69f;
        if(q.x< -r||q.x>g.w+r||q.y< -r||q.y>g.h+r)return;
        visible.push_back({a,m,q.z,id});
    }
    void outriders(){
        // A few stragglers cross at arm's length. Their tracks are fixed
        // in metres around the future meeting point of the two currents.
        if(g.shot!=WEIGHT)return;
        constexpr float pass=5.011f;
        auto camera=stage(WEIGHT,g.w,g.h,pass*24/(frames[WEIGHT]-1)).cam;
        for(int i=0;i<21;i++){
            RNG r(229725U+i*16687U);
            float k=r(),d=i==0?.859f:1.238f+1.257f*k,angle=r(-.273f,.091f);
            float delay=i==0?0:r(-.417f,.828f);
            float h=i==0?.081f:r(-.549f,.616f);
            V aim=camera.p+camera.f*d+camera.u*h;
            float age=local-pass;
            float speedX=-.788f-.369f*r(),speedY=-.216f+.046f*r();
            V v(speedX,speedY,angle);
            float speed=r(1.87f,2.46f),phase=TAU*r();
            V p=aim+v*(age-delay)+camera.r*(delay*.887f);
            p.y+=.077f*sinf(speed*age+phase);
            v.y+=.077f*speed*cosf(speed*age+phase);
            float shimmy=age*2.17f+.67f*phase;
            p.z+=.097f*(sinf(shimmy)-sinf(.67f*phase));
            v.z+=.211f*cosf(shimmy);
            float tilt=.301f*cosf(age*2.51f+phase)+.297f*sinf(.94f*age+1.07f)+.242f*sinf(shimmy);
            if(i!=0){
                float reach=age-delay+.124f;
                float turn=(h>0?.107f:-.107f)*gaussian(reach/.487f);
                p.y+=turn;v.y-=turn*2*reach/sq(.487f);
                tilt+=.238f*sinf(2.47f*age+phase);
            }
            // The two last fish meet at the edge of the vortex. Let one
            // tip up and the other drop beneath it as they leave the lens.
            if(i==15||i==18){
                float u=local-6.357f;
                float turn=(i==15?.046f:-.029f)*gaussian(u/.394f);
                p.y+=turn;v.y-=2*u*turn/sq(.394f);
                tilt+=turn*3.81f;
            }
            Member item{i==0?.189f:r(.121f,.192f),r(2.81f,4.19f),phase,pass-1.41f,1,1,.89f,5};
            add({p,v,tilt},item,i+91430);
        }
    }
    void draw(School& population){
        population.seek(local);
        for(int i=0;i<int(population.fish.size());i++)add(population.sample(i,local),population.fish[i],i);
        outriders();
        std::sort(visible.begin(),visible.end(),[](const Animal& a,const Animal&b){return a.depth==b.depth?a.id<b.id:a.depth>b.depth;});
        for(auto& x:visible)fish(x.state,x.m,x.id);
    }
    void fish(const State& a,const Member& m,int id){
        V P=a.p,screen=c.project(P);
        bool close=m.family==5;
        int ix=std::clamp(int(screen.x),0,g.w-1),iy=std::clamp(int(screen.y),0,g.h-1);
        float size=m.length*c.F/screen.z;
        if(size<2.65f&&f.z(ix,iy)<screen.z-.126f)return;
        int n=size>40?2:size<8?4:3;
        canvas.clear(screen,size,n);
        float t=local,amp=ss(-.16f,.167f,t-m.alarm)*ss(1.77f,.153f,t-m.alarm);
        float phase=m.phase+TAU*(m.beat*t+.959f*ss(-.07f,.948f,t-m.alarm));
        V forward=un(a.v),side0=un(cross(forward,Y)),vert0=un(cross(side0,forward));
        float angle=a.bank+.174f*sinf(t*2.18f+m.phase)+.058f*sinf(phase*.7f);
        V side=side0*cosf(angle)+vert0*sinf(angle),up=un(cross(side,forward));
        V ray=un(P-c.p);float distance=len(P-c.p);
        V haze=water.openWater(ray,distance)+water.backlight(ix,iy,ray,distance);
        V T=exp3(-light.extinction*distance)*light.illumination(P);
        V sun=light.sun,half=un(sun-ray);
        float exposed=light.shadow.visibility(P);
        float flux=light.flux.lookup(P)*light.clouds.sunlight(P);
        float silver=.81f+.39f*hash(id+413);
        float beam=(.123f+.877f*exposed)*min(3.3f,.191f+.799f*flux);
        float plane=abs(dot(side,half)),flash=q8(q4(plane));
        float spin=.5f+.5f*cosf(.727f*phase+m.phase);
        float flicker=.71f+.52f*spin;
        float display=silver*beam*flicker;
        if(close)display*=id==91430?.932f:.316f+.768f*hash(id*11+803);
        // The scale platelets near the lateral stripe are more nearly
        // parallel than the flanks. A brief bank exposes a strip of sky.
        float rocking=.41f*cosf(.71f*phase)+.24f*cosf(2.41f*t+.65f*P.x)+.191f*m.bias;
        V flake=side*cosf(rocking)+up*sinf(rocking);
        float strip=abs(dot(half,flake));
        float shift=dot(half,forward);
        float caustic=gaussian((abs(dot(half,up))-.317f-.29f*rocking)*8.7f)*gaussian((shift-.066f)*2.1f);
        float silverBand=(14.8f*q8(q8(strip))+1.94f*caustic)*(.32f+.82f*sq(spin));
        auto at=[&](float u,float y=0.f,float z=0.f){
            float twist=phase-5.187f*u;
            float wag=(.009f+.104f*sq(ss(.23f,1.15f,u)))*sinf(twist)*(.78f+.59f*amp);
            return P+(forward*(.427f-u)+side*(wag+z)+up*(y+.006f*sinf(3.76f*u+phase*.71f)))*m.length;
        };
        auto lit=[&](V col){return T*col+haze;};
        auto scales=[&](float u,float a,float b,V normal){
            float y=a,z=b;
            float back=ss(.13f,.681f,y);
            float bar=close?.129f+.661f*gaussian((y-.038f)*4.1f)+.21f*gaussian(y*1.73f):
                                  .49f+.51f*gaussian((y-.038f)*5.84f);
            float shine=sat(dot(normal,half));
            float mu=sat(dot(sun,normal));
            float waterLine=ss(-.38f,.643f,ray.y-2.f*dot(ray,normal)*normal.y);
            float spec=(15.1f*q8(q4(shine))+.393f*q8(shine)+1.41f*flash+silverBand)*bar*display;
            spec+=.41f*waterLine*bar*(.22f+.78f*exposed)*silver;
            if(close)spec*=.061f+.839f*ss(.048f,.191f,u);
            float tint=.84f+.186f*sinf(67.53f*u+.16f*id+.517f*z);
            float gill=1-.59f*gaussian((u-.19f+.019f*sq(y))*66.96f);
            V white=mix(V(.484f,.611f,.596f),V(.021f,.112f,.142f),back);
            V soft=mix(V(.011f,.024f,.034f),V(.096f,.164f,.194f),.156f+.747f*waterLine);
            V result=white*(soft+V(.882f,.951f,1.01f)*(mu*display))+.807f*V(1.289f,1.034f,1.027f)*spec;
            if(close){
                float stripe=gaussian((y+.047f-.04f*sinf(17*u))*10);
                float cap=ss(.126f,.731f,y);
                float cream=ss(-.181f,-.718f,y);
                float scale=fb(23*u+5.7f*y,16.1f*y,id);
                float fleck=gaussian((scale-.618f)*19);
                float glaze=ss(.08f,.228f,u)*ss(.828f,.719f,u);
                result*=.61f+.531f*scale;
                result*=.439f+.561f*ss(.019f,.125f,u);
                result+=V(.438f,.707f,.798f)*(.09f*cream+.051f*cap);
                result*=1-.574f*cap;
                result+=V(1.53f,1.181f,.941f)*((.09f+.43f*beam)*glaze*(.58f*stripe+.146f*fleck));
                result+=V(.184f,.504f,.626f)*sq(ss(.223f,-.012f,u))*(.29f+.82f*cream);
            }
            result*=tint*gill;
            return lit(result);
        };
        const float profile[]={0,.046f,.069f,.082f,.079f,.064f,.048f,.029f,.014f};
        const float station[]={0,.062f,.139f,.239f,.382f,.516f,.647f,.738f,.823f};
        auto section=[&](float u){
            int i=0;while(i<7&&u>station[i+1])++i;
            float dt=station[i+1]-station[i],t=(u-station[i])/dt;
            float q=1-t;
            auto slope=[&](int j){return (profile[min(8,j+1)]-profile[max(0,j-1)])/(station[min(8,j+1)]-station[max(0,j-1)]);};
            float s=slope(i),e=slope(i+1);
            float y=mix(profile[i],profile[i+1],sm(t))+dt*t*q*(q*s-t*e);
            float g=6*t*q*(profile[i+1]-profile[i])/dt+(3*t*t-4*t+1)*s+(3*t*t-2*t)*e;
            if(close){
                if(u<.124f){
                    float a=.0554f*sqrtf(max(.000001f,1-sq((u-.087f)/.087f)));
                    float m=ss(.123f,.016f,u);
                    y=mix(y,a,m);
                    g=mix(g,sq(.0554f/.087f)*(.087f-u)/max(.003f,a),m);
                }
                float gain=.918f+.157f*hash(id*41+372);
                y*=gain;g*=gain;
            }
            return V(y,g,.521f+.063f*ss(.52f,.16f,u));
        };
        constexpr int maximum=25;
        Vertex ringA[maximum],ringB[maximum];
        int steps=close?22:size<18?6:size<51?9:16;
        int sections=close?43:8;
        for(int j=0;j<=sections;j++){
            float u=close?.823f*powf(j/float(sections),1.27f):station[j];
            V sl=section(u);float b=sl.x;
            float derivative=sl.y;
            for(int k=0;k<steps;k++){
                float theta=TAU*k/steps,v=sinf(theta),w=cosf(theta);
                float flank=sl.z;
                float rib=close?.114f*ss(.27f,.876f,u)*cosf(phase-6.167f*u):0;
                V normal=un(up*v+side*(w/flank)+forward*(derivative+rib*w));
                V p=at(u,b*v,b*flank*w);
                ringB[k]=canvas.at(p,scales(u,v,w,normal));
            }
            ringB[steps]=ringB[0];
            if(j)for(int k=0;k<steps;k++){
                canvas.face(ringA[k],ringA[k+1],ringB[k+1]);
                canvas.face(ringA[k],ringB[k+1],ringB[k]);
            }
            for(int k=0;k<=steps;k++)ringA[k]=ringB[k];
        }
        if(close)for(int sign:{-1,1}){
            auto skin=[&](float u,float y,float depth,V color){
                V profile=section(u);
                float z=sqrtf(max(.0f,1-y*y))*profile.x*profile.z;
                return canvas.at(at(u,y*profile.x,sign*(z+depth)),lit(color));
            };
            auto ribbon=[&](int n,const auto& point){
                Vertex inner,outer;
                for(int j=0;j<=n;j++){
                    float t=j/float(n);
                    Vertex a=point(t,false),b=point(t,true);
                    if(j){canvas.face(inner,outer,b);canvas.face(inner,b,a);}
                    inner=a;outer=b;
                }
            };
            // Distribution of reflective platelets changes along the gill
            // cover. The mouth reaches back past the small dark pupil.
            ribbon(16,[&](float t,bool rim){
                float y=mix(-.663f,.698f,t),u=.193f-.031f*y*y+.005f*sinf(6*t);
                V dye=rim?V(.731f,.879f,.824f)*(.491f+.51f*beam):V(.031f,.054f,.074f);
                return skin(u+(rim?.012f:-.003f),y,.00134f,dye);
            });
            ribbon(14,[&](float t,bool rim){
                float y=-.39f-.06f*cosf(PI*t)+(rim?.054f:-.071f);
                return skin(.024f+.148f*t,y,.0011f,rim?V(.152f,.264f,.33f):V(.006f,.009f,.011f));
            });
            for(int i=0;i<144;i++){
                float u=.222f+.528f*hash(key(id,i,29));
                float y=-.61f+1.221f*hash(key(id,9330,i));
                float gloss=.19f+3.67f*q8(sinf(1.84f*u-.61f*y+angle*2.77f+6*hash(key(i,id,77))));
                V dye=V(.877f,1.21f,1.266f)*(gloss*(.233f+.656f*display));
                auto a=skin(u,y-.063f,.00131f,dye);
                auto b=skin(u+.013f,y,.00117f,dye*.481f);
                auto d=skin(u-.003f,y+.052f,.00116f,dye*.717f);
                canvas.face(a,b,d);
            }
        }
        V fin=lit(V(.028f,.079f,.097f)*(.619f+.531f*beam));
        V edge=lit(V(.116f,.273f,.296f)*(.536f+.69f*beam+.447f*flash));
        if(close){
            fin=lit(V(.083f,.19f,.211f)*(.46f+.736f*beam));
            edge=lit(V(.571f,.638f,.655f)*(.283f+.827f*beam+.721f*flash));
        }
        for(int sign:{-1,1}){
            Vertex root=canvas.at(at(.788f,.009f*sign),fin);
            Vertex tip=canvas.at(at(1.f,.105f*sign),edge);
            Vertex corner=canvas.at(at(.935f,.023f*sign),fin);
            Vertex cleft=canvas.at(at(.912f,0),edge);
            Vertex stem=canvas.at(at(.804f,0),fin);
            canvas.face(root,tip,corner,.921f);
            canvas.face(root,corner,cleft,.893f);
            canvas.face(root,cleft,stem,.92f);
            if(close)for(int j=1;j<8;j++){
                float t=j/8.f;
                V start=at(.808f,.008f*sign);
                float x=.915f+.086f*t,y=sign*(.021f+.083f*sq(t));
                V ray=lit(V(.496f,.654f,.594f)*(.147f+.713f*beam));
                auto tip=canvas.at(at(x,y,.003f),ray);
                auto mid=canvas.at(at(x,y+.0034f*sign,.003f),edge);
                canvas.face(canvas.at(start,fin),tip,mid,.89f);
            }
        }
        auto sail=[&](V p,V q,V r,float a=.65f){canvas.face(canvas.at(p,fin),canvas.at(q,edge),canvas.at(r,fin),a);};
        if(close){
            Vertex prev,root;
            float form=.83f+.247f*hash(id+451);
            for(int i=0;i<=11;i++){
                float x=i/11.f,u=.341f+x*.197f;
                float u2=u+.073f*form*sinf(x*2.53f);
                float y=section(u).x*.913f+.097f*form*sqrtf(x)*(1.31f-x);
                float v=.08f+.131f*hash(key(id,i,7));
                V pigment=mix(fin,edge,v);
                Vertex a=canvas.at(at(u,.944f*section(u).x),fin);
                Vertex b=canvas.at(at(u2,y,.013f*sinf(PI*x)),pigment);
                if(i){canvas.face(root,a,b,.748f);canvas.face(root,b,prev,.748f);}
                prev=b;root=a;
            }
        }else sail(at(.331f,.072f),at(.481f,.143f),at(.553f,.05f),.714f);
        sail(at(.601f,-.047f),at(.737f,-.088f),at(.754f,-.021f),.631f);
        if(size>11){
            for(int sign:{-1,1}){
                sail(at(.174f,-.017f,sign*.047f),at(.387f,-.046f,sign*.134f),at(.285f,-.037f,sign*.031f),.654f);
                if(size<25)continue;
                auto iris=[&](float r,float z,V pigment){
                    V origin=at(.118f,.014f,sign*z);
                    Vertex root=canvas.at(origin,lit(pigment)),prev=canvas.at(origin+forward*(r*m.length),root.color);
                    for(int k=1;k<=12;k++){
                        float th=TAU*k/12;
                        Vertex next=canvas.at(origin+(forward*cosf(th)+up*sinf(th))*(r*m.length),root.color);
                        canvas.face(root,prev,next);prev=next;
                    }
                };
                iris(close?.0291f:.0238f,.0456f,V(.624f,.693f,.492f)*(.357f+.74f*beam));
                iris(close?.0193f:.0157f,.0463f,V(.001f,.0021f,.0038f));
                sail(at(.431f,-.063f),at(.621f,-.119f,sign*.039f),at(.519f,-.04f),.428f);
            }
        }
        V motion=drift.velocity(a.p,a.v);
        float blur=close?min(2.46f,.114f*divergence(c,screen.z)):.0f;
        canvas.resolve(screen.z,motion*(close?.416f:.866f),blur);
    }
};
}
