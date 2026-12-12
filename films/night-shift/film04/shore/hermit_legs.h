#pragma once
#include "hermit_rig.h"
namespace coenobita {

inline void Animal::walkLeg(int side,int pair) {
    float s=side,fore=pair?0.f:1.f;
    int seed=212+pair*61+(side==1?0:31);
    float deploy=staged(legs,(pair?.44f:.0f)+(side>0?.195f:0.f));
    if(cap&&S<3.5f){
        // Rear support appears in silhouette under the seal before either
        // forward leg tests the ground. The shell stays canted on one edge.
        float test=pair?(side<0?ss(1.705f,2.103f,S):ss(1.972f,2.362f,S))
                      :(side<0?ss(2.113f,2.504f,S):ss(2.442f,2.864f,S));
        deploy=max(deploy,test);
    }
    const bool waking=c.id==0&&c.home==1&&S>=74.95f&&S<76.84f;
    float set=0,release=0;
    if(waking){
        float uncoil=pair?(side<0?75.69f:75.91f):(side<0?75.064f:75.313f);
        set=pair?(side<0?76.144f:76.326f):(side<0?75.426f:75.71f);
        deploy=max(deploy,ss(uncoil,set,S));
        release=pair?1.f:ss(side<0?75.878f:76.159f,side<0?76.246f:76.515f,S);
    }
    float size=(pair?.96f:1.045f)*(1+.044f*s);
    float swing=0;
    V toe=foot(side,pair,swing);
    V hip=face(s*(.084f+.010f*fore),-.056f,-.112f+.084f*fore);
    if(cap&&S<3.47f){
        float tuck=(1-ss(2.45f,3.248f,S));
        if(pair)toe+=V(-s*.095f,0,.101f)*tuck;
        else toe+=V(-s*.024f,0,.065f)*tuck;
        V soil=world(toe);
        toe.y+=tuck*(ground(soil.x,soil.z)-soil.y-D*.005f)/D;
    }
    if(waking&&!pair&&release<.9999f){
        // Do not drag the first two supporting points with the overturning
        // chamber. Each is fixed in world space until its opposite has set.
        const auto plant=block(set).crabs[0];
        V address=plant.p+(plant.r()*(s*(side<0?.182f:.202f))+facing(plant.yaw)*.098f)*D;
        address.y=ground(address.x,address.z)-.0037f*D;
        toe=mix(to(address),toe,release);
        float lift=.041f*sinf(release*PI);
        toe.y+=lift;toe.x+=s*.36f*lift;
    }
    V offset=V(s*.018f,.102f+.004f*fore,-.029f*fore+.027f*(1-fore)+swing*.011f);
    V ankle=toe+offset;
    V knee=bend(hip,ankle,V(.54f*s,1.22f,fore?.084f:-.61f),.211f-.011f*fore,.251f);
    knee+=V(0,.015f*swing,.010f*(1-fore));
    V elbow=mix(knee,ankle,.406f)+V(s*.047f,.019f,fore?.012f:-.010f);
    if(waking&&!pair){
        float roll=1-release;
        knee=mix(knee,V(s*.179f,min(knee.y,.253f),-.029f),roll*.85f);
        elbow=mix(elbow,V(s*.216f,.151f,.027f),roll*.77f);
    }
    V folded=A-E*.063f+L*(s*(pair?.138f:.118f))+T*(pair?-.011f:.045f);
    V k0=folded+T*(pair?.020f:.044f)-E*.029f;
    V a0=folded-T*.061f+L*(s*.003f);
    V f0=folded-T*.087f-L*(s*.058f);
    V e0=folded+E*.002f+L*(s*.02f);
    if(cap) {
        k0+=T*.131f-L*(s*.016f);
        e0+=T*.235f+L*(s*.050f)-E*.014f;
        a0+=T*.260f+L*(s*.066f);
        f0+=T*.281f+L*(s*.106f);
        float low=.79f*(1.f-ss(.17f,.99f,out));
        // The leading leg makes its first exploratory touch almost flat.
        knee.y=max(hip.y-.045f,mix(knee.y,.116f,low));
        elbow.y=mix(elbow.y,.087f,low);
        ankle.y=mix(ankle.y,.049f,low);
        toe.z+=fore*.129f*(1-ss(.04f,.88f,out));
    }
    if(waking){
        // Rise over the lip before the tip curls down. This makes an arch
        // in the sagittal plane while keeping the outward passage clear.
        float over=sin(deploy*PI);
        toe.y+=.058f*over;toe.z+=.062f*over;
        ankle.z+=.057f*over;
    }
    knee=mix(k0,knee,deploy);
    elbow=mix(e0,elbow,deploy);
    ankle=mix(a0,ankle,deploy);
    toe=mix(f0,toe,deploy);
    V lo(0,0,1);
    M disk=skin(mix(ink.dark,ink.joint,.62f),JOINT,seed+2,.38f,.20f);
    M tibia=skin(mix(ink.red,ink.flame,.35f),RUSSET,seed+3,.31f,.35f);
    M middle=skin(mix(ink.red,ink.flame,.21f),RUSSET,seed+4,.33f,.36f);
    M femur=skin(mix(ink.red,ink.purple,.19f),RUSSET,seed+5,.37f,.26f);
    float w=(.038f+.002f*fore)*size;
    auto bearing=[&](V a,V b,V guide,float radius,float slide,M material){
        V d=un(b-a),u=perp(guide,d),v=cross(d,u);
        berry(b-d*slide,u*radius,d*(radius*.71f),v*(radius*.84f),material,14,8);
    };
    // Merus: flattened near its socket, broad in section at the middle,
    // contracting to the glistening hinge between it and the carpus.
    V a=hip,b=knee,d=un(b-a),across=perp(lo,d),up=perp(Y,d);
    V bow=up*.015f+across*(fore?.005f:-.005f);
    Hide upper=sweep({{a-d*.019f,w*.50f,w*.51f},{a,w*.72f,w*.89f},
                 {mix(a,b,.18f)+bow*.57f,w*1.02f,w*1.13f},
                 {mix(a,b,.51f)+bow,w*1.06f,w*1.28f},
                 {mix(a,b,.76f)+bow*.60f,w*.97f,w*1.14f},
                 {b-d*.018f,w*.93f,w*.82f},{b+d*.004f,w*.51f,w*.52f}},
                 across,femur,17,3,.024f,.205f);
    bearing(a,b,across,w*.83f,.003f,disk);
    spines(upper,seed,14,s>0?4.55f:1.68f,.31f,.27f,.88f,.0034f,1.36f,ink.red);
    comb(upper,seed+1,15,1.42f,1.48f,.33f,.93f,.014f,.00101f,.67f,.32f);
    // Carpus shielded by a flange with a serrated upper ridge.
    a=knee;b=elbow;d=un(b-a);across=perp(Z,d);
    V jut=un(Y+X*s*.72f)*(.009f+.005f*fore);
    Hide carpus=sweep({{a-d*.007f,w*.65f,w*.56f},
              {mix(a,b,.14f)+jut*.51f,w*.85f,w*.94f},
              {mix(a,b,.26f)+jut,w*.94f,w*1.08f},
              {mix(a,b,.52f)+jut,w*.88f,w*.92f},
              {mix(a,b,.76f)+jut*.67f,w*.92f,w*.80f},
              {b-d*.010f,w*.82f,w*.83f},{b+d*.006f,w*.43f,w*.46f}},
              across,middle,17,3,.021f,.123f);
    bearing(a,b,across,w*.76f,.004f,disk);
    dew(carpus,seed+342,3,.0052f,ink.red,.25f,.70f);
    float top=s>0?4.42f:1.81f;
    spines(carpus,seed+10,13,top,.51f,.18f,.85f,.0042f,1.60f,ink.flame);
    spines(carpus,seed+11,8,0,.89f,.12f,.79f,.0029f,1.05f,ink.red);
    comb(carpus,seed+12,18,top,.66f,.09f,.95f,.022f,.00092f,.39f,.56f);
    comb(carpus,seed+13,16,.18f,1.31f,.18f,.85f,.015f,.00102f,.84f,.28f);
    // The propodus carries a row of rough teeth on its inner, groundward
    // edge and a scattering of bristles which catch the backlight.
    a=elbow;b=ankle;d=un(b-a);
    across=perp(Z,d);
    V curve=perp(X*s,d)*.006f+across*.004f;
    Hide lower=sweep({{a-d*.009f,w*.51f,w*.59f},{a+d*.006f,w*.85f,w*.77f},
               {mix(a,b,.19f)+curve*.6f,w*.97f,w*.81f},
               {mix(a,b,.40f)+curve,w*.91f,w*.72f},
               {mix(a,b,.70f)+curve*.68f,w*.72f,w*.59f},
               {b-d*.014f,w*.61f,w*.50f},{b-d*.004f,w*.63f,w*.53f},
               {b+d*.008f,w*.34f,w*.32f}},across,tibia,18,3,.018f,.165f);
    dew(lower,seed+355,5,.0043f,ink.red,.18f,.82f);
    bearing(a,b,across,w*.52f,.002f,disk);
    spines(lower,seed+14,19,s>0?1.71f:4.88f,.44f,.18f,.92f,.0034f,1.35f,ink.flame);
    comb(lower,seed+15,23,s>0?4.76f:1.49f,.43f,.13f,.98f,.024f,.00095f,.67f,.35f);
    comb(lower,seed+16,24,s>0?1.63f:4.66f,.53f,.12f,.98f,.021f,.00083f,.76f,.59f);
    comb(lower,seed+17,12,.18f,1.56f,.29f,.93f,.017f,.00088f,.72f,.39f);
    // A continuous curved dactyl, point set slightly into the sand. Amber
    // gives way to a black corneous hook and a rake of dark ventral spines.
    a=ankle;b=toe;d=un(b-a);
    V tangent=perp(V(s*.76f,-.32f,fore?.24f:-.34f),d);
    V hook=tangent*(.013f+.006f*fore);
    V footBow=hook+Y*.003f;
    auto digit=sweep({{a-d*.006f,w*.31f,w*.29f},{a+d*.008f,w*.48f,w*.45f},
                 {mix(a,b,.24f)+footBow*.69f,w*.46f,w*.38f},
                 {mix(a,b,.52f)+footBow,w*.33f,w*.30f},
                 {mix(a,b,.74f)+footBow*.77f,w*.20f,w*.17f},
                 {mix(a,b,.89f)+footBow*.48f,w*.118f,w*.10f},
                 {b,.0007f,.0008f}},perp(Z,d),skin(ink.flame,NAIL,seed+18,.29f,.39f),
                 14,3,.014f,.110f);
    comb(digit,seed+19,19,s>0?4.42f:1.58f,.68f,.06f,.65f,.019f,.00091f,1.31f,.36f);
    if(lod>0){
        for(int i=0;i<5;i++){
            float f=.19f+.10f*i,ang=s>0?1.32f:4.92f;
            V q=digit.p(f,ang),n=digit.n(f,ang),v=digit.tangent(f);
            V start=q-n*.0008f,end=q+n*(.0035f+.0006f*i)+v*.005f;
            pin(start,end,.0018f,.0002f,M(ink.horn,CHITIN,seed,.33f,.27f),5);
        }
    }
}
} // namespace coenobita
