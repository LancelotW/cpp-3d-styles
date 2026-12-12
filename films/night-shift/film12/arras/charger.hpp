#pragma once
#include "stitches.hpp"
namespace arras {
enum class Role { Lance, Banner, Trumpet, Shield, Falcon, Sword };
struct Mount {
    C hide,mane,boot,trim,cloth,cloak,mail;
};
inline const Mount stables[]={
    {clay,woad,ink,honey,green,rust,woad},
    {sage,clay,peat,rust,madder,sea,ink},
    {woad,gold,peat,rust,copper,clay,sage},
    {copper,green,woad,green,sea,madder,green},
    {green,straw,ink,madder,clay,woad,sea},
    {edam,woad,clay,madder,green,rust,ink},
    {rust,peat,woad,woad,sea,green,woad},
    {gold,madder,ink,sea,woad,clay,green}
};
struct Horse {
    Brush b; Mount palette; Role role;
    unsigned id;float t,phase,worry,jump,alert,hew,bob,rock;
    V rump,withers,seat,head,bit;
    float headAngle;
    Horse(Brush bb,int col,Role role,unsigned id,float t,float ph,float worry=0,float jump=0,float alert=0,float hew=0):
        b(bb),palette(stables[col%8]),role(role),id(id),t(t),phase(ph),worry(worry),jump(jump),alert(alert),hew(hew){
        bob=11*cos(ph*tau+.45f)+5*sin(ph*2*tau+.3f)-jump*84;
        rock=11*sin(ph*tau+.7f)+jump*45;
        // The spearman's chestnut sees the ball enter the space where
        // his hind shoes should come down and hauls them up in a second beat.
        float check=id==13?bell(t,2.567f,2.787f,2.934f,3.21f):0;
        bob-=21.f*check;
        rock-=17.f*check;
        rump=V{135,-296+bob+rock};
        withers=V{-134,-307+bob-rock};
        seat={-9,-363+bob-4*sin(ph*tau-.13f)};
        headAngle=.042f+.069f*sin(ph*tau-.77f)-alert*.19f+jump*.17f+hew*.12f;
        head={-258+11*sin(ph*tau-.83f)+7*alert+31*jump,-473+bob-rock*1.25f+10*cos(ph*tau-.23f)-42*alert-39*jump};
        bit=head+rot({-85,65},headAngle);
    }
    // The contact segment has the same slope as the ground travel.  The
    // carpus folds forward on recovery and the hock uncoils behind it.
    V hoofPath(bool hind,bool off,float &tip,float &fold)const{
        constexpr float U[]={0,.215f,.315f,.44f,.57f,.70f,.835f,.921f,1};
        const V fore[]={{-74,0},{74,0},{127,-31},{96,-85},{44,-137},{-88,-132},{-181,-85},{-132,-29},{-74,0}};
        const V back[]={{-74,0},{74,0},{158,-31},{206,-90},{153,-110},{13,-92},{-121,-67},{-118,-26},{-74,0}};
        const float foreTip[]={0,0,-.56f,-.99f,-1.28f,-.96f,.50f,.27f,0};
        const float backTip[]={0,0,-.58f,-.82f,-.77f,-.31f,.04f,.27f,0};
        const V* K=hind?back:fore;const float* T=hind?backTip:foreTip;
        float q=fract(phase-(hind?(off?.032f:.167f):(off?.368f:.513f)));
        int i=0;while(i<7&&q>U[i+1])i++;
        float u=(q-U[i])/(U[i+1]-U[i]);V p;
        if(i==0)p=lerp(K[0],K[1],u);
        else {
            V a=K[i],b=K[i+1],m=(K[i+1]-K[i-1])*.167f,n=(i==7?V{17,0}:(K[i+2]-K[i])*.167f);
            p=bez(a,a+m,b-n,b,u);
        }
        tip=lerp(T[i],T[i+1],smooth(u));fold=bell(q,.28f,.53f,.625f,.855f);
        V h=p+V{(hind?138.f:-132.f)+(off?-11.f:10.f),-9};
        V tucked=hind?V{133+(off?123.f:8.f),-105-(off?0.f:37.f)}:V{-130-(off?75.f:-18.f),-217+(off?11.f:-9.f)};
        // The last mare lands on her forefeet first. She keeps the two
        // hind shoes folded up until the tip of the tail has gone by.
        float kick=role==Role::Shield&&hind ? bell(t,6.84f,7.084f,7.501f,7.773f) : 0;
        float snatch=(id==13&&hind)?bell(t,2.565f,2.746f,2.961f,3.216f):0;
        float gather=max(max(jump,kick*.986f),snatch);
        h=lerp(h,tucked,gather);
        h.y-=kick*(off?68.f:34.f);
        h.x+=kick*(off?12.f:9.f);
        h.y-=snatch*(off?89.f:73.f);
        h.x+=snatch*(off?17.f:31.f);
        tip=lerp(tip,hind?-.38f:-1.02f,gather)-snatch*.31f;
        fold=lerp(fold,hind?.39f:.93f,gather);
        return h;
    }
    void leg(bool hind,bool off)const{
        float angle,fold;V hoof=hoofPath(hind,off,angle,fold);
        V top=(hind?rump:withers)+V{off?-12.f:7.f,3};
        if(!b.on({top,hoof},128))return;
        V pastern=hoof+rot({9,-22},angle*.59f);
        V knee,elbow;
        if(hind){
            elbow=lerp(top,pastern,.29f)+V{-55-22*fold,5};
            knee=lerp(top,pastern,.59f)+V{27+34*fold,-4};
        }else{
            elbow=lerp(top,pastern,.29f)+V{9,4-12*fold};
            knee=lerp(top,pastern,.582f)+V{-16-73*fold,-11-25*fold};
        }
        V lift=lerp(elbow,knee,.72f)+V{hind?-10.f:-3.f,0};
        V slim=lerp(knee,pastern,.7f);
        P edge=reed({{top,hind?43.f:33.f},{lerp(top,elbow,.39f),hind?43.f:29.f},{elbow,hind?28.f:19.f},{lift,hind?15.f:12.f},{knee,13},{lerp(knee,pastern,.25f),9},{slim,7},{pastern,9.3f},{hoof,7.5f}},true);
        C col=off?mix(palette.hide,palette.boot,.55f):palette.hide;
        C outline=off?peat:ink;
        b.lay(edge,col,ang(top-pastern)+.1f,3.7f,none,0,113+103*hind+29*off);
        if(off)b.ring(edge,outline,3.25f);else{
            Length outlinePath(edge);
            float arc=(hind?110.f:83.f)/outlinePath.total;
            b.stem(edge.line(hind?.01f:.046f,1-arc-(hind?.065f:.011f)),outline,3.35f);
            b.stem(edge.line(1-arc*.79f,1-arc*.24f),tint(col,.38f),3.05f);
        }
        P ridge=P{lerp(top,elbow,.45f)}.q(elbow+V{-8,2},lerp(elbow,knee,.68f),6);
        b.stem(ridge,tint(col,.29f),2.7f);
        if(!off){
            b.stem({lerp(knee,pastern,.17f)+V{-4,0},slim+V{-2,0},pastern},tint(col,.35f),2.3f);
            b.stem(P{knee+V{-7,-5}}.q(knee+V{2,-10},knee+V{8,-2},5),palette.boot,2.4f);
        }
        if((id+off+2*hind)%4!=1){
            V d=unit(pastern-knee),n=perp(d);
            auto band=[&](V p,C c,float wd){b.stem({p+n*8,p-n*8},c,wd);};
            band(lerp(pastern,knee,.15f),cream,6.8f);
            band(lerp(pastern,knee,.22f),palette.trim,3.3f);
        }
        auto foot=b.sub(hoof,1,angle,1,hind+off*4+300);
        foot.lay(P{{-8,-7},{6,-5},{10,5}}.q({-8,11},{-22,7}).l({-17,1}),palette.boot,.3f,3.05f,dark,2.8f);
        foot.stem({{-17,3},{-11,-2},{1,-3}},tint(palette.boot,.46f),2.3f);
        foot.one({-20,7},{7,7},peat,3);
    }
    void tail()const{
        V r=rump+V{45,-22};float a=sin(phase*tau-.85f)*16;
        if(!b.on(r+V{107,9},202))return;
        float w=phase*tau;
        std::vector<V> k={r,r+V{51,-9},r+V{97,-42+a},r+V{149,-26+26*cos(w+.6f)},r+V{191,22+32*sin(w+.7f)},r+V{233,10+27*sin(w+.3f)}};
        P outer=reed({{k[0],8},{k[1],13},{k[2],22},{k[3],24},{k[4],15},{k[5],1}},false);
        b.lay(outer,palette.mane,.06f,4,ink,3.5f,37);
        for(int j=0;j<7;j++){
            float f=(j-3)/3.f;
            P p{r+V{0,6*f}};
            for(int i=1;i<6;i++){
                float s=i==2||i==3?20.f:i==4?12.f:8.f;
                V v=k[i]+V{f*(i*2.f),s*f+.8f*sin(w+i*2)};
                if(i==5)v+=V{7*cos(4.f*j)+6,6*sin(2.f*j+1)};
                p.push_back(v);
            }
            b.stem(snake(p),j%3==0?palette.trim:j%3==1?ink:tint(palette.mane,.34f),j%2?2.6f:3.35f,11,j*35);
        }
        b.stem(P{k[1]}.c(k[2]+V{0,-74},k[3]+V{10,-36},k[3]+V{48,-24}).q(k[4]+V{12,-3},k[5]+V{16,-24}),palette.mane,3.5f,11,149);
        braid(b,{r+V{37,-18},r+V{40,6}},6,gold,rust);
    }
    void mane(const P& crest)const{
        if(!b.on(crest,78))return;
        Length L(crest);
        for(int j=0;j<14;j++){
            float u=(j+.5f)/14;
            V root=L.at(u*L.total),n=unit(L.at((u+.031f)*L.total)-L.at((u-.031f)*L.total));
            float q=sin(phase*tau-5*u);V tip=root+n*(22+8*q)+V{23+12*u,-8+13*q};
            V a=root-n*12,b1=root+n*13;
            P lock=P{a}.q(root+V{18,-8},tip).q(lerp(b1,tip,.34f)+V{-7,-1},b1);
            b.lay(lock,j%3==1?palette.mane:tint(palette.mane,.07f),ang(tip-root),3,ink,2.15f,37*j,false);
            b.stem({root,tip},j%3==1?palette.trim:tint(palette.mane,.39f),2.1f);
        }
    }
    void body()const{
        V r=rump,w=withers;
        V poll=head+rot({25,-21},headAngle),jaw=head+rot({14,34},headAngle);
        P crest=P{poll}.c(poll+V{93,-17},w+V{21,-57},w+V{89,-54},21);
        mane(crest);
        P form=crest;
        form.c(w+V{142,-43},r+V{-76,-80},r+V{-20,-70})
            .c(r+V{41,-69},r+V{70,-19},r+V{50,20})
            .c(r+V{27,68},r+V{6,45},r+V{-20,44})
            .c(r+V{-102,55},w+V{100,95},w+V{25,76})
            .c(w+V{-18,72},w+V{-45,38},w+V{-46,9})
            .c(w+V{-52,-59},jaw+V{35,55},jaw)
            .c(jaw+V{5,-26},poll+V{-11,-5},poll);
        b.lay(form,palette.hide,-.39f+.1f*(id%3),4.15f,ink,4.4f,29373u);
        // Directional hanks articulate the haunch and the strength at the poll.
        P haunch=P{r+V{-53,27}}.c(r+V{-67,-2},r+V{-44,-55},r+V{-5,-54})
                   .c(r+V{29,-52},r+V{48,-13},r+V{33,4});
        b.stem(haunch,tint(palette.hide,.37f),4.8f,15,7);
        b.stem(haunch.line(.09f,.67f),palette.boot,2.8f,10,1);
        b.stem(P{w+V{44,23}}.c(w+V{51,-18},w+V{-2,-77},jaw+V{21,-2}),tint(palette.hide,.28f),5.1f);
        b.stem(P{w+V{45,-7}}.q(w+V{28,-48},jaw+V{31,9}),palette.boot,2.8f);
        b.stem(P{w+V{-32,-5}}.q(w+V{-28,42},w+V{7,55}),tint(palette.hide,.28f),4.4f);
        b.stem(P{w+V{55,70}}.q(w+V{111,80},r+V{-45,47}),tint(palette.hide,.29f),4.05f);
    }
    void harness()const{
        V r=rump,w=withers;
        // Leatherwork seen from the side.
        P breast=P{seat+V{-52,23}}.q(w+V{11,35},w+V{-51,9});
        braid(b,breast,10,palette.trim,palette.cloth);
        buckle(b,w+V{-9,15},9.3f,palette.trim);
        fringe(b,w+V{-12,24},-.31f+.14f*cos(phase*tau),.83f,phase*tau,palette.trim,palette.cloth,7);
        if(id%3==1||id%5==2){
            P rumpBand=P{seat+V{101,15}}.q(r+V{16,-27},r+V{54,-3});
            braid(b,rumpBand,9,palette.trim,palette.cloth);
            for(int i=0;i<3;i++){
                V p=Length(rumpBand).at(22+i*32);fringe(b,p,-.44f,.61f,phase*tau+i*.37f,palette.cloth,palette.trim,7);
            }
        }
    }
    void nose()const{
        auto h=b.sub(head,1,headAngle,1,101);
        if(!h.on({-36,18},149))return;
        float bristle=.17f*sin(phase*tau-.3f)+.29f*alert;
        V e1={-13,-21},e2={9,-23};
        h.lay(leaf(e1,e1+polar(-1.94f+bristle,47),12,-2),palette.boot,-1.46f,3.6f,ink,3.2f,17);
        h.lay(leaf(e2,e2+polar(-1.23f+bristle,44),13,2),palette.hide,-1.57f,3.6f,ink,3.2f,19);
        h.stem({e2+V{2,-5},e2+polar(-1.23f+bristle,32)},palette.trim,3);
        float gape=6+2.5f*sin(phase*tau-.4f)+alert*7;
        P mand=P{{20,15}}.c({9,43},{-38,54+gape},{-76,74+gape}).q({-96,77+gape},{-88,64+gape}).l({-39,29});
        h.lay(mand,palette.hide,-.54f,3.82f,ink,3.4f,175);
        P face=P{{31,-15}}.c({20,-37},{-15,-40},{-36,-14})
              .c({-52,8},{-74,25},{-98,44}).q({-119,59},{-108,72})
              .q({-102,78},{-86,67}).c({-69,58},{-48,44},{-26,38})
              .c({3,48},{28,33},{31,7}).q({33,-6},{31,-15});
        h.lay(face,palette.hide,-.89f,3.8f,ink,3.95f,823);
        if(id%3!=2){
            P blaze=P{{-25,-21}}.q({-47,13},{-90,44}).l({-83,48})
              .c({-64,38},{-43,9},{-22,1}).l({-10,-11});
            h.lay(blaze,pale,-.69f,3.7f,none,0,821,false);
        }
        P nose=P{{-106,55}}.q({-97,39},{-86,42}).q({-76,46},{-75,59}).l({-100,73}).q({-115,74},{-106,55});
        h.lay(nose,tint(palette.hide,.23f),-.65f,3.4f,ink,2.45f,431,false);
        h.eye({-96,55},6.5f,3.8f,ink,peat,1.5f,-.36f);
        h.stem(P{{-102,66}}.q({-96,63},{-86,65}),ink,3.2f);
        V eye={-20,-1};float wide=1+.36f*alert;
        h.lay(P{{-37,2}}.q({-22,-18*wide},{-4,-2}).q({-18,11*wide},{-37,2}),pale,.16f,2.8f,ink,3.5f,93,false);
        V pup=eye+V{-2+6*worry,alert*1.5f+2*worry};
        h.eye(pup,5.5f,6.25f*wide,dark);h.eye(pup+V{-2,-2},1.7f,1.6f,pale);
        h.stem(P{{-37,-9}}.q({-22,-19-alert*6},{-5,-12}),ink,2.9f);
        h.stem(P{{-2,28}}.q({9,29},{18,9}),tint(palette.hide,.37f),3.7f);
        braid(h,{{10,-32},{-2,12},{-27,38},{-83,65}},6.9f,palette.trim,palette.cloth);
        braid(h,{{-74,28},{-66,52},{-58,63}},7.9f,cream,palette.trim);
        buckle(h,{3,1},7.5f);
        h.ring(oval({-85,65},10.3f,9),gold,4);
        h.ring(oval({-85,65},12,10.6f),ink,1.9f);
        for(int i=0;i<3;i++){
            V k={-33.f+i*4,-18.f-i*3};
            P lock=P{{2,-34}}.q({-17.f-i*7,-46.f+i*5},k).q({-14,-24},{9,-27});
            h.lay(lock,palette.mane,-.37f,3,ink,2.2f,35*i,false);
        }
    }
    void saddle()const{
        auto s=b.sub(seat,1,-.035f+.055f*sin(phase*tau+.5f));
        P cloth=P{{-68,8},{81,2},{112,94}}.q({36,117},{-81,110}).l({-70,51});
        s.lay(cloth,palette.cloth,1.3f,4.03f,ink,3.9f);
        P lower=P{{-66,19},{-73,99}}.q({21,108},{101,86}).l({81,11});
        braid(s,lower,10,palette.trim,pale);
        zig(s,P{{-66,88}}.q({21,95},{96,78}),palette.trim,cream,-16,18,3.05f);
        if(id%2){
            for(int i=0;i<5;i++){
                V at={-56.f+i*37,109.f+2*sin(i*.78f)-.91f*i*i};fringe(s,at,-.46f+.07f*i,.65f,phase*tau+i*.2f,palette.trim,palette.cloth,6);
            }
        }
        P seat=P{{-96,-35}}.q({-82,-49},{-72,-25}).q({-5,-3},{64,-26})
                .l({78,-44}).q({93,-48},{86,-22}).l({70,21}).q({10,32},{-68,20});
        s.lay(seat,peat,.13f,3.9f,ink,4.4f,701);
        s.stem(P{{-82,-28}}.q({-54,1},{4,-5}).q({65,-4},{77,-30}),straw,5.5f);
        s.stem(P{{-69,9}}.q({0,22},{75,7}),palette.trim,5.1f);
    }
    void charger()const{
        tail();leg(true,true);leg(false,true);
        body();leg(true,false);leg(false,false);harness();saddle();nose();
    }
};
}
