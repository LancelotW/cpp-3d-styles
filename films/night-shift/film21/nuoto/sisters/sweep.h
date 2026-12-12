#pragma once
#include "stances.h"

namespace sisters {
// The fingertips carry the top selvedge. Contact starts at the centre
// of the towel and travels round each shoulder. The as yet unwrapped
// portion leaves the body along a tangent. Only the top two grips are
// prescribed, the lower half has its own time and its own inertia.
struct Sweep:Sister {
    struct Catch {
        V requested,actual,wrist;
        float station,release,excess;
    };
    Catch hand[2];
    float length,drop,station;
    explicit Sweep(const Cue& c,int j):Sister(c,j){
        length=dad?1.256f:1.44f;
        drop=dad?.409f:.74f;
        station=dad?.914f:.702f;
        for(int i=0;i<2;++i)placeHand(i);
    }
    // Each wing is measured from the centre front to the short end.
    float turn(float s,float v)const{
        float lag=(dad?.132f:.181f)*v*(.84f+.16f*v);
        if(v==0)return s>0?h.nearWing:h.farWing;
        float elapsed=t-(dad?.068f:0)-lag;
        return s>0?ease(108.558f,109.27f,elapsed):ease(108.472f,109.095f,elapsed);
    }
    float holdAt(float s)const{return station+(s>0?.008f:-.008f);}
    float release(float s)const{
        if(dad)return s>0?ease(113.354f,113.701f,t):0;
        return s<0?ease(115.19f,115.57f,t):0;
    }
    float widthAtRest(float s)const{
        float lift=.020f*signal+.010f*poise;
        return (dad?.508f:.516f)+lift-.0044f*s+.0047f*cosf(2.1f*t+.67f*s);
    }
    V open(float s,float w,float v)const{
        float g=holdAt(s),x=w*s;
        float r=w/g,flow=ease(g,1.f,w),stretch=widthAtRest(s);
        float ready=ease(107.875f,108.551f,t-.117f*v);
        float slack=.76f+.24f*(1.f-signal);
        float swing=.021f*arc(105.686f,106.32f,t-(dad?0.f:.106f)-.31f*v);
        float across=stretch*r-(dad?.018f:.061f)*flow;
        across-=v*(.014f+.038f*flow)*w;
        float height=(dad?1.112f:1.015f)+.030f*signal+.019f*poise;
        height+=.0068f*s+.0035f*sinf(t*3.3f+.55f*s);
        float sag=(dad?.042f:.060f)*(1.f-sq(min(1.f,r)))*slack;
        float curl=(dad?.027f:.092f)*flow*(1-.61f*v);
        float reach=(dad?.241f:.217f)+.013f*signal+.052f*r+.018f*flow;
        float centre=h.base.z-reach;
        centre=blend(centre,h.shoulder.z+(dad?.170f:.093f)-.008f*w,ready);
        // The fold breaks in two places where the hands stop it.
        float cascade=1-bell(w,g,.081f)*bell(v,0,.125f);
        float line=(dad?28.8f:35.42f)*x+.47f*sinf(3.4f*v+3.9f*x)+1.71f*v;
        float valleys=sinf(line)+.38f*sinf(1.814f*line-.56f*v+.41f);
        float wave=.025f*v*sinf(6.17f*x+2.02f*v)+.018f*v*v*sinf(9.2f*x-.44f);
        float depth=(dad?.0141f:.0157f)*valleys*slack+.014f*v*sinf(2.84f*t+5*x)*(.42f+.58f*v);
        float y=height-sag-curl+.014f*v*v*cosf(6.19f*x+.361f)-.006f*flow;
        y+=swing*.48f*v+.004f*cascade*cosf(19.f*x-.35f*v);
        // A towel held by two people of different reach never looks as
        // square as a banner. One corner lifts, its mass travels down and
        // the lower edge follows the small step half a beat later.
        float dt=v*(dad?.147f:.206f);
        float weight=(1.f-ready)*((dad?1.f:-1.f)*bell(footTime()-dt,-.063f,.45f)+.39f*exchange);
        float sway=sinf((t-dt)*(dad?3.36f:2.72f)+2.44f*x);
        y+=x*(.018f*weight+.0064f*sway)-.009f*weight*weight+.013f*v*v*cosf(3.91f*x+.46f*t);
        float z=centre+cascade*(depth+wave)-swing*(.31f+v)
                         +.022f*x*weight-.011f*v*v*sway;
        return {h.base.x+s*across+.011f*v*sinf(8*x+1.6f*v),h.base.y+y-v*drop,z};
    }
    struct Orbit {V o;float radius,depth,tip;};
    Orbit fit(float s,float v)const{
        float b=ease(.03f,.71f,v),raise=1-ease(.004f,.19f,v);
        float pulse=t-.13f*v;
        float in=dad?hold(111.92f,112.63f,113.25f,113.66f,pulse):0;
        float tug=dad?hold(111.63f,112.75f,113.25f,113.5417f,pulse):0;
        float spring=dad?bell(pulse,113.487f,.126f):0;
        V centre=h.shoulder;
        float rx,rz,end;
        if(dad){
            rx=.269f+.008f*raise-.017f*in-.015f*b+.013f*spring-.004f*h.hug;
            rz=.168f-.015f*in+.019f*b+.003f*spring+.006f*h.hug;
            centre.z-=v*(.061f+.028f*h.bow+.017f*h.hug);
            centre.x+=.007f*b+.003f*in*s;
            // There is still cloth short of the middle. He inhales.
            // Only the rolled corners can meet, and only under tension.
            float gap=(s>0?.089f:.083f)+.020f*b+.024f*spring-.022f*h.hug;
            gap*=1-tug;
            gap+=(.008f+.058f*ease(.013f,.86f,v))*tug;
            gap-=.008f*tug*raise;
            gap+=.041f*h.hug*(s>0?1.f:0.f);
            end=pi-asinf(std::clamp(gap/rx,-.15f,.83f));
        }else{
            rx=.177f+.010f*raise+.011f*bell(v,.243f,.134f)-.023f*b;
            rz=.115f+.017f*b+.004f*(s>0)+.009f*h.look;
            centre.z+=.009f*ease(.09f,.76f,v)-.015f*raise-.004f*h.look;
            centre.x-=.005f*h.hug*b+.002f*h.look;
            // He disappears into a proper bath sheet. The second end is
            // above the first under the heel of the sweeping hand.
            end=pi+(s>0?1.037f:.941f)-.109f*v-.035f*h.look;
        }
        return {centre,rx,rz,end};
    }
    // Parameterise by arc length, so the material stripes keep their
    // actual width around the tighter bend over the upper arm.
    static float swingAngle(float end,float ratio,float w){
        float a=w*end,r=.5f*ratio;
        float total=end+r*sinf(2*end);
        for(int n=0;n<3;n++)
            a-=(a+r*sinf(2*a)-total*w)/(1+ratio*cosf(2*a));
        return a;
    }
    // Lay one wing outside the other over the small of his back. The
    // folded edges share the same ridges, a thumb's breadth apart.
    V overlap(V q,float s,float w)const{
        if(dad||h.wrap<.41f||w<.30f)return q;
        float v=sat((h.shoulder.y+.006f-q.y)/drop);
        float x=q.x-h.shoulder.x;
        float end=ease(.0f,.102f,h.shoulder.z-q.z)*ease(.32f,.54f,w)*ease(.415f,.837f,h.wrap);
        float depth=.124f+.021f*v-.004f*h.look;
        float k=std::clamp(x/(.207f-.014f*v),-.991f,.991f);
        float folds=.009f*sinf(x*60.f+1.4f*v)+.004f*sinf(x*93.f+.22f-3.f*v);
        float rear=h.shoulder.z-.014f-depth*sqrtf(1.f-k*k)+folds-.0053f*v*v;
        rear+=s>0?-.012f:.004f;
        q.z=blend(q.z,rear,end);
        return q;
    }
    V underarm(V q,float s,float w,float v,float fold)const{
        // They borrow the trick of leading with the knuckles. The centre
        // of the towel is already below the arms before its corners turn
        // behind the body. The finished V then rises toward their hands.
        float grip=holdAt(s);
        float enter=ease(dad?108.185f:107.298f,dad?108.833f:107.839f,t-.078f*v);
        if(enter<=0)return q;
        float shoulder=dad?.57f:.338f,limit=grip-.017f;
        float pit=bell(w,shoulder,dad?.151f:.128f);
        float below=1-ease(shoulder-.098f,limit,w);
        float curtain=(dad?.130f:.170f)*below+(dad?.047f:.059f)*pit;
        if(!dad){
            float catchUp=hold(107.314f,107.748f,108.59f,108.98f,t-.039f*v);
            float openHand=catchUp*(1-ease(.01f,.41f,fold));
            curtain+=(.037f*h.look+.057f*(1-fold))*bell(w,.218f,.161f);
            // Knees soften, and the middle dips to let his two damp
            // hands through. Both corners stay in her grasp all the way.
            q.y-=openHand*(.036f+.087f*ease(.31f,.686f,w))*(1-.32f*v);
            q.y-=.108f*bell(t,107.878f,.174f)*bell(w,.266f,.177f)*ease(.62f,0.f,v);
            q.z+=(.066f+.033f*bell(t,107.842f,.136f))*openHand*ease(.57f,.24f,w);
            q.z+=.033f*bell(t,107.854f,.112f)*bell(w,.276f,.107f)*ease(.246f,.041f,v);
            q.x-=s*.056f*openHand*ease(.24f,.703f,w);
        }
        curtain*=1-bell(w,grip,.089f)*bell(v,0.f,.18f);
        q.y-=curtain*enter*(1-.391f*v);
        float approach=ease(.025f,.538f,fold);
        float sleeve=approach*ease(limit+.045f,shoulder+.044f,w);
        float lift=bell(v,.35f,.34f);
        float letOut=1-ease(.51f,.989f,v);
        float narrow=dad?.056f+.010f*(1-lift)-.011f*h.inhale:
                         (.078f-.006f*lift)*letOut+.024f*(1-letOut);
        float rib=dad?.205f-.004f*h.inhale:.129f+.017f*ease(.04f,.265f,v);
        float d=(q.x-h.shoulder.x)*s;
        float tuck=min(narrow,smoothMax(d-rib,.020f))*sleeve;
        q.x-=s*tuck;
        if(dad){
            float lean=(.021f+.015f*h.bow+.014f*h.hug)*below;
            q.z-=lean*sleeve;
            q.z+=approach*(1-ease(.045f,.485f,w))*(.037f+.051f*lift-.017f*h.inhale);
            // The left side of the short towel comes to rest in his lap.
            // Gather a few pleats as it lands on the raised thigh.
            float lap=s<0?bell(w,.34f,.265f):0;
            lap+=.68f*bell(w,.0f,.227f);
            q.y+=lap*approach*ease(.57f,1.f,v)*(.054f+.030f*h.hug);
            q.z+=approach*ease(.25f,.68f,v)*bell(w,.071f,.305f)*(.026f+.009f*h.bow);
            if(s>0){
                // The hem gathers behind the knuckles when he bows.
                float wrist=hold(109.33f,109.57f,110.43f,110.789f,t);
                float tuck=approach*ease(.62f,.97f,v)*bell(w,.446f,.139f);
                q.y+=tuck*(.063f+.031f*wrist);
                q.z-=tuck*.014f*wrist;
            }
            if(fold<.802f)q=thread(q,s,w,v,fold);
        }
        return q;
    }
    V thread(V q,float s,float w,float v,float fold)const{
        // As he raises each elbow she bunches the corner under it, then
        // lifts to his shoulder blades. The lower hem follows a beat late.
        float close=ease(.003f,.232f,fold+.014f*v);
        float carry=close*(1-ease(.424f,.798f,fold));
        float hand=ease(.21f,.64f,w);
        float pleat=sinf(34.6f*w+1.87f*v+.393f*s);
        float dip=.151f+.186f*v-.012f*pleat;
        float ridge=.225f+.016f*sinf(pi*v)+.006f*pleat;
        float pass=(q.x-h.shoulder.x)*s;
        float gather=ease(.216f,.384f,w);
        if(s<0){
            float avoid=hold(108.314f,108.563f,108.814f,109.167f,t);
            avoid*=ease(.529f,.962f,v)*ease(.229f,.499f,w)*(1-ease(.194f,.48f,fold));
            q+=V{.008f,.119f,.051f}*avoid;
        }
        float rim=ease(.601f,.87f,w);
        float carryUp=turn(s,v*.57f);
        float lift=ease(.221f,.435f,carryUp)*ease(.549f,.049f,v)*rim;
        q.x-=s*carry*gather*smoothMax(pass-ridge,.046f);
        q.y-=carry*hand*(1-lift)*smoothMax(dip+q.y-h.shoulder.y,.022f);
        float along=ease(.145f,.691f,fold);
        float front=blend(.191f+.012f*v,-.167f-.065f*v,along);
        front+=.016f*pleat-.031f*ease(.74f,1,w);
        q.z=blend(q.z,h.shoulder.z+front,carry*hand*(1-.97f*lift));
        float turn=rim*ease(.813f,.087f,v)*ease(.028f,.171f,fold)*ease(.769f,.502f,fold);
        float corner=.196f-.368f*ease(.082f,.495f,carryUp);
        q.z=blend(q.z,h.shoulder.z+corner-.023f*v+.007f*pleat,turn);
        q.x+=s*.082f*turn*bell(carryUp,.411f,.157f)*ease(.286f,.008f,v);
        float crest=ease(.107f,.226f,carryUp)*ease(.456f,.267f,carryUp);
        q.y+=.193f*crest*rim*ease(.48f,.003f,v);
        return q;
    }
    static float smoothMax(float d,float radius){
        if(d<-radius)return 0;
        if(d>radius)return d;
        return sq(d+radius)/(4.f*radius);
    }
    V guide(float s,float w,float v)const{
        V free=open(s,w,v);
        float fold=turn(s,v);
        if(fold<=0)return underarm(free,s,w,v,fold);
        auto fit0=fit(s,v);
        V o=fit0.o;
        float rx=fit0.radius,rz=fit0.depth,end=fit0.tip;
        float k=(rx-rz)/(rx+rz);
        float goal=swingAngle(end,k,w);
        float limit=end*fold;
        float angle=min(goal,limit);
        float sn=sinf(angle),cs=cosf(angle);
        V tangent=unit(V{s*rx*cs,0,-rz*sn});
        V normal=unit(V{s*rz*sn,0,rx*cs});
        float arc=.5f*(rx+rz)*(goal-angle+.5f*k*(sinf(2*goal)-sinf(2*angle)));
        // Slack hangs below a hand instead of extending the arm. A pleat
        // passes down the cotton as the tip sweeps past the shoulder.
        float billow=hump(fold);
        float slack=(dad?.48f:.19f)*sq(tangent.z)*billow;
        V around=o+V{s*rx*sn,0,rz*cs}+tangent*(arc*(1-slack));
        float seat=ease(.0f,.29f,fold);
        float motion=1-ease(.0f,.24f,fold);
        around=mix(free,around,seat);
        float right=s>0?1.f:0.f,grip=holdAt(s);
        float rest=1-bell(w,grip,.118f)*bell(v,0,.13f);
        float rise=ease(.072f,.69f,fold);
        float flap=sinus(s,w,v,billow);
        float out=dad?.0102f:.0137f;
        float pull=dad?h.reach:.23f*h.squeeze;
        float relief=(out*flap*(1-.66f*pull)+.0054f*bell(v,.045f,.025f))*rest;
        relief+=.006f*ease(.015f,.33f,v)+.012f*v*v;
        relief+=.041f*billow*v*sinf(2.92f*w-2.41f*v+.54f*s);
        relief+=.014f*sq(billow)*(1-pull)*rest;
        if(!dad)relief+=.018f*right*ease(.55f,.78f,w);
        else relief+=.0061f*ease(.83f,1,w)*h.rebound;
        around+=normal*(relief*seat);
        float rag=.012f*sinf(8.87f*w*s+1.41f)+.016f*cosf(5.61f*w+.81f*s);
        float top=o.y+(dad?-.030f:-.016f);
        top+=(dad?.028f:.036f)*sq(sn)-.008f*cosf(3*angle);
        top+=(dad?.012f:.003f)*s*ease(.25f,.91f,w);
        top+=.047f*billow*ease(.34f,.87f,w)+.005f*h.press;
        top+=dad?.029f*h.reach*ease(.52f,.91f,w):.041f*bell(w,grip,.094f);
        if(dad){
            float left=1-right;
            top+=left*ease(.55f,.892f,w)*(.020f+.009f*h.look)*(1-.6f*h.reach);
            top-=h.hug*(.039f+.059f*right*ease(.59f,1,w));
            around.z-=left*.016f*h.look*ease(.64f,.93f,w);
        }
        else top-=.067f*ease(grip+.019f,1,w)+settle*(.012f+.057f*(1-right)*ease(.25f,.70f,w));
        float height=top-v*drop*(1-.050f*rise);
        height+=rag*v*v+.0096f*rest*sinf(11.4f*s*w+.81f)*v+.0037f*rest*cosf(19*w);
        height-=.045f*billow*ease(.44f,.91f,w)*v;
        height+=.027f*sq(v)*bell(t,109.509f+(dad?.1f:0.f),.19f)*cosf(5.82f*w+.71f*s);
        around.y=blend(free.y,height,1-motion);
        // The corner which has lost its hand falls first. The thick
        // rolled end tips over, the fold travels down the cloth and
        // the lower edge swings through under it, a little late.
        float bend=0;
        if(dad&&s>0&&t>113.43f){
            float clock=t-.173f*v;
            float flip=ease(113.43f,113.824f,clock);
            float kick=bell(clock,113.828f,.126f)-.38f*bell(clock,114.117f,.137f);
            float edge=ease(.513f,1.f,w);
            bend=edge*(flip+.143f*kick);
            around.y-=bend*.105f*(1-.54f*v);
            // Rest against the ribs where the shoulder strap disappears.
            around.x+=bend*(.028f*ease(.78f,1.f,w)-.014f+.006f*v)+.017f*v*kick*edge;
            around.z+=bend*(.029f-.023f*kick)*(1-.37f*v);
        }else if(!dad&&fold>.66f&&w>grip){
            float clock=t-.213f*v;
            float loose=s<0?ease(115.26f,115.69f,clock):.51f*ease(109.19f,109.63f,clock);
            float edge=ease(grip,1.f,w);
            bend=edge*ease(.66f,.985f,fold);
            float flutter=bell(clock,109.569f,.173f)-.52f*bell(clock,109.94f,.198f);
            around.y-=bend*(.042f+.039f*loose+.014f*flutter)*(1-.49f*v);
            around.x+=s*bend*(.041f+.026f*loose+.012f*flutter-.023f*v);
        }
        // Ripples have material landmarks. A small diagonal tug beginning
        // at the grip reaches the bottom hem well after the arm stops.
        float late=v*(dad?.145f:.246f);
        float energy=catchAt(late)+.53f*chuckle(late);
        float foldWave=(.6f+.4f*sinf(10.3f*w-3.7f*v+s))*(.52f+.48f*ease(.41f,1.f,w));
        float curl=v*v*seat*(.74f+.26f*foldWave);
        float heave=bell(t-late,109.514f+(dad?.045f:0.f),.236f)-
                    .49f*bell(t-late,109.816f+(dad?.045f:0.f),.291f);
        around+=normal*curl*(.018f*energy+.026f*heave+.012f*foldWave);
        around.x+=curl*(.018f*heave+.009f*energy+.011f*sinf(5.93f*w+1.8f*v+s));
        around.y+=curl*((.035f*heave+.013f*energy)*s+.009f*cosf(10.131f*w+2.39f*v+s));
        V q=overlap(underarm(around,s,w,v,fold),s,w);
        if(bend>0)q.z-=bend*(dad?.011f:.016f)*(.79f+.43f*sinf(5.81f*v+1.24f*s));
        return q;
    }
    static float sinus(float s,float w,float v,float roll){
        float p=27.84f*w*s-.64f*sinf(4.82f*v-.61f)+.92f*v+.31f;
        return sinf(p)+.36f*sinf(1.64f*p+.21f*v)+.23f*cosf(2.41f*p+1.5f*roll);
    }
    void placeHand(int i){
        float s=side(i),grip=holdAt(s),fold=turn(s,0),dropGrip=release(s);
        float swing=hump(fold);
        V contact=guide(s,grip,0);
        const auto&m=p.m();
        Arm&a=p.arm[i];
        a.root=p.chest(s*m.halfArm,0,0);
        a.root+=p.chest.v(s*(.004f+.004f*fold),.003f+.015f*swing+.004f*h.reach,
                          .005f+.022f*fold+.005f*h.reach);
        // The thumb rolls under the edge. The palm faces the recipient by
        // the time the arm is behind them, the fingers pointing inwards.
        V ready=unit(V{s*.624f,-.239f,-.758f});
        V back=dad?unit(V{-s*.76f,i?-.70f:-.874f,i?-.465f:-.393f}):
                       unit(V{-s*.86f,-.48f,-.69f});
        V across=unit(mix(ready,back,fold)-Z*(.741f*swing)+X*(s*.129f*swing));
        V inner=project(V{-s*(.59f*swing+.26f*fold),-.81f+.70f*fold,1.f-.63f*swing},across);
        V thumb=s*safe(cross(across,inner),Y);
        float scale=m.hand/.132f;
        V wrist=contact-(across*.084f+inner*.0127f+thumb*.0103f)*scale;
        if(dad&&i){
            // After the failed tuck she gives up the corner. The heel of
            // her palm stays with the man, then settles against his back.
            float pat=arc(114.491f,114.945f,t);
            float aloft=1-ease(113.774f,114.138f,t);
            V backPoint=h.shoulder+V{.143f,.007f-.007f*h.squeeze+.025f*pat,
                                       -.140f-.031f*aloft-.031f*pat+.0216f*h.look+.00041f*ease(114.43f,114.96f,t)};
            wrist=mix(wrist,backPoint,dropGrip)+Y*(.047f*hump(dropGrip));
            across=unit(mix(across,V{-.84f,-.45f,-.424f-.138f*h.look},dropGrip));
            inner=project(mix(inner,V{-.324f,.071f,1.f},dropGrip),across);
        }
        if(!dad&&!i){
            // A moment after her brother looks round she releases the
            // inside corner and cradles the back of his wet cap.
            float gather=ease(115.33f,116.02f,t);
            V cradle=h.capCentre+V{-.119f,-.092f,-.0924f};
            V rest=h.shoulder+V{-.117f,.066f,-.159f};
            V palm=mix(rest,cradle,gather);
            wrist=mix(wrist,palm,dropGrip)+V{-.025f,.039f,-.032f}*hump(dropGrip);
            across=safe(mix(across,V{.839f,.353f,-.139f},dropGrip));
            inner=project(mix(inner,V{.29f,.032f,1.f},dropGrip),across);
        }
        V pole={s*(.31f+1.31f*fold),-.61f+(dad?.41f:.73f)*fold-.18f*h.hug,.78f-.92f*fold};
        if(!dad)pole.y-=settle*(i?.48f:.36f);
        else pole.y=blend(pole.y,(i?.33f:.70f)+.296f*dropGrip+.104f*h.look+(i?.67f*bell(t,113.692f,.142f):0.f),ease(.29f,.76f,fold));
        if(dad)pole.y+=.50f*bell(fold,.372f,.12f);
        // Do not keep a pair of horizontal elbows in the embrace. The
        // girl's upper arm first clears the cap, then lies along the adult's
        // sleeve. The free hand can come down farther than the grip.
        float rest=dad?ease(109.13f,109.76f,t):ease(109.016f,109.53f,t);
        float soft=dad?ease(113.66f+(i?.04f:.13f),114.34f+(i?.04f:.19f),t):
                       ease(115.25f+(i?.16f:.02f),116.094f,t);
        if(dad){
            pole.y-=rest*((i?.31f:.27f)*(1-.74f*h.reach))+(i?.814f:.416f)*soft;
            pole.y+=.178f*chuckle(.036f*i);
            // She keeps the short corner in the inside hand. Relax
            // that elbow around his upper arm as he looks past her,
            // preserving both the pinch and the lengths of the bones.
            float listen=hold(114.48f,114.98f,115.53f,116.27f,t);
            if(!i)pole.y-=soft*(.672f+.581f*listen+.243f*bell(t,116.28f,.279f));
        }else{
            pole.y-=rest*(i?.61f:.748f)+soft*(i?-.135f:.176f);
            pole.y+=.139f*chuckle(.078f*i)+.136f*h.press;
            if(!i)pole.y-=.444f*hold(114.06f,114.66f,115.44f,116.29f,t);
        }
        float excess=len(wrist-a.root)-(m.reach()-.0012f);
        // Let the scapula follow when she has to reach over his shoulder.
        if(excess>0)a.root+=unit(wrist-a.root)*min(.022f,excess);
        milo::elbow(a,m,wrist,pole,across,inner,.48f-.32f*dropGrip,.16f+.20f*dropGrip);
        V pin=contact+(a.wrist-wrist);
        a.blot=1-dropGrip;a.pinch=pin;
        a.thumb=.39f+.24f*h.reach;
        if(dad&&i){
            // Fingers unroll after the hem slips. Rest the palm, then
            // let the little finger soften on his shoulder blade.
            a.palmFlat=dropGrip*(.78f+.16f*h.squeeze);
            a.curl+=dropGrip*(.09f+.103f*h.squeeze+.081f*bell(t,114.94f,.151f));
            a.spread-=.112f*dropGrip;
        }
        hand[i]={contact,pin,wrist,grip,dropGrip,excess};
    }
};
} // namespace sisters
