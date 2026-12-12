#pragma once
namespace capua {
inline void rettedLinen(Texel&t){
    linen(t);
    float s=t.u,v=t.v;
    float v0=.0031f*sinf(v*11.f+3.77f*s)+noise(s*37.f,v*17.f,392)*.0011f;
    float u=min(s,.413f-s)+v0;
    float edge=ss(.0237f,.0201f,u)*ss(.008f,.012f,u);
    float thread=ss(.00167f,.00063f,abs(u-.029f));
    float dark=ss(.003f,.001f,abs(u-.041f))+ss(.0018f,.0007f,abs(u-.006f));
    float ink=fb(s*36.73f,v*6.71f,64);
    float age=ss(.641f,.861f,ink);
    V dyed=rgb(194,167,123)*(.761f+.372f*ink);
    t.c=mix(t.c,dyed,sat(.583f*edge+.742f*thread)*(.91f-.67f*age));
    t.c*=.883f+.167f*ink-.34f*dark;
}
inline void shelfCuttings(Stage&g,const Plane&L,float y){
    M pith(rgb(99,88,47),TRUNK,67);
    V root=L.at(-.367f,y+.008f,1.317f);
    RNG r(3271);
    auto stem=[&](float s){return root+L.r*(s*.419f)+L.d*(.067f*s+.035f*sinf(s*4.61f))+Y*(.0028f*sinf(s*5.37f));};
    for(int i=0;i<13;i++){
        float f=i/13.f;
        V p=stem(f),q=stem((i+1.f)/13);
        g.cyl(p,q,.0021f,pith,5,.00157f);
        if(i==1||i==4||i==5||i==10)continue;
        V d=un(L.d*((i%2?-.65f:.79f)+r(-.417f,.27f))+L.r*r(.29f,1.14f))*r(.054f,.091f)+Y*r(-.002f,.009f);
        float curl=r(-.0034f,.011f);
        V side=un(cross(d,Y))*r(.0071f,.0127f)+Y*r(-.005f,.005f);
        V tip=p+d,spine=mix(p,tip,.54f)+Y*curl;
        V c=(i%3==0?rgb(155,157,106):rgb(91,114,61))*r(.72f,1.149f);
        M m(c,LEAF,i+457);
        for(float a:{-1,1}){
            V edge=mix(p,tip,.456f)+side*a+Y*(.32f*curl);
            g.tri(p,edge,spine,m);g.tri(tip,edge,spine,m);
        }
        g.wire(p+Y*.00087f,spine+Y*.00087f,.000741f,M(rgb(169,151,84),LEAF,i));
        g.foot(mix(p,tip,.48f)-Y*.004f,.012f,.38f,.011f);
    }
    // A shallow splash on the board and several split husks still caught
    // in the seam left by gathered grain.
    M husk(rgb(194,147,81),STRAW,521),ash(rgb(118,87,46),STRAW,919);
    for(int i=0;i<22;i++){
        float v=r(-.05f,.063f),u=r(-.034f,.087f);
        V p=L.at(.017f+u,y+.005f,1.497f+v);
        V grain=horizon(r(0,TAU))*.0067f;
        g.oval(p,grain,Y*.00173f,un(cross(Y,grain))*.0022f,r.test(.8f)?husk:ash,6,4);
        if(i%3==0)g.wire(p,p+grain*2.17f+Y*.001f,.00069f,husk);
    }
}
}
