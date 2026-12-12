#pragma once
#include "charger.hpp"
#include "heraldry.hpp"

namespace arras {
// A processional vocabulary of Norman helms, scales, cloaks, a long
// straight trumpet, hunting pennons and pear-shaped shields.
inline void mail(const Brush& b,const P& edge,C cloth,C thread,float dx,float dy){
    if(!b.on(edge,10))return;
    b.lay(edge,cloth,1.47f,3.7f,ink,3.6f,39);
    float lo=1e8f,hi=-lo;for(V v:edge){lo=min(lo,v.y);hi=max(hi,v.y);}
    for(int j=0;j*dy<hi-lo-dy*.8f;j++){
        float y=lo+(j+.76f)*dy;std::vector<float> hits;
        V a=edge.back();
        for(V z:edge){
            if((z.y>y)!=(a.y>y))hits.push_back(a.x+(z.x-a.x)*(y-a.y)/(z.y-a.y));
            a=z;
        }
        std::sort(hits.begin(),hits.end());
        for(int k=0;k+1<(int)hits.size();k+=2){
            float first=hits[k]+dx*(.56f+.39f*(j%2)),last=hits[k+1]-.43f*dx;
            for(float x=first;x<last;x+=dx){
                float ty=y+wig(unsigned(j*151+int(x)))*.65f;
                V u{x,ty},r{dx*.38f,-dy*.31f};
                P link=P{u+V{-r.x,r.y}}.q(u+V{0,dy*.82f},u+r,4);
                b.stem(link,thread,2.3f,5.6f,j*43);
                if(dx*b.scale>8)b.one(u+V{-r.x,r.y},u+V{-r.x*.72f,dy*.12f},tint(thread,.58f),1.8f);
            }
        }
    }
}
inline void hand(const Brush& b,V at,float angle,C skin,bool point=false){
    auto h=b.sub(at,1,angle,1,81);
    h.lay(P{{11,8},{3,11},{-9,8},{-15,2},{-14,-7},{-9,-10},{-2,-10},{9,-7}},skin,.35f,3.4f,ink,2.9f,379,false);
    for(int j=0;j<3;j++){
        float x=-9+j*5.f;
        h.stem({{x,-7},{x-1,2},{x+2,5}},peat,1.68f);
    }
    if(point){
        h.stem({{-3,-7},{-17,-12},{-37,-12}},ink,8.8f);h.stem({{-3,-7},{-17,-12},{-37,-12}},skin,5.4f);
    }
    h.stem(P{{5,7}}.q({-8,4},{-8,-6},6),peat,7);
    h.stem(P{{5,7}}.q({-8,4},{-8,-6},6),skin,4);
}
struct Rider {
    const Horse& h;
    const Mount& c;
    unsigned id;float ph,alarm,pull,lean,sway,t;
    Brush b;
    C skin,skinShadow,metal;
    V seat,neck,face,elbow,grip,pivot,boss,heel,knee;
    float headangle,shieldangle;
    Rider(const Horse& h):h(h),c(h.palette),id(h.id),ph(h.phase*tau),alarm(h.alert),pull(h.hew),t(h.t),b(h.b){
        sway=10*sin(ph-.39f);
        lean=-11+8*cos(ph-.53f)-12*h.jump+alarm*19+pull*26-19*h.worry;
        seat=h.seat+V{-1.f,-9+3*cos(ph-.3f)-5*h.jump};
        neck=seat+V{-13+lean,-143+sway*.57f-7*alarm};
        face=neck+V{-17+lean*.21f,-45+2*sin(ph+.7f)};
        headangle=-.085f+.063f*cos(ph+.35f)-h.worry*.44f+alarm*.19f+pull*.24f;
        if(h.role==Role::Trumpet)headangle+=.21f+.038f*sin(t*7)+.14f*bell(t,3.07f,3.31f,3.93f,4.21f);
        elbow=seat+V{-18+lean*.41f,-65+sway*.71f+6*h.jump};
        grip=seat+V{-118+lean*.4f,-89+7*cos(ph+.17f)-22*h.jump+13*h.worry-12*alarm};
        pivot=seat+V{-61+lean*.68f,-104+sway*.77f};
        boss=seat+V{-22+lean*.25f,-55+sway*.6f};
        shieldangle=-.24f+.066f*sin(ph-.26f);
        if(h.role==Role::Shield){
            float lift=bell(t,6.43f,6.713f,7.102f,7.38f);
            boss+=V{-89-22*h.worry+38*pull,130+18*h.worry-17*pull-22.3f*lift};
            shieldangle=-.12f+.047f*sin(ph)+pull*.43f+.082f*h.worry;
        }
        knee=seat+V{-61+7*sin(ph),50+sway*.54f-14*h.jump};heel=seat+V{-35+17*sin(ph-.6f),138+sway*.55f-9*h.jump};
        skin=(id%4==3?rgb(0xd4a072):id%4==1?rgb(0xc68c60):rgb(0xdeb47c));
        skinShadow=mix(skin,clay,.43f);
        metal=id%3==1?sage:id%3==2?sea:woad;
    }
    void mantle()const{
        if(!b.on(neck+V{122,48},235))return;
        V r=neck+V{26,1}; float a=sin(ph-.45f);
        P cape=P{r+V{-5,0}}.c(r+V{84,1},r+V{115,65+14*a},r+V{193,34+19*sin(ph+.37f)})
           .q(r+V{211,31},r+V{238,59+26*sin(ph-.61f)})
           .c(r+V{179,43+10*a},r+V{214,115+8*a},r+V{155,119+6*a})
           .q(r+V{95,120},r+V{40,95}).l(r+V{14,102});
        b.lay(cape,c.cloak,.17f,4.6f,ink,3.78f,918);
        b.stem(cape.line(.01f,.417f),gold,4.2f);
        P fold=P{r+V{28,23}}.c(r+V{101,37+11*a},r+V{128,91+25*a},r+V{199,50+23*sin(ph+.24f)});
        b.stem(fold,tint(c.cloak,.3f),4.1f);
        b.stem(P{r+V{35,44}}.q(r+V{112,107+13*a},r+V{184,89+13*sin(ph)}),peat,3.7f);
        b.stem(P{r+V{39,69}}.q(r+V{101,111},r+V{157,108+5*a}),cream,3.3f);
    }
    void reins()const{
        if(!b.on({h.bit,grip},100))return;
        for(int j:{-1,1}){
            V a=h.bit+V{j*3.f,7.f*j},k=grip+V{j*4.f,j*-2.f};
            P line=P{a}.q(lerp(a,k,.57f)+V{0,52+12*sin(ph)+j*13},k,18)
              .q(k+V{68,17},seat+V{19,-18},9);
            b.stem(line,ink,5.6f);
            b.stem(line,j<0?straw:c.trim,2.45f,12);
        }
    }
    void hauberk()const{
        V w=seat,n=neck;
        P form=P{n+V{-31,-9}}.c(n+V{-58,20},w+V{-43,-61},w+V{-39,-37})
              .l(knee+V{-34,-14}).q(knee+V{17,43},w+V{86,39})
              .l(w+V{58,-19}).q(n+V{69,-8},n+V{21,-13});
        bool plain=h.role==Role::Trumpet||h.role==Role::Falcon;
        if(plain)b.lay(form,c.cloak,1.09f,4,ink,4.2f,9);
        else mail(b,form,c.mail,tint(c.mail,.61f),11.5f,9.55f);
        P collar=P{n+V{-32,3}}.q(n+V{2,36},n+V{31,-5});
        braid(b,collar,8.45f,c.trim,gold);
        V lo=w+V{-32.f,-33.f};
        P waist=P{lo}.q(w+V{-4,-24},w+V{53,-43});
        braid(b,waist,12.5f,earth(),straw);
        buckle(b,lo+V{17,1},7);
        P hem=P{knee+V{-25.f,-23.f}}.q(knee+V{9,24},w+V{76,30});
        braid(b,hem,10,c.trim,c.cloth,ink);
        if(plain){
            for(int j=0;j<3;j++)b.stem({w+V{17.f*j,-47},n+V{j*9.f,21.f}},tint(c.cloak,.31f),3.5f);
        }
        P boot=reed({{knee+V{0,-3},18},{lerp(knee,heel,.44f)+V{1,1},15},{heel+V{0,-15},9},{heel,10}},true);
        b.lay(boot,c.cloth,ang(heel-knee),3.5f,ink,3.2f,41);
        for(int j=0;j<4;j++){
            V p=lerp(knee,heel,.23f+j*.17f);float k=14-j*1.3f;
            b.stem({p+V{-k,-2},p+V{k,-10}},straw,3.2f,11);
        }
        auto shoe=b.sub(heel,1,.048f*sin(ph)-.1f);
        P toe=P{{12,-8}}.q({17,9},{8,14}).l({-42,11}).q({-57,9},{-47,2}).l({-18,-4}).l({-10,-14});
        shoe.lay(toe,c.mane,.01f,3.68f,ink,3.3f,921);
        shoe.stem({{-42,6},{2,8}},straw,2.7f);
        shoe.stem(P{{10,4}}.q({20,9},{32,0}),peat,4.3f);shoe.eye({31,0},4,4,gold,ink,1.94f);
        P stir=P{heel+V{-37,11},knee+V{12,-4},heel+V{4,9}}.q(heel+V{-6,25},heel+V{-37,11});
        b.stem(stir,ink,6.7f);b.stem(stir,straw,3.45f,12);
    }
    C earth()const{return id%3==1?woad:madder;}
    void head()const{
        auto g=b.sub(face,1,headangle,1,313);
        if(!g.on({0,0},108))return;
        bool trump=h.role==Role::Trumpet,soft=trump||h.role==Role::Falcon;
        P hood=P{{-43,-14}}.q({-32,-49},{16,-40}).q({48,-23},{43,13}).l({53,48}).q({19,61},{-24,43});
        if(!soft)mail(g,hood,c.mail,tint(c.mail,.61f),9.4f,8);
        else g.lay(hood,id%3?peat:copper,1.29f,3.7f,ink,3.2f);
        P skinshape=P{{-26,-31}}.q({-42,-19},{-42,-5}).l({-56,10}).q({-58,16},{-44,15})
              .l({-44,21}).l({-49,26}).l({-43,30}).q({-43,47},{-21,43})
              .l({-6,37}).l({2,48}).q({27,46},{25,36}).l({16,14})
              .q({28,-18},{20,-29}).q({3,-37},{-26,-31});
        g.lay(skinshape,skin,.72f,3.45f,ink,3.45f,154);
        g.stem(P{{-4,15}}.q({-18,34},{-32,36}),skinShadow,3.5f);
        g.stem({{-45,15},{-36,13}},peat,2.5f);
        float eyeOpen=1+.36f*alarm;
        P eye=P{{-40,-2}}.q({-29,-14*eyeOpen},{-15,-5}).q({-24,6*eyeOpen},{-40,-2});
        g.lay(eye,pale,0,2.3f,ink,2.55f,25,false);
        g.eye({-32+2*h.worry,-3+3*h.worry},3.6f,4.6f,ink);
        g.stem(P{{-41,-11}}.q({-26,-21-6*alarm},{-14,-12}),dark,3.5f);
        if(!soft){
            g.lay(P{{14,-29},{33,-12},{28,22},{43,45},{18,43},{3,29},{6,-19}},c.mail,1.46f,3,ink,2.73f,376);
            g.stem({{12,-19},{9,29},{23,39}},c.trim,3.1f);
        }else{
            for(int j=0;j<4;j++){
                V a={15.f+j*6,-26.f},d={12.f+j*9,18.f+j*5};
                g.stem(P{a}.c(a+V{2,20},d+V{-6,4},d).q(d+V{9,1},d+V{7,-6}),j%2?copper:peat,5.3f);
            }
        }
        g.eye({10,7},7.6f,10,skin,peat,2.5f,.1f);
        g.stem(P{{5,4}}.q({13,0},{11,9}),peat,2.2f);
        if(trump){
            g.eye({-22,17},11.5f,11.6f,skinShadow,none,0,.43f);g.stem({{-46,26},{-36,25}},madder,4.3f);
        }else if(alarm>.4f){
            g.eye({-42,26},5.9f,3.2f+4.7f*alarm,peat,clay,1.92f);
        }else {
            g.stem(P{{-45,26}}.q({-35,28},{-30,23+4*h.worry}),madder,3.8f);
            if(id%3==0)g.stem(P{{-45,20}}.q({-30,11},{-16,28}),peat,4.8f);
        }
        if((id%4==3||id%4==2)&&!trump){
            P beard=P{{-46,32}}.q({-25,47},{1,15}).q({2,53},{-40,58}).l({-48,48});
            C hair=id%4==3?peat:straw;
            g.lay(beard,hair,1.92f,3.3f,ink,2.9f,57);
            for(int j=0;j<4;j++)g.stem({{-7.f-j*7,31.f+j*1.5f},{-21.f-j*7,50.f+j}},tint(hair,.4f),2.6f);
        }
        if(!soft){
            // Norman iron cap, gilded crest and narrow nasal.
            P helm=P{{-48,-15}}.q({-44,-49},{-7,-80}).q({26,-61},{42,-13}).q({7,-26},{-48,-15});
            g.lay(helm,metal,1.5f,3.71f,ink,3.8f,74);
            g.stem(P{{-8,-74}}.q({-28,-43},{-30,-21}),tint(metal,.65f),5.5f);
            g.stem(P{{-5,-75}}.q({10,-49},{13,-22}),gold,5.1f);
            braid(g,P{{-45,-17}}.q({-10,-28},{39,-17}),9.76f,straw,metal);
            g.stem({{-43,-18},{-45,-5},{-55,11}},ink,7.85f);
            g.stem({{-43,-18},{-45,-5},{-55,11}},metal,4.15f);
            g.eye({-6,-78},5.3f,5.25f,gold,ink,2.27f);
        }else{
            P cap=P{{-43,-21}}.q({-31,-49},{-11,-53}).q({17,-56},{44,-31}).l({57,-5}).q({21,-26},{-43,-21});
            g.lay(cap,c.trim,.23f,3.58f,ink,3.7f);
            braid(g,P{{-42,-21}}.q({3,-31},{41,-16}),8.6f,cream,c.cloak);
            fringe(g,{50,-11},-.76f+.24f*sin(ph),.76f,ph,c.trim,c.cloak,7);
        }
    }
    void arm(V shoulder,V bend,V fist,C co,bool pointing=false,float strip=1)const{
        if(!b.on({shoulder,bend,fist},38))return;
        V palm=lerp(bend,fist,.84f);
        P cloth=reed({{shoulder,21*strip},{lerp(shoulder,bend,.62f),19*strip},{bend,17*strip},{lerp(bend,fist,.43f),13*strip},{palm,11.8f*strip}},true);
        b.lay(cloth,co,ang(fist-bend)+.21f,3.4f,ink,3.2f,791);
        b.stem(P{shoulder+V{-10,-4}}.q(lerp(shoulder,bend,.54f)+V{-10,2},bend+V{-7,-6}),tint(co,.35f),3.5f);
        V d=unit(fist-bend),z=perp(d);
        for(int i=0;i<3;i++){
            V p=palm-d*float(i*6);b.one(p-z*12,p+z*12,i==1?clay:gold,3.8f,i+88);
        }
        hand(b,fist,ang(-d),skin,pointing);
    }
    void shield()const{
        bool hero=h.role==Role::Shield;
        auto g=b.sub(boss,hero?1.23f:.87f,shieldangle,1,504);
        if(!g.on({0,41},187))return;
        C base=hero?woad:c.cloth,edge=hero?clay:c.mane;
        P kite=P{{0,-92}}.c({62,-94},{92,-44},{83,12}).c({77,74},{33,138},{0,202})
              .c({-29,140},{-85,62},{-85,3}).c({-91,-60},{-52,-92},{0,-92});
        g.lay(kite,base,1.18f,3.83f,ink,5.36f,573);
        P inset;for(V v:kite)inset.push_back(v*.912f);
        braid(g,inset,10.4f,straw,edge,peat,true);
        g.ring(kite,ink,3.96f);
        if(!hero){badge(g,id,base,edge);return;}
        constexpr int n=8;
        for(int i=0;i<n;i++){
            float k=tau*i/n+pi*.5f;V d=polar(k),e=perp(d);
            float len=i==0?160.f:64.f+9.f*max(0.f,d.y);
            V end=d*len;
            P ray=P{d*13-e*5}.q(d*(len*.55f)-e*3,end-e*10.f).l(end+d*4).l(end+e*10.f).q(d*(len*.69f)+e*1,d*16+e*5.f);
            g.lay(ray,i%2==0?straw:pale,k,3.28f,ink,2.2f,72*i,false);
            if(i!=0)g.eye(d*(len-2),3.6f,3.7f,edge,peat,1.5f);
            float a=k+pi/n;V x=polar(a);
            V p=x*(43+10*max(0.f,x.y));V m=perp(x);
            g.lay({p-x*13,p-m*7,p+x*14,p+m*7},edge,a,3,straw,2.58f,85*i,false);
        }
        g.eye({0,0},33,32,edge,ink,3.5f);
        braid(g,oval({},27,27),7,cream,gold,ink,true);
        g.eye({},21.3f,21,gold,peat,3,-.6f);
        g.stem(P{{-17,0}}.q({-11,-17},{3,-16}),honey,5);
        g.eye({-8,-7},5,4.7f,pale);
        // The eight ends in the escutcheon dart out through the rim on
        // impact. A second moment of slack sends the small pearls further.
        if(hero&&t>6.176f&&t<6.475f){
            float fly=ease(6.186f,6.428f,t);
            for(int i=0;i<8;i++){
                float delay=.017f*wig(125+i*51);
                float awake=bell(t-delay,6.173f,6.257f,6.318f,6.474f);
                float a=2.53f+i*.396f+.053f*wig(i*71);
                V d=polar(a),n=perp(d);
                float length=94.f+49.f*fly+(21.f+13.f*wig(i*373))*awake;
                V tip=d*length,start=d*(87+38*fly);
                float spread=3.1f+1.35f*wig(1297+i);
                auto m=g;m.alpha*=sqrt(awake);
                m.lay(leaf(start,tip,spread*2.7f*awake,4.4f*wig(i+210)),i%3?honey:bone,a,
                    2.91f,peat,2.64f*awake,779+i,false);
                m.one(start+n,lerp(start,tip,.71f),bone,2.78f*awake,85+i);
                if(i%2==1){
                    V p=tip+d*(3+17*fly)+n*(9*fly);
                    m.eye(p,4.88f*awake,5.32f*awake,gold,peat,2.01f*awake);
                }
            }
        }
    }
    void trumpet()const{
        V lip=face+rot({-46,25},headangle);
        float wave=.075f*sin(ph*.69f)+headangle+.258f+.129f*bell(t,3.05f,3.31f,3.83f,4.2f);
        auto g=b.sub(lip,1,wave,1,1839);
        P brass=P{{0,-5},{-54,-7},{-119,-11}}.q({-218,-15},{-260,-54})
                 .l({-266,-51}).l({-266,42}).q({-219,15},{-151,13}).l({-11,5});
        g.lay(brass,gold,-.1f,3.78f,ink,3.87f,927);
        g.stem(P{{-17,-2}}.c({-126,-8},{-221,-7},{-255,-32}),pale,4.7f);
        g.stem(P{{-53,4}}.q({-205,11},{-249,20}),copper,4.1f);
        g.eye({-266,-6},13,50,peat,ink,3.9f,-.051f);
        g.ring(oval({-267,-6},9,45,-.056f),honey,3.8f);
        for(int j=0;j<4;j++){
            float a=-14-j*54.f;
            g.stem({{a,-6.f-j*2},{a,5.f+j*3}},ink,6.8f);
            g.stem({{a,-6.f-j*2},{a,5.f+j*3}},straw,3.7f);
        }
        auto banner=g.sub({-223,3},.726f,-wave+.14f+.231f*cos(ph));
        P penn=P{{-9,9},{71,11},{85,94},{57,79},{42,104},{17,83},{-2,99}};
        banner.lay(penn,madder,1.29f,3.97f,ink,3.76f);
        braid(banner,{{1,87},{-1,18},{63,21},{75,82}},7.4f,cream,gold);
        blossom(banner,{35,50},23,6,honey,straw,ink);
        fringe(banner,{43,99},-.29f,.72f,ph,gold,madder,7);
        V forearm=g.tr({-94,1});
        V handAt=b.tr.inverse(forearm);
        arm(neck+V{17,16},neck+V{-73,71},handAt,c.cloak);
    }
    void lance()const{
        V fist=neck+V{98+11*cos(ph*.79f),21+12*sin(ph+.62f)};
        float a=-1.83f+.134f*sin(ph-.61f)+.4f*alarm;
        if(h.role==Role::Lance)a=-2.67f+.11f*cos(ph)+.28f*h.jump;
        if(h.role==Role::Sword)a=-2.03f-.43f*cos(ph*.51f)+.24f*alarm;
        auto g=b.sub(fist,1,a,1,781);
        if(h.role==Role::Sword){
            g.lay({{9,-8},{143,-7},{177,0},{141,7},{8,8}},sage,.02f,3.68f,ink,3.61f,473);
            g.one({24,-2},{155,-2},pale,3.75f);
            g.stem({{18,-28},{16,29}},ink,8.38f);g.stem({{18,-26},{16,26}},gold,4.83f);
            g.stem({{-34,0},{13,0}},peat,8.52f);buckle(g,{-35,0},7.48f);
        }else{
            float reach=h.role==Role::Lance?492.f:253.f;
            g.stem({{-194,0},{reach,0}},ink,8.3f,21);
            g.stem({{-193,0},{reach,0}},copper,4.82f,16);
            P point=P{{reach-3,-8},{reach+53,0},{reach-3,8},{reach+1,0}};
            g.lay(point,sage,0,3,ink,3.3f,37,false);g.one({reach+3,-1},{reach+35,0},cream,2.48f);
            if(h.role==Role::Banner){
                auto penn=b.sub(b.tr.inverse(g.tr({reach-7,1})),1,-.11f+.1f*sin(ph-.2f));
                float rip=18*sin(ph-.63f);
                P p=P{{0,0}}.c({73,-26},{118,16+rip},{212,-4+rip})
                     .l({179,20+rip}).l({238,37+rip}).l({184,55+rip}).l({222,91+rip})
                     .c({125,107+rip},{78,70},{20,96});
                penn.lay(p,c.cloak,.17f,4,ink,3.6f,810);
                penn.stem(p.line(.0f,.28f),honey,4.82f);
                penn.stem(p.line(.7f,.99f),straw,5.05f);
                blossom(penn,{56,41},32,8,honey,cream,ink);
                for(int j=0;j<3;j++)penn.eye({112.f+j*20.f,42+rip*.48f},6,6,pale,ink,2.5f);
            }
        }
        arm(neck+V{22,30},neck+V{80,70},fist,c.mail);
    }
    void falcon()const{
        // The jesses stay tied to a linen glove. One wing springs open as
        // the ball passes, nearly knocking the cap from the man's head.
        float up=bell(t,1.47f,1.87f,2.13f,2.41f);
        float wingbeat=sin((t-1.42f)*16.44f);
        V fist=neck+V{-116+6*sin(ph),-8-7*up+6*cos(ph)};
        V root=neck+V{16,24},knee=neck+V{-65,47};
        arm(root,knee,fist,c.cloak);
        auto g=b.sub(fist,1,.06f*sin(ph+.27f),1,1337);
        P glove=P{{-34,-13},{-22,-19},{12,-12},{20,3},{1,12},{-18,8},{-35,1}};
        g.lay(glove,peat,.16f,3.05f,ink,3,235);
        g.stem({{-29,-7},{3,-8},{11,0}},straw,2.51f);
        for(int j=0;j<2;j++){
            float k=j*10.f;
            g.stem(P{{-13+k,-28}}.c({-16+k,30},{-25+9*up,41.f+k},{13.f+k,18}),j?clay:gold,2.34f);
            g.stem({{-12+k,-34},{-13+k,-17},{-22+k,-14}},gold,3.82f);
        }
        auto bird=g.sub({-11,-44-7.5f*up},1,-.16f*up);
        P body=P{{-22,-21}}.q({-26,8},{-11,21}).q({-3,32},{14,14})
             .l({43,36}).l({50,31}).l({28,-4}).q({12,-34},{-22,-21});
        bird.lay(body,sage,.96f,3.25f,ink,3.14f,243);
        bird.stem({{-18,-8},{-14,8},{-5,17}},pale,4.16f);
        for(int j=0;j<3;j++)bird.one({26.f+j*5,15.f+j*4},{37.f+j*5,8.f+j*4},peat,2.53f,j+79);
        auto wing=bird.sub({5,-8},1,-up*(1.237f+.331f*wingbeat));
        for(int j=0;j<4;j++){
            V tip{38+23*up+6*sin(float(j)),41-j*7.f};
            V start={-3.f+3*j,5.f-j*4};
            P quill=leaf(start,tip,7.8f,-6);
            wing.lay(quill,j%2==1?copper:woad,.46f,3.33f,ink,2.43f,j*17,false);
            wing.one(start,lerp(start,tip,.83f),j%2?cream:straw,1.78f);
        }
        wing.eye({2,3},14,12.4f,woad,ink,2.8f,.37f);
        wing.stem(P{{-7,9}}.q({5,17},{14,7}),gold,2.8f);
        auto skull=bird.sub({-13,-25},1,-up*.57f+.11f*cos(ph));
        skull.lay(P{{-6,-6},{-28,-1},{-24,8},{-17,3},{-5,5}},gold,0,3.4f,ink,2.6f,33,false);
        skull.eye({},17,14.5f,woad,ink,2.9f);
        skull.lay(leaf({-8,3},{5,13},7),cream,-.23f,2.7f,none,0,63,false);
        skull.eye({-6,-4},5.04f,4.82f,honey,ink,1.8f);
        skull.eye({-7,-3},2.5f,2.7f,dark);skull.one({-14,-10},{1,-9},copper,2.31f);
    }
    void draw()const{
        if(!b.on({0,-440},629))return;
        reins();
        if(id%2==0||h.role==Role::Trumpet)mantle();
        hauberk();
        if(h.role==Role::Lance||h.role==Role::Sword)lance();
        head();
        arm(neck+V{-14,38},elbow,grip,h.role==Role::Trumpet?c.cloak:c.mail,false,.85f);
        if(h.role==Role::Trumpet)trumpet();
        else if(h.role==Role::Shield){
            arm(neck+V{13,21},seat+V{-77,-21},boss+V{18,-10},c.mail);
            shield();
        }else if(h.role==Role::Falcon){
            falcon();
        }else{
            if(h.role!=Role::Sword||id%2==0)shield();
            if(h.role==Role::Banner)lance();
        }
    }
};
inline void knight(const Horse& h){h.charger();Rider(h).draw();}
}
