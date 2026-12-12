#pragma once
#include "moisture.h"
namespace milo {
// Moisture lives in the coordinates of the face. The thumb-sized panel
// of the film taken up by the temple needs a little family of highlights
// and a track that catches up to the bead after it has begun to move.
struct SaltWater {
    const Bust& b;const Acting& a;const Basis& q;const Bench& g;
    SaltWater(const Bust&x):b(x),a(b.a),q(b.q),g(b.w.face){}
    using Surface=DampSpot;
    Surface contact(float az,float y)const{
        V p=b.contour(az,y);
        V h=safe(b.contour(az+.004f,y)-b.contour(az-.004f,y));
        V v=safe(b.contour(az,y+.41f)-b.contour(az,y-.41f));
        V n=safe(cross(v,h),q.f);
        if(dot(n,p-q.o)<0)n=-n;
        float x=b.section(y).w*sinf(az)+b.asym(y);
        return {p,h,project(v,h),n,b.dye(x,y,cosf(az))};
    }
    void pearl(float az,float y,float radius,float pull,float skew,float clarity=1.f,bool hero=false)const{
        if(radius>.000175f)Moisture{g,b.w.c.eye}.place(contact(az,y),radius,pull,skew,clarity,hero);
    }
    void freckle()const{
        if(g.quality<2)return;
        Chisel ch(754+b.who*183);
        int n=g.count(b.who==2?92:59);
        for(int j=0;j<n;j++){
            float x=ch(-67,68),d=abs(x),y=ch(-31.f,-44.f)-d*.081f;
            if(d<17)y+=11.81f;
            float w=ch(.16f,.73f);if(j%13==0)w*=1.43f;
            float dy=w*ch(.62f,1.12f),tilt=ch(-.57f,.49f);
            float patina=ch(.13f,.37f)*(j%13==0?1.23f:1);
            C colour=mix(b.dye(x,y,.9f),C{148,75,48},patina);
            auto p=[&](float a){return b.S(x+w*cosf(a),y+dy*sinf(a)+tilt*w*cosf(a),.32f);};
            V mid=b.S(x,y,.349f);
            for(int k=0;k<5;k++){
                float a0=k*tau/5.f,a1=(k+1)*tau/5.f;
                V p0=p(a0),p1=p(a1);
                V n=b.q.f;
                n=safe(cross(p0-mid,p1-mid),n);
                if(dot(n,b.q.f)<0)n=-n;
                smooth(mid,p0,p1,n,n,n,M{colour,b.w.skin.kind});
            }
        }
        // Very small warm and cool points break the largest unmarked
        // planes. The spacing and values stay put under camera movement.
        if(g.quality<3)return;
        for(int j=0;j<g.count(507);j++){
            float x=ch(-79,80),y=ch(-105,44);
            float w=ch(.11f,.32f);
            if(abs(x)>.83f*b.section(y).w||abs(y+12)<15&&abs(x)<58||
               (abs(x)<32&&abs(y+71)<16))continue;
            float v=ch(-13,9);
            C c=b.dye(x,y,.9f)+V{v,.92f*v,.89f*v};
            V p=b.S(x,y,.175f);
            V n=safe(cross(b.S(x,y+.44f,.175f)-p,b.S(x+.44f,y,.175f)-p));
            V dx=q.r*(w*b.xk),dy=q.u*(w*b.yk);
            smooth(p-dx,p+dy,p+dx-dy*.73f,n,n,n,M{c,b.w.skin.kind});
        }
    }
    void beadLine(float travelled,int route,float amp)const{
        float l=sat(travelled);
        if(l<=0||amp<.01f)return;
        // A drop rolling from the cap hits the zygoma, bends towards
        // the nose and hangs under the softer skin beside the jaw.
        auto path=[&](float u){
            float x=score(u,{{0,-.797f},{.19f,-.858f,-.26f},{.4f,-.903f},
                 {.61f,-.808f,.34f},{.739f,-.77f,.57f},{.921f,-.637f,.54f},{1,-.59f}});
            float y=35.9f-128.3f*u;
            x+=.011f*sinf(16.4f*u)+.0053f*cosf(32.1f*u);
            if(route==1){x=-.091f+x*1.092f;y=29.3f-111.f*u;}
            if(route==2){x=-.068f-x*.973f;y=31.8f-124.f*u;}
            if(route==3){x=-.019f+1.047f*x;y=28.6f-131.7f*u;}
            return V{x,y,0};
        };
        V front=path(l),h=path(l+.004f)-path(l-.004f);
        float run=route==0?.344f:route==3?.279f:.216f;
        float slip=step(.008f,.103f,l)*(1-step(.931f,.992f,l));
        float radius=(route==0?.00243f:route==3?.00221f:.00177f)*amp*(.581f+.419f*step(.01f,.181f,l));
        float tip=max(0.f,l-.012f);
        if(l>.023f)g.grid(g.n(9,5),g.n(41,17),[&](float u,float v){
            float start=max(.006f,tip-run),t=blend(start,tip,v);
            auto e=path(t);
            float spread=radius*(.214f+.371f*v+.051f*sinf(72.3f*t))*step(0,.27f,v);
            auto a=contact(e.x,e.y);
            float w=2*u-1;
            return a.o+a.h*(spread*w)+a.n*(.000099f+spread*(1-w*w)*.203f);
        },[&](float u,float v,int i,int j){
            V p=path(blend(max(.006f,tip-run),tip,v));
            float x=b.section(p.y).w*sinf(p.x)+b.asym(p.y);
            C tone=b.dye(x,p.y,cosf(p.x));
            C colour=mix(tone,C{139,95,76},.602f*step(.61f,.08f,u)*v);
            colour=mix(colour,C{237,235,208},.536f*gauss(u,.764f,.14f)*(.53f+.47f*v));
            return M{colour,WETSKIN};
        },.013f);
        float slope=std::clamp(87.f*h.x/min(-.03f,h.y),-.59f,.57f);
        pearl(front.x,front.y,radius,1.12f+.31f*slip+.13f*sinf(21.9f*l),slope,.91f,true);
        if(l>.166f){
            V stop=path(l-.111f);
            pearl(stop.x-.003f,stop.y,radius*.38f,1.12f,.073f,.77f);
        }
    }
    void run()const{
        freckle();
        if(g.quality<2)return;
        float wet=a.wet,sweat=a.sweat;
        float amount=max(wet,sweat*.84f);
        if(amount<.01f)return;
        Chisel ch(3611+93*b.who);
        float time=b.p.t;
        int n=g.count(wet>.15f?119:72);
        for(int j=0;j<n;j++){
            float az=ch(-1.227f,1.224f);
            float y=ch(-74.f,42.f);
            if(j%3==1)y=ch(22.1f,35.3f);
            float x=b.section(y).w*sinf(az);
            if(y>22&&abs(az)>.73f||abs(x)<58&&abs(y+13)<13||
               (abs(x)<30&&abs(y+71)<20)||abs(az)>.98f&&y>7.f)continue;
            float motion=step(.18f,.91f,wet)*ch(.23f,1.f);
            float r=ch(.00039f,.00129f)*(.79f+.21f*wet);
            float offset=motion*8.31f*(.35f*cosf(4.1f*time+j)+.74f*step(102.21f,103.1f,time));
            float k=step(.037f,.92f,amount+ch(-.13f,.29f));
            pearl(az,y-offset,r*k,ch(.92f,1.78f),ch(-.17f,.23f),.781f);
        }
        if(sweat>.01f){
            if(a.drop>0)beadLine(a.drop,0,step(.07f,.79f,sweat));
            if(time>=46.5f&&time<=54.25f){
                float second=score(time,{{46.5f,.037f},{48.24f,.146f},{49.48f,.328f,.107f},
                    {49.793f,.408f,.29f},{50.037f,.441f},{50.437f,.619f,.352f},
                    {50.843f,.697f,.072f},{51.663f,.853f},{52.273f,.911f},
                    {53.226f,.941f},{53.537f,.997f},{54.25f,1}});
                beadLine(second,3,.988f);
            }
            if(sweat>.42f){
                float press=step(.42f,.96f,sweat);
                // Moisture glistens at the upper lip before a swallow.
                pearl(-.11f,-58.87f,.00089f*press,1.14f,.01f,.81f);
                pearl(.182f,-59.1f,.00061f*press,1.01f,.09f,.69f);
                pearl(-.883f,5.01f,.00114f*press,1.51f,.17f,.94f);
                pearl(.721f,-26.4f,.00097f*press,1.21f,-.01f,.78f);
            }
            if(time>75.4f&&time<93.f)
                beadLine(.45f+.404f*step(80.73f,82.12f,time),2,.54f);
        }
        if(wet>.28f){
            if(time>=101.5f&&time<104.5f){
                beadLine(.06f+.91f*step(101.94f,103.37f,time),1,.82f);
                beadLine(.033f+.907f*step(102.12f,103.77f,time),2,1.04f);
            }else if(time>=106.5f||b.who!=2){
                float t=time-(time>100?106.5f:b.who==0?13.25f:21.75f);
                beadLine(.21f+.59f*step(.33f,2.34f,t),b.who==0?1:2,.69f);
            }
        }
    }
};
inline void salt(const Bust&b){SaltWater(b).run();}
} // namespace milo
