#include "stage.h"
#include "polisher.h"
#include "autumn.h"

namespace solaire {
struct Take {const char* id;float sec;};
static constexpr Take cuts[]={{"polish",0},{"visitor",7},{"notice",13},{"catch",17},{"collect",27},{"again",34},{"reach",41},{"gust",47},{"resign",64},{"escape",64},{"passenger",70},{"cough",57.25f},{"attack",59.5f},{"one",63.5f},{"dismay",65.5f}};
int shotIndex(const string& shot){for(int i=0;i<15;i++)if(shot==cuts[i].id)return i;return -1;}
float startTime(const string&shot){int i=shotIndex(shot);return i<0?-1:cuts[i].sec;}
Stage blocking(const string&shot,float t){
    using namespace automatic64;
    Stage a{};a.t=t;a.door=entry(hotel(t));a.lift=lift(hotel(t));a.shot=shotIndex(shot);
    auto m=pose(t);V p(m.x,0,m.z),f(sin(m.yaw),0,-cos(m.yaw)),r(-f.z,0,f.x);
    a.machine=p;a.yaw=m.yaw;a.light=m.light;
    auto lens=glass(m);a.signal={lens.x,lens.y,lens.z};
    a.signalAxis=norm(V(sin(m.yaw+m.turret),-.399-(m.incline-.036)+m.pitch,-cos(m.yaw+m.turret)));
    if(t>=63.50){
        const double theta=m.incline+.054,ct=cos(theta);
        auto ray=mount(m,ct*sin(m.turret),-sin(theta),ct*cos(m.turret));
        auto zero=mount(m,0,0,0);
        a.signalAxis=norm(V(ray.x-zero.x,ray.y-zero.y,ray.z-zero.z));
    }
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
        float t=hotel(a.t);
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
    case 11:{
        // A loose flake bounces off the visor. Hold for the two looks.
        float q=step(57.99,59.44,t);
        c.eye={.325-.105*q,.261+.044*q,2.548+.138*q};
        c.look={-.019,.339+.034*q,3.283};c.field=47.4f-3.1f*q;
        c.focus=dot(a.signal-c.eye,norm(c.look-c.eye))-.007f;c.blur=.0096f;c.expose=1.166f;break;
    }
    case 12:{
        // Looking back into the hotel. Two counter-rotating fans of leaves
        // and a rectangle of completely bare terrazzo in the middle.
        float roll=step(60.22f,61.81f,t), settle=step(61.84f,63.514f,t);
        c.eye={.936-.593*roll,.849-.434*roll+.269*settle,.767-.316*roll+.218*settle};
        c.look={-.012,.175+.045*roll-.119*settle,2.871-.621*roll+.389*settle};
        c.field=59.5f+5.32f*roll-7.1f*settle;
        c.focus=length(p+Y*.19f-c.eye)-.215f;c.blur=.0068f;c.expose=1.202f; break;
    }
    case 13:{
        // At mop height. The patch is empty for one full breath.
        const float watch=step(64.162,64.649,t);
        c.eye={1.175f,.221f+.031f*watch,2.009f};
        c.look={-.015,.261-.030*watch,2.963-.24*watch};
        c.field=45.50f+3.21f*watch;
        V dirt{.048,.019,2.65};
        c.focus=dot(mix(a.signal,dirt,watch)-c.eye,norm(c.look-c.eye));
        c.blur=.0142f;c.expose=1.204f; break;
    }
    case 14:{
        // No camera compensation for the drop, leave the space above him.
        float q=step(65.42,67.326,t);
        // A three-quarter view lets the bowed hood cross the background.
        // Stay on the same side of the returning maple as the previous cut.
        c.eye={.536-.046*q,.498,2.556+.055*q};
        c.look={-.012,.466,3.245};c.field=37.f;
        c.focus=dot(a.signal-c.eye,norm(c.look-c.eye))+.004;c.blur=.0067f;c.expose=1.11f;break;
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
        pass(60.34f,63.11f,.094f);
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
