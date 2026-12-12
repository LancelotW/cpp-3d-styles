#pragma once
#include "porcelain.h"
#include "spray.h"
#include "plumes.h"
#include "bodies.h"
#include "surfacing.h"
#include "shafts.h"

namespace water::pool {
struct Tank {
    Cue c{};
    Daylight day;
    Entry entry;
    FreeSurface interface;
    Bodies bodies;
    Beads beads;
    WakeShadow shadow;
    Shafts shafts;
    float invF=1.f,lastRange=1.e8f;
    void setup(const Cue& frame) {
        c=frame;invF=1.f/std::max(1.f,c.focal);
        entry.set(c);day.ready=false;shafts.ready=false;lastRange=1.e8f;
        interface.ready=false;
        bool recital=c.shot==SWAN&&entry.age>=-.061f;
        if(c.shot==TWO||c.shot==AIR||recital||(c.shot==PIKE&&entry.age>=0.f))day.prepare(c);
        shadow.read(entry);
        bodies.read(c,entry.age);
        beads.make(c,entry);
        if(c.shot==SWAN||c.shot==PIKE)Spout{}.single(beads,entry,day);
        if(c.shot==TWO)Spout{}.throwBoth(beads,entry,day);
        if(c.shot==AIR)Surfacing{beads,entry.impact,{beads,day,entry.impact}}.rise();
        if(c.shot==FOAM||(beads.trail.present&&entry.impact.active))Entrained{beads,entry.impact}.run();
        if(c.shot==TWO||c.shot==AIR||recital)interface.mesh(c,day,entry,beads.rain);
        beads.index();
        if(c.shot==LIDO||c.shot==READY||c.shot==RUN||c.shot==BAND||c.shot==GAIT||
           c.shot==TOES||c.shot==DROP||c.shot==TANDEM||c.shot==SWAN||c.shot==PIKE||c.shot==PLAN||c.shot==DEEP){
            if(dot(c.forward,V(10.f,-.6f,6.10f)-c.eye)>-.82f)railings();
        }
    }
    inline C decorate(V p,V n,C rgb) {
        if(p.y>=.001f||!inside(p))return rgb;
        if(!day.ready)day.prepare(c);
        return receive(p,n,rgb);
    }
    inline C receive(V p,V n,C rgb)const{
        float a=day.flux(p)-1.f;
        float w=std::max(0.f,dot(n,sun));
        float focus=1.f+(.107f+.67f*w)*a/(1.f+.40f*fabsf(a));
        V lower=extinction({.045f,.015f,.004f},-p.y);
        if(c.eye.y<0.f){
            // The pale floor reflects sunlight back under brows and
            // shoulders. The moving focus is much softer on this return.
            float lift=clip(.58f+.32f*n.x-.47f*n.y);
            float light=lift*(.85f+.179f*a/(1.f+.44f*fabsf(a)));
            rgb+=rgb*C{.281f,.196f,.135f}*light;
        }
        return (rgb+V(.0011f,.0105f,.0113f)*(1.f-.68f*n.y))*lower*(focus*beads.gas.shade(p));
    }
    inline C pass(C radiance,float dist,bool person,bool deep,float light=1.f) const {
        V k=person?V(.118f,.046f,.032f):
                     deep?V(.291f,.113f,.077f):V(.268f,.063f,.036f);
        V trans=extinction(k,dist);
        C volume=(deep?C(.002f,.042f,.131f):C(.006f,.138f,.214f))*light;
        return radiance*trans+volume*(C{1,1,1}-trans);
    }
    inline C down(V p,V r,float before,float pixel,bool deep,float& path) const {
        Hit hit=masonry(p,r);
        path=hit.t;
        V q=p+r*hit.t;
        if(bodies.ready){
            C fabric;V normal;
            float t=path;
            if(bodies.trace(p,r,before,t,normal,fabric)){
                path=t;
                return pass(receive(p+r*t,normal,fabric),t+before,true,deep);
            }
        }else if(entry.age>=0){
            float t=entry.find(p,r);
            if(t>.001f&&t<hit.t){
                C colour=stage::submerged(p+r*t,C{-1,-1,-1});
                if(colour.x>=0){path=t;return pass(colour,t+before,true,deep);}
            }
        }
        // The lower half of the ladder is also reflected in the
        // underside of the water when the swimmer turns for the exit.
        if((q.x>9.36f||p.x>9.36f) && q.z>5.95f && r.z>.001f){
            float t=(6.10f-p.z)/r.z;
            V at=p+r*t;
            if(t>0.f&&t<hit.t&&fabsf(at.x-10.f)<.58f&&at.y> -1.31f){
                C colour=stage::submerged(at,C{-1,-1,-1});
                if(colour.x>=0){path=t;return pass(colour,t+before,false,deep);}
            }
        }
        float sample=(pixel+hit.t*invF)*(1.f+.40f/std::max(.205f,-dot(r,hit.n)));
        C bed=porcelain(day,q,r,hit,sample,shadow.at(q)*beads.gas.shade(q));
        return pass(bed,hit.t+before,false,deep);
    }
    inline C above(V eye,V ray,C scene,float limit) {
        float distance=0;V p,g;float footprint;
        if(interface.ready){
            if(!interface.hit(ray,distance,g)||distance>limit)return scene;
            p=eye+ray*distance;
            footprint=invF*distance/sqrtf(std::max(.052f,-ray.y));
            lastRange=distance;
        }else{
            if(ray.y>=-.00001f||eye.y>limit*-ray.y+.046f)return scene;
            distance=-eye.y/ray.y;
            p=eye+ray*distance;
            if(!inside(p))return scene;
            if(!day.ready)day.prepare(c);
            footprint=invF*distance/sqrtf(std::max(.052f,-ray.y));
            g=day.sample(p.x,p.z,footprint)+entry.packet(p);
            float delta=std::clamp(g.z/std::min(.49f*ray.y,ray.y-ray.x*g.x-ray.z*g.y),-.135f,.135f);
            if(distance+delta>limit)return scene;
            if(fabsf(delta)>.0013f){
                p+=ray*delta;
                if(!inside(p))return scene;
                g=day.sample(p.x,p.z,footprint)+entry.packet(p);
            }
        }
        V n=unit(V{-g.x,1.f,-g.y});
        float mu=std::max(.001f,-dot(n,ray));
        float ct=sqrtf(1.f-rior*rior*(1.f-mu*mu));
        V refract=ray*rior+n*(rior*mu-ct);
        float path;
        C body=down(p,refract,0,footprint,false,path);
        if(beads.trail.present)body=beads.trail.transmit(p,refract,path,body);
        V r=ray+n*(2.f*mu);
        if(r.y<.006f)r=unit(V(r.x,.006f+r.y*-.37f,r.z));
        // Anchor the image of close masonry at the waterline. Distant
        // reflections follow a facet through a much larger angle.
        V flat{ray.x,-ray.y,ray.z};
        float parallax=lerp(.456f,.96f,ramp(.15f,.63f,-ray.y));
        C sky;V face;float span=4.87f;
        if(c.shot!=AIR||!bodies.ready||!bodies.trace(p,r,distance,span,face,sky))
            sky=stage::sampleMirror(p,unit(mix(flat,r,parallax)));
        sky=beads.sheets.glint(p,unit(mix(flat,r,.767f)),sky);
        float f=fresnel(mu,ct,rior);
        C colour=mix(body,sky,f);
        float facing=dot(r,sunlight);
        if(facing>.958f) {
            float spread=.0101f+.0154f*ramp(.004f,.088f,footprint);
            float b=(1.f-facing)/(2.f*spread*spread);
            if(b<8.f) {
                float sparkle=std::min(10.f,.00105f/(spread*spread)*expf(-b))*through(p);
                colour+=C{1,.951f,.804f}*sparkle;
            }
        }
        float bubbles=entry.air(p,footprint);
        if(bubbles>0)colour=mix(colour,C{.874f,1.045f,1.036f}*(.52f+.48f*through(p)*beads.gas.shade(p)),bubbles);
        return colour;
    }
    inline C below(V eye,V ray,C scene,float limit) {
        if(!day.ready)day.prepare(c);
        Hit hit=masonry(eye,ray);
        float surface=ray.y>.00001f?-eye.y/ray.y:1.e8f;
        lastRange=std::min(limit,std::min(surface,hit.t));
        if(limit<std::min(surface,hit.t)) {
            bool swimmer=eye.z+ray.z*limit<5.95f;
            return pass(scene,limit,swimmer,true);
        }
        if(surface>hit.t) {
            V q=eye+ray*hit.t;
            float px=invF*hit.t/std::max(.24f,-dot(ray,hit.n));
            return pass(porcelain(day,q,ray,hit,px,shadow.at(q)*beads.gas.shade(q)),hit.t,false,true);
        }
        V p=eye+ray*surface;
        float foot=surface*invF/sqrtf(std::max(.04f,ray.y));
        V g=day.sample(p.x,p.z,foot)+entry.packet(p);
        V n=unit(V{-g.x,1,-g.y});
        float mu=std::max(.001f,dot(n,ray));
        float k=1.f-ior*ior*(1.f-mu*mu);
        V reflection=ray-n*(2*mu);
        // A grazing ray reflected upwards by one crest meets the next
        // crest immediately. Keep its return inside the basin.
        if(reflection.y>-.002f)reflection=unit(V{reflection.x,-.002f-.4f*(reflection.y+.002f),reflection.z});
        float path;
        C internal=down(p,reflection,surface,foot,true,path);
        C sky=internal;
        if(k>0) {
            float ct=sqrtf(k);
            V view=ray*ior+n*(ct-ior*mu);
            C beyond=stage::sampleMirror(p,view);
            float s=dot(view,sunlight);
            if(s>.954f)beyond+=V(3.34f,3.13f,2.54f)*expf(-455.f*(1.f-s));
            sky=mix(pass(beyond,surface,false,true),internal,fresnel(mu,ct,ior));
        }
        return mix(sky,pass({.86f,1.03f,1.02f},surface,false,true),entry.air(p,foot));
    }
};
inline Tank tank;
} // namespace water::pool
namespace water {
inline void draw(const stage::Cue& c) {pool::tank.setup(c);}
inline stage::C wet(stage::V p,stage::V n,stage::C source){return pool::tank.decorate(p,n,source);}
inline stage::C pixel(stage::V eye,stage::V ray,stage::C scene,float distance){
    auto& f=pool::tank;
    // The camera already has the surface, deck and swimmer distances.
    // Airborne drops may occupy a nearer plane than all three.
    if(eye.y>=0.f)f.lastRange=1.e8f;
    stage::C part=eye.y<0?f.below(eye,ray,scene,distance):f.above(eye,ray,scene,distance);
    if(eye.y<0.f) {
        if(!f.shafts.ready)f.shafts.prepare(f.c,f.day);
        float s=f.shafts.light(f.c,ray,f.lastRange);
        float a=(1.f-expf(-.117f*f.lastRange))*pool::ramp(.25f,1.12f,s);
        part+=stage::C{.024f,.153f,.191f}*a;
    }
    if(f.beads.active)part=f.beads.composite(ray,part,std::min(f.lastRange,distance),f.lastRange);
    return part;
}
// Called immediately after pixel, before the next sample on this one-thread camera.
inline float focus(stage::V ray,float currentInverseCameraDepth){
    const auto& tank=pool::tank;
    if(tank.lastRange>1.e7f)return currentInverseCameraDepth;
    float depth=tank.lastRange*stage::dot(ray,tank.c.forward);
    return std::max(currentInverseCameraDepth,1.f/std::max(.055f,depth));
}
} // namespace water
