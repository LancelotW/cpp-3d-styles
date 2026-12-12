#pragma once
#include "sandbar.h"

namespace gift {
// Four tiny objective lenses. An eye sees more than the offscreen strip
// of breaking surf. Use the physical view from each cornea, including the
// neighbouring crab and the light through the torn rim. The small captures
// are linear, roughness-filtered, and share the main sun and contact maps.
struct Reflection {
    static constexpr int size=117;
    Camera cam{};
    Pic light;
    Mask mask;
    bool valid=false;
    void expose(V pupil,V subject,int group,const Stage& stage,
                const Illumination& lamp,const coast::Exposure& shutter){
        if(len2(pupil)<1.f||len2(pupil-subject)<.021f||!stage.visible(pupil,.137f))return;
        valid=true;
        cam=Camera(size,size,pupil,subject,.328f);
        Raster field(cam);
        for(size_t i=0;i<stage.faces.size();++i){
            auto& t=stage.faces[i];
            if(t.m.k==HAIR||t.m.k==DROP||(t.m.k==EYE&&shutter.face[i+1]==group))continue;
            V q=t.a.p-pupil;
            float h=dot(q,cam.f);
            if(h<.079f||abs(dot(q,cam.r))>1.67f*h+.12f||abs(dot(q,cam.u))>1.67f*h+.12f)continue;
            if(dot(t.b.p-pupil,cam.f)<.079f||dot(t.c.p-pupil,cam.f)<.079f)continue;
            field.triangle(field.proj(t.a.p,0,0),field.proj(t.b.p,1,0),field.proj(t.c.p,0,1),int(i+1));
        }
        Pic scene(size,size);Mask coverage(size,size);
        for(int y=0;y<size;y++)for(int x=0;x<size;x++){
            auto r=field.image(x,y);
            if(!r.id)continue;
            V ray=cam.ray(x+.5f,y+.5f);
            float scale=1.f/r.iz;
            V p=pupil+ray*scale;
            if(p.y<-.027f)continue;
            V c=coast::opaque(stage.faces[r.id-1],r.u*scale,r.v*scale,p,-un(ray),scale/cam.F,stage.s,lamp);
            // Gas-white points on a droplet are smaller than an ommatidium.
            c=c*(1/(1+.329f*max(c.x,max(c.y,c.z))));
            scene(x,y)=c;coverage(x,y)=1;
        }
        light=Pic(size,size);
        mask=Mask(size,size);
        for(int y=1;y<size-1;y++)for(int x=1;x<size-1;x++){
            V z=0;float a=0;
            for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
                float weight=(i==0?.5f:.25f)*(j==0?.5f:.25f);
                z+=scene(x+i,y+j)*weight;a+=coverage(x+i,y+j)*weight;
            }
            light(x,y)=z;mask(x,y)=a;
        }
    }
    V see(V old,V n,V view,float strength)const{
        float nv=abs(dot(n,view));
        V ray=n*(2*dot(n,view))-view;
        // Temper the flat band of sky just where sand and life interrupt
        // the horizon. Keep the small glints in the unreduced exposure.
        float strip=ss(.161f,.014f,abs(ray.y-.107f));
        float waves=noise(ray.x*9.151f,ray.z*11.51f,64241);
        float gloss=ss(.057f,.34f,max(old.x,max(old.y,old.z)));
        V color=old*(1-.824f*strip*(1-.391f*waves)*(1-gloss)*strength);
        if(!valid)return color;
        float facing=dot(ray,cam.f);
        if(facing<.404f)return color;
        float x=cam.cx+cam.F*dot(ray,cam.r)/facing-.5f;
        float y=cam.cy-cam.F*dot(ray,cam.u)/facing-.5f;
        float feather=ss(1,14,min(min(x,y),min(size-1-x,size-1-y)));
        if(feather<.001f)return color;
        float amount=strength*feather;
        float front=.0556f+.126f*q4(1-nv);
        return color*(1-.71f*amount*mask.sample(x,y)*(1-.94f*gloss))+light.sample(x,y)*(front*amount);
    }
};
// The sunlit ring of damp sand around an occupied home bounces a little
// honey light into its mouth. Integrate the real shadow field. The nearest
// ochre grains are broad sources and the broken upper lip catches the sky.
struct Footlight{
    V direction{};
    float scale=0;
    void place(const CrabPose& c,const Illumination& light,float t){
        constexpr int n=147;
        V center=c.p+flat(c.f())*(.159f*c.D)+Y*(c.D*.257f);
        V vector=0;float flux=0,all=0;
        for(int i=0;i<n;i++){
            float q=(i+.5f)/n;
            float distance=(.242f+1.021f*q)*c.D;
            V pos=bed(center+horizon(2.399963f*i+.057f)*distance,.006f);
            V ray=pos-center;
            float w=-ray.y*distance/(len2(ray)*len(ray));
            float sunlight=light.key.cast(pos,Y)*surfShade(pos,t);
            float power=w*sunlight*(1-.39f*surfWet(pos,t));
            flux+=power;all+=w;
            vector+=un(ray)*power;
        }
        direction=un(vector-Y*.01f);
        scale=sat(flux/max(1.e-6f,all)*1.83f);
    }
    V lift(const FilmTri& piece,V old,V n,V view,float w)const{
        float launch=ss(-.51f,.65f,dot(n,direction));
        float key=.20f+.80f*launch;
        float under=ss(.795f,.056f,n.y);
        float shade=w*scale*key*(.42f+.58f*under);
        V below=V(.138f,.094f,.057f)*piece.m.c;
        float lit=sat(dot(n,un(direction+view)));
        float streak=q8(lit);
        return old+below*shade+V(.024f,.016f,.011f)*(shade*streak);
    }
};
struct Witness {
    array<V,4> pupil{};
    array<Reflection,4> lenses{};
    float weight=0,fill=0,shade=0;
    float underBrim=0;
    V lip{};
    array<Footlight,2> bounce{};
    void prepare(const Stage& g,const Illumination& light,const coast::Exposure& ex){
        auto block=giftBlock(g.s);
        // The sand sees a smaller disc of sky underneath the cap. The dark
        // middle protects the two rear toes until the bright rim lifts.
        lip=block.shells[0].p;
        shade=ss(gift::close-.016f,gift::close,g.s)*ss(rise+.56f,rise-.06f,g.s);
        fill=ss(77.802f,78.774f,g.s);
        underBrim=ss(84.f,84.533f,g.s);
        if(fill)for(int j=0;j<2;j++)bounce[j].place(block.crabs[j],light,g.s);
        weight=ss(77.426f,77.931f,g.s);
        if(weight<.001f||getenv("GROUND_GLASS")){weight=0;return;}
        for(int who=0;who<2;++who){
            V at=mix(faceAt(block.crabs[1-who]),shellCenter(block.shells[who]),.63f);
            for(int i=who*2;i<who*2+2;i++)
                lenses[i].expose(pupil[i],at,who+1,g,light,ex);
        }
    }
    V reflect(V old,const FilmTri& t,int group,float u,float v,V view)const{
        if(group<1||group>2)return old;
        if(t.m.k==CHITIN){
            if(group==2&&shade){
                V p=t.a.p*(1-u-v)+t.b.p*u+t.c.p*v;
                old*=1-.825f*shade*ss(1.043f,.553f,len(flat(p-lip)));
            }
            if(!fill)return old;
            V n=un(t.a.n*(1-u-v)+t.b.n*u+t.c.n*v);
            if(dot(n,view)<0)n=-n;
            return bounce[group-1].lift(t,old,n,view,fill*(group==1?.46f:1.f+1.34f*underBrim));
        }
        if(!weight)return old;
        int individual=(group-1)*3011+71;
        int i=(group-1)*2+((t.m.seed&65535)-individual==123);
        V n=un(t.a.n*(1-u-v)+t.b.n*u+t.c.n*v);
        if(group==2&&underBrim){
            // The ribbon of sunlit sky just above the beach still reaches
            // his corneas under the lid. Keep the patch in world space;
            // the glint travels as each stalk turns independently.
            V ray=n*(2*dot(n,view))-view;
            V gap=un(-away-.44f*across+.41f*Y);
            float window=ss(.966f,.9996f,dot(gap,ray));
            old+=V(.78f,.84f,.89f)*(window*window*underBrim);
        }
        return lenses[i].see(old,n,view,weight);
    }
};
}
