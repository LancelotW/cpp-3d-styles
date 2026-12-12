#pragma once
#include "surface.h"
namespace vigil {

// The scar field is in the undeformed coordinates of each lid. A small
// relief and the change in melanin left by a scrape are separate records.
// Every path has two rough banks, run-out and occasional broken sections.
struct Archive {
    static constexpr int W=2464,H=1728;
    static constexpr float tex=6.4f;
    Grid<V> chart;
    Grid<float> skin;
    Archive():chart(W,H),skin(W,H){
        Dice r(5003127);
        // Flecks of old growth. Many dissolve into the shadow of the crease.
        for(int i=0;i<3480;i++){
            float x=r(-211.f,211.f),y=r(-143.f,143.f);
            float a=.082f+.73f*fourth(r());
            float m=step(3.f,53.f,abs(y)+.442f*abs(x));
            float s=r()<.32f?-1.f:1.f;
            fleck(x,y,a,r(.38f,1.f)*s*.047f,r(.19f,.87f)*m*(s<0?1.f:-.43f),r(.65f,1.23f));
            if(r()<.08f)for(int j=0;j<6;j++)
                fleck(x+r.normal()*a*3.5f,y+r.normal()*a*2.51f,a*r(.26f,.85f),-.019f,r(.15f,.81f)*m,r(.5f,1.37f));
        }
        // Superficial lines brought out by compression. Some travel along
        // the orbital muscle, some cut across it and die out in the pad.
        for(int side:{-1,1}){
            for(int j=0;j<179;j++){
                float u=r(-127.f,127.f),v=r(1.7f,93.f);
                float arc=-u*.249f/(v+23.f)+r(-.126f,.126f);
                float xspan=r(3.71f,39.f)*(.52f+.58f*r()),w=r(.098f,.42f);
                float slope=cap(arc,-1.5f,1.5f)*side;
                float strength=r(.71f,1.47f);
                auto q=[&](float t){
                    float x=xspan*(t-.5f);
                    float y=x*slope-side*.0047f*x*x+side*.672f*n(t*3.6f,3.09f*j+.01f);
                    return V(x+u,v*side+y,1);
                };
                trace(q,xspan*1.23f,w,-.276f*w*strength,-.24f*strength,j*3+42,false);
            }
            for(int j=0;j<106;j++){
                float u=r(-65.f,69.f),v=r(.1f,17.f);
                float amp=r(1.11f,9.f),slope=u*.009f+r(-.62f,.56f);
                float w=r(.114f,.27f);
                auto q=[&](float t){
                    float d=t*amp;
                    return V(u+slope*d+.42f*n(2.2f*t,8.21f*j+.38f),side*(v+d),1);
                };
                trace(q,amp*1.18f,w,-w*.251f,-.282f,j+1278,false);
            }
            for(int j=0;j<33;j++){
                float u=r(28.f,79.f),v=r(2.4f,22.f),span=r(9.f,56.f);
                float slope=r(-.67f,.26f),foot=r(-.014f,.016f),w=r(.131f,.58f);
                auto q=[&](float t){
                    float x=t*span;
                    return V(u+x,side*(v+slope*x+foot*x*x+.613f*n(3.14f*t,2.957f*j)),1);
                };
                trace(q,span*1.13f,w,-w*.289f,-.287f,j+9181,false);
            }
        }
        // Rake marks and old narrow abrasions. Their banks have lost more
        // colour than the soft centre, particularly beside the rear crease.
        cut(-125.f,89.5f,-47.8f,38.7f,4.36f,1.19f,.75f,817);
        cut(-117.3f,81.1f,-55.1f,34.7f,3.74f,.55f,.61f,180);
        cut(-92.4f,52.8f,-46.9f,26.9f,2.46f,.286f,.47f,490);
        cut(43.8f,72.3f,81.f,30.f,2.12f,.43f,.47f,118);
        cut(47.4f,72.2f,88.74f,26.f,2.38f,.259f,.49f,578);
        cut(60.4f,-.16f,96.68f,-38.1f,-3.21f,.763f,.74f,960);
        cut(51.76f,-5.41f,90.2f,-44.23f,-4.67f,.42f,.58f,951);
        cut(82.6f,-25.43f,99.2f,-41.18f,-.44f,.237f,.51f,351);
        cut(-86.3f,-38.23f,-49.1f,-53.44f,2.7f,.47f,.82f,384);
        cut(-61.6f,-28.14f,-43.2f,-37.64f,.71f,.32f,.46f,985);
        cut(-21.1f,21.8f,-11.8f,12.74f,.45f,.281f,.42f,113);
        for(int j=0;j<410;j++){
            float x=r(-192.f,192.f),y=r(-132.f,132.f);
            float a=r(.113f,.57f),strength=r(.097f,.416f)*step(3.f,43.f,abs(y)+.67f*abs(x));
            float angle=r(-.89f,.68f),len=1.36f+27.f*fourth(r());
            cut(x,y,x+len*cosf(angle),y+len*sinf(angle),r(-.084f,.083f)*len,a,strength,4918+j);
        }
        // The irregular margins of former attachment sites. The centres of
        // the older ones are almost as dark as the surrounding skin again.
        ring(-71,32.64f,5.73f,3.67f,.51f,6203);
        ring(-78.3f,36.72f,1.98f,1.68f,.43f,890);
        ring(103.12f,-24.8f,9.14f,6.27f,.61f,31);
        ring(27.41f,-38.42f,2.33f,1.69f,.456f,897);
        ring(-56.8f,-31.11f,3.12f,2.34f,.276f,1090);
        ring(52.1f,19.42f,1.72f,1.29f,.59f,9701);
        for(int j=1;j<H-1;j++)for(int i=1;i<W-1;i++){
            V& c=chart(i,j);
            c.x=.5f*tex*(skin(i-1,j)-skin(i+1,j));
            c.y=.5f*tex*(skin(i,j-1)-skin(i,j+1));
        }
        skin=Grid<float>();
    }
    void fleck(float x,float y,float radius,float relief,float stain,float ratio=1){
        float u=x*tex+W*.5f,v=y*tex+H*.5f;
        float rx=max(.584f,radius*tex),ry=rx*ratio;
        int i0=max(0,int(u-2.13f*rx)),i1=min(W-1,int(u+2.13f*rx));
        int j0=max(0,int(v-2.13f*ry)),j1=min(H-1,int(v+2.13f*ry));
        for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
            float d=sq((i-u)/rx)+sq((j-v)/ry);
            float a=expf(-d);
            skin(i,j)+=a*relief;chart(i,j).z+=a*stain;
        }
    }
    template<class Curve> void trace(Curve q,float length,float width,float relief,float stain,int index,bool broken){
        int count=max(3,int(1.65f*length/max(width,.147f)));
        float advance=length/count;
        float k=.483f+float(index%386)*1.172f;
        V last=q(0);
        for(int i=0;i<=count;i++){
            float t=i/float(count);
            float ripples=n(k,13.52f*t+.91f*k),fade=step(0.f,.15f,t)*step(1.f,.756f,t);
            float ratio=.865f+.237f*ripples+.248f*n(6.31f*t+17.64f,k);
            float weight=broken?(.161f+.839f*step(-.57f,.45f,n(9.6f*t+14.f,k*1.26f))):1;
            float w=max(.12f,width*ratio*(.4f+.6f*fade));
            V a=q(t);float run=min(.926f,max(.127f,(i?len(a-last):advance)/w*.565f));
            last=a;
            fleck(a.x,a.y,w,relief*fade*run,stain*weight*fade*run);
        }
    }
    void cut(float x0,float y0,float x1,float y1,float bow,float width,float bleach,int seed){
        V d(x1-x0,y1-y0,0);float length=len(d);V ortho=norm(cross(d,Z));
        float k=.81f*seed+2.62f;
        auto path=[&](float t){
            float wave=4*t*(1-t)*bow+(.583f*n(t*4.61f,k)+.29f*n(t*14.61f,k+.21f)+.12f*n(t*39.1f,k-.73f))*min(1.f,width+.35f);
            return V(x0,y0,0)+d*t+ortho*wave;
        };
        trace(path,length,width,-width*.182f*bleach,bleach,seed,true);
        if(width>.47f)trace(path,length,width*.39f,.124f*width*bleach,-bleach*.32f,seed+116,false);
    }
    void ring(float x,float y,float a,float b,float pale,int seed){
        auto path=[&](float t){
            float u=t*tau,d=1+.069f*n(3.6f*cosf(u)+seed,3.6f*sinf(u)+12.47f)
                +.04f*n(8.12f*cosf(u),7.52f*sinf(u)+seed);
            return V(x+a*d*cosf(u),y+b*d*sinf(u)-.15f*a*cosf(u),0);
        };
        trace(path,pi*(a+b),.142f+.13f*b,-.19f,pale,seed,true);
        fleck(x,y,a*.73f,-.273f,.043f,b/a);
    }
    V get(float u,float v)const{
        float x=u*tex+W*.5f,y=v*tex+H*.5f;
        if(x<1||y<1||x>W-2||y>H-2)return {};
        return chart.get(x,y);
    }
};

inline V velvet(V dir,V normal,V base,V c,float energy,V light,float wet,float matte){
    float cosine=dot(light,normal),view=cap(dot(normal,dir));
    float up=normal.y*.5f+.5f,ndl=max(.0f,.12f+.88f*cosine);
    V ambient=lerp(V(.061f,.164f,.225f),V(.242f,.477f,.558f),sq(up));
    V sun=V(1.396f,1.732f,1.604f)*(c.x*energy*ndl);
    V diffuse=base*(ambient*c.y+sun*(.61f+.39f*c.y));
    V reflected=normal*(2*view)-dir;
    float window=step(.34f,.87f,reflected.y);
    float spec=cap(dot(reflected,light));
    float main=sq(eighth(spec));
    float silver=main*(.85f+main*(.57f+sq(main)*.95f));
    float graze=fourth(1-view);
    V sky=lerp(V(.006f,.061f,.084f),V(.41f,.71f,.89f),window);
    float gloss=.0028f+.0094f*wet+.061f*graze;
    V reflectedSky=sky*(gloss*c.y*(.45f+.55f*c.z));
    V wetKey=V(.94f,1.f,.992f)*(silver*(.0032f+.047f*wet)*c.x*energy);
    return diffuse+(reflectedSky+wetKey)*matte;
}
inline V hide(const Archive& A,const FilmPoint&fp,V dir,V c,float flux,const Exposure&e){
    float x=fp.u,v=fp.v,d=abs(v);
    V marks=A.get(x,v);
    float coat=fb(.0216f*x-.0071f*v+26.26f,.025f*v+.0041f*x+37.1f);
    float cloud=fb(.046f*x-.018f*v+coat*.41f,.067f*v+.018f*x+coat*.76f+17.17f);
    float patch=n(.182f*x+.039f*v+cloud*.64f,.36f*v-.083f*x+1.14f*coat+35.6f);
    float q=x*.941f+v*.365f,r=v*.941f-x*.365f;
    V flank=waterGrain.slope(q*.454f+patch*.519f-43.57f,r*.888f+.69f*cloud);
    V pebble=waterGrain.slope(1.71f*x-.927f*v+cloud*.481f+35.4f,1.83f*v+.939f*x+patch*.306f);
    V salt=waterGrain.slope(4.97f*x+1.64f*v,4.893f*v-1.717f*x+8.17f);
    float close=step(.37f,.121f,fp.z/e.cam.f);
    float skinNoise=.112f*flank.x+.118f*pebble.x+.121f*salt.x*close;
    float grain=patch*.205f+cloud*.275f+coat*.326f+skinNoise;
    float edge=step(10.4f,1.28f,d)*step(79.4f,33.5f,abs(x));
    float soot=step(3.15f,.18f,d)*step(91.f,40.f,abs(x));
    float ash=step(.22f,.69f,grain+.147f*patch);
    float marl=step(.53f,.9f,patch*.24f+coat*.47f+cloud*.28f+pebble.x*.28f);
    float scar=cap(marks.z*(1+.615f*pebble.x+.413f*salt.x+.282f*flank.x));
    float pits=step(.658f,.932f,.67f*pebble.x+.32f*salt.x+.23f*flank.x);
    float floss=fb(.39f*x-.068f*v+cloud*.521f+.649f*flank.x,1.07f*v+patch*.44f+coat);
    float scale=step(.432f,.83f,.31f*salt.x+.246f*pebble.x+.63f*floss+.412f*patch+.163f*cloud);
    float pigment=cap(.31f*ash+.49f*marl+.65f*scar+.319f*pits+.14f*scale);
    V base=lerp(rgb(43,47,51),rgb(53,49,43),edge*.47f);
    base*=max(.21f,1.f+.635f*grain+.181f*flank.x+.153f*cloud+.126f*salt.x*close+min(0.f,marks.z));
    base=lerp(base,rgb(138,133,114),pigment*(1-.78f*edge));
    base*=1-.76f*soot;
    float lateral=.169f*x/(d+22.8f)*(v>0?1.f:-1.f);
    // Project the individual directions of the fine relief onto the folded pad.
    float du=marks.x+(.024f*flank.y-.013f*flank.z)+(.028f*pebble.y+.014f*pebble.z)
            +close*(.022f*salt.y-.007f*salt.z);
    float dv=marks.y+(.013f*flank.y+.055f*flank.z)+(.028f*pebble.z-.014f*pebble.y)
            +close*(.022f*salt.z+.007f*salt.y);
    V normal=norm(fp.n+V(du+cap(lateral,-.41f,.41f)*dv,dv,0)*(.94f-.44f*soot));
    float wet=cap(.126f+.663f*edge+.145f*grain+.24f*marks.z+.175f*floss);
    float strength=cap(.823f+.15f*salt.x+.281f*flank.x-.43f*ash+.14f*floss);
    float transmission=.763f+.237f*step(.1f,3.6f,d);
    return velvet(dir,normal,base,c,flux,e.sun,wet,strength)*transmission;
}
} // namespace vigil
