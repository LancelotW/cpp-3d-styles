#pragma once
#include "field.hpp"

namespace arras {
// The unravelling starts just over a greedy bird. First it sees a
// loose end. Then it finds itself being taken for a walk.
struct Margot {
    Brush b;
    float t,stretch,release,grip,hop,wingBeat,wave,worry,tilt,dangling,blink;
    V centre,head,bill;float size,look;
    Margot(const Brush& world,const Movement& m):b(world),t(m.t){
        stretch=ease(6.38f,6.96f,t);grip=bell(t,6.71f,6.845f,8.647f,8.734f);
        release=ease(8.67f,9.019f,t);hop=ease(7.02f,7.42f,t);
        wingBeat=tau*((t-7.16f)*3.16f+.12f*sin(t*4.25f)+.28f*release);
        dangling=bell(t,7.08f,7.31f,8.7f,9.15f);
        wave=sin(wingBeat)*dangling;
        worry=bell(t,6.81f,7.147f,8.83f,9.132f);
        blink=bell(t,7.18f,7.23f,7.25f,7.31f)+bell(t,8.46f,8.508f,8.533f,8.589f);
        centre={shape(t,{{6.66f,12682},{6.91f,12642},{7.195f,12996},{7.445f,13355},{7.96f,13702},
                         {8.302f,14237},{8.657f,14954},{8.893f,15189},{9.26f,15105},{9.98f,14891}}),
            shape(t,{{6.38f,381},{6.67f,376},{6.92f,349},{7.06f,325},{7.195f,44},{7.46f,-216},
                     {7.84f,-135},{8.087f,-169},{8.454f,-118},{8.63f,-148},{8.83f,-264},{9.147f,-71},{9.5f,-160}})};
        centre.y+=wave*24;
        size=1.18f-.157f*hop+.065f*release;
        tilt=shape(t,{{6.405f,.03f},{6.777f,.069f},{7.068f,.171f},{7.268f,-.321f},{7.54f,-.26f},
                    {8.05f,-.035f},{8.47f,-.23f},{8.674f,-.192f},{8.946f,.233f},{9.31f,-.21f}})+.046f*wave;
        b=world.sub(centre,size,tilt,1,81551);
        V rest={-87,-128+6*sin(t*4.42f)};
        head=lerp(rest,V{-69,-220},stretch);
        head=lerp(head,V{-145,-83+17*wave},hop);
        head=lerp(head,V{-103,-144},release);
        look=shape(t,{{6.30f,-.05f},{6.77f,.264f},{7.045f,.184f},{7.32f,-.277f},{8.5f,-.36f},{8.657f,-.512f},{8.98f,.116f},{9.313f,-.49f}});
        bill=centre+rot((head+rot({-97,10},look))*size,tilt);
    }
    void web(int side)const{
        float a=wingBeat*.73f+side*pi*.5f;
        float lift=dangling*(.5f+.5f*sin(a));
        V ankle{39*side+32.f,60},knee=ankle+V{9+22*lift,31+7*side*hop};
        V tip={-39+side*55.f,135-4.f*side};
        tip+=V{(sin(a)*111+48)*dangling,(-11-49*cos(a))*dangling};
        knee+=V{32*sin(a*.9f)*dangling,-14*lift};
        C leg=side==1?copper:gold;
        b.stem({ankle,knee,tip},ink,10.8f,18);
        b.stem({ankle,knee,tip},leg,6.2f,14);
        b.eye(knee,6.6f,5.8f,leg,peat,2.7f);
        auto f=b.sub(tip,1,.48f*sin(a)*dangling-.064f);
        P palm=P{{5,1},{-20,-7},{-43,-9},{-36,-1},{-50,3},{-40,9},{-43,14},{-10,12},{5,7}};
        f.lay(palm,leg,.18f,3.8f,ink,3.59f,713);
        f.one({-35,5},{-10,3},honey,2.8f);
    }
    void pinion(bool distant)const{
        float k=distant?-.58f:.21f;
        float wave=sin(wingBeat+k),flap=bell(t,6.96f,7.21f,9.6f,10);
        V shoulder={-19,distant?-38.f:-19.f};
        float wing=.07f+.08f*sin(t*5+k);
        wing+=flap*(-.71f+.88f*wave)+(distant?-.41f*flap+.14f:0);
        auto g=b.sub(shoulder,(distant?.86f:1.f)*(1+.13f*flap),wing,1,distant?501:201);
        C c=distant?green:woad,C1=distant?clay:rust,C2=distant?moss:sage;
        P outer=P{{-38,9}}.c({-20,-61},{69,-37},{125,-53}).q({160,-68},{194,-89})
          .c({172,-36},{170,32},{41,55}).q({-34,63},{-38,9});
        g.lay(outer,c,-.4f,5.1f,ink,4.34f,883);
        for(int i=0;i<7;i++){
            float f=i/6.f;
            V a={34.f+29*f,-29+64*f};
            V tip={202+42*flap+16*sin(3*f),-98+126*f+(31*f-16)*flap};
            V bend={155+44*flap,-38+91*f+21*flap};
            P q=P{a}.q(bend+V{-22,-7},tip).q(bend+V{6,14},a+V{9,15});
            g.lay(q,i%2?C2:c,ang(tip-a),3.79f,ink,2.9f,194*i);
            g.stem(P{a+V{5,6}}.q(bend,tip-V{10,0}),i%2?honey:cream,2.9f,12);
        }
        g.lay(P{{-41,5}}.q({-31,-47},{79,-34}).q({111,-18},{105,22}).q({75,61},{-16,35}).q({-39,24},{-41,5}),
          C1,.26f,4.21f,ink,4.25f,832);
        braid(g,P{{18,-23}}.q({100,-16},{82,29}),9.1f,honey,cream);
        g.lay(P{{-17,-12}}.q({11,-34},{47,1}).q({19,32},{-19,19}),c,-.27f,3.82f,ink,3.5f);
        buckle(g,{9,3},12.05f,honey);
        for(int j=0;j<3;j++)g.eye({53.f+j*13,-3.f+j*8},4.51f,4.3f,straw,ink,1.62f);
    }
    void draw()const{
        if(t>9.84f||!b.on({0,-34},368))return;
        if(t>6.93f)pinion(true);
        web(1);web(-1);
        P tail=P{{82,-2}}.q({171,-12},{197,-54}).q({207,-20},{143,15}).l({201,2}).q({173,46},{73,46});
        b.lay(tail,sage,-.26f,4.5f,ink,4.8f,829);
        b.stem(P{{125,25}}.q({171,17},{182,11}),ink,3.5f);
        // The neck unbends like a long question-mark. Its silhouette remains
        // very pale, even in the forest of the approaching horses' hooves.
        V chin=head+V{-29,24},nape=head+V{23,7};
        P shapeB=P{chin}.c(chin+V{18,34},{-164,-7},{-76,54})
                   .c({-11,121},{124,72},{155,-12})
                   .c({103,-3},{12,-124},{-68,-44})
                   .c({-111,-11},nape+V{37,50},nape);
        b.lay(shapeB,cream,.65f,4.65f,ink,5.24f,991);
        b.stem(P{chin+V{17,0}}.c(chin+V{29,40},{-152,19},{-50,48}),gold,5.4f);
        b.stem(P{{-73,42}}.q({7,104},{98,39}),woad,4.54f);
        for(int j=0;j<5;j++){
            V a={-66.f+j*26,44+12*sin(j*.61f)};
            b.stem(P{a}.q(a+V{9,9},a+V{18,-2}),copper,3.31f);
        }
        pinion(false);
        auto face=b.sub(head,1,look,1,741);
        for(int i=0;i<3;i++){
            V end=polar(-1.35f+.45f*i+.34f*hop,58+5*sin(i+2.f)+wave*3);
            face.lay(leaf({2,-20},end,11.4f),i%2==0?clay:honey,ang(end),3.69f,ink,2.97f,41*i,false);
        }
        float open=(1-grip)*(4+28*bell(t,6.42f,6.671f,6.739f,7.05f)+31*release);
        P lower=P{{-27,11},{-102,11+open},{-57,24+open*.31f},{-18,22}};
        face.lay(lower,rust,-.16f,3.8f,ink,3.92f,425);
        if(open>8)face.stem({{-32,12},{-76,14+open*.43f}},madder,3.83f);
        face.lay(P{{-20,-12}}.q({-59,-4},{-112,6}).q({-92,13},{-23,13}),gold,-.04f,3.91f,ink,3.84f,674);
        face.one({-89,6},{-24,1},pale,2.7f);
        face.eye({-44,3},5.1f,2.9f,ink);
        P hood=P{{-35,9}}.q({-39,-38},{7,-40}).q({54,-39},{42,13}).q({29,42},{-12,36}).q({-25,34},{-35,9});
        face.lay(hood,cream,.65f,4.23f,ink,4.55f,153);
        face.stem(P{{-25,-22}}.q({8,-45},{31,-17}),woad,5.16f);
        face.stem(P{{-18,23}}.q({18,40},{33,4}),clay,4.02f);
        float r=14.9f+3.5f*worry;V eye={-6,-4};
        if(blink<.85f){
            face.eye(eye,r,max(3.f,r*(1-blink)),bone,ink,3.6f);
            V pupil=eye+V{-6.5f+8.5f*release,3+4*hop-6*stretch+6*release};
            if(blink<.5f){face.eye(pupil,7.2f,8.4f,ink);face.eye(pupil+V{-2,-2},2.4f,2.28f,cream);}
        }else face.stem(P{{-21,1}}.q({-8,8},{13,-2}),ink,4.12f);
        face.stem(P{{-26,-17-6*worry}}.q({-6,-29-7*worry},{16,-20-4*worry}),ink,3.54f);
        if(grip>.08f){
            float s=ease(.01f,.81f,grip);
            face.stem(P{{-90,10}}.q({-101,12},{-109,-7*s}),woad,7.68f);
        }
    }
};
}
