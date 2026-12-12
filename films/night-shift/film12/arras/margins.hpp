#pragma once
#include "stitches.hpp"

namespace arras {
struct Bestiary {
    Brush b;int id;float t,afraid,beat;
    C body,other,braidColor,edge,flash;
    Bestiary(Brush p,int i,float t,float look):b(p),id(i),t(t),afraid(look){
        const C sets[][5]={
            {woad,sage,straw,peat,madder},{copper,woad,cream,ink,clay},
            {moss,madder,gold,ink,sea},{clay,edam,straw,ink,woad},
            {sage,woad,cream,peat,madder},{straw,clay,green,ink,woad},
            {green,copper,pale,peat,woad},{rust,sea,honey,ink,clay}};
        int n=(id%8+8)%8;body=sets[n][0];other=sets[n][1];braidColor=sets[n][2];edge=sets[n][3];flash=sets[n][4];
        beat=t*(3.2f+1.7f*rnd(unsigned(id)))+id*7.27f;
    }
    void gaze(const Brush& g,V at,float r,bool left=true)const{
        float wide=1+.29f*afraid;
        g.eye(at,r,r*.83f*wide,pale,edge,r*.25f);
        V pupil=at+V{(left?-1.f:1.f)*(r*.21f-r*.33f*afraid),r*(.12f-.35f*afraid)};
        g.eye(pupil,r*.48f,r*.51f,ink);
        if(r*g.scale>5)g.eye(pupil+V{-r*.18f,-r*.16f},r*.145f,r*.14f,bone);
        g.stem(P{at+V{-r*1.13f,-r*.88f}}.q(at+V{0,-r*(1.48f+.27f*afraid)},at+V{r*.87f,-r*.83f}),edge,r*.21f);
    }
    void plumage(const Brush& g,float size=1)const{
        auto w=g.sub({},size);
        P wing=P{{-34,2}}.c({-35,-55},{43,-56},{74,-69}).q({137,-93},{149,-137})
             .q({169,-71},{127,-20}).q({92,22},{44,28}).q({-16,44},{-34,2});
        w.lay(wing,body,-.5f,4.1f,edge,4,51);
        for(int i=0;i<6;i++){
            float j=i/5.f;V a{16+32*j,-33+41*j},k{146-18*j,-119+91*j};
            P quill=P{a}.q({105+22*j,-56+49*j},k,8).q({132-15*j,-50+66*j},a+V{8,11},8);
            w.lay(quill,i%2==0?other:braidColor,-.5f,3.5f,edge,2.7f,32*i,false);
            w.stem(P{a+V{11,5}}.q({99,-44+49*j},k),i%2?other:cream,2.36f);
        }
        w.lay(P{{-35,-17}}.c({-11,-47},{40,-45},{67,-49}).q({37,-21},{55,-2}).q({21,28},{-11,24}).q({-37,11},{-35,-17}),other,-.83f,3.7f,edge,3.7f,67);
        braid(w,P{{-12,12}}.q({25,8},{43,-26}),6.2f,pale,flash);
        w.eye({-9,-7},13,11,braidColor,edge,3.12f);
        w.eye({-8,-7},6,6,flash);
    }
    void claw(V a,V k,V foot,bool darkLeg)const{
        C c=darkLeg?other:gold;
        b.stem({a,k,foot},edge,10.4f);b.stem({a,k,foot},c,5.6f);
        for(int i=0;i<3;i++){
            V n=foot+V{-30.f+16*i,3.f+i*3};
            b.stem(P{foot}.q(lerp(foot,n,.6f)+V{-5,-6},n),edge,4.6f);
            b.one(foot,n,c,2.58f);
        }
        b.one(k-V{6,3},k+V{4,-1},edge,3);
    }
    void bird(bool spurs)const{
        float s=sin(beat),v=cos(beat);float tilt=-.08f+.073f*s;
        V head={-114+13*v+18*afraid,-222-31*afraid+11*s};
        if(!spurs)head+=V{-11,-19};
        V foot={-32+36*afraid, -2-23*afraid};
        claw({-24,-92},{-5,-48},foot,true);
        claw({54,-81},{87,-46},{57+25*afraid,-7},false);
        for(int i=0;i<(spurs?6:3);i++){
            float f=i/5.f;V p={71,-108+32*f},end={192+18*sin(beat+.37f*i),-182-112*f+24*v};
            P tail=P{p}.q({195, -134-148*f},end).c({226,-140-190*f},{154,-77},p);
            b.lay(tail,i%2?other:body,ang(end-p),4.1f,edge,3.5f,72+i);
            b.stem(P{p}.q({181,-85-128*f},end),i%2?cream:braidColor,3.6f);
            if(spurs)b.eye(end+V{1,9},8,11,braidColor,edge,2.6f,.33f);
        }
        P bodyShape=P{head+V{-19,12}}.c(head+V{-17,85},{-141,-93},{-60,-57})
             .c({-5,-32},{89,-49},{116,-114}).q({145,-148},{162,-165})
             .q({66,-147},{-31,-164}).c({-86,-173},head+V{16,43},head+V{17,2});
        b.lay(bodyShape,body,.86f,4.55f,edge,4.75f,611);
        b.stem(P{head+V{-8,27}}.c({-116,-165},{-121,-99},{-50,-70}),braidColor,5);
        for(int j=0;j<4;j++)b.stem(P{{-81.f+j*34,-75.f+11*sin(j*.81f)}}.q({-58.f+j*34,-48.f},{-52.f+j*34,-68.f}),other,3.2f);
        plumage(b.sub({-9,-129},.89f,tilt-.65f*afraid));
        auto g=b.sub(head,1,.095f*v-.16f*afraid,1,47);
        if(spurs){
            for(int i=0;i<4;i++){
                float a=-2.07f+i*.49f;
                g.lay(leaf({0,-9},polar(a,54+7*sin(i+1.f)),14,3),madder,a,4,edge,3.4f,42*i,false);
            }
            g.eye({-15,29},12,20,madder,edge,3,.2f);
        }
        P beak=P{{-18,-10},{-88,-4-16*afraid},{-23,7}};
        g.lay(beak,gold,.15f,3.2f,edge,3.3f,374,false);
        g.lay({{-25,2},{-74,2+14*afraid},{-20,14}},straw,-.06f,3.5f,edge,3,43,false);
        g.eye({0,0},34,29,body,edge,4.17f);
        gaze(g,{-9,-4},12);
        braid(g,P{{-20,28}}.q({-2,39},{19,28}),8,braidColor,flash);
    }
    void hare()const{
        float s=sin(beat),u=s*.42f+.61f*afraid;
        V r={66,-111+7*s-19*afraid},w={-68,-123+8*s-31*afraid};
        V h=w+V{-48+17*u,-46-16*afraid};
        b.eye(r+V{83,-16},30,27,pale,edge,4.2f);
        for(int j=0;j<2;j++){
            V k=r+V{-52+24.f*j,39},toe={42-64.f*j+81*afraid,-12.f-j*11-9*afraid};
            V heel={129.f-j*27+35*afraid,-39.f-j*8};
            P leg=reed({{r,28},{k,23},{heel,13},{toe,8}},true);
            b.lay(leg,j==0?other:body,.29f,4.25f,edge,3.93f,53*j);
        }
        for(int j=0;j<2;j++){
            V u0=w+V{15.f*j,14},p=u0+V{-31.f+j*38,61-11*afraid};
            V toe={-197.f+j*61-15*afraid,-13.f-j*6-27*afraid};
            b.lay(reed({{u0,19},{p,12},{toe+V{26,-6},8},{toe,7}},true),j?body:other,.52f,4,edge,3.68f,127*j);
        }
        P torso=P{w+V{-35,-38}}.c(w+V{32,-48},r+V{-7,-101},r+V{53,-62})
             .c(r+V{123,2},r+V{54,62},r+V{-28,47}).q(w+V{49,39},w+V{-5,37}).q(w+V{-54,25},w+V{-35,-38});
        b.lay(torso,body,.27f,4.42f,edge,4.83f,66);
        b.stem(P{r+V{-58,34}}.c(r+V{-82,-42},r+V{44,-71},r+V{53,-14}),braidColor,5.03f);
        b.stem(P{r+V{-49,35}}.c(r+V{-59,-10},r+V{22,-43},r+V{31,-15}),other,4.68f);
        for(int j=0;j<3;j++)b.lay(leaf(w+V{3.f+j*24,7},w+V{24.f+j*24,-28},8),j%2?braidColor:other,-.7f,3.8f,edge,2.25f,j,false);
        auto g=b.sub(h,1,.09f*sin(beat)-afraid*.33f,1,15);
        for(int j:{-1,1}){
            V a={19.f+j*8,-16},u=polar(-1.1f+j*.24f+.22f*sin(beat-.17f*j)+.34f*afraid,114.f+j*6);
            g.lay(leaf(a,a+u,23,j*6),j>0?body:other,ang(u),4.21f,edge,3.78f,67*j);
            g.stem(P{a}.q(a+u*.65f+V{j*7.f,0},a+u*.85f),j<0?straw:cream,6.2f);
        }
        P face=P{{41,34}}.q({50,-51},{6,-42}).q({-41,-29},{-69,11}).q({-84,27},{-44,29}).q({-18,43},{41,34});
        g.lay(face,body,-.37f,4.37f,edge,4.01f);
        g.eye({-67,15},8,7.1f,edge);g.stem({{-65,23},{-46,19},{-29,26}},edge,3.42f);
        for(int j=-1;j<=1;j++)g.stem({{-53,13},{-99.f+j*8,10.f+j*12}},peat,2.17f);
        gaze(g,{-16,-7},12.7f);
        b.stem(P{h+V{5,45}}.q({-53,-93},w+V{32,26}),braidColor,4.6f);
    }
    void wyvern(bool second)const{
        float q=sin(beat),a=cos(beat);V shoulder={-86,-105-18*afraid},hip={71,-124+7*q};
        V head={-139+17*q,-204-23*afraid+13*a};
        V end={86+14*a,-218+21*q};
        P tail=P{hip}.c({133,-113},{206,-96},{205,-184}).c({198,-294+13*q},{35,-279},end);
        b.stem(tail,edge,23);b.stem(tail,body,15.2f);b.stem(tail,braidColor,4.6f);
        b.lay(leaf(end+V{-4,-22},end+V{21,33},17),other,1.1f,4,edge,3.8f);
        for(int i=0;i<2;i++){
            V a0=i==0?shoulder:hip,k=a0+V{i==0?17.f:48.f,44};
            V foot={a0.x+(i==0?-42:7)+35*afraid,-14.f-i*3};
            b.lay(reed({{a0,26},{k,15},{foot+V{9,-13},10},{foot,8}}),i?other:body,.96f,4.2f,edge,3.77f,34+i);
            claw(foot+V{4,-12},foot,foot+V{-13,3},true);
        }
        P p=P{head+V{-22,15}}.c({-151,-171},{-145,-79},{-87,-59})
           .c({-28,-37},{84,-43},{114,-104}).c({154,-188},{15,-172},{-46,-154})
           .c({-81,-149},head+V{39,23},head+V{25,8});
        b.lay(p,body,.5f,4.39f,edge,4.5f,138);
        b.stem(P{head+V{-8,9}}.c({-132,-128},{-142,-65},{-21,-63}),braidColor,5);
        if(second)plumage(b.sub({-37,-128},.77f,-.16f-.45f*afraid));
        else {
            for(int i=0;i<5;i++){
                V m={-76.f+i*32,-97.f+6*sin(i*.74f)};
                b.eye(m,9,10,other,edge,2.68f);b.eye(m,4,3.7f,braidColor);
            }
            b.stem(P{{-71,-124}}.q({21,-159},{82,-122}),other,5.57f);
        }
        auto g=b.sub(head,1,.12f*a+.28f*afraid);
        g.lay(leaf({-12,-20},{-25,-66},14,-4),body,-1.77f,4,edge,3.49f);
        g.lay(leaf({8,-25},{44,-56},16),other,-.62f,3.9f,edge,3.35f);
        g.lay(P{{-14,6},{-73,29+18*afraid}}.q({-25,46},{8,18}),other,-.36f,4,edge,3.58f);
        g.stem(P{{-38,18}}.q({-81,12},{-112,32+13*afraid}),madder,5.1f);
        P muzzle=P{{21,21}}.c({58,-35},{-22,-60},{-43,-16}).l({-86,-6}).q({-93,20},{-62,16}).q({-14,10},{21,21});
        g.lay(muzzle,body,-.42f,4.13f,edge,3.86f,30);
        g.eye({-77,1},6,5,edge);gaze(g,{-14,-8},11.62f);
        for(int i=0;i<3;i++){V u{-64.f+14*i,14};g.lay({u,u+V{7,9},u+V{11,-1}},cream,.8f,3,edge,1.8f,45*i,false);}
        braid(b,P{head+V{-22,37}}.q(head+V{4,55},head+V{45,22}),10,other,braidColor);
    }
    void draw(int kind)const{
        if(!b.on({0,-138},347))return;
        if(kind==0||kind==3)bird(kind==0);
        else if(kind==1)hare();else wyvern(kind==2);
    }
};
inline void sprig(const Brush& b,V o,V a,C stem,C leafC,C flower,int count=3,float wobble=0){
    V u=unit(a-o),n=perp(u);P p=P{o}.q(lerp(o,a,.49f)+n*wobble,a);
    b.stem(p,ink,7.8f);b.stem(p,stem,4.75f);
    Length run(p);
    for(int i=0;i<count;i++){
        float f=.14f+i*(.61f/count);
        for(int j:{-1,1}){
            V root=run.at((f+(j==1?.06f:0.f))*run.total);
            V end=root+(u*(.14f+.06f*(i%2))+n*(.19f*j))*run.total;
            P l=leaf(root,end,len(end-root)*.41f,j*6.2f);
            b.lay(l,i%2==0?leafC:stem,ang(end-root),4.85f,ink,3.65f,175*i+j,false);
            b.stem({root,lerp(root,end,.68f)},straw,3.28f);
        }
    }
    blossom(b,a,21,5,flower,gold,ink);
}
inline void partition(const Brush& b,int id,float wave=0){
    if(!b.on({0,-227},320))return;
    C a=id%3?madder:green,c=id%3==1?woad:gold;
    P p=P{{-94,22}}.q({-31,-177},{101,-427},17);
    b.stem(p,ink,24,30);
    b.stem(p,a,16,29);
    P r;for(V x:p)r.push_back(x+V{36,0});
    b.stem(r,c,8.2f,21);
    P s;for(V x:p)s.push_back(x-V{33,0});
    b.stem(s,moss,7.1f,21);
    braid(b,p,8.4f,straw,a,none);
    if(id%2){
        sprig(b,{-77,-240},{-90,-378},green,sage,clay,3,11+7*wave);
        sprig(b,{102,-9},{91,-154},moss,a,straw,2,-14+7*wave);
    }else{
        blossom(b,{-124,-301+wave*4},43,7,gold,a,ink);
        blossom(b,{105,-69+wave*5},45,7,c,edam,ink);
    }
}
constexpr float period=871.f,ruleY=21.5f,baseY=588.f;
inline void panel(const Brush& world,int slot,float t,float origin,float scale,float base,float afraid){
    float x=origin+period*slot*scale;
    auto b=world.sub({x,base},scale,0,1,slot*2561);
    int n=(slot%18+18)%18;int patterns[]={0,2,1,3,4,1,0,3,1,4,0,1,2,4,1,3,0,2};
    auto a=b.sub({0,-19},1.13f,-.019f*wig(437*n),n%4<2?1:-1,739);
    partition(a,n,sin(t*4+.13f*slot));
    if(slot==14&&base>0)return;
    int kind=patterns[n];float jump=afraid*sin(pi*clamp(afraid));
    auto animal=b.sub({440+21*wig(n*713)+25*afraid,-29-18*jump},kind==1?1.34f:1.29f,.076f*wig(n*96)+.053f*afraid,n%4<2?1:-1,31);
    Bestiary be(animal,n+2,t,afraid);be.draw(kind);
    auto plants=b.sub({440,-22},1,0,n%4<2?1:-1,313);
    if(n%3==1)sprig(plants,{231,-332},{275,-436},green,sea,rust,2);
    else blossom(plants,{221,-426+9*sin(t*2.33f+slot)},38,6,moss,clay,ink);
    blossom(plants,{-134,-437+6*sin(t*2.67f+slot)},26,5,woad,gold,ink,71);
}
}
