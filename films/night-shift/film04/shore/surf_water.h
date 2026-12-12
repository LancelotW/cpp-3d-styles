#pragma once
#include "surf_mesh.h"
#include "surf_spray.h"
#include "surf_skim.h"
#include "surf_forest.h"
namespace wash {
// First derivatives of a continuous sheet of moving wind ripples.
inline V ripple(float x,float y,int seed){
    int i=floorf(x),j=floorf(y);float a=x-i,b=y-j;
    float u=sm(a),v=sm(b);
    U m=key(i,j,seed);
    float f=hash(m),g=hash(m+key(1)),k=hash(m+key(0,1)),l=hash(m+key(1,1));
    float fx=g-f,fy=k-f,fxy=(l-k)-fx;
    return {6*a*(1-a)*(fx+v*fxy),f+fx*u+fy*v+u*v*fxy,6*b*(1-b)*(fy+u*fxy)};
}
struct Pearl {float x,y,r,id;};
inline Pearl pocket(float x,float y,int seed){
    int i=floorf(x),j=floorf(y);
    float u=x-i,v=y-j,r=1e6f;
    Pearl p={0,0,0,0};
    for(int b=0;b<=1;b++)for(int a=0;a<=1;a++){
        U s=mixhash(key(i+a,j+b,seed));
        float ox=u-a-float(int(s&1023)-512)*.000636f;
        float oy=v-b-float(int((s>>10)&1023)-512)*.000636f;
        float d=ox*ox+oy*oy;
        if(d<r){p={ox,oy,0,float(s>>20)*(1.f/4096)};r=d;}
    }
    p.r=sqrtf(r);return p;
}
inline V lace(V water,V froth,float coverage,float x,float y,float px,float rough,float facing,float s){
    float swish=noise(x*2.4f,y*2.15f+.4f*s,894);
    float pitch=.78f+.2f*swish+.22f*rough;
    float u=x*7.51f+1.21f*swish,v=y*7.63f+rough*.62f;
    auto a=pocket(u,v,722);
    float radius=(.086f+.309f*sq(.16f+.84f*a.id)+.059f*rough)*pitch;
    float r=a.r/max(.04f,radius);
    float dissolving=ss(.076f,.31f,px);
    float layer=ss(.09f,.83f,coverage+.39f*(swish-.51f)+.41f*(rough-.5f));
    V result=mix(water,froth,layer*(.583f+.288f*swish+.098f*rough));
    if(dissolving>.993f)return result;
    // Tiny entrapped bubbles fill the gaps between larger, dark, clear lenses.
    float fine=noise(u*4.05f,v*3.55f,944);
    float arcs=ss(.091f,.721f,abs((a.y-a.x*.39f)/radius));
    float rim=ss(.55f,.92f,r)*ss(1.2f,.96f,r)*(.41f+.59f*arcs);
    float inside=ss(.97f,.67f,r);
    float ring=ss(.32f,.76f,coverage+.35f*(a.id-.5f)+.34f*(swish-.5f));
    V tiny=froth*(.42f+.79f*fine);
    V packed=mix(result,tiny,ss(.28f,.7f,coverage+.48f*(fine-.5f))*.75f);
    float density=ss(.22f,.59f,coverage+.76f*(a.id-.5f)+.35f*(fine-.5f));
    float mask=max(ring,density);
    float glint=ss(.126f,.012f,sq(a.x/radius+.385f)+sq(a.y/radius-.426f));
    V aperture=mix(water*.76f,froth,.13f+.393f*layer+.11f*a.id);
    aperture*=.73f+.45f*fine+.18f*(1-facing);
    packed=mix(packed,aperture,inside*mask*(.56f+.38f*swish));
    packed=mix(packed,froth*(1.02f+.24f*fine+.32f*sat((a.y-a.x)*2.1f)),rim*mask*.96f);
    packed+=froth*(glint*mask*1.44f);
    if(px<.036f&&coverage>.155f){
        // Fines and mineral grit interrupt the arcs. The smallest bubbles merge
        // into the creamer parts of the foam and lose their perfectly round edge.
        Pearl tinyLens=pocket(u*2.21f-.52f*swish,v*2.08f+rough*.59f,602);
        float vR=tinyLens.r/(.17f+.264f*tinyLens.id);
        float ringlet=ss(.46f,.76f,vR)*ss(1.37f,.92f,vR);
        float hollow=ss(.82f,.29f,vR);
        float fill=ss(.035f,.0082f,px)*ss(.103f,.66f,coverage+.41f*(rough-.5f));
        float glisten=ss(.036f,.001f,sq(tinyLens.x+.117f)+sq(tinyLens.y-.103f));
        V iridescent=mix(V(.86f,.95f,1.14f),V(1.11f,1.017f,.867f),tinyLens.id);
        V fineFilm=packed*(1-.33f*hollow)+froth*iridescent*(.156f*ringlet+.291f*glisten);
        packed=mix(packed,fineFilm,fill*(1-.68f*inside));
    }
    if(coverage>.073f&&px<.087f){
        // In the froth, clusters of small bubbles fill polygonal liquid seams.
        // Sparse pockets open into larger, nearly transparent lenses.
        auto l=pocket(u*.47f+rough*.66f,v*.48f+swish*.33f,885);
        float wax=ss(.494f,.84f,l.id+.271f*(fine-.5f))*ss(.05f,.44f,coverage);
        float R=l.r/(.112f+.271f*sq(l.id));
        float edge=ss(.78f,.959f,R)*ss(1.091f,.954f,R);
        float inside=ss(.927f,.55f,R);
        float highlight=ss(.017f,.001f,sq(l.x+.114f)+sq(l.y-.139f));
        V bubble=mix(water*.714f,packed,.13f+.17f*swish)+froth*(.065f+.16f*R);
        packed=mix(packed,bubble,wax*inside*.79f);
        packed+=froth*(wax*(.26f*edge+highlight*.71f));
        float seam=ss(.171f,.0f,abs(fine-.595f));
        packed+=froth*(.28f*seam*ss(.41f,.75f,coverage)*ss(.044f,.01f,px));
    }
    return mix(packed,result,dissolving);
}
inline V marine(V p,float s,float shoreDepth){
    float q=noise(p.x*.119f+p.z*.027f,p.z*.136f+.83f*s,712);
    V sea=mix(V(.005f,.249f,.185f),V(.004f,.115f,.148f),ss(9.f,54.f,shoreDepth));
    sea=mix(sea,V(.006f,.071f,.12f),ss(47,297,p.z));
    sea*=.765f+.46f*q;
    return sea;
}
inline V mirror(V R,float sunFacing,float spot){
    float above=ss(-.075f,.083f,R.y);
    V top=mix(V(.412f,.673f,.734f),V(.077f,.298f,.539f),ss(.0f,.593f,R.y));
    top+=V(.45f,.383f,.26f)*(spot*.51f+.28f*sunFacing);
    return mix(V(.023f,.161f,.167f),top,above);
}
inline V waterPixel(const Camera&cam,const Pic&src,const Mask&opaque,int i,int j,float depth,
                    const WaterPoint& point,float s,const Section& section,float delta){
    const V &p=point.p;
    V Vw=un(cam.p-p);
    float px=depth/cam.F;
    float far=ss(29,155,p.z);
    float d=delta;
    float inv=1/(1+.0128f*max(0.f,p.z-11));
    float tideZ=p.z-section.edge*(.78f*ss(15.f,.1f,d));
    float u=p.x-.195f*s+.052f*p.z,v=tideZ+.817f*s;
    float foam=sat(point.foam),baseFoam=foam;
    V r1=ripple((p.x+.24f*p.z)*2.02f*inv+.67f*s,p.z*2.46f*inv+3.11f*s,54);
    V r2=ripple((p.x-.33f*p.z)*6.75f*inv-.68f*s+r1.y,p.z*7.42f*inv+3.87f*s,811);
    float jitter=.86f*r1.y+.14f*r2.y;
    float fine=noise(23.21f*inv*p.x-.88f*s,21.55f*inv*p.z+4.4f*s,691);
    float turbulence=ss(.29f,.86f,baseFoam+.22f*r2.y);
    float wet=ss(-.05f,.19f,d);
    float a=.09f+.067f*far+.14f*turbulence;
    V n=un(point.n+V(r1.x*.68f+r2.x*.78f,0,r1.z+r2.z*.71f)*(a*(.47f+.53f*wet)));
    if(dot(n,Vw)<0)n=-n;
    float nv=sat(dot(n,Vw));
    float fres=.0245f+.955f*q4(1-nv)*(1-nv);
    V ref=n*(2*nv)-Vw;
    float sun=sat(dot(ref,sunlight)),dir=sat(-ref.x);
    float pattern=.57f*jitter+.28f*r2.y+.15f*fine;
    float cover=surfShade(p,s);
    float locality=ss(35.f,18.f,p.z);
    float col=sat(1-ss(3.5f,8.25f,p.y));
    V sea=marine(p,s,d);
    float scatter=ss(.0f,.74f,max(0.f,p.y))*(.29f+sat(dot(sunlight,-n))*.54f);
    sea+=V(.045f,.328f,.221f)*(scatter*cover);
    if(section.run>.35f&&p.z<41.f){
        float thickness=ss(.06f,1.43f,p.y)*ss(13.f,1.6f,delta);
        float skyLight=ss(.04f,.62f,dot(n,sunlight)+.28f);
        float underCurl=ss(.21f,.67f,sat(-n.z))*(1-.51f*skyLight);
        sea*=V(.61f,.72f,.758f)+V(.39f,.28f,.242f)*(1-.92f*thickness*underCurl);
        float funnel=noise(.41f*p.x+.143f*p.z-.6f*s,.43f*p.y+.181f*tideZ+.64f*s,386);
        float ribbons=noise(.69f*p.x+.39f*p.z+1.61f*funnel,.78f*p.y+.54f*tideZ+1.7f*funnel+.79f*s,527);
        float caustic=ss(.108f,.001f,abs(ribbons+.27f*(funnel-.5f)-.59f));
        float dark=ss(.092f,.85f,.76f*funnel+.24f*ribbons);
        float glow=ss(.29f,.93f,.64f*ribbons+.36f*pattern);
        float tideLight=thickness*(.75f+.25f*skyLight);
        V illuminated=sea*V(.56f,.62f,.749f)*(.612f+dark*.813f)
                    +V(.008f,.186f,.138f)*glow+V(.011f,.064f,.044f)*(caustic*pattern);
        sea=mix(sea,illuminated,tideLight);
        float contact=opaque(i,j)-depth;
        if(contact>0.f&&contact<.28f&&p.y>.09f){
            foam=max(foam,ss(.28f,.032f,contact)*(.47f+.34f*pattern));
        }
    }
    V through=sea;
    if(locality>.001f){
        float bottom=-.022f*max(0.f,p.z-4);
        float height=max(.012f,p.y-bottom);
        V refracted=Vw*(-.75018f)+n*(.75018f*nv-sqrtf(.43723f+.56277f*nv*nv));
        float dist=min(5.42f,height/max(.165f,-refracted.y));
        V q=cam.project(p+refracted*dist);
        float k=.722f*ss(4.33f,.04f,height);
        float qx=mix(float(i),q.x-.5f,k),qy=mix(float(j),q.y-.5f,k);
        qx+=clip((n.x+.066f*r1.z)*.11f/px,-31.f,31.f);
        qy+=clip((n.z+.091f*r2.x)*.093f/px,-26.f,26.f);
        int x=std::clamp(int(qx),0,src.w-1),y=std::clamp(int(qy),0,src.h-1);
        float under=opaque(x,y),here=opaque(i,j);
        if(under<depth-.031f){
            qx=i;qy=j;
            under=here;
        }
        if(under>depth-.045f){
            V bed=src.sample(qx,qy);
            float thickness=min(max(.013f,under-depth),dist*1.43f+.06f);
            float stripe=abs(.55f-r1.y+.21f*(r2.y-.5f));
            float caustic=ss(.119f,.0f,stripe)*ss(.31f,.88f,jitter+.38f*fine);
            bed*=V(.682f,.887f,.872f)*(.833f+.123f*jitter+.84f*caustic*cover);
            V filter=exp3(V(-.955f,-.372f,-.454f)*thickness);
            through=sea+(bed-sea)*filter*(locality*col*(1-.51f*ss(1.6f,9.44f,d)));
        }
    }
    V air=mirror(ref,dir,pattern);
    // Catch reflections of bodies actually above the sheet when they are in frame.
    if(locality>.01f&&ref.y>.015f&&fres>.057f){
        V q=cam.project(p+ref*(.49f+.62f*nv));int sx=int(q.x),sy=int(q.y);
        if(unsigned(sx)<unsigned(src.w)&&unsigned(sy)<unsigned(src.h)){
            float z=opaque(sx,sy);
            if(z>.01f&&z<depth+1.4f&&z>depth-.58f){
                V sample=src(sx,sy);
                air=mix(air,sample,.54f*ss(.76f,.12f,abs(depth-z)));
            }
        }
    }
    V c=mix(through,air,fres*(.61f-.35f*far));
    float shine=22.5f/sq(1.f+431*(1-sun))+1.83f/sq(1.f+37*(1-sun));
    float glitter=ss(.779f,.981f,pattern)*ss(.34f,.95f,sun)*.71f;
    c+=V(1,.893f,.68f)*((shine+glitter)*cover);
    if(foam>.001f){
        float U=(u+.21f*r1.y)*inv,V0=(v+.14f*r2.y)*inv;
        float bed=noise(U*1.83f,V0*2.13f,686);
        float rough=.48f*bed+.24f*fine+.18f*r2.y+.10f*jitter;
        float clumps=.5f;
        if(far<.8f){
            float curl=noise(.63f*u-.041f*s,.51f*tideZ-.14f*p.y+.11f*s,912);
            float rake=noise(.883f*u+.21f*s,.362f*tideZ+.37f*p.y+.17f*s,651);
            clumps=fb(u*.69f+1.38f*curl,.83f*tideZ+.49f*p.y+.69f*rake+.54f*s,315);
            clumps+=.32f*(rake-.5f);
        }
        float foamy=foam+.94f*(rough-.5f)+1.67f*(clumps-.51f);
        if(p.z>15)foamy-=.09f*ss(29,81,p.z);
        if(foamy>.022f){
            float light=.13f+.81f*cover*ss(-.49f,.81f,dot(n,sunlight))+.26f*ss(.39f,.95f,clumps);
            light*=.52f+.42f*ss(.28f,.8f,clumps)+.19f*ss(.0f,.35f,p.y);
            V foamC=V(.074f,.14f,.184f)+V(1.31f,1.415f,1.369f)*(.71f+.57f*rough)*light;
            foamC+=V(1.42f,1.28f,.96f)*shine*.41f;
            float scale=.99f*inv;
            float xx=(u+.14f*bed+.09f*p.y+.18f*clumps)*scale;
            float yy=(tideZ+.84f*p.y+.33f*s+.098f*r1.y)*scale;
            c=lace(c,foamC,foamy,xx,yy,px*inv,rough,nv,s);
        }
    }
    // A shell is visible through the very last fraction of a centimetre of
    // the sheet. The meniscus catches sunlight on the side above the surface.
    float gap=opaque(i,j)-depth;
    if(p.y>.124f&&gap>=-.001f&&gap<.23f&&section.run>.18f){
        float liquid=ss(.229f,.018f,gap)*ss(.12f,.38f,p.y);
        float shift=clip(gap/px,0.f,13.f);
        V sample=src.sample(i+.26f*shift*n.x,j+.23f*shift*n.z);
        V body=sample*V(.707f,.865f,.836f)+V(.025f,.065f,.069f);
        float flash=ss(.48f,.86f,pattern)*ss(.069f,.0f,gap)*cover;
        c=mix(c,body,liquid*(.68f-.23f*foam))+V(.89f,1.f,.95f)*flash;
    }
    float haze=ss(391,3592,p.z);
    c=mix(c,V(.235f,.475f,.551f),.57f*haze);
    return c;
}
} // namespace wash
inline void surfLayer(Frame&frame,const Camera&cam,float s,const Blocking& b){
    using namespace wash;
    tide.build(s);
    distantGrove(frame,cam,s);
    Surface surf;
    if(!surf.possible(cam)){skim(frame,cam,s);Spray{frame,cam,s}.run(false);return;}
    Timer meter;
    Raster water(cam);
    surf.build(cam,s,water);
    if(getenv("SURFTIME"))fprintf(stderr,"%.3g vertices  ",double(surf.v.size()));
    if(getenv("SURFTIME"))meter.mark("mesh");
    if(surf.v.empty()){skim(frame,cam,s);Spray{frame,cam,s}.run(false);return;}
    Pic out=frame.color;
    Mask oz=frame.z;
    int any=0;
    for(int j=0;j<frame.h;j++)for(int i=0;i<frame.w;i++){
        int k=i+j*frame.w;
        const auto&hit=water.image[k];
        if(!hit.id)continue;
        float z=1.f/hit.iz;
        if(frame.z[k]>.001f&&frame.z[k]<z-.001f){
            float gap=z-frame.z[k];
            if(gap<.176f&&tide.surge>.013f){
                V point=cam.p+cam.ray(i+.5f,j+.5f)*frame.z[k];
                if(point.y>.093f){
                    float wave=noise(5.47f*point.x+1.156f*point.z,6.52f*point.y+.72f*s,716);
                    float arc=ss(.17f,.015f,gap)*ss(.093f,.25f,point.y);
                    float flash=ss(.41f,.78f,wave)*ss(.045f,.012f,gap);
                    V film=out[k]*V(.743f,.839f,.864f)+V(.029f,.084f,.092f)*(.43f+wave);
                    film+=V(.49f,.687f,.73f)*flash;
                    out[k]=mix(out[k],film,arc);
                }
            }
            continue;
        }
        WaterPoint p=surf.sample(hit,z);
        Section a=tide.row(p.p.x);
        float d=p.p.z-a.edge;
        if(d<-.098f)continue;
        V c=waterPixel(cam,frame.color,frame.z,i,j,z,p,s,a,d);
        out[k]=mix(frame.color[k],c,ss(-.097f,.016f,d));
        oz[k]=z;any++;
    }
    swap(frame.color,out);swap(frame.z,oz);
    if(getenv("SURFTIME")){meter.mark("wet");fprintf(stderr,"%d wet pixels\n",any);}
    skim(frame,cam,s);
    Spray{frame,cam,s}.run(any>0);
    (void)b;
}
