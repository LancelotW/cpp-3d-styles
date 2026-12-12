#pragma once
#include "../api.h"

namespace vesuvio {
// Film time throughout. The tip of a discharge is much shorter lived
// than its pale reflection in dust and in the roofs of the town.
inline float spark(float s,float at,float decay=.062f){
    float d=s-at;
    return d<-.071f ? 0.f : d<0 ? expf(d*91.f) : expf(-d/decay);
}
struct Day {
    Camera cam;
    float time,t;
    int shot;
    V direct,ambient,sun;
    V horizon,high,aerial;
    float bruise=0,flash=0,second=0,airCoeff=0;
    Day(const Stage& g):cam(g.cam),time(g.s),t(g.t),shot(g.shot){
        sun=un(V(.64f,.37f,.68f));
        direct={1.18f,.88f,.57f};ambient={.28f,.33f,.40f};
        high={.128f,.315f,.585f};horizon={.842f,.846f,.805f};aerial={.593f,.654f,.681f};
        airCoeff=.000134f;
        if(shot==TERRACE){
            sun=un(V(.895f,.53f,.376f));direct={1.26f,1.02f,.734f};
            ambient={.298f,.342f,.418f};
            high={.093f,.30f,.57f};horizon={.865f,.86f,.816f};airCoeff=.000109f;
        }
        if(shot==TREE){
            float shadow=ss(.32f,1.014f,t);
            flash=spark(time,54.458333f,.056f)+.56f*spark(time,54.583333f,.044f);
            sun=un(V(1.036f,.909f,1.116f));
            direct=mix(V(1.204f,1.007f,.742f),V(.851f,.573f,.321f),shadow);
            ambient=mix(V(.341f,.371f,.419f),V(.203f,.212f,.243f),shadow);
            high=mix(V(.089f,.213f,.429f),V(.103f,.128f,.179f),shadow);
            horizon=mix(V(.786f,.736f,.666f),V(.636f,.463f,.318f),shadow);
            aerial=mix(V(.467f,.511f,.566f),V(.276f,.243f,.221f),shadow);
            airCoeff=.000108f;
        }
        if(shot==RUN){
            bruise=ss(.09f,.927f,t);
            float night=ss(.58f,.99f,t);
            float yaw=1.97f-.097f*t;
            sun=un(V(sinf(yaw),mix(.24f,.068f,ss(.05f,.971f,t)),cosf(yaw)));
            direct=mix(V(.85f,.637f,.402f),V(.046f,.049f,.063f),ss(.032f,.855f,t));
            direct*=1.f-.53f*night;
            ambient=mix(V(.239f,.284f,.341f),V(.049f,.07f,.096f),bruise);
            high=mix(V(.092f,.150f,.221f),V(.011f,.020f,.038f),bruise);
            horizon=mix(V(.754f,.725f,.648f),V(.067f,.082f,.112f),bruise);
            aerial=mix(V(.405f,.441f,.461f),V(.041f,.054f,.078f),bruise);
            airCoeff=.000254f+.000234f*bruise;
        }
        if(shot==SURGE){
            flash=spark(time,72.541667f,.091f);
            second=.92f*spark(time,76.208333f,.098f)+.67f*spark(time,76.375f,.087f);
            sun=un(V(-.804f,.53f,.36f));
            float lift=.99f-.34f*ss(.125f,1.f,t);
            direct=V(.067f,.105f,.155f)*lift+V(.122f,.162f,.198f)*(.74f*flash+second);
            ambient=V(.065f,.083f,.114f)*lift+V(.047f,.072f,.087f)*(flash+second);
            high=V(.013f,.025f,.044f)*lift;horizon=V(.093f,.124f,.16f)*lift;
            aerial=V(.054f,.071f,.095f)*lift;
            airCoeff=.000685f+.000565f*ss(.26f,.94f,t);
        }
    }
    inline V path(V c,float distance,V d)const{
        float thickness=distance*airCoeff;
        float a=sat(dot(d,sun));
        float w=sq(a);w=w*w;w*=w;
        V haze=aerial*(.90f+.105f*sat(d.y*3))+direct*(.145f*w);
        float trans=1.f/(1.f+thickness*(1.f+.47f*thickness));
        return mix(haze,c,trans);
    }
};
// Azimuth wrap with a dense run of texels near the horizon. The image
// contains the circumsolar glow. The solar disc is a separate source.
struct Dome {
    Pic sky;
    Mask crystal;
    float scaleX=0,scaleY=0;
    int nx,ny;
    static inline float ordinate(float y){return y*(1.65f-.65f*y);}
    static inline float elevation(float v){return (1.65f-sqrtf(max(0.f,2.7225f-2.6f*v)))/1.3f;}
    inline V get(V d)const{
        float yaw=atan2f(d.x,d.z);
        float v=ordinate(sat(d.y));
        return sky.sample((yaw*(1.f/TAU)+.5f)*nx,v*ny);
    }
    static inline float airNoise(float x,float y,int seed){
        float a=fb(x,y,seed)-.5f;
        float b=fb(.73f*x-2.7f*y,2.7f*x+.73f*y,seed+5)-.5f;
        return a+.48f*b;
    }
    static V clear(const Day& day,V d){
        const float y=d.y;
        float a=dot(d,day.sun);
        float nearH=1.f/(1.f+y*(7.35f+5.7f*y));
        float forward=sat(.5f+.5f*a);
        float small=1.f/(1.f+57.f*(1.f-min(a,1.f)));
        V sky=mix(day.high,day.horizon,nearH);
        sky*=.855f+.247f*forward;
        V sunTint=day.direct*.47f+day.ambient*.26f;
        sky+=sunTint*(.11f*sq(forward)+(.616f+small*1.82f)*small);
        return sky;
    }
    static V weather(const Day& day,V d){
        V sky=clear(day,d);
        float x=d.x/(d.y+.017f),z=d.z/(d.y+.017f);
        float f=day.time;
        float q=ss(.007f,.136f,d.y);
        if(day.shot==RUN||day.shot==SURGE){
            bool surge=day.shot==SURGE;
            float elapsed=day.time-(surge?71.f:57.f);
            float a=d.y+.155f;
            float x1=1.34f*d.x/a+1.49f+.005f*f;
            float z1=1.34f*d.z/a+1.91f+elapsed*(surge?.048f:.148f);
            float bank=airNoise(x1,z1,273);
            float detail=airNoise(4.16f*x1+bank*.91f,4.16f*z1+.64f*bank,81);
            float soot=bank+detail*.295f;
            float cutoff=surge?.067f:.283f-.147f*day.bruise;
            float mask=ss(-.148f,.164f,d.y-cutoff+.345f*soot+.091f*d.z);
            V storm=day.high*(.85f-.64f*bank-.18f*detail)+day.aerial*(.12f-.13f*soot);
            float seam=gaussian((d.y-cutoff-.008f+.091f*d.z+.245f*soot)*10.7f);
            if(!surge){
                float west=sat(dot(d,day.sun));
                sky+=V(.575f,.316f,.149f)*(.56f-.5f*day.bruise)*seam*(.20f+.8f*q8(west));
                float glow=gaussian((d.y-(.119f-.061f*day.bruise)-.021f*soot)/(.037f-.015f*day.bruise))*q8(west);
                sky+=V(.898f,.551f,.271f)*(.35f-.239f*day.bruise)*glow;
                // The strip of horizon left between the low anvil and
                // coast is our last source of coloured light on the water.
                float opening=ss(56.68f,58.53f,f)*ss(64.73f,60.24f,f);
                float slit=gaussian((d.y-(.095f-.037f*day.bruise)-.012f*detail)/(.065f-.026f*day.bruise));
                float pupil=ss(.61f,.933f,west)*(.78f+.22f*q8(west));
                sky*=V(1.03f,.939f,.822f)*(.958f+.042f*slit)+V(-.021f,.085f,.18f)*day.bruise;
                sky+=V(1.223f,.534f,.174f)*(opening*pupil*slit*(.91f+.23f*soot));
                sky+=V(.287f,.129f,.049f)*(pupil*slit*(1.f-.71f*day.bruise));
            }else{
                storm+=V(.112f,.169f,.254f)*(.12f+seam)*(.63f*day.flash+.77f*day.second);
            }
            return mix(sky,storm,mask*.957f);
        }
        // High streaks and broken fields of small lower cloud at quite
        // different altitudes move through one another as the vessel turns.
        if(q>0){
            float u=.357f*x+.261f*z+.00062f*f;
            float v=.427f*z-.348f*x-.00024f*f;
            float shear=fb(u*.64f,v*.93f,276)-.5f;
            float n=airNoise(u*.77f+.21f*shear,v*2.85f+shear*.96f,214);
            float cirrus=ss(.046f,.494f,n)*(.46f+.56f*shear)*q;
            V white=day.ambient*.94f+day.direct*.46f;
            sky=mix(sky,white,cirrus*.372f);
            float p=x*.745f+.0018f*f;
            float r=z*.616f-.0026f*f;
            float clump=airNoise(p*1.11f,r,720);
            float flank=airNoise(3.11f*p+clump*.647f,3.42f*r,725);
            float height=clump+.279f*flank-.26f-.19f*ss(.28f,.66f,d.y);
            float cloud=ss(-.066f,.09f,height)*q;
            float shade=ss(.144f,-.091f,height-.06f*flank);
            white=day.ambient*1.24f+day.direct*(.263f+.334f*shade+.104f*clump);
            sky=mix(sky,white,.148f*cloud);
        }
        return sky;
    }
    // A field of thin ice crystals much higher than the mountain.
    // In projection each band runs towards a different vanishing point.
    // Very slight vertical shear unravels the thinner margins into streamers.
    static float veil(const Day& day,V d){
        if(d.y<.089f)return 0.f;
        float k=1.f/(d.y+.0034f);
        float x=d.x*k+day.cam.p.x*.000113f;
        float z=d.z*k+day.cam.p.z*.000113f;
        float time=day.time;
        float u=.954f*x-.282f*z-.00148f*time;
        float v=.954f*z+.282f*x+.00033f*time;
        float shear=fb(u*.936f,v*.764f,77812)-.5f;
        float spread=fb(.842f*u-.184f*v,.764f*v+.18f*u,81372)-.5f;
        float wide=ss(-.119f,.381f,spread+.43f*shear);
        float curl=v+.203f*shear+.156f*spread;
        float cloud=fb(u*1.37f,curl*5.862f,701)-.5f;
        float fine=fb(3.48f*u+.163f*cloud,15.7f*curl+.87f*cloud,103)-.5f;
        float thread=fb(7.7f*u+cloud-.89f*fine,curl*31.87f+2.72f*cloud+.73f*fine,913)-.5f;
        float over=ss(.091f,.245f,d.y);
        float spun=ss(.047f,.429f,cloud+.381f*fine+.155f*thread+.10f*spread);
        float silk=over*wide*(.35f+.83f*spun)*(.307f+.64f*spun+.317f*fine+.215f*thread);
        if(day.shot==TREE)silk*=.624f;
        return clip(silk*.49f,0.f,.58f);
    }
    inline V streamers(const Day& day,float x,float y,V d,V existing)const{
        if(d.y<.089f)return existing;
        float amount=crystal.sample(x*scaleX-.5f,y*scaleY-.5f);
        float aureole=q8(sat(dot(d,day.sun)));
        V pale=day.ambient*1.59f+day.direct*(.66f+.68f*aureole);
        return mix(existing,pale,amount);
    }
    static V photosphere(const Day& day,V d){
        float radius2=len2(d-day.sun);
        float nearGlow=5.94f/(1.f+16871.f*radius2);
        float farGlow=.944f/(1.f+847.f*radius2);
        float disc=ss(.00003058f,.0000148f,radius2);
        return V(1.094f,.838f,.543f)*(farGlow+nearGlow)+V(1.048f,.937f,.804f)*(15.f*disc);
    }
    explicit Dome(const Day& day){
        nx=std::clamp(day.cam.w/2,416,1088);ny=nx/4;
        sky=Pic(nx+1,ny+1);
        vector<V> direction(nx);
        for(int i=0;i<nx;i++){
            float angle=TAU*(float(i)/nx-.5f);
            direction[i]={sinf(angle),0,cosf(angle)};
        }
        for(int j=0;j<=ny;j++){
            float y=elevation(float(j)/ny),x=sqrtf(max(0.f,1.f-y*y));
            for(int i=0;i<nx;i++)sky(i,j)=weather(day,direction[i]*x+Y*y);
            sky(nx,j)=sky(0,j);
        }
        if(day.shot==COAST||day.shot==TREE){
            const Camera& c=day.cam;
            int w=min(c.w,999),h=max(2,int(roundf(float(c.h)*w/c.w)));
            scaleX=float(w)/c.w;scaleY=float(h)/c.h;
            crystal=Mask(w,h);
            for(int y=0;y<h;y++)for(int x=0;x<w;x++){
                V ray=un(c.ray((x+.5f)/scaleX,(y+.5f)/scaleY));
                crystal(x,y)=veil(day,ray);
            }
        }
    }
};
}
