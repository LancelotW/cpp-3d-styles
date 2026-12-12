#pragma once
#include "scene.h"
struct Vehicle:Unit{
    M body,window=M(rgb(26,39,47),CARGLASS),tyre=M(rgb(24,27,29),DIESEL),trim=M(rgb(117,117,114),CARPAINT),steel=M(rgb(166,164,154),CARPAINT);
    M seal=M(rgb(22,23,25),DIESEL),red=M(rgb(178,32,33),CARPAINT),shell=M(rgb(206,207,193),CARPAINT);
    void axle(float x,float y,float z,float radius,float distance){
        V p={x,y,z},s=X*(x<0?-1:1);
        if(distance>0.f)p.y+=(radius-.003f-a.at(p).y)/a.u.y;
        tube(p-s*.218f,p+s*.052f,radius,tyre,25);
        tube(p+s*.052f,p+s*.077f,radius,tyre,25,radius*.899f);
        tube(p+s*.077f,p+s*.078f,radius*.717f,seal,25);
        tube(p+s*.078f,p+s*.091f,radius*.617f,trim,25);
        rim(p+s*.093f,Y,Z,radius*.531f,.017f,steel,24);
        tube(p+s*.091f,p+s*.119f,radius*.287f,steel,17);
        for(int j=0;j<7;j++){
            float b=j*TAU/7+distance/radius;
            V t=p+(Y*cosf(b)+Z*sinf(b))*.139f;
            tube(t+s*.089f,t+s*.094f,.021f,seal,7);
        }
        for(int j=0;j<21;j++){
            float b=j*PI/21.f,c=b+PI/21;
            V t=p+s*.042f,u=Y*sinf(b)+Z*cosf(b),v=Y*sinf(c)+Z*cosf(c);
            quad(t+u*(radius+.007f),t+v*(radius+.007f),t+v*(radius+.069f),t+u*(radius+.069f),seal);
            line(t+u*(radius+.076f),t+v*(radius+.076f),.029f,trim);
            line(t+u*(radius+.095f),t+v*(radius+.095f),.025f,body);
        }
    }
    void plate(float z,float y,int seed){
        float s=z<0?-1:1;
        V p={0,y,z};
        box(p,{.509f,.152f,.023f},trim);
        box(p+Z*(s*.011f),{.485f,.136f,.016f},seal);
        std::u16string code=u"K 214";
        code[0]=char16_t(65+(seed*7)%23);
        code[2]=char16_t(49+seed%9);
        code[3]=char16_t(48+(seed/7)%10);
        code[4]=char16_t(48+(seed/13)%10);
        g.label(a.at(p+Z*(s*.022f)),-a.r*(s*.431f),a.u*.102f,code,rgb(223,215,192),rgb(25,26,24));
    }
    void panel(V a,V b,V c,V d,M mat,float edge=.046f){
        quad(a,b,c,d,mat);
        for(auto [p,q]:{pair{a,b},pair{b,c},pair{c,d},pair{d,a}})line(p,q,edge,seal);
    }
    void rearDoors(float w,float z,float H,float belt,float blue){
        float zi=-z-.037f;
        box({0,1.025f,-z-.028f},{2*w-.06f,.18f,.024f},red);
        box({0,1.299f,zi},{.017f,1.784f,.019f},seal);
        box({0,H-.24f,zi},{w*1.83f,.033f,.027f},trim);
        for(float k:{-1,1}){
            box({k*(w-.091f),1.28f,zi},{.021f,1.729f,.017f},seal);
            V p={k*.447f,1.69f,zi-.02f};
            box(p,{.694f,.631f,.039f},seal);
            face(p-Z*.023f,X*.615f,Y*.551f,M(rgb(28,42,55),CARGLASS,4));
            // The Red Cross shows through the two frosted rear panes when the brake lights come on.
            face(p-Z*.027f,X*.329f,Y*.098f,red);
            face(p-Z*.027f,X*.098f,Y*.329f,red);
            for(float y:{.69f,1.88f}){
                V latch={k*(w-.109f),y,zi-.033f};
                box(latch,{.151f,.053f,.029f},trim);
                tube(latch-Y*.049f,latch+Y*.049f,.021f,steel,8);
            }
            box({k*.124f,1.201f,zi-.019f},{.164f,.032f,.052f},tyre);
            box({k*.124f,1.206f,zi-.042f},{.137f,.023f,.031f},steel);
            V lamp={k*(w-.169f),.733f,zi-.037f};
            box(lamp,{.201f,.408f,.067f},seal);
            box(lamp+Y*.118f-Z*.037f,{.152f,.089f,.026f},M(rgb(194,108,28),CARPAINT));
            box(lamp-Y*.003f-Z*.039f,{.151f,.148f,.028f},M(0,CARLAMP,0,0,0,V(2.83f,.046f,.006f)));
            box(lamp-Y*.124f-Z*.038f,{.151f,.067f,.028f},trim);
            dotlight(lamp-Z*.069f,V(1,.037f,.009f)*4.4f,.077f);
            box({k*(w-.136f),H-.139f,zi},{.146f,.054f,.048f},M(0,CARLAMP,0,0,0,V(.66f,.025f,.006f)));
        }
        box({.231f,.517f,zi-.188f},{1.178f,.069f,.456f},tyre);
        line({-.373f,.552f,zi-.394f},{.814f,.552f,zi-.394f},.034f,trim);
        plate(zi-.035f,.76f,614);
    }
    void build(bool ambulance,bool wagon,int seed,float blue=0,float distance=0){
        RNG r(seed);
        V colors[]={rgb(194,54,43),rgb(179,172,142),rgb(174,79,46),rgb(65,84,92),rgb(57,92,111),rgb(69,97,87),rgb(182,184,163),rgb(210,164,98),rgb(175,161,125)};
        body=M(ambulance?rgb(227,224,210):colors[seed%9],CARPAINT,seed);
        float W=ambulance?1.968f:r(1.61f,1.811f),L=ambulance?4.96f:r(3.88f,4.68f);
        float H=ambulance?2.427f:wagon?r(1.65f,1.83f):r(1.388f,1.522f);
        float belt=ambulance?1.223f:H*.646f;
        float z=L*.5f,w=W*.5f,hood=ambulance?.474f:r(1.078f,1.27f);
        float boot=ambulance?.0f:wagon?.16f:.811f;
        float A=-z+boot,B=z-hood,run=ambulance?.411f:.493f,C=B-run,D=A+run*(ambulance?.0f:wagon?.17f:.759f);
        float low=.346f,front=belt-(ambulance?.109f:.092f),rear=belt-.052f;
        box({0,.381f,0},{W*.834f,.221f,L-.24f},tyre);
        box({0,.437f,0},{W-.14f,.196f,L-.06f},body);
        box({0,.5f*(low+rear-.069f),-.031f},{W-.096f,rear-.069f-low,L-.118f},body);
        // Rolled corners on the bonnet and beltline.
        for(float d:{-1.f,1.f}){
            V p={d*(w-.062f),front,z},q={d*(w-.054f),belt,B},t={d*(w-.043f),belt,A},u={d*(w-.046f),rear,-z};
            V p0={d*w,front-.091f,z-.074f},q0={d*w,belt-.059f,B},t0={d*w,belt-.059f,A},u0={d*w,rear-.068f,-z+.071f};
            quad(p,q,q0,p0,body);quad(q,t,t0,q0,body);quad(t,u,u0,t0,body);
            V pl={d*(w-.029f),.413f,z-.074f},ul={d*(w-.033f),.413f,-z+.071f};
            quad(p0,q0,{d*w,.424f,B},pl,body);
            quad(q0,t0,{d*w,.426f,A},{d*w,.424f,B},body);
            quad(t0,u0,ul,{d*w,.426f,A},body);
            quad(p,p0,pl,{d*(w-.062f),.425f,z},body);
            quad(u,u0,ul,{d*(w-.046f),.425f,-z},body);
            line(q+X*.007f*d,t+X*.007f*d,.028f,trim);
            line({d*(w+.012f),.59f,-z+.043f},{d*(w+.009f),.59f,z-.06f},.046f,seal);
            line({d*(w+.016f),.613f,-z+.061f},{d*(w+.014f),.613f,z-.079f},.012f,trim);
            line(p,p+V(-d*.089f,0,-.143f),.021f,trim);
            line(p+V(-d*.092f,0,-.144f),q-X*d*.09f,.01f,seal);
            line({d*(w+.011f),.431f,-z+.12f},{d*(w+.014f),.431f,z-.17f},.022f,trim);
        }
        quad({w-.062f,front,z},{-w+.062f,front,z},{-w+.054f,belt,B},{w-.054f,belt,B},body);
        quad({w-.046f,rear,-z},{-w+.046f,rear,-z},{-w+.043f,belt,A},{w-.043f,belt,A},body);
        box({0,.5f*(front+.412f),z-.033f},{W-.123f,front-.412f,.064f},body);
        box({0,.5f*(rear+.415f),-z+.028f},{W-.087f,rear-.415f,.059f},body);
        float lift=H-.091f,slope=ambulance?.049f:.146f;
        V U={w-.054f,belt,B},V0={w-slope,lift,C},T={w-.043f,belt,A},S={w-slope,lift,D};
        auto fl=[](V p){return V(-p.x,p.y,p.z);};
        panel(fl(U),U,V0,fl(V0),M(rgb(29,46,53),CARGLASS,1),.064f);
        for(float d:{-1.f,1.f})line({d*.03f,belt+.027f,B+.01f},{d*.478f,belt+.037f,B+.009f},.017f,seal);
        panel(fl(T),T,S,fl(S),ambulance?body:M(rgb(23,35,41),CARGLASS,2),.047f);
        box({0,H-.069f,.5f*(C+D)},{W-2*slope+.062f,.095f,C-D+.064f},M(body.c*1.11f,CARPAINT));
        box({0,H-.017f,.5f*(C+D)},{W-2*slope-.048f,.044f,C-D-.046f},M(body.c*1.161f,CARPAINT));
        if(ambulance)rearDoors(w,z,H,belt,blue);
        else plate(-z-.036f,.662f,seed);
        box({0,.414f,z+.031f},{W-.013f,.153f,.147f},tyre);
        box({0,.416f,-z-.061f},{W-.014f,.132f,.125f},tyre);
        box({0,.451f,z+.108f},{W-.079f,.046f,.024f},trim);
        box({0,.436f,-z-.129f},{W-.088f,.047f,.027f},trim);
        box({0,belt*.72f,z+.011f},{W*.471f,.249f,.046f},tyre);
        for(int j=0;j<6;j++)line({-.411f,.72f*belt-.092f+.039f*j,z+.038f},{.411f,.72f*belt-.092f+.039f*j,z+.038f},.017f,trim);
        if(!ambulance)plate(z+.09f,.541f,seed);
        for(float s:{-1.f,1.f}){
            V t=s<0?fl(T):T,b=s<0?fl(U):U,c=s<0?fl(V0):V0,d=s<0?fl(S):S;
            if(ambulance){
                quad(t,b,c,d,body);
                V u=mix(t,b,.693f),v=mix(d,c,.737f);
                panel(b+X*.014f*s,u+X*.014f*s,v+X*.014f*s,c+X*.014f*s,M(rgb(36,49,55),CARGLASS,3),.071f);
                box({w*s,1.048f,0},{.026f,.215f,L-.017f},red);
                V p={s*(w+.013f),1.639f,-.959f};
                face(p,Z*.769f,Y*.244f,red);face(p,Z*.244f,Y*.769f,red);
                V beacon={s*.619f,H+.137f,.71f};
                box({s*.619f,H+.035f,.71f},{.412f,.116f,.319f},seal);
                tube(beacon-Y*.061f,beacon+Y*.098f,.108f,M(0,CARLAMP,0,0,0,coldBlue*(.33f+blue*6.8f)),16);
                tube(beacon+Y*.094f,beacon+Y*.123f,.11f,steel,16,.078f);
                dotlight(beacon+Y*.03f,coldBlue*(26*blue+.21f),.136f);
                line({s*(w+.006f),.451f,.642f},{s*(w+.006f),2.193f,.642f},.016f,tyre);
                line({s*(w+.008f),.451f,-2.27f},{s*(w+.008f),2.188f,-2.27f},.017f,tyre);
            }else{
                panel(t,b,c,d,M(rgb(25,43,55),CARGLASS,3),.042f);
                line(mix(t,b,.532f),mix(d,c,.567f),.076f,trim);
                if(wagon)line(mix(t,b,.18f),mix(d,c,.21f),.085f,body);
                line(mix(t,b,.534f)+X*s*.041f,mix(d,c,.571f)+X*s*.036f,.051f,seal);
            }
            line(t,d,.071f,body);line(b,c,.078f,body);
            line(d,c,.042f,trim);
            for(int j=0;j<(ambulance?1:2);j++){
                float o=ambulance?.67f:mix(A,B,.061f+.471f*j);
                line({s*(w+.007f),.438f,o},{s*(w+.007f),belt-.064f,o},.011f,tyre);
                box({s*(w+.027f),belt-.175f,o+.153f},{.044f,.049f,.196f},tyre);
                line({s*(w+.053f),belt-.153f,o+.078f},{s*(w+.053f),belt-.153f,o+.231f},.017f,steel);
            }
            V mirror={s*(w+.175f),belt+.143f,B-.369f};
            line(mirror,mirror-X*s*.261f-Y*.101f,.043f,trim);box(mirror,{.179f,.134f,.11f},tyre);
            face(mirror-Z*.059f,X*.141f,Y*.097f,trim);
            for(float z0:{-z*.616f,z*.626f})axle(s*(w-.017f),ambulance?.355f:.326f,z0,ambulance?.356f:.329f,distance);
            V p={s*(w-.207f),belt*.755f,z+.048f};
            tube(p-Z*.057f,p,.133f,tyre,17);
            tube(p,p+Z*.009f,.114f,steel,17);
            tube(p+Z*.01f,p+Z*.021f,.096f,M(0,CARLAMP,0,0,0,cWarm*15),17);
            float face=sat(dot(a.f,un(g.cam.p-a.at(p))));
            dotlight(p+Z*.037f,cWarm*(12+172*q4(face)),.105f);
            if(!ambulance){
                V tail=V(s*(w-.193f),.706f,-z-.034f);
                box(tail,V(.287f,.183f,.076f),tyre);
                box(tail-Z*.039f,V(.256f,.137f,.021f),M(0,CARLAMP,0,0,0,V(.687f,.014f,.007f)));
                box(tail-Z*.051f+X*s*.083f,V(.069f,.129f,.014f),M(rgb(153,81,32),CARPAINT));
                dotlight(tail-Z*.06f,V(1,.031f,.005f)*1.7f,.064f);
                line({-w+.069f,.819f,-z-.009f},{w-.069f,.819f,-z-.009f},.013f,trim);
            }
        }
        tube({-.593f,.235f,-z+.29f},{-.593f,.235f,-z-.169f},.034f,trim,8);
    }
};
inline Axis vehiclePose(int j,int d){
    int seed=355+j*19+d*111;
    return Axis({14.14f*d+(h(seed)-.5f)*.34f,.006f,10.02f+j*24+1.86f*(h(seed,33)-.5f)},PI+d*(.317f+h(seed,47)*.201f));
}
inline void vehicles(Stage&g,const Action&act,int side){
    if(act.take==ANSWER&&side>0)Vehicle{g,act.van}.build(true,true,614,act.blue,Rescue::vanTravel(act.s));
    if(act.take==LAND)for(int d:{side})for(int j=0;j<26;j++){
        auto a=vehiclePose(j,d);
        if(g.visible(a.o,4.33f))Vehicle{g,a}.build(false,h(j,d,61)>.44f,355+j*19+d*111);
    }
}
