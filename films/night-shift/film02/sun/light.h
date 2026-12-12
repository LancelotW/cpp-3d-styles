#pragma once
// Matching the hotel's 1964 negative. The lift's two practicals, the
// original Venetian cast and the cabinet bounce come from tessera.
// Hour supplies moving shutters, evening skylight and the working lamp.
#include "timeofday.h"
#include "surfaces.h"
#include "signage.h"
#include "../tessera/bounce.h"
#include "continuity.h"
namespace solaire {
inline V skyColour(V d){
    float q=step(-.076f,.326f,d.y),halo=sat(dot(d,sun));
    float wisp=noise(d.x*13.8f,d.y*36.0f+.28f*noise(d.x*9,d.y*3.7f));
    V sky=mix(V(1.38,1.496,1.39),V(.167,.47,.868),q);
    return sky+V(.47,.343,.215)*pow4(pow4(halo))+V(.23,.21,.17)*step(.55f,.84f,wisp);
}
inline V roomReflection(V p,V r,float rough){
    if(p.z<-.12f)return mix(V(.16,.134,.088),V(1.1,1.62,1.69),step(-.13f,.4f,r.y));
    float v=r.y,fuzz=.016f+rough*rough*.43f;
    V c=mix(V(.13,.18,.156),V(.23,.139,.068),step(-fuzz,fuzz,v));
    if(p.z>8.99f){
        c=mix(V(.077,.14,.115),V(.345,.17,.07),step(-fuzz,fuzz,v));
        c+=V(2.3,1.72,1.04)*step(.68f-fuzz,.72f+fuzz,v);
        float u=abs(r.x)+.098f*r.y;
        c+=V(.93,.685,.377)*step(.08f+fuzz,.013f,abs(u-.81f));
        return c;
    }
    if(r.z<-.025f){
        float d=-p.z/r.z;float x=p.x+r.x*d,y=p.y+r.y*d;
        float edge=min(5.82f-abs(x),min(y,3.79f-y)),f=.021f+fuzz*d;
        if(edge>-f){
            float post=min(abs(abs(x)-1.73f),min(abs(abs(x)-3.48f),abs(x)));
            float bar=min(post,abs(y-2.85f)-.074f);
            float g=step(-f,f,edge)*(.16f+.84f*step(.01f-f,.062f+f,bar));
            float k=noise(x*.74f,y*1.30f);
            V light=mix(V(1.03,.85,.57),V(1.15,1.52,1.57),step(.83f,2.77f,y));
            c=mix(c,light*(.61f+1.16f*k),g);
        }
    }
    c+=V(.41,.355,.27)*step(.22f,.51f,r.y);
    float stripe=step(.051f+fuzz,.004f,abs(r.y-.384f+.099f*r.x));
    c+=V(1.0,.72,.41)*stripe*(.21f+.60f*step(-.67f,.24f,r.z));
    return c;
}
inline float sunSpec(float r,float refl){
    // Normalized lobe with a soft shoulder for brushed nickel.
    float a=.006f+.64f*r*r,b=a+(1-refl);
    return min(8.f,.086f*a/(b*b));
}
struct Lighting{
    const Scene&s;const Stage&a;const Hour&hour;const Ground&ground;const Venetian&tile;
    const Frame*floor=nullptr,*glazing=nullptr,*liftReflection=nullptr;
    const Arcade* arcade=nullptr;
    // The mottling travels with the source leaf, down to the smaller
    // traces of mildew in the dry ochre patches between the main veins.
    lamplight::Piece leafMark=lamplight::passenger(lamplight::beat(a.t));
    V pin=october::horiz(leafMark.yaw),across=october::side(leafMark.yaw);
    void vellum(Coat& c,V p,float footprint)const{
        V d=p-leafMark.p;
        if(dot(d,d)>.0181f)return;
        float u=dot(d,across)/tessera::redSize,v=dot(d,pin)/tessera::redSize;
        float broad=noise(4.28f*u,3.84f*v),mottle=noise(17.94f*u+v*1.86f,21.34f*v);
        float pore=noise(82.7f*u,91.3f*v);
        float dry=step(.54f,.961f,.35f*broad+.49f*mottle+.16f*pore);
        float rust=step(.75f,.899f,.62f*pore+.38f*mottle)*step(.48f,.77f,broad);
        float fade=step(.001f,.00021f,footprint);
        c.al*=1+fade*(-.262f+.219f*broad+.108f*mottle+.097f*pore);
        c.al=mix(c.al,paint(0xed8721),.19f*dry*fade);
        c.al=mix(c.al,paint(0x721f13),.774f*rust*fade);
        // A very fine translucent mesh exists only in the insert. Warp
        // it with the grain rather than holding it on the camera gate.
        float x=u*66.f+1.10f*mottle+.52f*broad,y=v*55.f-.74f*mottle;
        int i=floori(x),k=floori(y);
        float first=10,second=10;
        for(int j=k-1;j<=k+1;j++)for(int m=i-1;m<=i+1;m++){
            float dx=x-m-.10f-.80f*hash(m,j,12354),dy=y-j-.10f-.80f*hash(m,j,426373);
            float d0=dx*dx+dy*dy;
            second=min(second,max(first,d0));first=min(first,d0);
        }
        float membrane=step(.126f,.019f,second-first);
        c.al*=1+.077f*fade*(membrane-.194f);
        c.al.y+=fade*(.004f+.009f*dry)*membrane;
        c.rough+=.136f*dry;
    }

    V practical(V p,V n,V r,float rough,V&spec)const{
        V c{};
        auto bulb=[&](V l,V col,float range,float hot){
            V d=l-p;float d2=dot(d,d);
            if(d2>=range*range)return;
            d=d/std::sqrt(d2+.0001f);
            float w=sq(1-d2/(range*range))/(hot+d2);
            float k=max(0.f,dot(d,n)),q=sat(dot(r,d));
            c+=col*((.054f+.946f*k)*w);spec+=col*(w*sunSpec(rough,q));
        };
        if(p.z>8.97f&&abs(p.x)<1.18f){
            bulb({-.55,2.24,9.72},V(1.29,.936,.57),3.4f,.66f);
            bulb({.38,2.22,10.72},V(1.06,.785,.45),3.1f,.51f);
            bulb({.94,1.8,9.74},V(.48,.32,.141),2.74f,.61f);
        }else{
            if(p.z>5.8f){
                bulb({p.x<0?-1.55:1.55,1.78,8.62},V(.737,.435,.18),3.20f,.245f);
                bulb({0,3.4,7.54},V(1.173,.91,.565),3.87f,.36f);
            }
            if(p.x<-1.64f){
                bulb({-3.85,1.66,tessera::axis-1.076},V(.89,.529,.230),2.63f,.17f);
                bulb({-3.85,1.66,tessera::axis+1.076},V(.89,.529,.230),2.63f,.17f);
                if(p.x<-2.34f)bulb({-4.82,1.97,tessera::axis+(p.z>tessera::axis?3.38f:-3.38f)},
                       V(.749,.499,.221),2.66f,.391f);
            }
            if(p.x>1.94f)bulb({4.06,1.91,2.2},V(1.12,.712,.321),2.91f,.20f);
        }
        if(a.light>0&&p.y<1.21f){
            V d=p-a.signal;
            float ds=dot(d,d);
            if(ds<1.69f){
                float cone=step(.62f,.91f,dot(d,a.signalAxis)/sqrtf(max(.00001f,ds)));
                float output=.0026f+.052f*cone*step(.035f,.185f,sqrtf(ds));
                bulb(a.signal,V(1,.335,.044)*(output*a.light),1.30f,.014f);
            }
        }
        return c;
    }
    V surface(const Mat&m,V p,V n,V e,float ao,float px,float j,float fx,float fy,View mode)const{
        float coverage=0,bevel=1;
        Mat mat=m.texture>=100?labelLook(m,p,n,coverage,bevel,px):m;
        Coat coat(mat);
        bool interior=p.z>=-.085f,car=p.z>8.97f&&abs(p.x)<1.18f,stone=m.texture==FLOOR;
        bool leaf=m.texture==LEAF||m.texture==FOLIAGE;
        V sun=hour.key;float nl=dot(n,sun),nv=sat(dot(n,e));
        float swept=0,contact=1;
        V refl=n*(2*nv)-e;
        if(stone){
            swept=ground.sample(ground.polish,p);contact=ground.sample(ground.contact,p);
            terrazzo(coat,tile,p,px/(.31f+.72f*nv),swept);
        }else finish(coat,mat,p,n,j);
        if(m.texture==LEAF&&a.shot==lamplight::car&&mode==DIRECT)vellum(coat,p,px);
        if(m.texture>=100){
            auto ink=signs[m.texture-100].ink;
            coat.al=mix(coat.al,paint(ink.hex),coverage)*bevel;
            coat.rough=lerp(coat.rough,ink.rough,coverage);
            coat.metal=lerp(coat.metal,ink.metal,coverage);
            mat.emit=lerp(mat.emit,ink.emit,coverage);
        }
        float direct=(nl>-.005f||leaf)?hour.sundial.visibility(p,nl):0;
        float outside=step(.76f,-.25f,p.z),skylight=sat(.5f+.5f*n.y);
        if(car)direct=0;
        float fromPark=step(8.95f,-.46f,p.z);
        V ambient=mix(V(.143,.109,.082),V(.256,.395,.441),fromPark)*(.58f+.43f*skylight);
        ambient+=V(.119,.079,.037)*(.44f+.56f*sat(n.y));
        ambient+=V(.15,.138,.102)*fromPark*sat(-n.z);
        ambient=mix(ambient,mix(V(.27,.216,.125),V(.49,.622,.736),skylight),outside);
        if(car)ambient=V(.267,.185,.117)*(.75f+.36f*skylight);
        if(interior)ambient*=.83f+.17f*step(0,.17f,p.y);
        if(interior&&p.y<.172f&&!stone&&!leaf)ambient*=.64f+.36f*step(.002f,.092f,p.y);
        V spec{};
        ambient*=hour.fill;
        if(interior)ambient+=practical(p,n,refl,coat.rough,spec)*(1.f-.742f*hour.night);
        float transmit=leaf?.64f*max(0.f,-nl)+.20f:0;
        V gold=hour.sunColour*direct;
        float lambert=sat(nl+.028f);
        V diff=ambient*ao*contact+gold*((lambert+transmit)*(.60f+.40f*ao)*(.23f+.77f*contact));
        if(arcade&&a.shot<=lamplight::trial&&p.x<5.81f&&p.z>1.34f&&p.z<8.95f&&p.y<3.85f){
            float l=dot(n,sideLight);
            if(l>-.03f){
                float vis=arcade->transmission(p,l);
                if(vis>.0001f){
                    V light=V(1.395,.976,.501)*vis;
                    diff+=light*(sat(l+.064f)*(.60f+.4f*ao)*(.18f+.82f*contact));
                    spec+=light*sunSpec(coat.rough,sat(dot(refl,sideLight)));
                }
            }
        }
        if(leaf)diff+=V(.157,.117,.069)*(.6f+.4f*sat(nl))*hour.fill;
        if(hour.night>.1f&&!stone)diff+=hour.edge*(.94f*hour.night*sq(sat(.71f*abs(n.x)-.63f*n.z)));
        if(leaf&&a.shot==lamplight::landing&&p.y>.036f&&p.x>.86f&&p.z>2.93f&&p.z<6){
            // Thin, back-lit lamina in front of the dark key rack.
            diff+=V(.52,.151,.065)*step(.22f,.61f,p.y)*(.666f+.334f*sat(-nl));
        }
        if(leaf&&p.z>8.39f&&abs(p.x)<.614f){
            float pool=step(8.33f,8.71f,p.z)*step(9.74f,9.21f,p.z);
            diff+=V(.657,.57,.35)*pool*(.52f+.48f*sat(nv));
        }
        float rough=coat.rough;
        float power=pow5(1-nv);
        V rs=mix(V(.039,.040,.044),coat.al*1.15f,coat.metal);
        V fr=mix(rs,white,power*(.91f-.67f*rough));
        if(!stone){
            if(rough<.72f||coat.metal>.1f)spec+=roomReflection(p,refl,rough)*(.77f-.47f*rough)*hour.returnLight;
        }else if(floor&&mode==DIRECT){
            float blur=rough*rough*(1+.68f*(1-nv)),k=floor->w;
            float dy=(noise(p.x*10.45f,p.z*11.2f)-.5f)*k*.0018f*(1.20f-swept);
            float dx=(noise(p.x*14.0f,p.z*9.6f)-.5f)*k*.0015f*(1.14f-swept);
            float x=fx*floor->w+dx-.5f,y=fy*floor->h+dy-.5f;
            float d=k*.013f*blur;
            V reflection=floor->pixel(x,y)*.28f;
            reflection+=(floor->pixel(x+d,y-.4f*d)+floor->pixel(x-d,y+.4f*d)+
                         floor->pixel(x+.44f*d,y+1.55f*d)+floor->pixel(x-.44f*d,y-1.55f*d))*.18f;
            float gloss=.38f+.468f*swept+.15f*step(.98f,.14f,nv);
            spec+=reflection*gloss;
            fr=mix(fr,V(.27,.26,.24),.117f+.322f*swept);
        }else spec+=V(.16,.17,.13)*hour.returnLight;
        if(nl>0)spec+=gold*sunSpec(rough,sat(dot(refl,sun)));
        spec*=fr*(.17f+.83f*ao)*(.17f+.83f*contact);
        if(mat.emit>2.2f&&mat.hex==0xFFDF9E){
            mat.emit*=.29f+.84f*sq(nv);
            diff*=.39f;
        }
        V c=coat.al*(diff*(1-.83f*coat.metal)+white*mat.emit)+spec;
        if(interior&&p.y<.702f){
            float beam=hour.pool(a,p,n);V d=norm(a.signal-p);
            float brdf=max(0.f,dot(d,n));
            bool metal=m.texture==lamplight::champleve;
            if(metal||m.texture==lamplight::vitrail){
                float chip=noise(p.x*227.f+p.z*45.f,p.z*161.f);
                float brush=noise(p.x*841.f,p.z*56.1f)*.45f+.55f*chip;
                if(!metal)c*=.53f;
                else {
                    V v=p-lamplight::stamp;
                    float axis=dot(norm(v),d);
                    float rake=.16f+.84f*step(-.64f,.72f,-axis);
                    c=c*(.084f+.106f*brush)+V(.007f,.014f,.011f);
                    V gilting=coat.al*V(1.86f,1.27f,.74f);
                    c+=gilting*(beam*(.586f+.616f*brush)*(.741f+hour.glint*(.867f+1.54f*rake)));
                    c+=V(1,.664,.174)*beam*pow4(rake)*hour.glint*.848f;
                }
            }
            if(beam>0){
                V lamp(1.f,.503f,.148f);
                c+=coat.al*lamp*(beam*(.149f+.98f*brdf)*(metal?.19f:1.f));
                c+=lamp*fr*(beam*sunSpec(rough,dot(refl,d))*.9f);
                if(leaf)c+=coat.al*V(.781f,.299f,.054f)*(beam*.57f);
            }
        }
        if(m.texture==LIFT_BRASS){
            float k=noise(p.x*12.6f,p.y*.887f),fine=noise(p.x*357.f,p.y*10.3f);
            c*=.865f+.155f*k+.132f*fine;
            c+=V(.075,.047,.019)*(.41f+.56f*k);
            if(liftReflection&&mode==DIRECT){
                float x=fx*liftReflection->w,y=fy*liftReflection->h;
                V b=liftReflection->pixel(x,y);
                c=c*.74f+b*V(.405,.343,.238)+V(.040,.029,.016);
            }
        }
        if(!interior){
            float haze=step(-1.53f,-36.f,p.z);
            c=mix(c,V(.92,.922,.805),.205f*haze);
        }
        return c;
    }
    V behindGlass(V c,V ray,V eye,float z,float fx,float fy,View mode)const{
        if(ray.z>=-.0001f||eye.z<.10f||eye.z+ray.z*z>=-.016f)return c;
        V p=eye+ray*(-eye.z/ray.z);
        float x=abs(p.x),y=p.y;
        if(y<.035f||y>3.78f||x>5.86f)return c;
        int panes=(x>=1.726f||y>=2.752f)+(x>=1.67f*a.door&&x<=1.695f+1.67f*a.door&&y<2.719f);
        if(!panes)return c;
        V mirror=glazing&&mode==DIRECT?glazing->pixel(fx*glazing->w-.5f,fy*glazing->h-.5f):V(.21,.173,.114);
        float glassX=p.x-(p.x>0?1:-1)*1.67f*a.door;
        float soil=noise(glassX*8.f,p.y*.94f);
        float streak=noise(glassX*48.f,p.y*2.76f);
        float weight=.082f+.411f*pow5(1+norm(ray).z)+.018f*streak;
        V v=V(.921,.976,.949);
        for(int i=0;i<panes;i++)c=mix(c*v,mirror,weight)+V(.013,.020,.015)*(.22f+soil);
        return c;
    }
    void light(Frame&b,const Lens&l,View mode){
        for(int y=0,i=0;y<b.h;y++)for(int x=0;x<b.w;x++,i++){
            auto ray=l.pixelRay(x,y);
            float fx=(x+.5f)/b.w,fy=(y+.5f)/b.h;
            float inv=b.inv[i],z=b.id[i]<0?1000.f:1/inv;
            V p=l.eye+ray*z,c;
            if(b.id[i]<0)c=skyColour(norm(ray));
            else {
                const auto&t=s.faces[b.id[i]];
                V n=adjustedNormal(t,p,ray);
                float ao=1;
                if(mode==DIRECT&&p.z>-12.f&&t.m.emit<1.5f)ao=occlusion(b,l,ray,n,x,y,z);
                c=surface(t.m,p,n,-norm(ray),ao,z/l.f,hash(x,y),fx,fy,mode);
            }
            if(mode!=DOOR_VIEW)c=behindGlass(c,ray,l.eye,z,fx,fy,mode);
            b.rgb[i]=c;
        }
    }
};
}
