#pragma once
#include "raster.h"
namespace wash {
inline M haze(V c){return M(c,LUMINOUS,0,1);}
// The opposite shore-facing angle looks inland under dense sea grape. Large,
// leathery leaves, little green grapes and windows of hard tropical light.
inline void understory(Stage&g){
    auto color=[&](float h,float d,float tint){
        float a=ss(.075f,.72f,h);
        V shadow=mix(V(.008f,.032f,.021f),V(.021f,.055f,.028f),tint);
        V lit=mix(V(.059f,.131f,.049f),V(.221f,.277f,.039f),tint);
        return mix(shadow,lit,a)*d+V(.012f,.023f,.024f);
    };
    for(int row=0;row<2;row++){
        for(int i=0;i<27;i++){
            RNG rand(mixhash(key(row,i,6743)));
            // Axial angles from the central beach. All roots sit beyond the
            // sandbar, 0.6 to 2.5 m away, with parallax between the two banks.
            float az=.58f+(i+rand(.11f,.87f))*.035f;
            float radius=(47.f+16.f*row+rand(1,23))/max(.093f,cosf(az));
            V p(-13+radius*sinf(az),-.12f,1.f-radius*cosf(az));
            float size=radius*rand(.041f,.111f),H=radius*rand(.087f,.29f);
            if(!g.visible(p+Y*(H*.5f),H+size))continue;
            V tilt=V(rand(-.29f,.39f),1,rand(-.22f,.29f));
            V top=p+tilt*H;
            V base=p+tilt*(.29f*H);
            float hue=rand();
            M brown=haze(mix(V(.032f,.027f,.014f),V(.144f,.099f,.054f),rand()));
            g.cyl(p,base,.04f*H,brown,5,.031f*H,false);
            g.cyl(base,top,.034f*H,brown,5,.011f*H,false);
            for(int j=0;j<11;j++){
                float angle=j*2.39f+.18f*row;
                float rank=j/12.f;
                V joint=mix(p,top,rank+.064f);
                V arm=horizon(angle)*(size*rand(.28f,1.16f));
                V end=joint+arm+Y*(size*rand(.28f,.78f));
                g.cyl(joint,end,.014f*H,brown,4,.006f*H,false);
                float base=rand(.37f,1.21f);
                // A pair of deep olive masses behind the translucent outer leaves.
                g.ell(end-arm*.32f,V(.73f,.35f,.7f)*size,haze(color(rank*.61f,base*.86f,hue)),7);
                for(int k=0;k<8;k++){
                    float q=k*2.39f+angle;
                    V axis=horizon(q);
                    float breeze=.13f*sinf(g.s*1.33f+az*4.2f+q)+.08f*cosf(g.s*2.13f+j);
                    V normal=un(V(axis.x*.84f,rand(.3f,1.26f),axis.z*.86f));
                    V right=un(cross(Y,normal)),up=un(cross(normal,right));
                    float scale=size*rand(.24f,.73f);
                    V center=end+axis*scale+Y*((breeze+rand(-.6f,.36f))*scale);
                    V shade=color(rank,base*rand(.618f,1.43f),sat(hue+rand(-.18f,.24f)));
                    if(rand.test(.061f))shade=shade*V(2.6f,1.1f,.46f);
                    V last=center+right*(.78f*scale);
                    for(int w=1;w<=7;w++){
                        float x=TAU*w/7;
                        V next=center+(right*(cosf(x)*.81f)+up*sinf(x))*scale;
                        g.tri(last,next,center+normal*(.11f*scale),haze(shade*rand(.91f,1.12f)));
                        last=next;
                    }
                }
            }
        }
    }
}

// The inland plants are well beyond the focal plane. Rasterise the distant
// canopy at a pitch finer than its smallest blur disc, then pass real depths
// to the film lens so that nearby legs and grains stay perfectly resolved.
inline void distantGrove(Frame&frame,const Camera&cam,float s){
    if(s<72.f||s>=79.f)return;
    int div=std::max(1,cam.w/474);
    Camera c=cam;
    c.w=(cam.w+div-1)/div;c.h=(cam.h+div-1)/div;
    c.F/=div;c.cx/=div;c.cy/=div;
    Stage grove(c,s);
    understory(grove);
    if(grove.faces.empty())return;
    Raster groveDepth(c);groveDepth.draw(grove);
    Pic hue(c.w,c.h);Mask z(c.w,c.h);
    for(int i=0;i<c.w*c.h;i++){
        auto a=groveDepth.image[i];
        if(a.id){hue[i]=grove.faces[a.id-1].m.c;z[i]=1.f/a.iz;}
    }
    for(int y=0;y<cam.h;y++)for(int x=0;x<cam.w;x++){
        int k=y*cam.w+x;
        if(frame.z[k]>0.f&&frame.z[k]<26.f)continue;
        float dep=z(x/div,y/div);
        if(dep<=0.f||(frame.z[k]>0.f&&frame.z[k]<=dep))continue;
        float u=(x+.5f)/div-.5f,v=(y+.5f)/div-.5f;
        V color=hue.sample(u,v);
        if(z.sample(u,v)<.74f*dep)color=hue(x/div,y/div);
        frame.color[k]=color;frame.z[k]=dep;
    }
}
}
