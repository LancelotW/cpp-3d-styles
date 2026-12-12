#pragma once
#include "hermit_rig.h"
namespace coenobita {
inline void abdomen(Animal& g) {
    V A=g.A,E=g.E,L=g.L,T=g.T,B=g.B;
    const float twist=g.twist, out=g.out;
    const float move=ss(.015f,.79f,out);
    const auto& ink=g.ink;
    // The abdomen folds around the columella, concave side to the right.
    // Beneath the blue screw top it has to seek purchase against the far wall.
    // Retracted, the whole fold lies behind the cephalic shield.
    V mouth=mix(A-E*.153f-T*.012f,A,move);
    float flat=g.cap?1.f:0.f;
    float exposed=ss(.06f,.94f,twist);
    if(!g.cap)mouth-=T*((.077f-.012f*g.c.id)*move*(1-exposed));
    V curl=mix(L,un(L*.88f-Y*.32f-E*.22f),exposed);
    V behind=-E;
    V base=B+g.headF*.010f-g.headY*.014f;
    V joint=mix(base,mouth,.48f)-Y*(.020f+.017f*twist)-L*(.018f+.014f*twist);
    V crown=mouth+behind*.022f-T*(.029f*flat);
    V turn=mouth+behind*(.128f-.056f*exposed)-T*(.091f*flat+.014f)+L*.012f;
    V bow=mouth+behind*(.205f-.066f*exposed)-T*(.112f*flat+.006f)+curl*.058f;
    V crook=mouth+behind*(.242f-.096f*exposed)-T*(.100f*flat-.012f)+curl*.119f;
    V end=mouth+behind*(.227f-.105f*exposed)-T*(.079f*flat-.013f)+curl*.166f;
    V tip=mouth+behind*(.181f-.109f*exposed)-T*(.073f*flat+.012f)+curl*.183f;
    if(g.cap){
        turn=mouth+behind*.067f-T*.166f+L*.012f;
        bow=mouth+behind*.105f-T*.242f+L*.052f;
        crook=mouth+behind*.152f-T*.267f+L*.116f;
        end=mouth+behind*.184f-T*.229f+L*.160f;
        tip=mouth+behind*.156f-T*.178f+L*.155f;
    }
    // At the crossing the last coils unroll sideways and stiffen under
    // load. Keep their silhouette round, with the uropods tucked under.
    auto coil=[&](V support,V rel){return mix(support,mouth+rel,exposed);};
    turn=coil(turn,-E*.079f-L*.011f+T*.026f);
    bow=coil(bow,-E*.125f+L*.049f+T*.039f);
    crook=coil(crook,-E*.126f+L*.120f+T*.019f);
    end=coil(end,-E*.096f+L*.172f-T*.022f);
    tip=coil(tip,-E*.034f+L*.169f-T*.062f);
    if(!g.cap&&out<.40f){
        float hide=1-ss(.02f,.4f,out);
        turn=mix(turn,A+behind*.207f,hide);
        bow=mix(bow,A+behind*.251f+L*.039f,hide);
        crook=mix(crook,A+behind*.269f+L*.091f,hide);
        end=mix(end,A+behind*.262f+L*.124f,hide);
        tip=mix(tip,A+behind*.241f+L*.157f-T*.034f,hide);
    }
    V tailtone=mix(mix(ink.dark,ink.rust,.23f)*.36f,rgb(201,133,94),exposed*.91f);
    auto sack=g.sweep({{base,.082f,.054f},{mix(base,joint,.54f)-T*.008f,.098f,.069f},
              {joint,.105f,.078f},{mix(joint,crown,.42f)-L*.008f,.113f,.092f},
              {crown,.123f,.096f},{mix(crown,turn,.34f),.125f,.101f},
              {mix(crown,turn,.54f),.121f,.096f},{turn,.131f,.105f},
              {mix(turn,bow,.36f),.118f,.093f},{bow,.113f,.088f},
              {mix(bow,crook,.49f),.093f,.076f},{crook,.079f,.068f},
              {end,.064f,.058f},{tip,.039f,.034f},{tip+E*.024f-T*.012f,.014f,.013f}},
              L,g.skin(tailtone,MEMBRANE,63,.44f-.15f*exposed,.19f+.27f*exposed),32,4,.014f,.547f);
    // Each ring of the sack has a recessed suture. On the soft abdomen
    // the little dorsal plates are reduced to mottled patches along it.
    if(g.lod>=2){
        for(int side:{-1,1}){
            float angle=side<0?PI-.24f:.21f;
            g.comb(sack,2183+side,19,angle,.30f,.13f,.61f,.013f,.00074f,.42f,.26f);
        }
    }
    // The reduced fourth and fifth pereiopods grip the wall inside the
    // shell. Loose ends flex against the exposed abdomen during transfer.
    for(int side:{-1,1}){
        float d=side;
        V p=B+g.headX*(d*.062f)-g.headY*.021f;
        V stop=mix(mouth+L*(d*.159f)-T*.051f,mouth+L*(d*.211f)-T*.096f,flat);
        V k=mix(p,stop,.54f)+L*(d*.050f)-Y*(.045f+.033f*twist);
        V claw=stop-E*.081f-T*.012f;
        claw=mix(claw,mouth+L*(d*.132f)-T*.096f-E*.056f,exposed);
        V reach=mix(stop,claw,.51f)+T*.012f;
        auto limb=g.sweep({{p,.014f},{mix(p,k,.57f),.026f,.021f},{k,.021f,.015f},
                         {mix(k,stop,.55f),.022f,.019f},{stop,.018f,.014f},{reach,.014f,.011f},
                         {claw,.003f,.005f}},
                         T,g.skin(mix(ink.red,ink.joint,.38f),JOINT,24+side),12,2,.014f,.243f);
        g.comb(limb,287+side,13,.2f,1.3f,.55f,.92f,.017f,.00089f,.9f,.47f);
        g.pin(claw+E*.009f,claw-E*.023f+T*.006f,.0051f,.0004f,M(ink.horn,CHITIN),6);
        V n=mouth+L*(d*.099f)-T*.041f;
        V q=turn+L*(d*.131f)-T*.018f;
        V tip2=bow+L*(d*.090f)-T*.041f;
        g.sweep({{n,.015f,.020f},{mix(n,q,.39f)+L*d*.027f,.019f,.026f},{q,.018f,.014f},
                 {mix(q,tip2,.57f),.012f,.013f},{tip2,.004f,.003f}},
                 T,g.skin(mix(ink.dark,ink.red,.54f),RUSSET,37+side),10,2,.02f,.162f);
    }
    if(twist>.02f){
        g.comb(sack,198,48,.84f,2.71f,.44f,.92f,.014f,.00078f,.47f,.45f);
        V ending=tip+E*.015f;
        for(int j:{-1,1}){
            V q=ending+L*(.018f*j),r=q+E*.021f-T*.020f;
            V end=q+E*.043f+L*(.009f*j)-T*.019f;
            g.sweep({{q,.018f,.013f},{r,.022f,.012f},{end,.008f,.006f},{end+E*.014f+T*.012f,.0007f}},
                     L,g.skin(mix(ink.dark,ink.flame,.41f),NAIL,92+j),10,2,.014f,.056f);
        }
    }
}
} // namespace coenobita
