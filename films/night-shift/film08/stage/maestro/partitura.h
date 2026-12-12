#pragma once
#include "axis.h"

namespace maestro {
// A position in the conducting pattern. Each hand is measured from the
// centre of his shoulders, in moving coat axes. The baton has its own axis.
// Roll of the empty hand is 0 for palm down, 90 edge on, 180 palm up.
struct Gesture {
    V r,l;
    float az,el,roll,open,spread;
    Gesture operator+(const Gesture& a)const{return{r+a.r,l+a.l,az+a.az,el+a.el,roll+a.roll,open+a.open,spread+a.spread};}
    Gesture operator*(float s)const{return{r*s,l*s,az*s,el*s,roll*s,open*s,spread*s};}
};
inline Gesture blend(Gesture a,Gesture b,float u){return a*(1-u)+b*u;}
struct Cue{float t;Gesture hand;};
inline Gesture gesture(float t,std::initializer_list<Cue> score){
    auto a=score.begin(),b=a+1;
    if(t<=a->t)return a->hand;
    for(;b<score.end();++a,++b)if(t<b->t)return blend(a->hand,b->hand,step(a->t,b->t,t));
    return a->hand;
}
inline Gesture conducting(float beats,bool abandon=false) {
    // The ictus, rebound, outward second beat and high third, with
    // anticipation at the elbow. There is no loop reset at the barline.
    static constexpr Gesture waltz[]={
        {{ .126f,-.214f,.463f},{-.209f,-.160f,.423f},-24,  4, 22,.74f,.52f},
        {{ .181f,-.053f,.437f},{-.268f,-.079f,.461f},-16, 42, 36,.82f,.57f},
        {{ .331f, .002f,.393f},{-.286f,-.009f,.393f},-11, 44, 77,.71f,.43f},
        {{ .509f,-.101f,.311f},{-.396f,-.028f,.364f}, 41,  7,104,.85f,.47f},
        {{ .489f, .032f,.272f},{-.467f, .076f,.297f}, 18, 39,112,.91f,.61f},
        {{ .333f, .097f,.303f},{-.429f, .102f,.312f},-16, 60, 83,.80f,.72f},
        {{ .174f, .054f,.353f},{-.361f, .076f,.347f},-45, 27, 60,.58f,.29f},
        {{ .206f, .206f,.308f},{-.259f, .153f,.335f},-24, 67, 52,.43f,.21f},
        {{ .298f, .252f,.285f},{-.208f, .134f,.296f}, -2, 83, 31,.44f,.28f}
    };
    float q=part(beats/3.f)*9;
    int i=int(q);float t=q-i,s=1-t;
    Gesture a=waltz[(i+8)%9],b=waltz[i%9],c=waltz[(i+1)%9],d=waltz[(i+2)%9];
    Gesture h=b*((1+2*t)*s*s+.5f*t*t*s)+c*((1+2*s)*t*t+.5f*s*s*t)+a*(-.5f*s*s*t)+d*(-.5f*t*t*s);
    float variation=.68f*sinf(2.08f*beats-.3f)+.32f*sinf(.718f*beats);
    h.l+=(X*.047f+Y*.081f-Z*.057f)*variation;
    h.r+=V(.014f,-.025f,.019f)*variation;
    h.el+=5.f*variation;
    if(!abandon){
        // The music rest slopes up toward the rear. The wrist finishes the
        // downbeat just above its lower edge, the stick already rebounding
        // over the top line of the score. Allow for his forward bow as well.
        float beatOne=step(.160f,.017f,abs(part(beats/3.f+.5f)-.5f));
        h.r+=V(.044f,.105f,-.047f)*beatOne;
        h.l+=V(-.027f,.108f,-.043f)*beatOne;
        h.el+=18.5f*beatOne;
    }
    if(abandon){
        h.r.x=.238f+1.27f*(h.r.x-.230f);
        h.r.y=h.r.y*1.33f+.031f;
        h.l.x=-.320f+1.13f*(h.l.x+.32f);
        h.l.y+=.117f*sinf(tau*(beats-.37f)/3)+.078f;
        h.l.z+=.072f;
        h.az+=13*sinf(tau*beats/3+.61f);h.el+=13*cosf(tau*beats/3+1.f);
        h.open=clamp(h.open+.03f+.10f*variation);
        h.spread=clamp(h.spread+.2f);
    }
    return h;
}
inline Gesture score(float t) {
    constexpr Gesture arrest={{.404f,.190f,.312f},{-.363f,.076f,.380f},-13,61,38,.39f,.30f};
    constexpr Gesture second={{.388f,.211f,.335f},{-.398f,-.052f,.399f},27,48,59,.34f,.19f};
    constexpr Gesture pre={{.293f,.263f,.283f},{-.322f,.083f,.390f},12,77,54,.57f,.34f};
    constexpr Gesture check={{.216f,-.064f,.479f},{-.248f,-.141f,.356f},-28,13,48,.47f,.25f};
    constexpr Gesture compose={{.175f,-.124f,.367f},{-.182f,-.307f,.228f},-45,52,73,.33f,.12f};
    constexpr Gesture turn={{.311f,-.183f,.242f},{-.203f,-.363f,.149f},17,33,88,.20f,.13f};
    constexpr Gesture prepared={{.481f,.098f,.270f},{-.227f,-.307f,.246f},37,77,89,.31f,.16f};
    constexpr Gesture point={{.126f,.025f,.535f},{-.215f,-.314f,.264f},-3,14,91,.39f,.16f};
    constexpr Gesture offer={{.124f,.025f,.535f},{-.536f,-.167f,.322f},-3,14,172,.96f,.87f};
    constexpr Gesture lift={{.442f,.232f,.269f},{-.366f,.179f,.347f},30,71,98,.62f,.36f};
    constexpr Gesture triumph={{.426f,.271f,.234f},{-.544f,.216f,.289f},21,54,152,.92f,.82f};
    constexpr Gesture thanks={{.221f,-.399f,.217f},{-.469f,.032f,.400f},14,-38,173,.96f,.78f};
    constexpr Gesture folded={{.171f,-.333f,.226f},{-.052f,-.170f,.230f},-17,-49,82,.47f,.24f};
    constexpr Gesture proud={{.382f,.046f,.302f},{-.323f,-.172f,.271f},24,62,140,.73f,.44f};
    constexpr Gesture awful={{.341f,-.041f,.326f},{-.294f,-.192f,.259f},12,-24,121,.51f,.34f};
    if(t<5.9166f){
        // Begin on an extravagant outward arc. As the dolly comes round,
        // contract the radius little by little until the hand hangs still.
        Gesture h=conducting(t*2);
        float wide=step(5.56f,.0f,t),ictus=step(.15f,.025f,abs(part(t/1.5f+.5f)-.5f));
        h.r+=V(.126f+.083f*wide,0,-.034f);
        h.r+=V(.082f,.021f,-.020f)*ictus;
        h.el+=8.f*ictus;
        h.l.x-=.032f;
        h.az+=15.f+62.f*ictus+12.f*wide;
        return blend(h,arrest,step(5.566f,5.9166f,t));
    }
    if(t<13.5f){
        Gesture h=arrest;
        // The stick's vibration outlives the strings. The hand is fixed.
        float relax=step(10.22f,11.91f,t);
        h.el+=2.73f*sinf(26.31f*(t-10))*step(11.29f,10.f,t);
        h.l+=V(.011f,-.039f,-.008f)*relax;
        h.open-=.116f*relax;
        return h;
    }
    if(t<14)return gesture(t,{{13.5f,arrest},{13.75f,{{.345f,.282f,.289f},{-.452f,.201f,.315f},-3,83,151,.93f,.9f}},
                                      {14,conducting(0)}});
    if(t<16.4166f)return blend(conducting((t-14)*2),second,step(16.106f,16.4166f,t));
    if(t<22.0f){
        Gesture v=second;
        v.l+=V(.126f,-.214f,-.133f)*step(18.39f,19.46f,t);
        v.r+=V(-.042f,-.043f,-.015f)*step(18.88f,19.40f,t);
        v.el+=10*step(18.9f,19.76f,t);
        return v;
    }
    if(t<32)return gesture(t,{{22,second},{25.46f,pre},{26.057f,pre},{26.193f,{{.332f,.291f,.279f},{-.318f,.089f,.387f},17,84,54,.59f,.38f}},
                           {26.4166f,check},{26.87f,check},{27.59f,compose},{28.04f,compose},
                           {29.16f,turn},{29.63f,turn},{30.33f,prepared},{30.50f,prepared},
                           {30.8333f,point},{31.00f,point},{31.63f,offer},{32,offer}});
    if(t<40){
        Gesture beat=gesture(t,{{32,offer},{36.42f,offer},
                         {36.84f,{{.158f,-.039f,.454f},{-.455f,-.073f,.353f},-5,25,155,.83f,.54f}},
                         {37.50f,{{.397f,.194f,.285f},{-.443f,.166f,.304f},20,68,127,.85f,.63f}},
                         {37.82f,{{.331f,.187f,.312f},{-.411f,.128f,.333f},8,73,111,.73f,.40f}},
                         {38.49f,{{.158f,-.041f,.424f},{-.268f,-.076f,.399f},-39,23,54,.48f,.27f}},
                         {39.00f,{{.446f,.014f,.326f},{-.380f,-.060f,.360f},28,24,88,.62f,.39f}},
                         {39.52f,{{.253f,.012f,.377f},{-.231f,.031f,.342f},-29,14,49,.50f,.22f}},
                         {39.829f,lift},{40,conducting(0)}});
        // Out from his chest first, then up. The stick describes a loop
        // around his line of sight as he gives her time to draw breath.
        float awe=g(t,37.089f,.184f),down=g(t,38.159f,.176f);
        float lead=g(t,39.664f,.104f)+g(t,39.927f,.064f);
        beat.r+=V(.047f,-.026f,-.02f)*(awe+down)+V(.071f,-.034f,-.013f)*lead;
        beat.az+=17.f*awe+29.f*down+16.f*lead;
        beat.el-=5.f*awe+12.f*down+10.f*lead;
        return beat;
    }
    if(t<46)return conducting((t-40)*2.f);
    if(t<54.f){
        Gesture beat=conducting((t-46)*3,true);
        // Reach into the first desks on the turn, then give the soloist
        // the same emphatic cue in the third bar.
        float tutti=g(t,46.798f,.145f),solo=g(t,48.445f,.139f);
        beat.r+=V(-.025f,-.011f,.152f)*tutti+V(-.108f,-.063f,.128f)*solo;
        beat.el-=12.f*solo;
        return blend(beat,triumph,step(53.76f,54.f,t));
    }
    if(t<65.f)return gesture(t,{{54,triumph},{55.29f,triumph},
                 {55.58f,{{.517f,.212f,.235f},{-.539f,.145f,.326f},51,19,169,.87f,.66f}},
                 {55.88f,{{.324f,.117f,.320f},{-.505f,.055f,.362f},-21,47,173,.86f,.72f}},
                 {56.33f,thanks},{56.91f,thanks},{57.33f,folded},{58.12f,folded},
                 {58.92f,thanks},{59.66f,thanks},{60.68f,proud},{65,proud}});
    Gesture m=gesture(t,{{65,proud},{66.1666f,proud},{66.583f,awful},
                             {66.748f,{{.337f,-.033f,.325f},{-.294f,-.203f,.258f},12,-17,119,.49f,.30f}},
                             {67.12f,awful},{68,awful}});
    m.el-=4.6f*step(67.236f,67.59f,t);
    return m;
}
} // namespace maestro
