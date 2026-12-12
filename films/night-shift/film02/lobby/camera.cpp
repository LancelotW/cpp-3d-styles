#include "stage.h"
#include "polisher.h"
#include "autumn.h"

namespace solaire {
struct Take {const char* id;float sec;};
static constexpr Take cuts[]={{"polish",0},{"visitor",7},{"notice",13},{"catch",17},{"collect",27},{"again",34},{"reach",41},{"gust",47},{"resign",56},{"escape",64},{"passenger",70}};
int shotIndex(const string& shot){for(int i=0;i<11;i++)if(shot==cuts[i].id)return i;return -1;}
float startTime(const string&shot){int i=shotIndex(shot);return i<0?-1:cuts[i].sec;}
Stage blocking(const string&shot,float t){
    using namespace automatic64;
    Stage a{};a.t=t;a.door=entry(t);a.lift=lift(t);a.shot=shotIndex(shot);
    auto m=pose(t);V p(m.x,0,m.z),f(sin(m.yaw),0,-cos(m.yaw)),r(-f.z,0,f.x);
    a.machine=p;a.yaw=m.yaw;a.light=m.light;
    auto lens=glass(m);a.signal={lens.x,lens.y,lens.z};
    a.signalAxis=norm(V(sin(m.yaw+m.turret),-.399,-cos(m.yaw+m.turret)));
    Camera &c=a.cam;
    c={V(0,1.55,8.04),V(0,1.14,1.65),68.5f,0,.0025f,1.02f};
    switch(a.shot){
    case 0:{
        // A floor-level dolly arcs up from the braided edge of the machine.
        float turn=step(.35f,4.40f,t),up=step(.34f,3.59f,t),last=step(4.50f,6.42f,t);
        float d=.678f+.798f*turn+.222f*last,theta=1.02f+.499f*turn+1.42f*step(4.47f,6.91f,t);
        c.eye=p+r*(d*sinf(theta))+f*(d*cosf(theta))+Y*(.072f+.353f*up+.19f*last);
        c.look=p+Y*(.039f+.176f*up+.015f*last-.024f*step(.80f,2.12f,t)*step(3.58f,2.15f,t))+f*(.257f*(1-up)+.14f*turn-.108f*last)+r*(.164f*(1-up));
        c.field=lerp(54.f,50.f,up)+3.f*last;
        V rope=p+r*.154f+f*.198f+Y*.034f;
        c.focus=lerp(length(rope-c.eye)-.132f,length(c.look-c.eye)-.195f,up);
        c.blur=lerp(.0026f,.0074f,up);c.expose=1.01f;
        break;
    }
    case 1:{
        c.eye={-.40,.705,5.70};c.look={.055,.559,.62};c.field=39.6f;
        c.focus=4.91f;c.blur=.0182f;break;
    }
    case 2:{
        auto point=glass(m);
        float q=step(13.15f,16.55f,t);
        c.eye={.872f-.179f*q,.53f-.031f*q,3.54f-.057f*q};
        c.look={.266,.399,4.05};
        c.field=29.5f+6.9f*step(15.24f,16.77f,t);
        c.focus=length(V(point.x,point.y,point.z)-c.eye)+.009f;
        c.blur=.0145f;c.expose=1.1f;break;
    }
    case 3:case 5:{
        // A repeated composition. Keep the 1960s proscenium and its eye-line.
        c.eye={4.62,1.10,3.48};c.look={.06,.809,2.479};c.field=57.3f;
        c.focus=4.56f;c.blur=.0055f;break;
    }
    case 4:{
        float q=step(27.f,34.f,t);
        auto b=pose(t+.21);
        c.eye={-1.57f-.25f*q+.27f*m.x,.349f+.084f*q,m.z+.714f-.572f*q+.75f*step(28.53f,29.98f,t)*step(31.49f,29.95f,t)};
        c.look={m.x*.69+b.x*.31,.185,b.z+.097};
        c.field=47.2f;c.focus=length(c.look-c.eye)-.128f;c.blur=.0091f;break;
    }
    case 6:{
        float q=step(41,46.55f,t);
        c.eye={-1.52+.16*q,.138+.016*q,.311+.053*q};
        c.look={.03,.186,1.16-.052*q};c.field=43.4f;
        c.focus=length(c.look-c.eye)-.085f;c.blur=.0092f;break;
    }
    case 8:{
        float track=step(60.33f,63.99f,t),square=step(59.49f,60.84f,t),liftUp=step(60.94f,63.94f,t);
        c.eye={-1.25f+1.25f*square,.405f+.593f*liftUp,1.63f+.13f*track};
        c.look={0,.237f+.721f*step(61.96f,64.40f,t),3.47f+.84f*(m.z-3.4f)+1.08f*track};
        c.field=53.4f-3.1f*track;
        c.focus=length(p+Y*.29f-c.eye)-.11f;
        c.blur=.011f-.005f*track;c.expose=1.33f;break;
    }
    case 9:{
        c.eye={0,.972,2.29};c.look={0,1.276,9.08};c.field=58.f;
        c.focus=6.59f;c.blur=.005f;c.expose=1.39f;
        if(t>=67.875f){
            // The last passenger slips between the closing sashes.
            float hop=step(68.001f,68.999f,t),push=step(68.051f,69.418f,t);
            c.eye={.763f-.076f*push,.122f+.044f*push,7.616f+.127f*push};
            c.look={-.233f+.247f*hop,.139f+.393f*hop-.122f*step(69.18f,69.77f,t),8.597f+.351f*push};
            c.field=49.0f-5.2f*push;
            V blade=autumnPassenger(t);
            V target=mix(blade,V(0,.45,8.978),step(69.12f,69.32f,t));
            c.focus=dot(target-c.eye,norm(c.look-c.eye));c.blur=.0172f;c.expose=1.38f;
        }
        break;
    }
    case 10:{
        c.eye={.723,.104,9.06};c.look={.09,.197,9.92};
        c.field=66.7f;c.focus=.83f;c.blur=.0038f;c.expose=1.17f;
        break;
    }
    }
    if(c.focus==0)c.focus=length(c.look-c.eye);
    // Each turning disc sweeps its own arc. Nothing is accumulated from
    // previous renders, so split rolls and single-frame edits match.
    auto dab=[&](float when){
        auto b=pose(when);
        V f(sin(b.yaw),0,-cos(b.yaw)),r(-f.z,0,f.x);
        V center=V(b.x,0,b.z)+f*.198f;
        a.trail.push_back({center-r*.154f,center+r*.154f});
    };
    auto pass=[&](float first,float end,float delta){
        if(t<first)return;
        float last=min(t,end);
        for(float k=first;k<last;k+=delta)dab(k);
        dab(last);
    };
    if(a.shot!=10){
        pass(0,6.05f,.36f);
        pass(16.67f,33.5f,.16f);
        pass(37.97f,52.15f,.22f);
    }
    return a;
}
void addActors(Scene&s,float t){
    s.machineStart=int(s.faces.size());
    polisher(s,t);
    s.machineEnd=int(s.faces.size());
    autumn(s,t);
}
}
