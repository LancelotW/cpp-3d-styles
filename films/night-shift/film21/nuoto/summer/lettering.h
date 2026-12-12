#pragma once
#include "workshop.h"
namespace summer {
// Painted by the same sign shop that made the chromed lettering on the
// sun terrace. A round six, high-waisted R, open 4 and very narrow '1'.
inline float body(char a){
    switch(a){
        case ' ':return .44f;case 'I':return .143f;case '1':return .4f;
        case 'F':case 'L':case 'E':case 'J':return .584f;
        case '0':case '6':case '8':case '9':return .679f;
        case 'M':case 'W':return .997f;case 'O':case 'G':case 'Q':return .916f;
        case 'A':case 'V':case 'D':case 'R':case 'C':return .807f;
        case '.':return .16f;default:return .722f;
    }
}
inline void stencil(V p,V U,V H,char a,M mat,float thickness,int resolution){
    float w=body(a),s=.5f*thickness;
    V Xs=unit(U)*len(H);
    auto f=[&](float x,float y){return p+U*(x*w)+H*y;};
    auto segment=[&](float x,float y,float b,float d){
        V v=f(x,y),q=f(b,d);V h=unit(cross(cross(U,H),q-v))*(s*len(H));
        strip(v,q,h,mat);
    };
    auto joint=[&](float x,float y){disc(f(x,y),Xs*s,H*s,mat,6);};
    auto arc=[&](float x,float y,float r,float h,float p0=0,float p1=2){
        int n=std::max(3,int((p1-p0)*resolution*.51f+.5f));
        V prev,back;
        for(int i=0;i<=n;i++){
            float th=piS*along(p0,p1,float(i)/n);
            V dir=Xs*cosf(th)+H*sinf(th),q=f(x+r*cosf(th),y+h*sinf(th));
            V v=q-dir*s,u=q+dir*s;if(i)quad(prev,back,u,v,mat);
            prev=v;back=u;
        }
    };
    float l=s/w,b=1-l,u=1-s;
    auto left=[&](){segment(l,0,l,1);};auto right=[&](){segment(b,0,b,1);};
    auto top=[&](){segment(0,u,1,u);};auto base=[&](){segment(0,s,1,s);};
    switch(a){
        case 'A':segment(l,.012f,.5f,u);segment(.5f,u,b,.012f);joint(.5f,u);segment(.236f,.322f,.764f,.322f);break;
        case 'B':left();segment(0,u,.56f,u);segment(0,.522f,.56f,.522f);segment(0,s,.56f,s);
                 arc(.56f,(u+.522f)/2,b-.56f,(u-.522f)/2,-.5f,.5f);
                 arc(.56f,(s+.522f)/2,b-.56f,(.522f-s)/2,-.5f,.5f);break;
        case 'C':arc(.52f,.50f,.52f-l,.50f-s,.224f,1.776f);break;
        case 'D':left();segment(l,u,.39f,u);segment(l,s,.39f,s);arc(.39f,.5f,b-.39f,.5f-s,-.5f,.5f);break;
        case 'E':left();base();top();segment(l,.517f,.887f,.517f);break;
        case 'F':left();top();segment(l,.52f,.90f,.52f);break;
        case 'G':arc(.5f,.5f,.5f-l,.5f-s,.21f,2.f);segment(b,.5f,.56f,.5f);break;
        case 'H':left();right();segment(l,.5f,b,.5f);break;
        case 'I':segment(.5f,0,.5f,1);break;
        case 'J':segment(b,.29f,b,1);arc(.5f,.29f,.5f-l,.29f-s,1,2);break;
        case 'K':left();segment(l,.38f,b,.968f);segment(.415f,.606f,b,.03f);break;
        case 'L':left();base();break;
        case 'M':left();right();segment(l,u,.5f,.337f);segment(.5f,.337f,b,u);joint(.5f,.337f);break;
        case 'N':left();right();segment(l,u,b,s);break;
        case 'O':case '0':case 'Q':arc(.5f,.50f,.5f-l,.5f-s);
                 if(a=='Q')segment(.6f,.30f,1,-.055f);break;
        case 'P':case 'R':left();segment(l,u,.55f,u);segment(l,.446f,.55f,.446f);
                 arc(.55f,(u+.446f)/2,b-.55f,(u-.446f)/2,-.5f,.5f);
                 if(a=='R')segment(.506f,.449f,b,.032f);break;
        case 'S':arc(.5f,.725f,.42f-l,.28f-s,.117f,1.49f);arc(.5f,.271f,.50f-l,.27f-s,1.089f,2.509f);
                 segment(.51f,.516f,.499f,.483f);break;
        case 'T':top();segment(.5f,0,.5f,1);break;
        case 'U':segment(l,.34f,l,1);segment(b,.34f,b,1);arc(.5f,.34f,.5f-l,.34f-s,1,2);break;
        case 'V':segment(l,1,.5f,s);segment(.5f,s,b,1);joint(.5f,s);break;
        case 'W':segment(l,.99f,.255f,s);segment(.255f,s,.5f,.69f);segment(.5f,.69f,.745f,s);segment(.745f,s,b,.99f);break;
        case 'X':segment(l,.97f,b,.03f);segment(l,.03f,b,.97f);break;
        case 'Y':segment(l,.97f,.5f,.51f);segment(.5f,.51f,b,.97f);segment(.5f,0,.5f,.51f);break;
        case 'Z':top();base();segment(l,s,b,u);break;
        case '1':segment(.115f,.742f,.76f,.922f);segment(.76f,0,.76f,1);break;
        case '2':arc(.49f,.709f,.46f-l,.285f-s,-.187f,1);segment(.799f,.593f,.071f,s);base();break;
        case '3':arc(.45f,.729f,.43f-l,.27f-s,-.5f,.80f);arc(.45f,.27f,.5f-l,.27f-s,1.18f,2.5f);break;
        case '4':segment(.719f,0,.719f,1);segment(.71f,.952f,l,.303f);segment(0,.303f,1,.303f);break;
        case '5':segment(.139f,u,b,u);segment(.171f,1,.14f,.476f);arc(.451f,.298f,.5f-l,.31f-s,1.205f,2.73f);break;
        case '6':arc(.5f,.302f,.5f-l,.302f-s);segment(l,.317f,.173f,.61f);segment(.173f,.61f,.635f,.967f);break;
        case '7':top();segment(b,u,.273f,.022f);break;
        case '8':arc(.5f,.735f,.443f-l,.265f-s);arc(.5f,.265f,.5f-l,.265f-s);break;
        case '9':arc(.5f,.70f,.5f-l,.30f-s);segment(b,.679f,.815f,.375f);segment(.815f,.375f,.39f,.03f);break;
        case '.':joint(.50f,s);break;
        default:break;
    }
}
inline float lengthOf(std::string_view word,float track){
    float w=-track;for(char a:word)w+=body(a)+track;return std::max(0.f,w);
}
inline void capitals(V ctr,V right,V up,std::string_view word,float h,M m,float tracking=.15f,float stroke=.139f,int segs=18){
    V U=right*h,H=up*h;V p=ctr-U*(lengthOf(word,tracking)*.5f)-H*.5f;
    for(char a:word){if(a!=' ')stencil(p,U,H,a,m,stroke,segs);p+=U*(body(a)+tracking);}
}
inline void aurora(Front f,float rad,M sun,M seaColour,int segs=18){
    disc(f.at(0,0,.008f),f.r*(.624f*rad),Y*(.624f*rad),sun,segs,0,piS);
    for(int i=0;i<11;i++){
        float a=(i+1.f)*piS/12;
        V d=f.r*cosf(a)+Y*sinf(a),u=Y*cosf(a)-f.r*sinf(a),p=f.at(0,0,.008f);
        quad(p+d*(rad*.697f)-u*(rad*.031f),p+d*(rad*.697f)+u*(rad*.031f),
            p+d*(rad*(i%2?.896f:1.f))+u*(rad*.057f),p+d*(rad*(i%2?.896f:1.f))-u*(rad*.057f),sun);
    }
    for(int k=0;k<3;k++){
        float r=(2.01f-.45f*k)*rad;
        f.pane(0,(-.064f-.116f*k)*rad,.009f,r,.064f*rad,seaColour);
    }
}
} // namespace summer
