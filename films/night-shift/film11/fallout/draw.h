#pragma once
#include "image.h"
#include "surfaces.h"
#include "coating.h"
#include "blackout.h"
#include "lumen.h"
#include "cassia.h"
#include "portico.h"
namespace pompeii {
inline Skin dough(const Face&f,V p,const Group&g,const Loaf&loaf,float size){
    auto&m=*loaf.mesh;Tri i=m.tris[f.dough];
    const auto&A=m.verts[i.i];const auto&B=m.verts[i.j];const auto&C=m.verts[i.k];
    V e=B.p-A.p,h=C.p-A.p,r=p-A.p,k=cross(e,h);float det=1.f/max(1.e-21f,dot(k,k));
    float b=dot(cross(r,h),k)*det,c=dot(cross(e,r),k)*det,a=1-b-c;
    Vertex v{p,norm(A.n*a+B.n*b+C.n*c),A.a*a+B.a*b+C.a*c,A.b*a+B.b*b+C.b*c};
    auto q=baker::crust(v,loaf.recipe,size);
    return {q.color,g.f.vec(q.n),q.rough,0,q.ao,0};
}
inline float lobe(float d,float rough,float spread=.0015f){
    float slope=spread+.196f*sq(rough),s=slope/(max(0.f,1-d)+slope);
    return sq(s)/(.017f+3.66f*slope);
}
struct Lamps{
    const Beat&a;
    const fallout::Blackout*column=nullptr;
    std::unique_ptr<ShadeMap> sun,rim;
    std::unique_ptr<WaxLight> flame;
    std::unique_ptr<Portico> outside;
    std::unique_ptr<ShadowLeaves> canopy;
    Lamps(const Scene&s,const Beat&a,int w):a(a){
        if(a.shot==TREMOR)outside=std::make_unique<Portico>(a);
        if(a.shot==TABLE)canopy=std::make_unique<ShadowLeaves>(a.t);
        bool close=a.shot==STAMP||a.shot==NAME||a.shot==COAL;
        V centre=close?a.mark.p:meal(a.shot)?V(-1,2,.353f):a.loaf({0,2.77,0});
        float field=close?10.2f:meal(a.shot)?67.2f:mantel(a.shot)?51.862f:29.6f;
        int sz=max(944,min(2716,int(w*1.14f)));
        sun=std::make_unique<ShadeMap>(s,a.light,centre,sz,field);
        rim=std::make_unique<ShadeMap>(s,a.kicker,centre,max(738,int(sz*.645f)),field*1.24f);
        if(evening(a.shot)&&a.fire>0)flame=std::make_unique<WaxLight>(s,a.lampTip+Y*1.096f+X*(.061f*sinf(a.t*13.08f)+.464f*pulse(a.t,69.365f,.138f)),w);
    }
    V sky(V)const{
        if(gallery(a.shot))return V(.003,.004,.0049);
        if(mantel(a.shot))return V(.041,.008,.0016);
        return evening(a.shot)?V(.046,.051,.073):V(3.722,2.765,1.865);
    }
    V radiance(Skin m,V p,V v,Texture tex,float ao)const{
        V n=m.n,r=refl(v,n);float nl=dot(n,sun->dir),nr=dot(n,rim->dir);
        float top=sat(.5f+.5f*n.y);
        float key=nl>-.015f?sun->lit(p,nl,true):0;
        float edge=nr>0?rim->lit(p,nr,true):0;
        V airPath=column?column->pass(a.desk.local(p)):V(1);
        edge*=airPath.y;
        if(tex==WINE)return vinum(p,v,n,a,key)*sqrtf(airPath.x*airPath.z);
        if(tex==WET)return pooledWine(p,v,n,a)*sqrtf(airPath.x*airPath.z);
        if(tex==SHADE)return m.al*(m.heat+.03f)*(a.shot==BLAST?1.f-.984f*smooth(80.67f,81.193f,float(a.t)):1.f);
        float rough=m.rough,schlick=pow5(1-sat(dot(v,n)));
        V spill,sky,accent;
        V direct=a.keyColour;
        bool bake=mantel(a.shot),modern=gallery(a.shot);
        if(modern){
            sky=V(.381,.433,.471);spill=V(.094,.083,.078);
            accent=V(.681,.727,.811);
            if(a.shot==NAME){
                V d=p-a.mark.p;
                float bar=.751f*dot(d,a.mark.down)+.463f*dot(d,a.mark.right);
                float drift=-1.887f+2.717f*smooth(118.311f,129.913f,a.t);
                direct*=.348f+1.752f*fall(bar-drift,1.318f);
                sky*=.688f;
            }
            if(a.shot==CASE){
                float walk=fall(p.x+9.4f*p.y-(104.38f-12.67f*(float(a.t)-94)),5.161f);
                direct*=1-.137f*walk;
                if(tex==MARBLE||tex==WALL){direct*=.196f;sky*=.214f;accent*=.327f;}
            }
            if(a.shot==RELIC&&(tex==WALL||tex==MARBLE)){direct*=.043f;sky*=.063f;spill*=.241f;accent*=.263f;}
            if(tex==PLINTH){
                V q=a.loaf.local(p);
                float f=fall(sqrtf(sq(q.x)+sq(q.z)),10.52f);
                direct*=.111f+.769f*f;sky*=.155f+.449f*f;accent*=.317f;
            }
        }else if(bake){
            float x=a.crossing;
            sky=mix(V(.651,.188,.062)*a.fire,V(.276,.365,.493),x);
            spill=mix(V(.439,.101,.031),V(.465,.263,.145),x);
            accent=mix(V(.457,.364,.264),V(.983,.472,.253),x);
        }else if(evening(a.shot)){
            sky={.021,.028,.052};spill={.03,.014,.008};accent={.062,.077,.106};
            if(a.shot==BLAST){
                float obstruction=smooth(80.516f,81.21f,float(a.t));
                float skim=smooth(81.367f,81.916f,float(a.t));
                float late=(1-.337f*smooth(82.011f,82.301f,float(a.t)))*
                           (1-.94f*smooth(82.438f,82.979f,float(a.t)));
                sky*=1-.728f*obstruction;
                spill*=1-.793f*obstruction;
                float line=p.y+.613f*p.z-.417f*p.x;
                float slit=fall(line-(10.1f+4.947f*sinf(3.13f*(float(a.t)-81.4f))),8.45f);
                float peak=1+.187f*pulse(float(a.t),82.039f,.114f);
                accent=V(.373,.402,.457)*((.462f-.321f*obstruction+1.022f*skim)*late)*(.697f+1.09f*slit)*peak;
            }
        }else{
            sky={.369,.367,.392};spill={.558,.236,.095};
            accent={.811,.634,.389};
        }
        float nl0=sat(nl+.015f),nr0=sat(nr+.028f);
        if(bake){
            float open=lerp(.531f,.84f,a.crossing);
            key=lerp(.723f,key,open);edge=lerp(.755f,edge,open);
            if(tex==OVENBRICK){
                V d=p-V(17,5,-13);float hot=1671.f/(dot(d,d)+704.f);
                direct=V(2.815,.674,.125)*(hot*a.fire);
                accent=V(.05,.006,.001);sky=V(.09,.021,.006);spill=V(.073,.025,.012);
            }
            if(tex==FLOOR||tex==OVENBRICK||tex==LOG||tex==CINDER||tex==CHARCOAL){
                float oven=smooth(32,11,p.z);
                float light=smooth(34,29,p.z);
                direct*=1-.53f*oven;
                sky*=1-.637f*light;spill*=1-.476f*light;accent*=1-.68f*light;
            }
        }
        if(meal(a.shot)){
            float stripe=shutters(p,a.light,a);
            bool house=tex==WALL||tex==FRESCO||tex==STUCCO||p.z<-30;
            if(house){
                float lintel=p.y+.516f*p.x+.12f*(p.z+56.447f);
                float rise=smooth(69.214f,70.354f,a.t)*26.14f;
                float bright=smooth(9.462f,4.4f,abs(lintel-6.862f-rise+.711f*sinf(a.t*.643f)));
                float leaves=noise(.223f*p.x+.113f*sinf(1.4f*a.t),.163f*p.y+.124f*cosf(a.t));
                float penumbra=.137f+.516f*bright*(.281f+.691f*smooth(.291f,.701f,leaves));
                sky*=.414f;spill*=.392f;accent*=.277f;
                if(!evening(a.shot)){
                    sky+=V(.713,.436,.192)*penumbra;
                    spill+=V(.742,.367,.119)*penumbra;
                    stripe=1;
                }
                direct*=penumbra;
            }
            if(!evening(a.shot)){
                if(canopy&&!house)stripe*=(*canopy)(p,a.light);
                direct*=.016f+.984f*stripe;
                sky*=.693f;spill*=.688f;accent*=.514f;
            }else{
                direct*=stripe*1.741f;
                spill*=.694f;
            }
        }
        if(gallery(a.shot)&&tex==PLINTH){key=.688f+.312f*key;edge=.719f+.281f*edge;}
        float k0=key*nl0,k1=edge*nr0;
        V light=mix(spill,sky,top)*((.392f+.436f*key+.172f*edge)*airPath.z);
        V gloss;
        light+=direct*k0+accent*k1;
        gloss=direct*(k0*lobe(dot(a.light,r),rough))+accent*(k1*lobe(dot(a.kicker,r),rough,.012f));
        if(bake){
            V d=p-V(17.97,4.391,-7.36);float dist=dot(d,d);
            V to=-d/sqrtf(max(.0174f,dist));
            float z=smooth(35,12,p.z);
            float ember=(197.f/(dist+76.f))*(.39f+.69f*sat(dot(to,n)))*a.fire;
            light+=V(1.7,.413,.063)*(z*ember);
            if(tex==CRUST){
                float dim=fall(p.z+4,12.f)*(.7f+.37f*a.fire);
                light+=V(.301,.199,.152)*(dim*(.63f+.51f*sat(dot(n,norm(V(-.37f,.21f,.91f))))));
            }
        }
        if(evening(a.shot)&&a.fire>0){
            V d=a.lampTip+Y*.961f-p;float d2=dot(d,d);d=d/sqrtf(max(.003f,d2));
            float visible=flame?flame->sample(p,dot(n,d)):1;
            float power=258.376f*(a.fire*airPath.x)/(24.617f+d2)*(.093f+.907f*visible);
            V lamp=V(1,.398,.079f)*(power*sat(dot(n,d)+.106f));
            light+=lamp;gloss+=lamp*lobe(dot(r,d),rough,.0021f);
        }
        if(meal(a.shot)&&(tex==OAK||tex==LINEN)&&p.z>-29){
            float dim=furniture(p,a);
            light*=dim;gloss*=dim;
        }
        if(tex==ASH&&a.shot==BLAST){
            // Dense crushed tuff has very little sheen. Its incident
            // light is the same as that on the cup and its enclosure.
            float beyond=airPath.z*(1-.31f*smooth(82.093f,82.419f,float(a.t)))*
                         (1-.93f*smooth(82.50f,82.971f,float(a.t)));
            float upwind=sat(.22f+.46f*n.y-.21f*n.x+.1f*n.z);
            light+=V(.088,.089,.098)*(upwind*beyond);
            float returning=smooth(81.823f,82.146f,float(a.t))*beyond;
            float gathering=.343f+.813f*sat(dot(n,V(-.78f,.51f,.371f)));
            light+=V(.072f,.079f,.091f)*((1.f-.69f*edge)*gathering*returning);
            light*=.932f+.171f*sat(dot(n,a.kicker));
            gloss*=.093f;
        }
        if(tex==KYLIX){
            V q=a.cup.local(p);
            float upper=smooth(.37f,4.371f,q.y);
            float glaze=.137f+.816f*upper;
            float open=fall(r.y-.542f*r.x-.625f,.271f)+.437f*fall(.77f*r.x+.415f*r.z-.241f,.16f);
            float glancing=fall(r.y-.941f*r.x+.116f,.072f);
            float strip=fall(r.x+.363f*r.z-.324f,.045f);
            float amber=evening(a.shot)?.041f+.203f*a.fire:.616f;
            light+=V(.754,.398,.214)*amber*sat(.619f+.65f*n.z)*(.274f+.626f*upper);
            light*=.673f+.37f*smooth(0,1.847f,q.y);
            gloss+=V(.973f,.664f,.416f)*(1.328f*open+.811f*glancing+.242f*strip)*glaze*amber;
            if(evening(a.shot)){
                float first=smooth(67.647f,67.981f,float(a.t));
                float spread=atan2f(q.z,q.x);
                float stain=first*fall(spread-.949f-.012f*sinf(q.y*3.417f),.186f)*smooth(2.51f,4.09f,q.y);
                light*=1-.471f*stain;
                gloss+=V(.687,.269,.061)*stain*(.071f+.743f*glancing)*a.fire;
            }
        }
        if(tex==GLAZED||tex==LUCERNA||tex==CLAY){
            float amber=evening(a.shot)?.043f+.141f*a.fire:.236f;
            light+=V(.861,.431,.216)*amber*sat(.543f+.78f*n.z);
        }
        if(tex==FIG||tex==CUTFIG||tex==SEED||tex==OLIVE){
            float fruit=1;
            if(tex==SEED||tex==CUTFIG)fruit=.823f;
            float upper=sat(.5f+.61f*n.y);
            float edgeLight=fall(.269f*r.x+.783f*r.y-.567f*r.z+.126f,.193f);
            light+=V(.687,.451,.218)*sat(n.z+.147f)*((evening(a.shot)?.123f:.421f)*fruit);
            if(!evening(a.shot)){
                light+=V(.995,.713,.451)*((.13f+.343f*upper)*sat(.211f+.74f*n.y-.361f*n.x));
                gloss+=V(.941f,.776f,.571f)*(1.893f*edgeLight+.144f)*upper;
            }
            if(tex==FIG&&evening(a.shot))light*=.743f;
            if(tex==SEED)light*=1.431f;
        }
        if(tex==CRUST){
            V q=a.loaf.local(p);
            float under=smooth(.02f,1.541f,q.y);
            if(a.shot==TABLE){
                float peel=sat(n.y*.67f+n.z*.44f);
                light+=V(.648f,.308f,.153f)*(.271f*peel+.126f*sat(.516f+n.z));
            }
            if(!modern&&a.shot!=BLAST){
                // Flour and steam light the shadow side of the fresh crust.
                light+=V(.426,.174,.061)*sat(.284f-nl)*(.28f+.72f*top)*(.16f+.84f*key);
            }
            light*=.401f+.599f*under;
        }
        if(tex==PLINTH||tex==FLOOR||tex==OAK||tex==PEEL){
            V q=a.loaf.local(p);float d=sqrtf(sq(q.x)+sq(q.z));
            float contact=1-.986f*smooth(11.856f,8.969f,d)*smooth(-1.52f,-.061f,q.y);
            if(tex==PLINTH)contact*=.363f+.637f*fall(d,19.77f);
            light*=contact;
        }
        float strip=fall(.752f*r.x+.51f*r.z+.137f*r.y+.194f,.032f+sq(rough)*.236f);
        float ray=fall(.567f*r.y+.841f*r.z-.136f,.019f+.141f*sq(rough));
        float glint=fall(.771f*r.y-.213f*r.x-.211f,.026f+.113f*sq(rough));
        V skyGloss=V(.873,.971,1.087)*(strip*.292f+glint*.417f)+V(.933,.653,.371)*ray*.32f;
        if(bake)skyGloss*=V(1.509,.481,.154);
        if(gallery(a.shot)&&tex!=CRUST)skyGloss*=.129f;
        if(evening(a.shot))skyGloss*=.187f;
        if(m.metal>.22f){
            float arc=smooth(-.392f,.61f,r.y+.147f*r.x);
            float slot=fall(r.y+.513f*r.x-.419f,.018f+sq(rough)*.087f);
            float band=fall(r.z-.86f*r.x+.296f,.041f+sq(rough)*.235f);
            skyGloss+=V(1,.724,.396)*(.056f+.581f*arc+1.141f*band+4.281f*slot)*(evening(a.shot)?.148f:gallery(a.shot)?.053f:1.f);
        }
        V base=mix(V(.031f),m.al,m.metal);
        V fres=mix(base,white,schlick*(.866f-.722f*rough));
        V shine=(gloss*(1-.71f*rough)+skyGloss*(1-.829f*rough))*fres;
        if(a.shot==COAL&&tex==CRUST&&rough<.075f)shine*=.012f+3.73f*fall(float(a.t)-90,.062f);
        if(a.shot==RELIC&&tex==CASEBAR){shine*=.073f;light*=.172f;}
        V col=(light*m.al*(1-.814f*m.metal)+shine)*((.246f+.754f*ao)*(.184f+.816f*m.ao));
        if(m.heat>0){
            if(tex==LOG||tex==CINDER||tex==COALBED||tex==EMBER){
                float fire=m.heat*(tex==LOG?.629f:1.f)*a.fire;
                float scorching=smooth(.19f,6.113f,fire);
                float pulse=.787f+.362f*noise(.371f*p.x+.763f*a.t,.328f*p.z+.63f*p.y);
                col+=V(.977f,.042f+.124f*scorching,.0027f+.014f*sq(scorching))*(fire*pulse);
            }else col+=m.al*m.heat;
        }
        if(meal(a.shot)&&!evening(a.shot)){
            float d=smooth(-13,-60,p.z);
            V dust=V(.049f,.031f,.016f);
            col=col*(1-.087f*d)+dust*(d*(.207f+.797f*fall(p.x+41.22f,21.28f)));
        }
        if(outside)col+=outside->bounce(p,n,tex,m.al);
        if(a.shot==BLAST&&p.z< -23){
            float dark=smooth(80.397f,81.341f,float(a.t)-.0039f*(p.x+21));
            col*=1-dark*smooth(-23.f,-42.f,p.z)*.928f;
        }
        return limit(tone(col*a.gain),11.9f);
    }
};
inline void exposeLight(Image&b,const Lens&c,const Scene&s,const Lamps&l,const fallout::Current*flow=nullptr){
    for(int y=0,i=0;y<b.h;y++)for(int x=0;x<b.w;x++,i++){
        V ray=c.ray(x,y);
        if(b.id[i]<0){b.l[i]=l.sky(ray);continue;}
        const Face&f=s.faces[b.id[i]];const Group&g=s.groups[f.part];
        float z=1/b.z[i],size=z/c.f;
        V p=c.eye+ray*z,u=g.f.local(p),v=-norm(ray);
        Skin d;
        if(f.dough>=0)d=dough(f,u,g,s.loaves[g.object],size);
        else d=material(f.m,u,shadingNormal(f,p),g.f,size);
        if(dot(d.n,v)<0)d.n=-d.n;
        if(flow)fallout::deposit(d,*flow,l.a,p,u,size,f.m.tex);
        float ao=obstruction(b,x,y,b.z[i],size);
        b.l[i]=l.radiance(d,p,v,f.m.tex,ao);
    }
}
}
