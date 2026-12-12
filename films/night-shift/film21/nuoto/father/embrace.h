#pragma once
namespace father {
struct BackMark{
    V surface,normal,aim;
};
// Two different heights on the curved back of the red knitted suit.
// Offsets are from the girl's common shoulder-blade guide. Her sternum
// rises while he holds her and relaxes as she starts to look round.
inline BackMark placePalm(const Frame&f,const ceremony::Chart&e,int side){
    const float t=f.t,s=side;
    V back=f.space.rel(e.girlBack);
    float squeeze=e.squeeze;
    float rock=wave(115.156f,115.931f,116.41f,117.313f,t);
    float give=wave(114.58f,115.189f,115.793f,116.478f,t);
    float pat=g(t,114.718f,.092f)-.29f*g(t,114.89f,.121f);
    float chuckle=g(t,115.317f,.104f)+.577f*g(t,115.732f,.146f);
    float settle=step(113.737f,114.148f,t);
    if(side<0){
        V offset(-.0482f-.008f*(1-settle)+.0057f*rock+.0018f*give,
                 -.1021f-.0103f*rock-.007f*(1-settle)-.0017f*chuckle,
                  .0165f+.00143f*give+.00127f*squeeze);
        V inward{.282f,-.154f+.017f*rock+.046f*(1-settle),-.947f};
        V toward{1,-.121f+.051f*squeeze-.028f*rock,.312f};
        return {back+offset,unit(inward),normalTo(toward,unit(inward))};
    }
    V offset(.0396f+.0078f*rock+.001f*give,
              .0347f-.0121f*rock-.0121f*(1-settle)+.0016f*chuckle,
              -.0128f+.0023f*give+.00015f*squeeze+.00118f*pat);
    V inward{-.041f,-.404f+.074f*(1-settle),-.913f};
    V toward{-1,.119f-.023f*give+.046f*rock,.077f};
    return {back+offset,unit(inward),normalTo(toward,unit(inward))};
}
inline void takeDaughter(Frame&f,const ceremony::Chart&e,int side,float lift,float swing,float trail){
    int i=side>0;float s=side,t=f.t;
    float k=e.kneel,h=e.hug,b=e.inhale;
    float lead=wave(107.327f,107.987f,108.219f,108.882f,t);
    float glee=g(t,115.31f,.161f)+.514f*g(t,115.739f,.182f)+.31f*g(t,116.31f,.192f);
    float respond=side>0?step(113.488f,114.107f,t):step(113.681f,114.321f,t);
    float catchUp=side>0?step(113.629f,114.213f,t):step(113.842f,114.451f,t);
    float breathe=g(t,113.573f,.192f)-.319f*g(t,113.767f,.166f);
    float sink=side>0?step(114.031f,114.474f,t):step(114.227f,114.773f,t);
    float elbowUp=side>0?wave(108.419f,108.792f,108.91f,109.236f,t):
                            wave(108.531f,108.911f,108.981f,109.351f,t);
    float carry=side>0?wave(113.597f,113.987f,114.154f,114.611f,t):
                         wave(113.804f,114.24f,114.337f,114.746f,t);
    float living=sin(3.71f*t+.71f*s);
    Arm& arm=f.arms[i];arm.bare=true;
    arm.shrug=.012f*e.wrap-.011f*h+.0067f*e.squeeze+.003f*glee+.016f*elbowUp
             +.0051f*s*swing+.0031f*living-.0067f*breathe+.0081f*carry-.003f*sink;
    float pull=s*(.198f+.009f*e.wrap+.012f*e.wrap*(1-respond)+.017f*elbowUp-.005f*b);
    arm.shoulder=f.shoulder+f.coat.orient({pull,arm.shrug,
                                          -.013f*b+.009f*s*swing+.014f*respond-.0037f*e.squeeze});
    float upper=-8.783f+s*swing*16.32f+lead*5.77f-.94f*living;
    float lower=12.91f+s*trail*18.37f+7.13f*lead-.91f*s;
    Gesture wait=dropArm(f,side,upper,lower,-7.19f+9.19f*swing,.19f+.069f*lead,.019f+lead*.043f);
    float trailIn=wave(107.421f,108.177f,108.256f,108.719f,t);
    wait.wrist+=f.coat.orient({.0287f*s*trailIn,.012f*lead,.037f*trailIn});
    arm.soft=.51f+.24f*living;
    arm.lag=.57f*(swing-trail)-.48f*elbowUp-.57f*carry+.31f*breathe;
    arm.spread=.117f+.26f*lead+.41f*carry;
    // His right hand is near the high knee. The other hangs beside the
    // folded leg with a little more elbow room for the passing towel.
    V lap=f.pelvis(s*((side>0?.269f:.284f)+.038f*elbowUp+.009f*breathe),
             (side>0?.066f:.030f)+.071f*elbowUp+.007f*living+.013f*breathe,
             (side>0?.246f:.193f)+.044f*b+.018f*e.bow+.013f*breathe);
    Gesture rest=reachFor(lap,unit(f.coat.orient({-.279f*s,side>0?-.37f:-.613f,.839f})),
        f.coat.orient({-.78f*s,-.64f,-.16f}),f.coat.orient({s*(side>0?.937f:.839f),-.571f,-.447f+.104f*b}),s,
        .13f+.06f*e.bow+.074f*b,{0,0,.054f});
    float arrive=side>0?step(107.646f,108.637f,t):step(107.476f,108.719f,t);
    Gesture pos=pass(wait,rest,arrive);
    if(t>113.47f){
        BackMark red=placePalm(f,e,side);
        V pole=side>0?V(.769f,-.696f,-.11f):V(-.665f,-.94f,-.185f);
        pole.x+=s*(.233f*carry-.039f*sink);
        pole.y-=.076f*sink+.034f*e.squeeze;
        float pressure=e.squeeze*catchUp+.28f*glee;
        float stroke=g(t,116.372f,.316f);
        // He meets her back with the heel of one hand first and the
        // lower palm a fraction later. The thumbs remain free to close.
        V surface=red.surface+red.normal*(.0008f*pressure-.00073f*glee);
        surface-=red.normal*(side>0?.0051f+.0025f*e.squeeze+.0019f*g(t,116.43f,.24f)-.0023f*g(t,114.83f,.17f):
                     .0011f*e.squeeze+.00065f*wave(114.58f,115.189f,115.793f,116.478f,t)+.0003f*g(t,116.41f,.24f));
        surface+=Y*(side<0?.0067f*stroke:-.0041f*stroke);
        // The lower hand rolls on the heel. The upper hand settles with
        // its ring finger first and bears more weight when he leans back.
        float roll=side<0?.063f+.011f*pressure:.0137f;
        V snug=unit(red.normal+unit(cross(red.aim,red.normal))*(s*roll));
        float give=side>0?follow(t,{{113.825f,0},{114.077f,-.00138f},{114.172f,.00048f},
            {114.587f,.00172f},{114.847f,.0001f},{115.165f,.00157f},{115.484f,-.00148f},
            {115.744f,-.00163f},{116.021f,-.00279f},{116.273f,-.00194f},{116.57f,.00039f},{116.956f,-.00071f}}):
            follow(t,{{114.119f,0},{114.389f,.00134f},{114.827f,.00119f},{115.56f,.00007f},
              {115.922f,.00049f},{116.535f,.00315f},{116.716f,.00251f},{116.979f,.00026f}});
        surface+=red.normal*give;
        Gesture close=reachFor(surface,red.aim,snug,f.coat.orient(pole),s,.093f,
                               {0,.0237f,.0561f});
        pos.pole=unit(pos.pole);close.pole=unit(close.pole);
        pos=pass(pos,close,respond);
        float swingOut=4*respond*(1-respond);
        float weigh=4*catchUp*(1-catchUp);
        pos.wrist+=V(s*(side>0?.101f:.103f),side>0?.024f:-.017f,side>0?.119f:.137f)*swingOut;
        if(side<0)pos.wrist.z+=.011f*g(t,114.172f,.106f);
        else pos.wrist.z+=.0068f*g(t,113.949f,.071f);
        pos.pole+=f.coat.orient({.116f*s*weigh,-.23f*swingOut,-.027f*weigh});
        arm.cradle=step(.32f,.982f,respond);
        arm.press=pressure;
    }
    perform(arm,s,pos,respond);
}
} // namespace father
