#pragma once
#include "surf_tide.h"
namespace wash {
// Spheres on the surface, and detached droplets. Resolve the two sides of the
// air/water interface against the actual photograph immediately below each one.
struct Spray {
    Frame& frame;
    const Camera&cam;
    float s;
    int count=0;
    void bead(V p,float rad,float strength,float angle,bool air,V velocity=0,bool stranded=false){
        if(rad<=.0004f||strength<=.013f)return;
        V c=cam.project(p);
        if(c.z<.063f)return;
        float zoom=cam.F/c.z,R=zoom*rad;
        if(R<.293f||R>cam.w*.142f)return;
        float dx=dot(velocity,cam.r),dy=-dot(velocity,cam.u);
        float speed=sqrtf(dx*dx+dy*dy);
        float a=speed>.005f?dx/speed:1.f,b=speed>.005f?dy/speed:0.f;
        float major=R+min(R*2.88f,speed*zoom*.00154f);
        float minor=R*(air?1.f:(stranded?.73f:.84f));
        int x0=max(0,int(floorf(c.x-major-.56f))),x1=min(cam.w-1,int(c.x+major+.57f));
        int y0=max(0,int(floorf(c.y-major-.56f))),y1=min(cam.h-1,int(c.y+major+.57f));
        if(x0>x1||y0>y1)return;
        int midX=std::clamp(int(c.x),0,cam.w-1),midY=std::clamp(int(c.y),0,cam.h-1);
        float A=frame.z(midX,midY);
        if(A>.01f&&A<c.z-2.3f*rad&&A<c.z-.11f)return;
        strength*=ss(.235f,.85f,R);
        float invX=1/max(.58f,major),invY=1/max(.58f,minor);
        float feather=min(.83f,.74f/max(.56f,R));
        V eye=un(cam.p-p),half=un(eye+sunlight);
        float shade=surfShade(p,s);
        V middle=frame.color(midX,midY);
        V rimTint=V(.057f,.092f,.109f)+V(.034f,.027f,.011f)*angle;
        V under=frame.color.at(midX+int(.35f*R),midY+int(.66f*R));
        V blue=V(.43f,.749f,.873f);
        V incident=V(1.37f,1.54f,1.49f)*(.43f+.57f*shade);
        float spark=.5f+.5f*angle;
        for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
            float u=x+.5f-c.x,v=y+.5f-c.y;
            float U=(u*a+v*b)*invX,B=(-u*b+v*a)*invY;
            float r=U*U+B*B;
            if(r>1.f+feather)continue;
            float z=sqrtf(max(.001f,1.f-r));
            float d=c.z-rad*z;
            int k=y*cam.w+x;
            if(frame.z[k]>0&&frame.z[k]<d-.0017f)continue;
            float nx=a*U-b*B,ny=-b*U-a*B;
            V n=cam.r*nx+cam.u*ny+eye*z;
            float chi=sat(dot(n,half));
            float sun=12.f/sq(1.f+211.f*(1-chi))+.63f/sq(1.f+13.f*(1-chi));
            float trans=ss(.81f,.23f,r);
            float reflected=ss(-.21f,.49f,ny+.34f*nx);
            float edge=ss(.36f,.81f,r)*ss(1.065f,.85f,r);
            float grey=ss(.61f,.87f,r)*ss(1.11f,.983f,r);
            float brilliance=(air?.26f:.12f)+.58f*edge;
            V base=mix(middle,under,sat(.54f-.43f*ny));
            V clarity=mix(base,frame.color[k],air?.18f:.47f);
            V body=clarity*(.53f+.25f*trans)+rimTint*(.33f+.26f*trans);
            body=mix(body,mix(rimTint,blue,reflected),brilliance);
            body=mix(body,incident,grey*(.39f+.36f*reflected));
            // A second, inverted image of the bright opening in the trees.
            float window=ss(.073f,.009f,sq(nx-.28f)+sq(ny+.613f));
            float spark2=ss(.081f,.009f,sq(nx+.43f)+sq(ny-.41f));
            body+=V(.92f,1.03f,1.07f)*(window*(.27f+.51f*spark)+spark2*.79f);
            body+=V(1.f,.855f,.652f)*(sun*shade*(.62f+spark));
            if(air)body+=incident*(.29f+.38f*ss(.91f,.29f,R));
            if(stranded){
                V lens=mix(clarity*V(.71f,.79f,.795f),V(.055f,.124f,.138f),.19f+.12f*trans);
                lens+=rimTint*(.24f+.46f*reflected);
                lens+=blue*(.19f*grey+.061f*edge);
                lens+=V(.88f,.912f,.928f)*(.101f*window+.221f*spark2+sun*.105f);
                body=mix(lens,clarity,.14f);
            }
            float alpha=ss(1+feather,1-feather,r)*strength;
            frame.color[k]=mix(frame.color[k],body,alpha);
            if(alpha>.486f)frame.z[k]=d;
        }
        count++;
    }
    void ballistic(){
        if(!((s>12.77f&&s<17.36f)||(s>67.16f&&s<71.06f)))return;
        bool large=s<20.f;
        float axis=large?11.42f:-15.64f;
        float photoscale=large?.55f:.61f;
        int now=floorf(s*19.f);
        Tide atBirth;
        for(int stamp=now-5;stamp<=now;stamp++){
            RNG random(mixhash(stamp+12411));
            float birth=(stamp+.13f)/19.f;
            if(birth>s)continue;
            atBirth.build(birth);
            for(int i=0;i<63;i++){
                float x=axis+random(-1.f,1.f)*(large?14.2f:7.29f);
                Section a=atBirth.row(x);
                float z=a.tip+random(-5.77f,1.65f);
                float impulse=random(.42f,1.21f);
                if(z<a.edge+.63f||a.run<.57f)continue;
                Swell surface=elevation(x,z,a,birth);
                z-=surface.travel;float y=surface.y;
                if(y<.39f)continue;
                V origin(x,y-.026f,z);
                float f=ss(.42f,1.7f,y);
                float lateral=random(-19.f,15.f);
                float up=random(17.f,55.f)*impulse;
                float outward=random(-29.f,-7.3f);
                int n=random.i(5)+2;
                for(int k=0;k<n;k++){
                    float t=(s-birth-random(-.006f,.029f))*photoscale;
                    V vel=V(lateral+random(-6.f,6.f),up+random(-7.6f,7.6f),outward+random(-6.f,6.f));
                    float r=.0053f+.041f*q4(random());
                    float gleam=random();
                    if(t<=0||t>.118f)continue;
                    V p=origin+vel*t-Y*(490.5f*t*t);
                    if(p.y<.054f)continue;
                    float lit=ss(0,.008f,t)*ss(.118f,.087f,t)*f;
                    bead(p,r,lit,gleam,true,(vel-Y*(981.f*t))*photoscale);
                }
            }
        }
    }
    void cluster(float x,float z,float density,U id,bool dry){
        RNG r(id);
        int n=2+r.i(dry?7:11);
        float span=r(.052f,.339f);
        float phase=r(0.f,6.283f);
        float size=r(.56f,1.28f);
        for(int k=0;k<n;k++){
            float drift=span*r();
            float a=k*2.399963f+phase;
            float u=x+drift*cosf(a),v=z+drift*sinf(a)*.71f;
            float h=r(),rad=(.014f+.069f*q4(h))*size;
            float color=r(.1f,1.f);
            Section section=tide.row(u);
            if(dry){
                float strength=density*ss(.035f,.32f,section.edge-v);
                if(strength<.04f)continue;
                float top=ground(u,v);
                bead({u,top+.15f*rad,v},rad*(.26f+.54f*strength),strength*.75f,color,false,0,true);
            }else{
                if(v<section.edge-.044f)continue;
                float top=elevation(u,v,section,s).y;
                bead({u,top+.22f*rad,v},rad,density*.88f,color,false);
            }
        }
    }
    void afloat(){
        // Air gathered and drawn out into necklaces on the last two millimetres
        // of advancing water. Patches are continually captured and broken.
        RNG r(100979);
        for(int i=0;i<522;i++){
            float start=r(-38.f,38.f),phase=r(),life=r(.85f,2.9f);
            float age=fr(s/life+phase);
            U cycle=U(floorf(s/life+phase));
            float strength=ss(.0f,.22f,age)*ss(1.f,.85f,age)*r(.54f,1.f);
            float x=start+.22f*sinf(1.74f*s+phase*TAU)+.28f*(age-.5f);
            float l=r(.01f,1.f);
            Section a=tide.row(x);
            float z=a.edge+.019f+.93f*sq(l)+.162f*age;
            if(strength<.03f)continue;
            V p=cam.project({x,.06f,z});
            if(p.z<.14f)continue;
            float scale=cam.F/p.z;
            if(p.x<-.91f*scale||p.y<-.91f*scale||p.x>cam.w+.91f*scale||p.y>cam.h+.91f*scale)continue;
            cluster(x,z,strength,key(i,cycle,1401),false);
        }
    }
    void stranded(){
        float peak=0,center=0,span=0,drain=0,interval=0;
        if(s>3.15f&&s<8.12f){peak=3.21f;center=-9.7f;span=8.f;drain=3.23f;interval=3.6f;}
        if(s>15.65f&&s<23.25f){peak=15.12f;center=10.71f;span=15.f;drain=16.23f;interval=5.1f;}
        if(s>69.22f&&s<79.82f){peak=69.47f;center=-15.51f;span=9.69f;drain=70.15f;interval=7.1f;}
        if(peak==0)return;
        Tide previous;previous.build(peak);
        RNG r(int(peak*163));
        for(int i=0;i<274;i++){
            float x=center+r(-span,span);
            float k=sq(r()),z=previous.row(x).edge+(.06f+8.26f*k);
            float cleared=drain+k*1.42f;
            float lifetime=interval*r(.28f,1.16f);
            float strength=ss(cleared,cleared+.34f,s)*ss(cleared+lifetime,cleared+.59f*lifetime,s);
            V p=cam.project({x,.01f,z});
            if(p.z<.12f||strength<.03f)continue;
            float scale=cam.F/p.z;
            if(p.x<-.87f*scale||p.y<-.87f*scale||p.x>cam.w+.87f*scale||p.y>cam.h+.87f*scale)continue;
            cluster(x,z,strength,key(i,17,int(peak*383)),true);
        }
    }
    void run(bool hasWater){
        if(hasWater){afloat();ballistic();}
        stranded();
        if(getenv("SURFTIME"))fprintf(stderr,"%d drop lenses\n",count);
    }
};
} // namespace wash
