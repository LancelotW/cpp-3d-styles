#pragma once
#include "resort.h"
#include "programme.h"

namespace staff::tribuna {
inline V Spectator::knee(float s)const{
    float separate=child?.100f:lady?.072f:who.action==EAGER?.137f:.115f;
    float bring=who.action==CROSS?-.022f:0;
    return lap(s*(separate+bring),-.016f+.013f*s*sinf(phase),.330f+.019f*s*cosf(phase));
}
inline void Spectator::legs()const{
    bool shortHem=child||who.cut==RESORT;
    bool sam=who.action==CROSS;
    bool first=close()&&row==0;
    int facets=first?30:17;
    for(float s:{-1.f,1.f}){
        V hip=lap(.083f*s,.003f,-.021f),kneecap=knee(s);
        V heel=kneecap-Y*(.381f*g)+hips.z*(g*(.012f+.021f*sinf(phase+.8f*s)));
        heel.x+=sam?-.091f*s*w:s*(lady?-.012f:.015f)*w;
        if(child){
            float d=(.037f+.031f*frolic)*sinf(c.pose*4.3f+phase+2.3f*s);
            heel+=hips.z*(d*g)+Y*(.041f+.020f*cosf(c.pose*4.3f+phase+2.3f*s));
        }else heel.y=point.y+.091f*g+.015f*(sam&&s>0);
        heel.z=max(heel.z,point.z-.380f);
        V dx=hips.x;
        auto up=[&](float u){return mix(hip,kneecap,u);};
        auto down=[&](float u){return mix(kneecap,heel,u);};
        if(!dress){
            if(shortHem)k.tube({{up(.48f),.062f*w,.073f*g},{up(.75f),.058f*w,.058f*g},
            {kneecap,.049f*w,.054f*g},{down(.060f),.046f*w,.044f*g}},dx,skin,facets,1,.024f,.13f);
            float length=shortHem?.62f:1.f;
            k.tube({{hip-hips.z*.051f,.054f*w,.059f*g},{hip,.086f*w,.085f*g},
                    {up(.24f*length),.088f*w,.083f*g},{up(.56f*length),.078f*w,.073f*g},
                    {up(.87f*length),.068f*w,.071f*g},{up(length),.069f*w,.068f*g},
                    {up(length)+hips.z*.026f,.060f*w,.056f*g},
                    {up(length)+hips.z*.048f,.045f*w,.043f*g},
                    {up(length)+hips.z*.063f,.004f*w,.006f*g}},
                   dx,cloth,facets,1,.041f,.15f);
        }
        if(shortHem||dress){
            V cap=dress?down(.237f):kneecap;
            k.tube({{cap+Y*.019f*g,.034f*w,.035f*g},{cap,.049f*w,.051f*g},
                     {down(dress?.31f:.18f),.048f*w,.050f*g},{down(.378f)-hips.z*.007f,.043f*w,.049f*g},
                     {down(.72f),.028f*w,.035f*g},{heel,.025f*w,.030f*g},
                     {heel-Y*.033f*g,.025f*w,.026f*g}},dx,skin,facets,1,.023f,.12f);
        }else{
            k.tube({{kneecap+Y*.037f*g,.043f*w,.041f*g},{kneecap,.063f*w,.066f*g},
                    {down(.131f),.064f*w,.068f*g},{down(.40f),.058f*w,.063f*g},
                    {down(.70f),.051f*w,.056f*g},{down(.87f),.057f*w,.061f*g},
                    {heel,.054f*w,.056f*g}},dx,cloth,facets,1,.038f,.14f);
        }
        float toe=3.f+12.f*s+6.7f*sinf(phase+.64f*s);
        Frame shoe(heel,toe,child?(-11.f+4.7f*sinf(3.46f*c.pose+phase+s*1.4f)):0);
        M hide=child?trim:lady?M(coat.rgb*.84f,LEATHER):M(85,54,38,LEATHER);
        if(first){
            // The front row has its own cobbler. Work from a longitudinal
            // last with a heel, instep, welt and a turned-up toe.
            static constexpr V last[]={
                {.005f,.003f,-.071f},{.032f,.018f,-.075f},{.039f,.016f,-.074f},
                {.041f,.013f,-.074f},{.042f,.002f,-.070f},{.046f,-.009f,-.068f},
                {.048f,-.016f,-.073f},{.047f,-.021f,-.075f},{.038f,-.024f,-.073f},
                {.021f,-.033f,-.068f},{.001f,-.048f,-.064f}
            };
            float length=child?.202f:lady?.211f:.245f;
            auto upper=[&](float u,float v){
                V a=through(last,11,v);
                float angle=pi*(u-.5f),d=powf(max(0.f,cosf(angle)),.764f);
                float y=lerp(a.z,a.y,d);
                return shoe((a.x*sinf(angle)+s*.004f*v)*w,y*g,(length*v-.068f)*g);
            };
            auto welt=[&](float side,float v,float t){
                V p=upper(side,v);
                float rise=.0105f*sstep(.75f,1.f,v)+.0107f*bell(v,.42f,.139f);
                return p+shoe.x*((side-.5f)*.0036f*w)+
                    shoe.y*(t*(-.091f+rise-through(last,11,v).z)*g);
            };
            M leather=hide;
            if(child)leather=M(hide.rgb*.926f,LEATHER);
            k.plane(6,10,upper,leather,.061f);
            for(float side:{0.f,1.f}){
                k.plane(10,1,[&](float v,float t){return welt(side,v,t);},leather*.50f,.12f);
                k.seam([&](float v){return welt(side,v,.11f);},10,.00164f*g,leather*1.35f);
            }
            k.plane(1,10,[&](float u,float v){return welt(u,v,1.f);},M(71,44,30,LEATHER),.103f);
            if(lady||child){
                M stripe=child?coat:trim;
                k.plane(6,1,[&](float u,float v){
                    return upper(u,.329f+.078f*v)+shoe.y*.0024f*g;
                },stripe,.075f);
                k.marble(upper(s<0?.249f:.75f,.368f),V(.0082f,.0062f,.0068f)*g,
                         shoe.x,shoe.y,brass,9,6);
            }else{
                k.seam([&](float u){return upper(u,.683f+.077f*sin(pi*u))+shoe.y*.00091f;},
                          7,.00163f*g,leather*.64f);
                for(int j=0;j<3;j++){
                    float v=.34f+.057f*j;
                    k.seam([&](float u){return upper(.33f+.34f*u,v)+shoe.y*.00163f;},
                              4,.0021f*g,leather*.54f);
                }
                if(!shortHem){
                    V crease=heel+hips.z*.061f*g;
                    k.braid(kneecap+hips.z*.0671f*g,down(.33f)+hips.z*.066f*g,
                         down(.72f)+hips.z*.056f*g,crease,.00173f*g,.00148f*g,cloth*1.18f,6);
                }
            }
            continue;
        }
        V foot=shoe(0,-.049f*g,.041f*g);
        k.marble(foot,{.046f*w,.034f*g,.106f*g},shoe.x,shoe.y,hide,13,7);
        k.marble(foot-shoe.z*.048f*g+Y*.020f*g,V(.042f*w,.040f*g,.056f*g),shoe.x,shoe.y,hide,11,7);
        if(k.level){
            k.marble(foot-Y*.028f*g,V(.045f*w,.011f*g,.107f*g),shoe.x,shoe.y,hide*.56f,12,7);
            if(lady||child)k.braid(foot-shoe.x*.040f*w,foot-shoe.x*.024f*w+Y*.047f*g,foot+shoe.x*.026f*w+Y*.047f*g,
                                   foot+shoe.x*.040f*w,.0059f*g,.0057f*g,trim,6);
        }
    }
    if(dress){
        // A horizontal cross section starts at the belt, spreads over
        // both thighs and then drops down outside the knees. The opening
        // of the skirt therefore faces the floor, even on crossed ankles.
        float hem=who.cut==COAT?.234f:who.cut==SUNDRESS?.194f:.158f;
        auto folds=[&](float angle,float v){
            float a=angle*tau,s=sinf(a),d=cosf(a);
            float drape=sstep(.22f,.83f,v);
            float flair=(.0089f*sinf(11*a+phase+v*2.3f)+.0091f*cosf(7*a-1.34f*v))*drape;
            float width=curve(v,{{0,.144f},{.15f,.175f},{.47f,.191f},{.67f,.193f},{1,.205f}})+flair;
            float front=curve(v,{{0,.112f},{.16f,.227f},{.365f,.333f},{.53f,.391f},
                                 {.641f,.420f},{.787f,.427f},{1,.416f}});
            float back=curve(v,{{0,-.127f},{.37f,-.114f},{.524f,-.059f},{.644f,.111f},
                                {.802f,.213f},{1,.226f}});
            float across=copysignf(powf(abs(d),.53f),d);
            float y=curve(v,{{0,.111f},{.211f,.085f},{.413f,.072f},{.529f,.048f},
                      {.696f,-.037f},{.855f,-hem*.67f},{1,-hem}});
            float spread=sstep(.006f,.44f,v)*sstep(.78f,.48f,v);
            y-=spread*(.039f*(1-d)+.019f*s*s);
            y+=.49f*flair+.008f*s*s*(1-v)+.016f*s*s*sstep(.83f,1.f,v);
            float z=lerp(back,front,(1+across)*.5f)+flair*d;
            V start=clothPoint(a,lerp(.083f,.043f,sat(v/.22f)),.006f);
            return mix(start,lap(width*s,y,z),sstep(.004f,.209f,v));
        };
        k.field(k.n(13,18,21,28),k.n(7,11,15,19),folds,
            [&](float u,float v,int i,int j){return cloth*(.969f+.049f*speck(i,j,id)+.044f*sin(7*u*tau));},.132f,true);
        k.seam([&](float t){return folds(t,.998f);},k.n(15,20,25,32),.0048f*g,trim);
        if(k.level&&who.cut==SUNDRESS&&id%3!=1){
            for(int j=0;j<24;j++){
                float u=speck(j,260,id)*.42f-.21f,v=.16f+.79f*speck(j,301,id);
                V p=folds(u,v)+hips.z*.0036f+Y*.0032f;
                V a=unit(folds(u+.009f,v)-folds(u-.009f,v))*.0074f*w;
                V b=unit(folds(u,v+.011f)-folds(u,v-.011f))*.0077f*g;
                quad(p-a,p+b,p+a,p-b,trim);
            }
        }
    }
}
inline void Spectator::hands(int side,V point,V orient)const{
    auto cut=who.cut;
    float s=side;
    bool bare=cut==SUNDRESS||cut==SHIFT;
    bool longSleeve=cut==SUIT||cut==COAT||cut==KNIT;
    V root=body(s*(bare?.165f:.172f),.395f,.006f);
    V direction=unit(orient),wrist=point-direction*(.046f*g);
    V pole=jacket.x*(s*.34f)-Y-jacket.z*.17f;
    if(who.action==OPERA||who.action==BROWNIE||who.action==SHADE||who.action==BRIM)
        pole=jacket.x*(s*.391f)-Y-jacket.z*.097f;
    V elbow=joint(root,wrist,pole,.263f*g,.239f*g);
    V rear=unit(elbow-root),fore=unit(wrist-elbow);
    V axis=flat(jacket.x,rear);
    float v=bare?.92f:1.f;
    float arm=g*(lady?.951f:1.03f);
    bool modelled=close()&&(row<2||who.action==BROWNIE||who.action==SHADE||who.action==BRIM||who.action==FAN);
    int facets=modelled?27:15;
    M sleeve=longSleeve?coat:skin;
    // Each pose has its own supported elbow. Taper through a small
    // elliptical socket at the wrist, under the turnback of the cuff.
    V cap=body(s*.121f,.431f,.002f);
    V roll=root-rear*.028f*g-jacket.x*(s*.010f*w);
    if(!longSleeve&&!bare){
        k.tube({{mix(root,elbow,.37f),.042f*arm,.051f*arm},
                {mix(root,elbow,.53f),.049f*arm,.052f*arm},
                {mix(root,elbow,.75f),.043f*arm,.047f*arm},
                {elbow,.039f*arm,.040f*arm},
                {elbow+rear*.023f*arm,.029f*arm,.031f*arm},
                {elbow+rear*.033f*arm,.007f*arm,.008f*arm}},axis,skin,facets,1,.024f,.13f);
    }else k.tube({{cap,.030f*arm,.029f*arm},{mix(cap,roll,.61f),.046f*arm,.043f*arm},
             {roll,.049f*arm},{root,.061f*arm*v,.064f*arm*v},{mix(root,elbow,.35f),.052f*arm*v,.055f*arm*v},
             {mix(root,elbow,.71f),.043f*arm*v,.047f*arm*v},{elbow,.039f*arm,.040f*arm},
             {elbow+rear*.023f*arm,.029f*arm,.031f*arm},
             {elbow+rear*.033f*arm,.007f*arm,.008f*arm}},axis,sleeve,facets,1,.027f,.131f);
    if(!longSleeve&&!bare){
        k.tube({{cap,.046f*arm,.042f*arm},{mix(cap,roll,.54f),.055f*arm},
            {roll,.060f*arm},{root,.069f*arm},{mix(root,elbow,.26f),.067f*arm},{mix(root,elbow,.503f),.061f*arm},
            {mix(root,elbow,.527f),.049f*arm}},axis,coat,facets,1,.037f,.13f);
        V a=mix(root,elbow,.43f);
        rod(a,a+rear*.017f*g,.065f*arm,cut==BAND||cut==POLO?trim:coat*.81f,k.n(5,7,9,11),false);
    }
    V x=flat(jacket.x,fore);float breadth=longSleeve?arm*1.14f:arm;
    k.tube({{elbow-fore*.032f*arm,.013f*breadth},{elbow-fore*.021f*arm,.033f*breadth},
            {elbow,.041f*breadth},{mix(elbow,wrist,.25f),.044f*breadth,.042f*breadth},
            {mix(elbow,wrist,.60f),.036f*breadth,.034f*breadth},
            {wrist,.026f*breadth,.023f*breadth},{wrist+fore*.019f*g,.018f*breadth}},
           x,sleeve,facets,1,.025f,.124f);
    if(longSleeve)rod(wrist-fore*.039f*g,wrist-fore*.006f*g,.0383f*arm,.035f*arm,
                    cut==KNIT?trim:snow,k.n(5,7,9,11),true);
    else if(lady&&s<0&&k.level)rod(wrist-fore*.023f*g,wrist-fore*.015f*g,.0301f*arm,gild,7,true);
    auto act=who.action;
    bool grip=act==CONE||act==JUICE||act==BAG||act==BROWNIE||act==OPERA||act==FAN;
    V inward=-jacket.y-.17f*jacket.z;
    if(act==BROWNIE||act==OPERA)inward=-jacket.x*s*.71f-jacket.z*.59f-jacket.y*.12f;
    if(act==PROGRAM)inward=-jacket.z-.37f*s*jacket.x-.49f*jacket.y;
    if((act==JUICE||act==CONE)&&s<0)inward=jacket.x*.72f-jacket.z;
    if(act==FAN&&s>0)inward=-jacket.z-.46f*jacket.x;
    if(act==BRIM||act==SHADE)inward=unit(mix(inward,-h.q.y-.35f*h.q.z,habit));
    V in=flat(inward,direction),across=unit(cross(in,direction));
    if(modelled){
        // The knuckles follow a shallow arc. Four fingers close around
        // the binoculars or rest on a neighbour's forearm. The thumb
        // starts behind the index finger and opposes it across the prop.
        k.tube({{wrist-direction*.018f*g,.019f*arm,.018f*arm},
                {wrist,.028f*arm,.022f*arm},
                {point-direction*.020f*g,.035f*arm,.021f*arm},
                {point+direction*.008f*g,.034f*arm,.016f*arm},
                {point+direction*.021f*g,.028f*arm,.010f*arm},
                {point+direction*.026f*g,.012f*arm,.003f*arm}},
                across,skin,24,1,.016f,.13f);
        for(int j=0;j<4;j++){
            static constexpr float lengths[]={.049f,.054f,.049f,.041f};
            float dx=(j-1.5f)*.0151f*s*arm;
            float l=lengths[j]*g,bow=(grip?.026f:act==PROGRAM?.013f:.011f)*g;
            V a=point+direction*(g*(.0041f+.0041f*sinf(pi*j*.313f)))+across*dx;
            V b=a+direction*(.51f*l)-in*.004f*g+across*(.039f*dx);
            V n=a+direction*(.86f*l)+in*(.45f*bow)+across*(.021f*dx);
            V tip=a+direction*l+in*bow-across*(.039f*dx);
            float r=(.0089f-.00048f*j)*arm;
            k.tube({{a,r,r*1.22f},{b,r*.91f,r},{n,r*.799f,r*.842f},{tip,r*.412f,r*.551f}},
                    across,dye(skin,h.p.blush,.046f+.036f*j),14,1,.021f,.101f);
            if(row==0&&j<3){
                V pad=mix(n,tip,.43f)-in*(r*.704f);
                V ax=unit(tip-n)*(.0043f*arm);
                rect(pad,across*(.0035f*arm),ax,dye(skin,h.p.pale,.45f));
            }
        }
        V thumb=point-across*(s*.023f*arm)-direction*.022f*g;
        V base=point-across*(s*.035f*arm)-direction*.008f*g+in*.006f*g;
        V curl=point-across*(s*.037f*arm)+direction*.017f*g+in*.015f*g;
        V tip=point-across*(s*(grip?.014f:.029f)*arm)+direction*.030f*g+in*(grip?.033f:.018f)*g;
        k.tube({{thumb,.015f*arm},{base,.014f*arm},{curl,.0107f*arm},{tip,.0054f*arm}},
               across,dye(skin,h.p.blush,.093f),17,1,.018f,.086f);
        return;
    }
    k.tube({{wrist-direction*.017f*g,.021f*arm,.020f*arm},{wrist,.028f*arm,.021f*arm},
            {point-direction*.009f*g,.036f*arm,.021f*arm},{point+direction*.017f*g,.033f*arm,.018f*arm},
            {point+direction*.041f*g+in*.009f*g,.027f*arm,.014f*arm},
            {point+direction*.052f*g+in*.014f*g,.010f*arm,.007f*arm}},
           across,skin,15,1,.031f,.16f);
    V a=point-across*(s*.024f*arm)-direction*.014f*g;
    V b=point-across*(s*.035f*arm)+direction*.019f*g+in*.018f*g;
    rod(a,b,.014f*arm,.008f*arm,skin,k.n(5,6,8,10),true);
    if(k.level){
        for(int j=-1;j<=1;j++){
            V a=point+across*(j*.015f*arm)-in*.018f*g;
            k.braid(a,a+direction*.027f*g,a+direction*.034f*g+in*.012f*g,
                    a+direction*.046f*g+in*.019f*g,.00089f*g,.00053f*g,h.p.dark,4);
        }
    }
}
inline void Spectator::business()const{
    auto action=who.action;
    V x=jacket.x,y=jacket.y,z=jacket.z;
    V dl=unit(z-Y*.23f+x*.17f),dr=unit(z-Y*.31f-x*.09f);
    V left=knee(-1)+Y*.081f*g-z*.040f*g,right=knee(1)+Y*.082f*g-z*.033f*g;
    if(action==CHAT_L||action==CHAT_R||action==PRIM||action==CROSS||action==LISTEN){
        left=lap(-.032f,.123f,.213f);right=lap(.010f,.145f,.229f);
        dl=unit(x*.86f+z*.31f-Y*.31f);dr=unit(-x*.89f+z*.47f-Y*.17f);
        if(action==CHAT_L){
            right=mix(right,body(.122f,.272f,.210f),.7f*(1-look)*(1-focus));
            dr=unit(mix(dr,Y+z*.73f,.57f*(1-look)*(1-focus)));
        }
        if(action==LISTEN){
            left=body(.061f,.192f,.173f);right=body(-.084f,.241f,.174f);
            dl=x;dr=-x;
        }
    }
    if(action==SHADE||action==BRIM){
        float side=id%2?-1.f:1.f;
        V target=h.place({.096f*side,.057f,who.hair==FLOPPY?.187f:.139f});
        V resting=side>0?right:left;
        V hand=mix(resting,target,habit)+z*(.126f*sinf(pi*habit));
        V direction=unit(mix(side>0?dr:dl,-h.q.x*side+h.q.z*.27f,habit));
        if(side>0){right=hand;dr=direction;}else{left=hand;dl=direction;}
    }
    if(action==FAN){
        V hub=body(.119f,.171f+.057f*frolic,.280f);
        float angle=(lerp(-32.f,23.f,frolic)-12*look)*deg;
        V forward=unit(z*cosf(angle)+Y*sinf(angle));
        V up=unit(cross(x,forward));
        right=hub+Y*.004f;dr=unit(Y+z*.23f);
        int folds=k.n(10,17,22,28);
        auto leaf=[&](int j,float distance){
            float a=lerp(-1.01f,1.18f,j/float(folds))-.28f;
            return hub+(x*sinf(a)+up*cosf(a))*(distance*g)+forward*((j%2?.006f:-.003f)*g);
        };
        for(int j=0;j<folds;j++){
            quad(leaf(j,.057f),leaf(j+1,.057f),leaf(j+1,.221f),leaf(j,.221f),j%2?snow:trim*.89f);
            line(hub,leaf(j,.205f),.00166f*g,M(160,97,44,WOOD));
            line(leaf(j,.215f),leaf(j+1,.215f),.0032f*g,coat);
        }
        k.marble(hub+forward*.011f,{.007f,.007f,.004f},x,up,brass,8,6);
    }
    if(action==CONE||action==JUICE){
        bool cone=action==CONE;float d=cone?.151f:.206f;
        V raised=h.lips()+h.q.z*(cone?.042f:.104f)-Y*(d*g);
        V hold=mix(body(-.133f,.268f,.282f),raised,habit);
        left=hold-x*.009f;dl=unit(Y*.71f+z*.69f);
        if(cone){
            V top=hold+Y*(.077f*g);
            rod(hold-Y*.061f*g,top,.006f*g,.045f*g,M(204,134,63,WOOD),k.n(6,8,12,15),true);
            k.marble(top+Y*.017f*g,V(.047f,.046f,.045f)*g,x,Y,M(250,226,172,MATTE),14,8);
            k.marble(top+Y*.063f*g+x*.006f*g,V(.037f,.038f,.036f)*g,x,Y,M(220,118,106,MATTE),13,8);
            if(k.level)for(int i=0;i<8;i++){
                float a=i*tau/8.f;
                line(hold-Y*.031f*g+(x*cosf(a)+z*sinf(a))*.015f*g,
                     top+(x*cosf(a+.39f)+z*sinf(a+.39f))*.044f*g,.00141f*g,M(146,90,39,PAINT));
            }
        }else{
            V lip=hold+Y*.079f*g;
            rod(hold-Y*.054f*g,lip,.030f*g,.041f*g,M(225,144,36,LACQUER),k.n(7,9,12,16),true);
            k.ring(lip,x*(.041f*g),z*(.041f*g),.0032f*g,snow,12);
            V tip=lip+Y*.117f*g-z*.076f;
            rod(lip,tip,.0039f*g,poppy,6,true);
            k.marble(lip+x*.032f*g,{.023f*g,.025f*g,.005f*g},x,Y,M(249,207,75,PAINT),9,6);
        }
    }
    if(action==BROWNIE||action==OPERA){
        bool camera=action==BROWNIE;
        V lift=h.place({camera?.042f:0.f,0,.184f});
        V p=mix(body(.004f,.278f,.248f),lift,habit)+z*.119f*sinf(pi*habit);
        V a=unit(mix(x,h.q.x,habit)),f=unit(mix(z,h.q.z,habit)),u=unit(cross(a,f));
        M leather{55,44,36,LEATHER},metal{172,171,149,BRASS};
        float w=camera?.077f:.081f;
        left=p-a*(w+.008f)-u*.021f;right=p+a*(w+.008f)-u*.019f;dl=unit(u+f*.67f);dr=unit(u+f*.67f);
        if(camera){
            box(p,a*w,u*.05f,f*.036f,leather);
            box(p+u*.041f,a*(w+.001f),u*.013f,f*.037f,metal);
            box(p+u*.057f,a*.027f,u*.012f,f*.032f,metal);
            box(p+u*.058f+f*.032f,a*.018f,u*.006f,f*.0024f,inky);
            V o=p+f*.035f-u*.002f;
            rod(o,o+f*.046f,.037f,.032f,inky,11,true);
            rod(o+f*.034f,o+f*.049f,.035f,metal,12,true);
            rod(o+f*.049f,o+f*.052f,.027f,M(28,44,51,GLASS),12,true);
            k.marble(p+a*.055f+u*.058f,{.0141f,.009f,.0141f},a,u,metal,9,6);
            for(float s:{-1.f,1.f})
                k.braid(body(s*.074f,.459f,.051f),body(s*.095f,.289f,.135f),
                         p+a*(s*.081f)-Y*.108f,p+a*(s*.075f),.0037f,.0041f,leather,7);
        }else{
            rod(p-a*.043f,p+a*.043f,.012f,brass,6,true);
            for(float s:{-1.f,1.f}){
                V o=p+a*(s*.046f);
                rod(o-f*.052f,o+f*.062f,.022f,.034f,leather,9,true);
                for(float d:{-.043f,.041f})rod(o+f*d,o+f*(d+.011f),d<0?.025f:.035f,brass,8,true);
                rod(o+f*.059f,o+f*.067f,.028f,M(22,43,52,GLASS),8,true);
            }
        }
    }
    if(action==PROGRAM){
        float lower=look;
        if(c.t<7.f)lower*=sstep(5.51f+.13f*speck(id,31),6.12f+.14f*speck(id,31),c.pose);
        float rock=.037f*sinf(phase)+.012f*sinf(.93f*c.pose+phase);
        V p=body(.002f,.253f-.071f*lower,.285f+.009f*lower);
        V a=unit(x+y*rock),b=flat(Y*.881f-z*(.45f+.587f*lower),a);
        V f=unit(cross(b,a));
        Programme paper{p,a,b,f,.59f*sinf(3.32f*c.pose+phase),close()};
        paper.draw();
        left=paper.at(0,99,4);right=paper.at(150,93,4);
        dl=unit(b+x*.56f+f*.14f);dr=unit(b-x*.53f+f*.28f);
    }
    if(action==BAG){
        V p=lap(0,.164f,.213f);
        M leather{125,67,36,LEATHER};
        k.tube({{p-Y*.059f,.084f,.045f},{p-Y*.054f,.110f,.054f},{p+Y*.018f,.111f,.041f},
            {p+Y*.051f,.092f,.021f},{p+Y*.059f,.080f,.008f}},x,leather,19,1,.041f,.14f);
        k.ring(p+Y*.036f,x*.067f,Y*.083f,.0057f,leather,k.n(8,11,15,18),0,0,pi);
        box(p+Y*.045f+z*.019f,x*.018f,Y*.009f,z*.0053f,brass);
        left=p-x*.102f;right=p+x*.096f;dl=unit(x*.81f+Y);dr=unit(-x*.74f+Y);
    }
    hands(-1,left,dl);hands(1,right,dr);
}
} // namespace staff::tribuna
