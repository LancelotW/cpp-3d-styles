#pragma once
#include "../api.h"
namespace cetus {
enum Part : U { HIDE=1, WING, TAIL, SADDLE, KNOB, LID, IRIS, SLIT, PLATE, LIP, PIT, SCUTE, HAIR, SEAM, CUFF, HEALED, EDGE, MANTLE, AURICLE, CYAMID };
struct Ink{
    U bits=0;
    Ink()=default;
    Ink(Part kind,int side=1,int id=0):bits(U(kind)|((side<0?1u:0u)<<7)|((U(id)&0xfffffu)<<8)){}
    int side()const{return bits&128?-1:1;}
    Part part()const{return Part(bits&127);}
    int id()const{return int((bits>>8)&0xfffffu);}
};
struct Sample{
    V c;
    float gloss;
};
}
#include "chalk.h"
#include "patina.h"
namespace cetus {
// Coordinates here live on the animal. Salt scars do not crawl when
// the shoulder rolls or the threads of the tail stock stretch.
inline float flukeMap(float t,float u,int side,const Pose&p,float fleck){
    if(p.mode==CALF){
        // A young calf has a softer grey wash over the two blades.
        // The marks have yet to resolve into an adult identity.
        float flank=u-.481f+.108f*t*side+.114f*cosf(5.4f*t+.79f*side);
        float d=sq((t-.413f-.092f*side)/.399f)+sq(flank/.28f);
        float mist=ss(1.881f,.109f,d+1.1f*fleck)*ss(.0f,.117f,t);
        return .107f+.531f*mist;
    }
    if(p.mode==MOTHER){
        float b=.334f+.153f*sinf(t*9.73f+side*.68f)+.056f*sinf(t*32.41f);
        float pigment=ss(b-.033f,b+.058f,u+fleck)*ss(.983f,.773f,u)*
                ss(.96f,.736f,t)*ss(.005f,.213f,t);
        float dark=ss(.086f,.026f,len(V(t-.587f+.033f*side,u-.591f,0))+.21f*fleck);
        float spill=ss(.121f,.053f,len(V(t-.266f,u-.267f-.17f*side,0))+.193f*fleck);
        return sat(pigment*(1.f-dark)+spill*.719f);
    }
    float islands=10;
    auto stone=[&](float x,float y,float a,float b,float tilt){
        float dx=t-x,dy=u-y-tilt*dx;
        islands=min(islands,sq(dx/a)+sq(dy/b));
    };
    if(side<0){
        stone(.344f,.644f,.172f,.218f,.51f);
        stone(.498f,.553f,.116f,.159f,-.71f);
        stone(.536f,.767f,.052f,.079f,-.21f);
        stone(.621f,.346f,.071f,.124f,-.23f);
        stone(.689f,.438f,.024f,.049f,-.10f);
        stone(.736f,.264f,.033f,.062f,-.24f);
        stone(.211f,.284f,.063f,.071f,-.27f);
        stone(.284f,.367f,.028f,.042f,.34f);
        stone(.136f,.655f,.023f,.05f,.31f);
    }else{
        stone(.25f,.561f,.147f,.198f,-.41f);
        stone(.157f,.411f,.086f,.143f,-.44f);
        stone(.428f,.467f,.033f,.047f,.31f);
        stone(.516f,.241f,.064f,.085f,.12f);
        stone(.692f,.77f,.09f,.071f,-.63f);
    }
    return ss(1.24f,.739f,islands+6.9f*fleck);
}
inline float wingMap(float span,float u,float top,int side,const Pose&p,float stain){
    float band=.452f+.194f*sinf(span*13.22f+side*.371f)+.094f*cosf(span*26.3f);
    if(p.mode==MOTHER)band=.25f+.184f*cosf(11.19f*span-side*.81f);
    if(p.mode==CALF)band=.39f+.124f*sinf(8.12f*span+.97f*side);
    float dark=ss(band-.13f,band+.052f,u+stain)*ss(.821f,.44f,span);
    dark=max(dark,ss(.325f+.13f*u,.071f,span+stain*.54f));
    if(p.mode==CALF)dark*=.741f;
    float tip=ss(.811f,.966f,span+stain*.153f);
    return sat(1.f-dark*(.26f+.721f*ss(-.428f,.479f,top))-.18f*tip);
}
inline float countershade(float x,float a,int k,const Pose&p,float stain){
    float w=ss(-6.93f,-5.77f,x)*ss(4.52f,1.74f,x);
    float threshold=2.167f+.167f*sinf(1.58f*x+.44f*k)+.094f*sinf(x*3.16f-.81f*k);
    if(p.mode==MOTHER){
        threshold=1.961f+.147f*sinf(x*1.83f-.552f*k)+.141f*cosf(x*2.71f+.694f*k)
                  +.229f*bell((x+1.864f)/.712f);
        w=ss(-6.958f,-6.037f,x)*ss(4.293f,1.848f,x);
    }
    if(p.mode==CALF){
        threshold=1.909f+.172f*sinf(1.213f*x-.31f*k)+.123f*cosf(3.143f*x+.374f*k);
        float fog=ss(threshold-.191f,threshold+.238f,a+.573f*stain);
        return (fog*.8f+.1f*ss(1.865f,2.973f,a))*ss(-6.974f,-6.207f,x)*ss(5.031f,1.687f,x);
    }
    float cream=ss(threshold-.097f,threshold+.112f,a+stain);
    float jaw=ss(-4.508f,-6.17f,x)*ss(1.84f,2.14f,a+stain);
    return sat(cream*w+(.732f-.34f*cream)*jaw);
}
inline V roughColour(Ink ink,V q,const Pose&p){
    switch(ink.part()){
        case HIDE:case KNOB:
            return mix(rgb(38,43,46),rgb(161,158,147),countershade(q.x,q.y,ink.side(),p,0));
        case WING:return mix(rgb(46,53,54),rgb(189,187,175),wingMap(q.x,q.y,q.z,ink.side(),p,0));
        case TAIL:return mix(rgb(34,40,44),rgb(193,186,167),flukeMap(q.x,q.y,ink.side(),p,0)*ss(.55f,-.304f,q.z));
        case PLATE:case SCUTE:return rgb(155,143,117);
        case PIT:case IRIS:case SLIT:return rgb(14,16,17);
        default:return rgb(42,46,47);
    }
}
inline Sample coat(Ink ink,V q,V&n,float pixel,const Pose&p,int chart){
    int side=ink.side(),id=ink.id();
    Part part=ink.part();
    float seat=-1.f;
    bool healed=part==HEALED;
    if(part==CUFF||healed){
        seat=q.z;part=Part(id>>16);id&=65535;
        if(part==WING||part==TAIL){
            q.z=sinf(q.y);q.y=.5f-.5f*cosf(q.y);
        }else q.z=0;
    }
    int seed=p.mode==CALF?9233:p.mode==MOTHER?10193:17870;
    if(part==WING)seed+=side*187;
    V skin=rgb(35,40,44),ivory=rgb(198,193,178);
    float tone=1,shine=.493f,light=0;
    float u=q.x,v=q.y;
    if(part==MANTLE||part==AURICLE){
        float phase=q.y*q.y;
        float flute=q.y*(16.f*phase*phase-20.f*phase+5.f);
        float salt=noise(5.233f*q.y+1.337f*q.z,11.41f*q.x,id);
        float stripe=ss(-.068f,.74f,flute+.326f*(salt-.5f));
        V flesh=mix(rgb(86,71,68),rgb(155,129,111),.57f*h(id,131)+.43f*salt);
        V ink=mix(rgb(37,34,38),rgb(61,48,49),salt);
        V c=mix(flesh,ink,stripe*(.73f-.37f*ss(.36f,.744f,q.x)));
        float atLip=ss(.392f,.863f,q.z)*bell(q.y/.214f);
        float pallor=ss(.651f,.774f,q.x)*ss(.93f,.753f,q.x)*ss(.42f,.916f,abs(q.y));
        c=mix(c,rgb(181,164,143),pallor*.446f);
        if(part==AURICLE)c=mix(c,ink,.163f+.309f*atLip);
        c*=.613f+.314f*ss(.0f,.384f,q.x);
        c*=1-.641f*atLip*ss(.388f,.624f,q.x);
        return {c,.389f};
    }
    if(part==CYAMID){
        float joint=ss(-.361f,.91f,cosf(8.f*TAU*q.x));
        V oxide=mix(rgb(89,66,37),rgb(170,129,76),h(id,331));
        return {oxide*(.661f+.27f*joint+.118f*q.z),.264f};
    }
    if(part==EDGE){
        float grain=fb(q.x*16.317f,q.y*14.62f,seed+131);
        V edge=mix(rgb(64,57,44),rgb(155,139,100),grain);
        return {edge*(.737f-.58f*q.z),.197f};
    }
    if(part==IRIS){
        float r=sqrtf(sq(q.x*2.95f)+sq(q.y));
        float iris=ss(.91f,.677f,r)*ss(.419f,.566f,r);
        float band=.74f+.41f*noise(23.f*q.x,19.f*q.y,491);
        return {mix(rgb(11,14,17),rgb(76,47,23),iris*band)*(.874f-.556f*q.z),.968f};
    }
    if(part==SLIT)return {rgb(9,12,13)*(.65f+.326f*q.z),.091f};
    if(part==HAIR)return {mix(rgb(28,27,24),rgb(95,82,63),q.x),.32f};
    if(part==PLATE||part==LIP||part==SCUTE||part==PIT)
        return chalk(ink,q,n,pixel,p);
    if(part==HIDE||part==KNOB||part==LID||part==SEAM){
        float a=q.y;
        u=q.x+.286f*side*sinf(a);
        v=1.157f*cosf(a)+.347f*side*sinf(a);
        if(chart==1){u=q.x;v=a*side;}
        if(chart==2){u=q.x+3.76f;v=(PI-a)*side;}
    }
    if(part==WING){
        u*=4.317f;
        v=copysignf(sat(q.y)*.843f+.112f*abs(q.z)*(1-2*q.y),q.z);
    }
    if(part==TAIL){u*=side*2.448f;v=1.39f*v+.137f*q.z;}
    if(part==SADDLE){u=q.x+.14f*q.z;v=q.z+(q.y-.942f)*.771f;}
    float fine=ss(.017f,.00165f,pixel),medium=ss(.051f,.012f,pixel);
    float field=fb(.72f*u,.81f*v,seed+69);
    float wrinkle=fb(4.3f*u+field*.89f,5.76f*v-field*.91f,seed);
    float coast=fb(u*14.37f+1.69f*wrinkle,v*20.63f-.76f*field,seed+78);
    float grain=medium>0?noise(79.19f*u,103.1f*v,seed+51):.5f;
    float porous=fine>0?noise(227.4f*u,267.31f*v+grain,seed+67):.5f;
    Wear wear=weather(part,q,side,p,seed,u,v,pixel,field,wrinkle,coast,grain,porous);
    float scar=(field-.5f)+.728f*(wrinkle-.5f)+.304f*(coast-.5f)+.134f*(grain-.5f);
    float age=ss(.186f,.518f,scar);
    V lead=p.mode==CALF?rgb(61,67,68):p.mode==MOTHER?rgb(33,39,42):rgb(39,44,47);
    skin=mix(lead,rgb(82,84,80),age*(p.live()?.184f:.537f));
    if(part==HIDE||part==KNOB){
        float x=q.x,a=q.y;
        light=countershade(x,a,side,p,.427f*scar);
        if(part==HIDE&&a>2.904f&&x>.03f&&x<1.f){
            float mark=navel(x,a);
            light*=1-.563f*mark;
            tone*=1-.411f*mark;
            shine*=1-.468f*mark;
        }
        if(p.mode==CALF&&x>1.52f&&x<4.6f){
            // A few fading fetal folds on the flank of the peduncle.
            float dx=x+.138f*cosf(a)+.058f*ss(2.11f,1.37f,a)*side+.074f*scar;
            float band=.14f*bell((dx-2.032f)/.134f)+.11f*bell((dx-2.728f)/.097f)+
                       .073f*bell((dx-3.499f)/.124f)+.043f*bell((dx-4.146f)/.116f);
            light+=band*ss(.807f,1.327f,a)*ss(3.07f,2.748f,a);
        }
        float throat=pleatWeight(x,a)*(p.mode==CALF?.654f:1.f);
        if(throat>.003f){
            float phase=pleatPhase(x,a,side)+.031f*(coast-.5f)+.024f*(grain-.5f);
            Pleat fold=foldAt(x,phase);
            float groove=fold.groove*throat;
            float lip=fold.lip*throat;
            tone*=1-(.21f+.288f*fold.strength)*groove+.046f*lip;
            light*=1-(.324f+.371f*fold.strength+.112f*(wrinkle-.5f))*groove;
            shine*=1-.37f*groove;
            light*=.911f+.141f*fold.strength;
        }
        float jaw=closing(x);
        if(jaw>.0001f){
            float d=abs(a-PI*.5f);
            float seam=ss(.051f+pixel,.009f-pixel,d)*jaw;
            tone*=1-.88f*seam;
            shine*=1-.691f*seam;
            float wash=ss(.133f,.029f,abs(a-1.784f+scar*.21f))*jaw;
            light+=wash*ss(.071f,.38f,scar)*.283f;
        }
        if(x>-3.051f&&x<-.854f){
            float dx=x+2.021f,dy=a-1.711f-.117f*dx;
            float shoulder=bell(sqrtf(sq(dx/.619f)+sq(dy/.267f)));
            tone*=1-.465f*shoulder;
            shine*=1-.286f*shoulder;
        }
        if(part==KNOB){
            float pallor=ss(.07f,.78f,q.z)*(.006f+.098f*ss(.39f,.78f,coast)*h(id,9));
            tone*=.927f+.137f*q.z;
            tone*=1-.59f*ss(.87f,.993f,q.z);
            light+=pallor;
        }
    }else if(part==WING){
        float w=wingMap(q.x,q.y,q.z,side,p,scar*.363f);
        light=(.043f+.946f*w)*ss(.008f,.198f,q.x);
        if(p.mode==CALF)light=mix(light,.67f,.271f*ss(.022f,.157f,q.x));
        ivory=rgb(205,203,189);
        float wear=ss(.355f,.026f,q.y)*ss(.203f,.46f,q.x);
        float old=ss(.579f,.762f,.22f*field+.55f*wrinkle+.23f*coast);
        light*=1-(p.live()?.132f:.37f)*wear*old;
        light+=.04f*ss(.97f,.69f,q.y)*ss(.006f,.144f,q.x);
        tone*=.771f+.258f*ss(.0f,.57f,q.x);
        float root=ss(.19f,.0f,q.x);
        shine*=1-.419f*root;
        tone*=1-.312f*root;
        float cuff=ss(.15f,.021f,q.x);
        float pressure=ss(.007f,.076f,q.x)*cuff;
        float crease=q.x+.0081f*(wrinkle-.5f)-.021f*q.y+.0037f*q.z;
        tone*=1-.18f*pressure*bell((crease-.039f)/.0091f);
        light*=1-cuff*(.739f-.334f*coast);
    }else if(part==TAIL){
        float white=flukeMap(q.x,q.y,side,p,scar*.36f);
        light=white*(.042f+.958f*ss(.63f,-.558f,q.z));
        float edge=ss(.116f,.005f,1-q.y+scar*.029f);
        light+=edge*(.128f+.253f*wrinkle);
        skin*=.851f;
    }else if(part==LID||part==SEAM){
        float dist=q.z;
        float tuck=ss(.133f,.012f,dist);
        float crease=ss(.062f,.004f,abs(dist-.317f+.094f*(coast-.5f)));
        float rim=bell((dist-.109f)/.048f);
        float ash=ss(.242f,.452f,scar+.15f*porous)*ss(.083f,.271f,dist);
        skin=mix(skin,rgb(67,62,55),.55f*ash);
        tone*=1-.58f*tuck-.28f*crease+.19f*rim;
        shine=.509f+.193f*rim-.311f*tuck;
    }else if(part==SADDLE)tone*=.886f;
    float freckle=ss(.619f,.81f,.56f*coast+.306f*grain+.134f*field);
    float mottling=ss(.625f,.74f,.493f*wrinkle+.318f*coast+.189f*grain);
    float relief=(.075f+.147f*medium)*(.52f+.48f*fine);
    float fineLine=ss(.0037f,.00062f,pixel);
    float streak=fine>0?noise(61.39f*u+2.37f*coast,197.44f*v+1.11f*wrinkle,seed-713):.5f;
    float pebble=fineLine>0?noise(497.34f*u+.67f*coast,653.71f*v+.73f*grain,seed+703):.5f;
    float lining=.159f*(streak-.5f)*fine+.198f*(pebble-.5f)*fineLine;
    V agitation=V(coast-.5f,grain-.5f,porous-.5f)*relief+
                   V(.37f*lining,.72f*lining,wear.relief-.611f*lining);
    n=un(n+p.axis(agitation));
    tone*=1+.186f*fine*(streak-.5f)+.196f*fineLine*(pebble-.5f);
    tone*=1+.383f*(field-.5f)+.324f*(wrinkle-.5f)+.281f*(coast-.5f)+
                 medium*.265f*(grain-.5f)+fine*.219f*(porous-.5f);
    light=sat(light)*(1.f-.41f*mottling-.284f*freckle);
    V c=mix(skin,ivory,light)*tone;
    if(part==WING&&q.y<.271f&&q.x>.216f)c*=1-.141f*freckle;
    V calc=mix(rgb(129,120,103),rgb(194,190,166),coast);
    c=mix(c,calc,sat(wear.salt));
    c=mix(c,c*V(.782f,.688f,.576f)+rgb(26,22,14),sat(wear.burnished));
    c=mix(c,rgb(32,35,36)*(.674f+.54f*grain),sat(wear.coal));
    shine*=1-.42f*sat(wear.salt+wear.coal+.331f*wear.burnished);
    if(seat>=0){
        float worn=ss(1.561f,1.025f,seat+.217f*(coast-.5f)+.121f*(porous-.5f));
        float band=bell((seat-1.02f-.164f*(grain-.5f))/.179f);
        float dark=ss(1.228f,.842f,seat+.192f*(grain-.5f));
        if(healed){
            float old=ss(.841f,.279f,seat);
            c=mix(c,mix(rgb(67,61,54),rgb(133,118,84),coast),worn*.774f);
            c=mix(c,rgb(185,174,144),band*(.51f+.39f*grain));
            c*=1-.31f*old+.19f*(coast-.5f)*worn;
        }else{
            V edge=mix(rgb(62,51,38),rgb(119,97,67),coast);
            c=mix(c,edge,.46f*worn);
            c*=1-.641f*dark-.067f*band;
        }
        shine*=1-.433f*worn;
    }
    if(p.loss>0){
        float time=ss(.031f,.721f,p.loss);
        float bleach=ss(.031f,.646f,p.loss+.317f*scar-.11f);
        float margin=part==HIDE?ss(.193f,.0f,q.z):0.f;
        float flaking=ss(.429f,.713f,.468f*wrinkle+.348f*coast+.184f*grain);
        V oxide=mix(rgb(64,61,52),rgb(145,127,92),.641f*coast+.359f*field);
        V pearl=mix(rgb(111,101,79),rgb(183,165,126),.62f*wrinkle+.38f*grain);
        c=mix(c,oxide*tone,sat(.71f*time+.497f*margin));
        c=mix(c,pearl*tone,sat(.41f*bleach+.471f*margin)*flaking);
        c*=1-.341f*margin*(1-flaking)-.178f*time;
        shine*=1-.671f*time;
    }
    return {c,shine*(.791f+.427f*wrinkle+.046f*float(id&1))};
}

// The longitudinal atlas is well conditioned on the flanks. At the crown
// and the midline of the pleats two shorter charts avoid a pinched texture
// and meet without a mirror seam as the body rolls under the camera.
inline Sample paint(Ink ink,V q,V&n,float pixel,const Pose&p){
    Part kind=ink.part();
    bool trunk=kind==HIDE||kind==KNOB||kind==LID||kind==SEAM;
    if(!trunk&&(kind==HEALED||kind==CUFF))trunk=(ink.id()>>16)==HIDE;
    if(!trunk)return coat(ink,q,n,pixel,p,0);
    int chart=abs(q.y)<PI*.5f?1:2;
    float weight=chart==1?ss(.686f,.432f,abs(q.y)):ss(2.497f,2.761f,abs(q.y));
    if(weight<=.0f)return coat(ink,q,n,pixel,p,0);
    if(weight>=1.f)return coat(ink,q,n,pixel,p,chart);
    V other=n;
    Sample ax=coat(ink,q,n,pixel,p,0),pole=coat(ink,q,other,pixel,p,chart);
    n=un(mix(n,other,weight));
    return {mix(ax.c,pole.c,weight),mix(ax.gloss,pole.gloss,weight)};
}
}
