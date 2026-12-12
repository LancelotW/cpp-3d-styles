#pragma once
#include "surf_tide.h"
namespace wash {
// The draining blanket is thinnest over the tops of the grains. In hollows,
// short reflection rays find the shell above them and the sky between leaves.
inline void skim(Frame&frame,const Camera&cam,float s){
    float strength=.0f;
    if(s<8.f)strength=.59f*ss(7.84f,4.15f,s);
    if(s>15.19f&&s<26.91f)strength=ss(15.42f,17.25f,s)*ss(26.88f,18.11f,s);
    if(s>69.41f&&s<83.3f)strength=ss(69.46f,71.11f,s)*ss(83.3f,73.19f,s);
    if(s>84.12f)strength=.52f*ss(84.12f,86.17f,s);
    if(strength<.01f)return;
    for(int y=0;y<cam.h;y++)for(int x=0;x<cam.w;x++){
        int k=y*cam.w+x;
        float z=frame.z[k];
        if(z<.05f||z>128.f)continue;
        V ray=cam.ray(x+.5f,y+.5f);
        V p=cam.p+ray*z;
        float h=p.y+.022f*max(0.f,p.z-4.f);
        if(h>.047f||h<-.055f||p.z< -13.f||p.z>14.f)continue;
        Section a=tide.row(p.x);float distance=a.edge-p.z;
        if(distance<.015f||p.z<a.history-.62f)continue;
        float broad=noise(p.x*1.15f,p.z*.81f,803);
        float edge=ss(-.57f,.39f,p.z-a.history+.58f*(broad-.5f));
        float speck=noise(p.x*21.7f,p.z*24.3f,135);
        float pore=noise(4.81f*p.x+.05f*s,5.35f*p.z-.17f*s,617);
        float count=.56f*broad+.28f*pore+.16f*speck;
        float close=ss(2.63f,.05f,distance);
        float coverage=ss(.22f,.62f,count+.18f*close);
        float film=strength*edge*ss(.048f,.018f,h)*(.22f+.76f*coverage);
        if(film<.013f)continue;
        float angle=ss(.39f,.77f,count);
        V normal=un(V((pore-.53f)*.14f+(speck-.5f)*.037f,1.f,(broad-.42f)*.166f+(pore-.5f)*.039f));
        V eye=-un(ray);
        float nv=sat(dot(eye,normal));
        V refl=normal*(2*nv)-eye;
        if(refl.y<0)refl.y=-refl.y;
        float F=.061f+.83f*q4(1-nv);
        V sky=mix(V(.047f,.132f,.078f),V(.32f,.555f,.62f),ss(-.36f,.24f,refl.z));
        V glint=sky*(.44f+.449f*surfShade(p,s));
        if(F>.144f&&angle>.025f){
            for(float t:{.29f,.744f,1.51f,2.73f,4.26f}){
                V q=cam.project(p+refl*t);int i=int(q.x),j=int(q.y);
                if((unsigned)i>=unsigned(cam.w)||(unsigned)j>=unsigned(cam.h))break;
                float hit=frame.z(i,j);
                if(hit<z-.027f||hit>q.z+.074f)continue;
                V high=cam.p+cam.ray(i+.5f,j+.5f)*hit;
                if(high.y<.024f)continue;
                glint=mix(glint,frame.color(i,j),.86f*ss(.013f,.15f,high.y));
                break;
            }
        }
        float shine=1.92f/sq(1.f+235.f*(1-sat(dot(refl,sunlight))));
        V wet=frame.color[k]*V(.59f,.649f,.716f)*(.76f+.27f*speck);
        wet=mix(wet,glint,F*(.58f+.37f*angle))+V(1,.89f,.67f)*shine;
        frame.color[k]=mix(frame.color[k],wet,film);
    }
}
}
