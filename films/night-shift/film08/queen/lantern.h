#pragma once
#include "follow.h"
#include "iris.h"
// Keep the stage's glass, texture and print response. The Queen and the
// front rail share one depth buffer in this reverse angle. Her jewellery
// therefore casts a shadow on the ermine and her gloves can disappear
// behind the bolster.
namespace loge {
struct Lantern {
    const Act& act;
    float frame,level,radius,throwLength,rise,settle;
    V lamp,aim,beam,filmEnd,filmAxis;
    float filmLength;
    Follow field;
    Lantern(const Act& f,const Gloves& g):act(f),frame(f.frame){
        filmEnd=f.space(g.nip[0]);
        V span=f.space.orient(g.nip[1]-g.nip[0]);
        filmAxis=unit(span);filmLength=len(span);
        float t=frame;
        float miss=step(8.72f,9.08f,t);
        float seek=step(13.37f,31.f,t);
        float lift=step(44,77,t);
        float spring=lag(t,30.f,8.4f,6.f);
        level=miss*(1.f+.12f*bump(t,8.5f,10.2f,12.6f)+.041f*lag(t,9.2f,3.8f,3.4f));
        float x=lerp(-.898f,.007f,seek)+.0314f*spring;
        float y=lerp(.597f,.382f,step(16.31f,31.f,t))-.071f*sinf(pi*seek)+.034f*lift;
        radius=.198f+.177f*step(18.46f,32.8f,t)-.016f*lift;
        lamp=f.space(-.496f,.939f,5.542f);
        aim=f.space(x,y,-.171f);
        beam=unit(lamp-aim);throwLength=len(lamp-aim);rise=lift;settle=seek;
        if(level>.001f)field.init(lamp,aim,radius,cam.W>=1200?1488:864);
    }
    float radial(V p)const{
        V d=p-aim;float a=dot(d,beam);
        return sqrtf(max(0.f,dot(d,d)-sq(a)))*throwLength/(radius*max(.19f,throwLength-a));
    }
    V expose(const Face& t,V p,V ray,V n,float z,float ao)const{
        V src=relight(t,p,ray,n,z,ao);
        bool actor=t.layer==STAR;
        bool hair=t.mat.kind==HAIR;
        bool face=t.mat.kind==SKIN||t.mat.kind==PAINT;
        bool stones=t.mat.kind==GLASS||t.mat.kind==BRASS||t.mat.kind==VARNISH;
        bool plush=t.mat.kind==VELVET;
        bool green=t.mat.rgb.y>t.mat.rgb.x*1.49f&&t.mat.rgb.y>t.mat.rgb.z*1.15f;
        float d=radial(p);
        float diffuse=step(1.071f,.961f,d)*(.928f+.072f*step(.95f,.49f,d));
        float feather=g(d,1.012f,.104f);
        V eye=unit(-ray),light=unit(lamp-p),H=unit(eye+light);
        float nl=dot(n,light),facing=sat(dot(n,eye));
        float lit=level*diffuse;
        if(lit>.001f&&nl>.0001f)lit*=field.sample(p,n,nl,actor);
        float pre=step(6.7f,12.34f,frame);
        float wash=actor?.793f-.157f*pre+.023f*rise:.806f-.167f*pre;
        float spill=(actor?.124f:.045f)*level*step(1.61f,.283f,d);
        V out=src*V(.97f,.936f,1.016f)*(wash+spill);
        V base=t.mat.rgb;
        float curve=sqrtf(max(0.f,nl));
        float hot=powf(sat(dot(H,n)),stones?86.f:hair?30.f:18.f);
        float rim=sq(1-facing);
        float flake=grain(p.x*294.f,p.y*277.f)+grain(p.z*289.f,p.y*621.f)-1;
        if(actor){
            bool pale=(t.mat.kind==IVORY||t.mat.kind==SILK||t.mat.kind==WOOL)&&base.y>150;
            float body=face?.438f:stones?.423f:hair?.367f:pale?.337f:.512f;
            if(pale)out*=1-.106f*lit;
            float bounce=step(-.86f,.71f,dot(n,unit(V{.68f,-.37f,-.63f})));
            out+=base*(bounce*(face?.123f:pale?.036f:.071f));
            out+=base*V(1.038f,.986f,.876f)*((.052f+body*curve)*lit*(1.f-.57f*ao)*(1+.051f*flake));
            out+=V(255,230,187)*((stones?.52f:hair?.133f:face?.049f:pale?.071f:.122f)*hot*lit);
            out+=V(38,23,14)*(rim*level*step(1.29f,.68f,d));
            if(pale&&t.mat.kind==SILK){
                // Pearl-grey silk, with the same dark reflected house as
                // the insert. The bent faces at the nip catch the warm
                // stage reflection and a tiny green return from the film.
                float high=powf(sat(dot(H,n)),27.f);
                out=out*V(.905f,.889f,.881f)+V(22,20,16)*(lit*high+.19f*rim);
                V delta=filmEnd-p;
                delta-=filmAxis*clamp(dot(delta,filmAxis),-filmLength,.0f);
                float d2=dot(delta,delta);
                if(d2<.0041f){
                    float ink=expf(-d2*1841.f);
                    float k=step(-.44f,.81f,dot(unit(delta),n));
                    out=out*(1.f-.143f*ink)+V(-23.7f,13.1f,2.1f)*(ink*k*(.51f+.46f*lit));
                }
            }
            if(green){
                float sweep=sq(sat(1.f-abs(dot(n,H)-.71f)*12.f));
                V r=n*(2*facing)-eye;
                float rail=g(r.y,.19f+.15f*r.x,.072f)+.43f*g(r.y,.353f+.15f*r.x,.043f);
                float flare=powf(sat(dot(H,n)),126);
                float light=step(-.96f,.86f,r.y+.39f*r.x);
                V malachite=mix(V(1,37,26),V(4,130,65),.31f+.54f*light+.14f*flake);
                float brightness=.674f+.31f*lit;
                out=(malachite*.574f+base*V(.21f,.529f,.497f))*brightness+
                    V(14,54,36)*(rim+.57f*curve*lit)+V(131,123,68)*((.24f*sweep+.63f*rail)*level)+
                    V(215,185,113)*(flare*(.27f+.64f*lit));
                if(p.y<act.space.p.y+.37f&&!act.solo){
                    float catchlight=step(24,31,frame);
                    out*=.645f+.355f*catchlight;
                }
            }
        }else{
            if(plush){
                float nap=.897f+.168f*grain(p.x*218,p.y*137)+.191f*flake;
                out+=(base*V(1.52f,.73f,.43f)+V(73,11,4))*(lit*nap*(.14f+.84f*curve));
                out+=V(12,1,.4f)*(feather*level);
            }else out+=(base*V(.81f,.757f,.565f)+V(11,6,3))*(lit*curve);
        }
        if(t.mat.kind==LIGHT)out=src;
        return out;
    }
};
inline void photography(const Act& f,int width,int height,int total,int frame){
    cam.set(OVERTURE,width,height,total,frame);
    cam.key=OVERTURE;cam.wide=false;cam.house=false;
    float u=step(0,83,frame),v=step(39,83,frame);
    float field=1.464f-.067f*u-.073f*v;
    cam.o=f.space(.223f-.086f*u,.116f+.057f*u,2.713f-.123f*u);
    cam.target=f.space(-.015f+.018f*u,.346f+.020f*u+.023f*v,-.131f);
    if(f.solo){
        // The repeat is a closer answering angle. A slight track to the
        // left keeps the space between hands and chin open as she leans.
        float bow=step(77,109,frame);
        field=1.126f-.039f*bow;
        cam.o=f.space(-.731f-.108f*bow,.443f-.066f*bow,2.301f-.094f*bow);
        cam.target=f.space(-.001f+.008f*bow,.409f+.022f*bow,-.119f);
    }
    cam.d=unit(cam.target-cam.o);cam.r=unit(cross(Y,cam.d));cam.u=unit(cross(cam.d,cam.r));
    cam.lens=cam.w*len(cam.target-cam.o)/field;
    cam.focus=len(cam.target-cam.o)-.048f+.017f*u;
    cam.aperture=(30.1f-3.3f*v)*width/1800.f;
    if(f.solo){cam.focus=len(cam.target-cam.o)-.014f;cam.aperture=19.6f*width/1800.f;}
    cam.exposure=1.05f;cam.tiltX=0;
    key=unit(V(-.57f,.85f,-.67f));rim=unit(V(.58f,.68f,.80f));
}
inline std::vector<unsigned char> print(const Act& f,const Gloves& instrument){
    using std::vector;
    Buffer field;field.reset(cam.w,cam.h);drawPass(field);
    V mark=f.space(0,.35f,-.165f);
    keymap.init(key,mark,3.82f,cam.W>=1280?2016:1272,false);
    solo.init(key,mark,1.39f,cam.W>=1280?1802:1168,true);
    Lantern lamp(f,instrument);
    int W=cam.W,H=cam.H,N=W*H,ss=cam.ss;
    vector<V> pixels(N);vector<float> coc(N);
    auto expose=[&](int x,int y,int k,int id,float depth,V ray){
        if(id<0)return V(13,5,8);
        V p=cam.o+ray*depth;
        auto& t=mesh[id];V n=faceNormal(t,p,ray);
        float occ=ambientShadow(field,k,x,y,ray,n,depth);
        V color=lamp.expose(t,p,ray,n,depth,occ);
        return color*color;
    };
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        int x=i*ss,y=j*ss,p=i+j*W,k=y*cam.w+x;
        int id=field.ids[k];float inv=field.z[k];V col;
        if(ss==2&&id==field.ids[k+1]&&id==field.ids[k+cam.w]&&id==field.ids[k+cam.w+1]){
            inv=(inv+field.z[k+cam.w+1])*.5f;
            col=expose(x,y,k,id,1/max(.00001f,inv),cam.ray(x+1.f,y+1.f));
        }else{
            inv=0;
            for(int v=0;v<ss;v++)for(int u=0;u<ss;u++){
                int q=k+v*cam.w+u;inv+=field.z[q];
                col+=expose(x+u,y+v,q,field.ids[q],1/max(.00001f,field.z[q]),cam.ray(x+u+.5f,y+v+.5f));
            }
            col=col/float(ss*ss);inv/=float(ss*ss);
        }
        coc[p]=(inv-1.f/cam.focus)*cam.aperture;
        pixels[p]=col;
    }
    if(!getenv("STAGE_PINHOLE"))lensBlur(pixels,coc);
    sparkle(f,instrument,field,pixels);
    vector<unsigned char> out(N*3);
    auto dye=[](float v){v=sqrtf(max(0.f,v));if(v>210.f)v=210.f+45.f*(1-1/(1+(v-210.f)/45.f));
        return (unsigned char)clamp(v+.5f,.0f,255.f);};
    for(int i=0;i<N;i++){V c=pixels[i];out[3*i]=dye(c.x);out[3*i+1]=dye(c.y);out[3*i+2]=dye(c.z);}
    return out;
}
}
