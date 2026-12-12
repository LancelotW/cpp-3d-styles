#pragma once
#include "dance.h"
#include "enamel.h"
#include "vibrissa.h"
#include "../shore/hermit_abdomen.h"
#include "../shore/hermit_claw.h"
#include "../shore/hermit_face.h"

namespace coenobita {
// The old walk had free space behind each knee. A house that drags on
// its last turn takes up that space. Brace the load against the haunch
// and splay each dactyl around the flared lip before solving the knee.
struct Resident:Animal {
    using Animal::Animal;
    V face(float x,float y,float z)const{
        // As the shield disappears into the new room, the outside rear
        // leg folds forward at the socket, the last joint past the rim.
        if(x>0&&z<-.1f&&c.id>0){
            float h=tenants::pulse(S,tenants::grasp(c.id)-.014f,tenants::finish[c.id]-.046f,
                                    tenants::finish[c.id]+.121f,tenants::finish[c.id]+.37f);
            z+=(c.id==3?.081f:.047f)*h;
        }
        return Animal::face(x,y,z);
    }
    V clear(V p,float margin)const{
        if(!c.id)return p;
        float h=tenants::join(c.id,S);
        float engage=1.f-tenants::pulse(h,.123f,.356f,.624f,.881f);
        float span=(c.home>=1?tenants::size[c.home]:D)/D;
        V axis=localDir(facing(c.aperture.yaw));
        float d=margin*span-dot(p-A,E);
        float advance=.5f*(d+sqrtf(d*d+.000061f));
        return p+axis*(engage*advance/max(.66f,dot(axis,E)));
    }
    V foot(int side,int pair,float&lift){
        V q=Animal::foot(side,pair,lift);
        if(!c.id&&!pair&&S>23.354f&&S<24.43f){
            auto s=honey::rest();
            float h=side<0?tenants::pulse(S,23.367f,23.566f,23.973f,24.424f):
                           tenants::pulse(S,23.527f,23.756f,23.989f,24.31f);
            V p=s.to(world(q));
            p.x-=h*(side<0?.249f:.061f);p.y+=h*(side<0?.581f:.711f);
            // Lead with the tip, then fold the leg inside the rolled edge.
            if(side<0)p.z+=.078f*tenants::pulse(S,23.328f,23.396f,23.452f,23.641f);
            q=to(s.at(p));
        }
        if(c.id&&side<0){
            float w=tenants::pulse(S,tenants::grasp(c.id)-.08f,tenants::finish[c.id]+.041f,
                                     tenants::finish[c.id]+.281f,tenants::finish[c.id]+.567f);
            q.x+=w*(pair?.048f:.102f);q.z-=w*(pair?.004f:.041f);
        }
        if(c.id&&side>0&&!pair){
            float h=tenants::join(c.id,S);
            float w=tenants::pulse(h,.027f,.206f,.336f,.499f);
            q.x-=w*.072f;q.z-=w*.079f;
        }
        if(pair){
            float wrap=c.home==4?(c.id==3?.269f:.227f):c.home==2?.229f:.189f;
            q=clear(q,side>0?wrap:.082f);
        }else if(side>0&&c.home==2)q=clear(q,.281f);
        // A plant owns a point on the real bed even when the haunch
        // swings round, or sand has been displaced since the last step.
        if((c.id||S<23.341f||S>26.51f)&&legs>.742f){
            V p=world(q);
            p.y=ground(p.x,p.z)+D*(lift*(pair?.064f:.081f)-.0032f);
            q=to(p);
        }
        return q;
    }
    V bend(V a,V b,V pole,float u,float v)const{
        bool rear=pole.z<0;
        if(rear&&!cap&&pole.x>0)pole.z=.267f;
        V knee=coenobita::bend(a,b,pole,u,v);
        if(cap||(!rear&&(pole.x<0||c.home!=2)))return knee;
        float margin=c.home==4?(c.id==3?.309f:.281f):c.home==2?.292f:.244f;
        return clear(knee,pole.x>0?margin:.109f);
    }
    // The soft abdominal coil compresses around the columella. Its tail
    // cannot keep the diameter it has in open air while passing the rim.
    void trunk(){
        size_t begin=g.faces.size();
        Animal::trunk();
        auto fit=[&](const ShellPose&shell,float engage){
            if(engage<=.0001f)return;
            V R=shell.r(),U=shell.u(),F=shell.f();
            float d=shell.D,inv=1/d;
            auto contract=[&](PN& vertex){
                V delta=(vertex.p-shell.p)*inv;
                float z=dot(delta,F);
                if(z>(cap?.01f:.213f))return;
                float x=dot(delta,R),y=dot(delta,U);
                float r2=x*x+y*y;
                if(cap){
                    if(z<-.332f)vertex.p+=F*((-.332f-z)*d*engage);
                    if(r2<.177f)return;
                }else if(r2<.027f||r2>.336f)return;
                float radius=sqrtf(r2);
                float bore=cap?.429f:(shell.id==5?.210f:.187f);
                float soft=radius-bore;
                float squeeze=.5f*(soft+sqrtf(soft*soft+.000118f));
                float f=cap?ss(.01f,-.096f,z):ss(.213f,.104f,z)*ss(.564f,.381f,radius);
                vertex.p-=(R*x+U*y)*(engage*f*d*squeeze/radius);
            };
            for(size_t i=begin;i<g.faces.size();i++){
                auto&face=g.faces[i];
                contract(face.a);contract(face.b);contract(face.c);
            }
        };
        if(cap){
            if(S>30.26f&&S<31.87f)fit(block(S).shells[0],1.f);
            return;
        }
        float h=tenants::join(c.id,S);
        if(h>.482f&&h<.546f)return;
        auto owner=block(S).shells;
        if(h<.5f)fit(owner[c.id],ss(.482f,.403f,h));
        if(h>.5f)fit(owner[c.id+1],ss(.546f,.701f,h));
    }
    void chela(int side){
        size_t first=g.faces.size();
        Animal::chela(side);
        if(c.id==0&&side>0&&S>23.49f&&S<23.96f){
            auto s=honey::rest();
            float lift=tenants::pulse(S,23.49f,23.643f,23.686f,23.96f);
            V slide=(s.u()*.035f-s.r()*.007f)*lift;
            auto freeTip=[&](PN& q){q.p+=slide*ss(.104f,.237f,-s.to(q.p).y/s.D);};
            for(size_t k=first;k<g.faces.size();++k){
                auto& q=g.faces[k];freeTip(q.a);freeTip(q.b);freeTip(q.c);
            }
        }
        tenants::pinch(g,c,side,first);
    }
    void antenna(int side){
        size_t first=g.faces.size();
        Animal::antenna(side);
        tenants::feel(g,c,code,first);
    }
    void walkLeg(int side,int pair);
    void draw();
};
}
// Reuse the original muscles, scales and bristles with these joint solvers.
#define Animal Resident
#include "../shore/hermit.h"
#undef Animal
