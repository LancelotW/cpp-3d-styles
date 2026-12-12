#pragma once
#include "strand.h"
#include "tympanum.h"
#include "vicus.h"
namespace capua {
inline void portico(Stage&g,const Plane&f,float W,float D,float H,int count,int seed,int lod,bool ochre=false){
    M lintel(rgb(220,198,160),MARBLE,seed);
    M cornice(ochre?rgb(184,117,45):rgb(165,62,37),PAINT,seed);
    M beam(timber(seed),WOOD,seed);
    float col=H*.0583f;
    for(int i=0;i<count;i++){
        V p=f.at((i/float(count-1)-.5f)*W);
        column(g,p,H,col,seed+i,!ochre,lod);
        if(i==0||i==count-1)column(g,p+f.d*D,H,col,seed+i,!ochre,lod);
    }
    f.block(g,0,H+.172f,0,W+col*2.88f,.391f,col*2.13f,lintel);
    f.block(g,0,H+.481f,0,W+col*3.02f,.223f,col*2.34f,cornice);
    f.block(g,0,H+.623f,0,W+col*3.58f,.113f,col*2.84f,lintel);
    f.block(g,0,H+.719f,D*.5f,W+col*3.69f,.133f,D+col*3.73f,beam);
    for(float d:{-.5f,.5f}){
        f.block(g,d*W,H+.18f,D*.5f,col*2.17f,.38f,D,lintel);
        f.block(g,d*W,H+.477f,D*.5f,col*2.38f,.22f,D,cornice);
    }
    for(float x=-W*.5f;x<=W*.5f;x+=.483f){
        f.block(g,x,H+.615f,D*.5f-.252f,.111f,.178f,D+.76f,beam);
    }
}
inline void aedicula(Stage&g,Plane f,float W,float D,float H,int seed,bool colour){
    M marble(rgb(222,205,174),MARBLE,seed),line(rgb(179,91,49),PAINT,seed),plinth(rgb(191,169,134),ASHLAR,seed);
    M plaster(colour?rgb(181,72,39):rgb(213,176,115),PLASTER,seed);
    int n=6;
    for(int i=0;i<n;i++){
        f.block(g,0,.083f+.167f*i,i*.183f-.919f,W+1.227f-i*.087f,.174f,1.91f-i*.281f,plinth);
    }
    f.block(g,0,.421f,D*.5f,W+.862f,1.129f,D+.73f,plinth);
    f.block(g,0,1.056f,D*.5f,W+1.f,.186f,D+.89f,marble);
    Plane front(f.at(0,1.16f,.183f),f.r,f.d);
    portico(g,front,W,D-.68f,H,4,seed,1,!colour);
    float gap=D*.33f;
    f.block(g,0,1.16f+H*.5f+.23f,(D+gap)*.5f,W-.46f,H+.61f,D-gap,plaster);
    f.block(g,0,1.16f+.92f,(D+gap)*.5f,W-.31f,1.82f,D-gap+.17f,line);
    opening(g,Plane(f.at(0,1.16f,gap-.122f),f.r,f.d),1.816f,H*.777f,seed,2,false,true);
    float peak=H*.36f;
    float y=H+1.931f;
    Plane top(f.at(0,y,D*.493f),f.d,f.r);
    roof(g,top,D+1.73f,W+1.57f,peak,seed,g.shot==TERRACE?3:1,false);
    float half=W*.5f+.699f;
    V a=f.at(-half,y,-.987f),b=f.at(half,y,-.987f),c=f.at(0,y+peak,-.987f);
    g.tri(a,b,c,M(rgb(113,74,52),PAINT,seed));
    beam(g,a,c,.229f,.184f,marble);beam(g,b,c,.229f,.184f,marble);
    beam(g,a,b,.191f,.241f,marble);
    pediment(g,f,y,peak,W,seed,marble);
    for(V p:{a,b,c})palmette(g,p,f.r,f.d,seed+41);
    if(dusk(g)>0)wick(g,f.at(-1.51f,2.97f,gap-.17f),seed+147,1.37f);
}
inline void shrine(Stage&g){
    if(g.shot==TREE)return;
    V base=V(-19.11f,8.27f,15.013f);
    Plane ground(base);
    M trim(rgb(210,188,154),MARBLE,572),wall(rgb(183,149,112),ASHLAR,178,1);
    ground.block(g,0,.066f,6.3f,32.387f,.257f,17.72f,trim);
    aedicula(g,Plane(ground.at(-4.37f,.198f,3.41f),.031f),7.36f,9.43f,4.59f,4180,false);
    Plane temple(ground.at(-11.87f,.19f,4.46f),.034f);
    home(g,Plane(temple.at(.041f,.057f,4.37f),.052f),6.67f,7.43f,1,66,1);
    portico(g,Plane(temple.at(0,.091f,-1.37f),.049f),6.36f,2.1f,3.54f,4,713,1);
    roof(g,Plane(temple.at(.04f,4.35f,.059f),.055f),7.69f,3.71f,.51f,43,1,true);
    cypress(g,ground.at(-16.03f,.01f,7.61f),9.17f,5985,2);
    cypress(g,ground.at(1.67f,.03f,3.71f),9.27f,5117,2);
    cypress(g,ground.at(3.19f,.03f,5.43f),7.14f,5119,1);
    olive(g,ground.at(-14.81f,0,-.31f),4.02f,692,1);
    Plane fence(ground.at(1.78f,.183f,7.39f));
    fence.block(g,0,.79f,-.12f,.413f,1.68f,11.07f,wall);
    fence.block(g,0,1.62f,-.12f,.618f,.161f,11.22f,trim);
    hedge(g,ground.at(-8.61f,.211f,-.47f),ground.at(-2.31f,.211f,-.47f),.94f,93);
    ground.block(g,6.69f,.43f,.07f,2.02f,.61f,1.13f,trim);
    ground.block(g,6.69f,1.15f,.07f,1.87f,1.16f,1.19f,wall);
    ground.block(g,6.69f,1.762f,.07f,2.25f,.171f,1.28f,trim);
    for(int i=0;i<6;i++){
        V p=ground.at(2.8f+2.077f*i,.155f,-.936f);
        g.box(p+Y*.377f,V(.371f,.771f,.37f),trim);
        if(i!=5)g.cable(p+Y*.701f,p+Y*.701f+X*2.063f,.209f,.036f,M(rgb(92,74,41),BRONZE,352));
    }
    if(g.shot!=TERRACE){
        M wood(timber(899),WOOD,899);
        V p=ground.at(9.56f,1.986f,1.13f);
        for(float side:{-.5f,.5f}){
            g.cyl(p+X*side-Y*1.811f,p+X*side+Y*.277f,.062f,wood,7);
        }
        Sailcloth(g,p-X*.86f,p+X*.921f,Z*1.21f+Y*.36f,369).spread(rgb(199,158,92),.489f,0);
    }
}
inline void houseOfDeer(Stage&g){
    // Gardens above the colonnade are read first from the sea. The camera
    // later passes through an upper court, above and behind the portico.
    Plane court(V(8.79f,8.354f,23.1f),-.028f);
    M wall(rgb(181,132,84),ASHLAR,35,1),paint(rgb(196,145,81),PLASTER,63);
    M dark(rgb(123,55,36),PAINT,1),slab(rgb(213,191,151),MARBLE,536);
    court.block(g,0,1.983f,4.42f,40.12f,4.175f,10.41f,wall);
    court.block(g,0,4.112f,4.482f,40.57f,.215f,10.78f,slab);
    court.block(g,0,.801f,-.853f,40.207f,1.663f,.262f,dark);
    for(int i=-8;i<=8;i++){
        float x=i*2.021f;
        opening(g,Plane(court.at(x,1.9f,-.793f),court.r,court.d),.853f,1.39f,19031+i,1,i%4==2,false);
        if((i+8)%3==0)court.block(g,x-.961f,2.03f,-.957f,.274f,4.054f,.461f,paint);
    }
    Plane hall(court.at(0,4.19f,.072f),court.r,court.d);
    portico(g,hall,36.22f,3.427f,3.51f,17,836,1);
    // Tied linen blinds shelter only a few bays from the afternoon sun.
    for(int j:{-7,-6,1,4,5}){
        float step=36.22f/16.f;
        float drop=j==5?1.913f:j==4?.632f:j==1?.77f:j==-6?1.369f:1.057f;
        V a=hall.at(j*step+.181f,3.422f,-.046f),b=hall.at((j+1)*step-.147f,3.421f,-.046f);
        g.cyl(a-hall.r*.032f,b+hall.r*.021f,.057f,M(timber(j+723),WOOD,1478+j),6);
        Sailcloth(g,a,b,-Y*drop-hall.d*.221f,7940+j).spread(j>3?rgb(189,154,104):rgb(166,142,105),.474f,1,true);
    }
    court.block(g,.1f,6.286f,6.616f,36.54f,4.21f,6.187f,M(rgb(175,83,47),PLASTER,869));
    for(int i=-5;i<=5;i++){
        opening(g,Plane(hall.at(3.086f*i,.039f,3.414f),court.r,court.d),1.61f,2.911f,9734+i,1,false,true);
    }
    roof(g,Plane(court.at(0,8.449f,4.682f),court.r,court.d),38.908f,10.863f,1.576f,746,g.shot==TERRACE?2:1,true);
    for(float i:{-1.f,1.f}){
        Plane wing(court.at(i*18.92f,4.116f,2.04f),court.r,court.d);
        home(g,wing,5.647f,8.513f,i==1?2:1,1310+int(i),g.shot==TERRACE?2:1);
    }
    Plane walk(court.at(10.727f,.023f,-4.29f),court.r,court.d);
    walk.block(g,0,.113f,0,13.4f,.233f,5.416f,slab);
    hedge(g,walk.at(-6.64f,.238f,-2.35f),walk.at(-1.13f,.238f,-2.35f),1.17f,61);
    hedge(g,walk.at(2.59f,.238f,-2.35f),walk.at(6.81f,.238f,-2.35f),.842f,419);
    for(float x:{-5.527f,4.104f,6.527f})cypress(g,walk.at(x,.19f,.73f),x>5?5.337f:7.381f,5776+int(5*x),1);
    // A built plinth with a small monumental silhouette above a public stair.
    V P=court.at(-.17f,.017f,-7.552f);
    g.box(P+Y*.274f,V(3.517f,.51f,2.77f),slab);
    g.box(P+Y*.611f,V(3.01f,.269f,2.4f),slab);
    g.box(P+Y*1.584f,V(2.627f,1.72f,2.065f),paint);
    g.box(P+Y*2.518f,V(3.155f,.237f,2.34f),slab);
    g.box(P+Y*2.703f,V(2.682f,.155f,2.11f),slab);
    g.box(P+Y*2.928f,V(1.26f,.352f,1.061f),slab);
    g.cyl(P+Y*3.09f,P+Y*4.692f+X*.06f,.448f,slab,11,.322f);
    g.ell(P+Y*4.874f,V(.429f,.536f,.275f),slab,9);
    g.ell(P+Y*5.496f+X*.081f,V(.174f,.221f,.173f),slab,8);
    g.cyl(P-Y*.06f+Y*4.405f-X*.177f,P+Y*5.121f-X*.58f,.161f,slab,7,.129f);
    g.cyl(P+Y*5.078f-X*.491f,P+Y*5.52f-X*.773f,.099f,slab,7,.079f);
    g.cyl(P+Y*5.157f+X*.209f,P+Y*4.479f+X*.489f,.197f,slab,7,.136f);
    for(int n=0;n<9;n++){
        float angle=n*TAU/9;
        g.cyl(P+Y*3.123f+horizon(angle)*.408f,P+Y*4.913f+horizon(angle+.941f)*.319f,.081f,slab,5,.043f);
    }
    for(int i=0;i<5;i++){
        V p=walk.at(-6.58f+i*2.92f,.291f,1.8f);
        if(i==1||i==3)olive(g,p,3.619f+i*.119f,13+i,1);
    }
    if(dusk(g)>0){
        for(int i:{2,6,13})wick(g,hall.at((i-8)*2.223f,1.731f,.673f),7831+i,2.38f);
        wick(g,P-X*1.79f+Y*1.481f,164,1.91f);
    }
}
inline void thermal(Stage&g){
    if(g.shot==TREE)return;
    M wall(rgb(175,133,101),ASHLAR,42,1),redStone(rgb(152,81,54),BRICK,841),coping(rgb(210,177,133),ASHLAR,11);
    Plane b(V(54.59f,1.481f,11.83f));
    b.block(g,1.53f,3.327f,5.091f,39.39f,7.125f,10.194f,wall);
    b.block(g,1.494f,6.894f,5.03f,39.784f,.233f,10.57f,coping);
    for(int i=0;i<8;i++){
        float x=-15.8f+4.887f*i;
        Plane wallface(b.at(x,0,-.04f));
        b.block(g,x-2.061f,3.498f,-.256f,.712f,6.981f,.954f,redStone);
        b.block(g,x-2.061f,2.884f,-.353f,1.022f,5.89f,1.177f,wall);
        for(float y:{1.33f,3.361f,5.94f,6.58f})b.block(g,x,y,-.072f,4.99f,.157f,.161f,redStone);
        if(i<=2||i==6){
            b.wall(g,x,3.38f,-.131f,2.43f,4.582f,M(rgb(117,84,64),ASHLAR,11,1));
            float a=1.213f;
            for(int j=0;j<9;j++){
                float p=PI*j/9,q=PI*(j+1)/9;
                auto at=[&](float k,float r){return wallface.at(r*cosf(k),3.94f+r*sinf(k),-.143f);};
                g.quad(at(p,a),at(q,a),at(q,a+.24f),at(p,a+.24f),redStone);
            }
            opening(g,Plane(b.at(x,2.1f,-.166f)),1.014f,1.357f,i+313,2,false);
        }
    }
    b.block(g,2.31f,9.18f,4.804f,36.93f,4.61f,9.24f,M(rgb(184,146,101),PLASTER,697));
    for(int i=0;i<9;i++)opening(g,Plane(b.at(-12.17f+i*3.621f,8.632f,.182f)),1.428f,1.96f,i+663,2,false);
    roof(g,Plane(b.at(2.31f,11.38f,4.816f)),37.991f,10.83f,1.841f,167,1,true);
    // The bath complex has a curved apse, high openings and a deeper
    // clerestory facing the cove. Cut each tile wedge in perspective.
    V center=b.at(-5.35f,5.89f,1.637f);
    float radius=4.29f;
    for(int j=0;j<18;j++){
        float a=(j+.0f)*PI/18+PI,c=(j+1.f)*PI/18+PI;
        V q=center+horizon(a)*radius,p=center+horizon(c)*radius;
        V N=un(horizon((a+c)*.5f));
        float l=len(p-q),h=7.71f;
        g.quad(q-Y*1.72f,p-Y*1.72f,p+Y*h,q+Y*h,wall);
        g.quad(q-Y*5.94f,p-Y*5.94f,p-Y*1.71f,q-Y*1.71f,M(rgb(144,113,80),ASHLAR,19));
        for(float y:{-.11f,1.34f,5.105f,7.23f})g.block((q+p)*.5f+Y*y+N*.063f,(p-q)*1.086f,Y*.194f,N*.21f,redStone);
        V apex=center+Y*9.08f;
        g.tri(q+Y*h+N*.239f,p+Y*h+N*.239f,apex,M(slip(42),TILE,j));
        g.cyl(q+Y*h+N*.237f,apex,.059f,redStone,5);
        if(j%2==1){
            Plane slot((q+p)*.5f+N*.023f+Y*3.075f,un(p-q),-N);
            opening(g,slot,l*.71f,1.737f,j,1,false);
        }
    }
    for(int i=0;i<6;i++){
        V p=b.at(-17.81f+i*.78f,6.81f,3.941f);
        cypress(g,p,i%2==1?7.09f:5.631f,7132+i,1);
    }
    home(g,Plane(b.at(.24f,6.911f,13.68f)),17.72f,10.87f,3,2471,1);
    home(g,Plane(b.at(14.836f,6.878f,11.283f)),10.61f,11.26f,2,1451,1);
    if(dusk(g)>0)wick(g,b.at(5.464f,4.181f,-.41f),103,1.48f);
}
inline void gardens(Stage&g){
    if(g.shot==TREE)return;
    for(int s=0;s<4;s++){
        V at(-56.01f-s*2.81f,8.32f,29.19f-s*3.69f);
        if(g.visible(at,19))cypress(g,at,10.49f-(s%2)*2.813f,5136+s,1);
    }
    Plane seaView(V(-46.67f,8.31f,19.165f),-.136f);
    // A second, low garden opened to the bay, held by a tufa terrace.
    M support(rgb(153,113,79),ASHLAR,677,1);
    seaView.block(g,-.141f,1.261f,4.51f,20.32f,2.651f,12.01f,support);
    seaView.block(g,-.141f,2.613f,4.51f,20.53f,.178f,12.21f,M(lime,MARBLE,1));
    portico(g,Plane(seaView.at(.06f,2.712f,-.632f),seaView.r,seaView.d),17.26f,3.59f,3.512f,8,1922,1,true);
    home(g,Plane(seaView.at(-.17f,2.721f,6.823f),seaView.r,seaView.d),19.377f,7.89f,2,3154,1);
    roof(g,Plane(seaView.at(-.03f,6.979f,1.051f),seaView.r,seaView.d),18.931f,4.94f,.77f,271,1,true);
    home(g,Plane(V(-62.841f,grade(-63,27),24.41f),.131f),11.34f,12.31f,2,3619,1);
    for(int i=0;i<5;i++){
        V p=seaView.at(-9.691f+i*4.847f,.01f,-2.78f);
        olive(g,p,3.02f+i*.37f,1377+i,1);
    }
    for(int i=0;i<7;i++){
        float x=-81.66f+i*4.683f,z=28.97f+i*.821f;
        if(i==1||i==4)pine(g,V(x,grade(x,z),z),15.367f+.47f*i,8113+i,2);
        else olive(g,V(x,grade(x,z),z),6.61f+.291f*i,8173+i,1);
    }
    for(int i=0;i<5;i++){
        float x=29.633f+i*2.269f,z=22.63f+i;
        if(i==4)pine(g,V(x,grade(x,z),z),13.54f,16279+i,2);
        else cypress(g,V(x,grade(x,z),z),8.31f+1.33f*i,14173+i,1);
    }
    if(g.shot!=TERRACE)pine(g,V(-13.681f,grade(-13.681f,31.61f),31.61f),15.402f,34017,2);
}
inline void publicGround(Stage&g){
    shrine(g);thermal(g);gardens(g);
    if(g.shot!=TREE)houseOfDeer(g);
}
}
