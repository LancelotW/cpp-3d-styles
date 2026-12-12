#pragma once
namespace cetus {
inline Sample chalk(Ink ink,V q,V&n,float pixel,const Pose&p){
    int id=ink.id();
    float weather=h(id,457),gold=h(id,833);
    float detail=ss(.003f,.00057f,pixel);
    if(ink.part()==PLATE){
        float a=q.x*TAU,level=q.y,wall=q.z;
        float co=cosf(a),si=sinf(a);
        float blot=noise(3.924f*co+level*1.04f,4.63f*si-level*3.19f,id);
        float ash=noise(11.f*co+5.f*level,11.39f*si+6.11f*level,id-451);
        float grit=noise(47.f*co+23.f*level,45.f*si-17.4f*level,id+57);
        float b=2.68f*blot+1.187f*ash+.895f*weather+.372f*grit;
        float orange=ss(1.13f,3.761f,b)*ss(.831f,.256f,level);
        V limerock=mix(rgb(170,161,134),rgb(222,215,192),.28f+.72f*weather);
        V iron=mix(rgb(87,71,51),rgb(143,115,78),gold);
        float rim=ss(.298f,.641f,level);
        float aperture=ss(.682f,.982f,level);
        float lower=ss(.341f,.082f,level);
        float channel=ss(.62f,.096f,wall);
        float striation=sin(TAU*(14.671f*level+.249f*blot+.12f*ash+.14f*si));
        float line=ss(.67f,.984f,striation);
        float crack=ss(.62f,.781f,.61f*grit+.39f*ash)*detail;
        V c=mix(limerock,iron,sat(.64f*orange+.28f*lower+.143f*channel+.35f*aperture));
        c=mix(c,rgb(228,220,197),.43f*rim*(1-channel)*(1-aperture));
        float shade=(.757f+.451f*ash+.419f*(blot-.52f)+.478f*detail*(grit-.5f))*
                (.521f+.479f*wall)*(1-.517f*lower)*(1-.79f*aperture);
        shade*=1-.148f*line*detail-.492f*crack;
        float soot=ss(.89f,.251f,level)*ss(.376f,.06f,wall);
        c=mix(c,rgb(54,52,46),soot*.608f);
        n=un(n+V(ash-.5f,grit-.5f,blot-.5f)*(.201f+.133f*detail));
        c*=shade*(1-.17f*p.loss);
        return {c,.098f+.083f*blot};
    }
    if(ink.part()==SCUTE){
        float ridge=noise(16.4f*q.x,9.73f*q.y,id);
        V c=mix(rgb(82,67,53),rgb(154,135,106),ridge);
        return {c*(.46f+.39f*weather)*(.72f+.14f*q.z),.188f};
    }
    float v=noise(q.x*4.69f,q.y*4.18f,id+471);
    V inner=mix(rgb(58,40,39),rgb(102,76,39),gold);
    float shade=ss(1.f,.432f,q.z)*(.319f+.388f*v)*(1-.581f*bell(q.x/.127f));
    return {mix(rgb(17,18,18),inner,shade),.264f+.229f*detail};
}
}
