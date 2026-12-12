#pragma once
// The soft pleon has come out of a dextral shell. The heavy first rings
// follow the sternum. The last rings draw round and the asymmetrical
// uropods stay flexed beneath them. All dimensions are fractions of D.
// Include after the shore hermit. Call covecrab::torso in place of trunk.
#include "../shore/hermit.h"
namespace covecrab {
// The procuticle here is a flexible membrane. The darker folds show through
// the translucent upper skin, with pearl and tiny flecks on its outer face.
inline void velvet(Texel&t){
    V pale=t.c;
    coenobita::cuticle(t);
    float ridge=coenobita::suture(t.v);
    float flesh=noise(16.6f*t.v,5.4f*cosf(t.u),1951);
    float warm=ss(.41f,.88f,flesh);
    float pock=ss(.711f,.937f,noise(t.v*262.f,77.f*cosf(t.u),3041));
    V under=pale*V(.83f+.13f*warm,.72f+.09f*warm,.71f+.08f*warm);
    t.c=mix(t.c,under,.20f+.29f*ridge+.14f*warm);
    t.c=mix(t.c,rgb(232,186,135),.183f*pock);
    t.m.e+=t.c*V(.048f,.035f,.021f)*(.8f+.2f*warm);
    t.m.rough=clip(t.m.rough-.071f+.15f*pock,.244f,.56f);
}
inline void curl(coenobita::Animal& g,float bare,float fear,float sway){
    using namespace coenobita;
    if(bare<.0001f){abdomen(g);return;}
    const auto& ink=g.ink;
    V R=g.headX,F=g.headF;
    V root=g.B+F*.013f-g.headY*.017f;
    float recoil=sat(fear),breathe=.004f*sinf(g.time*8.76f)+.0014f*cosf(14.68f*g.time);
    float jolt=.012f*g.gait*cosf(TAU*g.phase-.41f);
    float lateral=.016f*g.gait*sinf(TAU*g.phase-.43f)+sway*.038f;
    float high=max(.136f,root.y-.047f+breathe+jolt+.031f*recoil);
    float lost=.016f*recoil;
    // Dorsal arch, heavy belly, then the last light hook. Swing and
    // contraction die away towards the joint with the thorax.
    auto free=[&](float u,float x,float y,float z){
        float t=u*u*(3-2*u);
        V p(x+lateral*t,y+t*jolt,z+lost*t);
        p.x+=.28f*g.B.x+(1.f-t)*g.lean*.42f;
        return p;
    };
    V base=free(.09f,-.008f,mix(root.y,high,.329f),-.056f);
    V waist=free(.21f,-.019f,high+.023f,-.107f);
    V fore=free(.32f,-.033f,high+.015f,-.158f);
    V mid=free(.45f,-.041f,high+.010f,-.220f);
    V turn=free(.58f,-.023f,high+.032f+.013f*recoil,-.279f);
    V arc=free(.69f, .018f,high+.063f+.011f*recoil,-.319f);
    V bow=free(.78f, .071f,high+.085f,-.324f);
    V crook=free(.86f,.125f,high+.085f,-.299f);
    V end=free(.95f, .160f,high+.056f,-.264f);
    V tip=free(1.f, .169f,high+.020f,-.231f+.011f*recoil);
    // A lift puts the curl behind the moving lip. Each ring finds the
    // same berth that it occupies in the original cap rig.
    V A=g.A,E=g.E,L=g.L,T=g.T;
    V lip=mix(A-E*.153f-T*.012f,A,ss(.015f,.79f,g.out));
    V joint=mix(root,lip,.48f)-Y*.020f-L*.018f;
    V crown=lip-E*.022f-T*.029f;
    V tuck=lip-E*.067f-T*.166f+L*.012f;
    V cover=lip-E*.105f-T*.242f+L*.052f;
    auto halfway=[&](V held,V open){return mix(held,open,bare);};
    base=halfway(mix(root,joint,.54f)-T*.008f,base);
    waist=halfway(joint,waist);
    fore=halfway(mix(joint,crown,.42f)-L*.008f,fore);
    mid=halfway(crown,mid);
    turn=halfway(mix(crown,tuck,.59f),turn);
    arc=halfway(tuck,arc);bow=halfway(cover,bow);
    crook=halfway(lip-E*.152f-T*.267f+L*.116f,crook);
    end=halfway(lip-E*.184f-T*.229f+L*.160f,end);
    tip=halfway(lip-E*.156f-T*.178f+L*.155f,tip);
    V tangent=un(tip-end),rim=perp(mix(L,X,bare),tangent),down=cross(rim,tangent);
    V flesh=mix(mix(ink.dark,ink.rust,.23f)*.36f,rgb(234,177,128),sqrtf(bare));
    M inside=g.skin(flesh,MEMBRANE,63,.335f,.57f);
    inside.e=rgb(166,63,25)*(.016f*bare);
    const float d=1.f+.016f*sinf(g.time*10.1f);
    size_t start=g.g.faces.size();
    auto pleon=g.sweep({{root,.082f,.054f},{base,.089f,.061f},
        {waist,.092f*d,.075f},{fore,.106f*d,.088f},{mid,.109f*d,.097f},
        {turn,.105f,.089f},{arc,.093f,.082f},{bow,.082f,.073f},
        {crook,.068f,.059f},{end,.053f,.041f},{tip,.030f,.025f},
        {tip+tangent*.021f,.017f,.013f},{tip+tangent*.026f,.003f,.003f}},
        un(mix(L,R,bare)),inside,35,4,.0094f,.537f);
    for(size_t i=start;i<g.g.faces.size();i++)g.g.faces[i].m.paint=velvet;
    g.comb(pleon,492,31,.71f,1.84f,.17f,.73f,.0087f,.00072f,.59f,.68f);
    g.comb(pleon,493,19,2.97f,.31f,.27f,.81f,.0103f,.00065f,.84f,.83f);
    g.dew(pleon,9,6,.0033f,flesh,.24f,.72f);
    // The reduced ambulatory legs can only just reach back under the
    // soft wall. The short combs are much paler than the walking legs.
    for(int side:{-1,1}){
        float j=side;
        V p=g.B+g.headX*(j*.060f)-g.headY*.022f;
        V w=waist+X*(j*.096f)-Y*.048f;
        V stop=mix(lip+L*(j*.196f)-T*.080f,fore+X*(j*.106f)-Y*.054f,bare);
        V lower=mix(p,stop,.34f)+X*(j*.049f)-Y*.036f;
        V finger=mix(lip+L*(j*.172f)-E*.084f-T*.077f,mid+X*(j*.082f)-Y*.073f,bare);
        auto shortLeg=g.sweep({{p,.016f,.014f},{lower,.026f,.023f},
            {mix(w,lower,.41f),.022f,.019f},{w,.021f,.016f},
            {mix(w,stop,.52f)+X*(j*.008f),.022f,.017f},{stop,.018f,.013f},
            {mix(stop,finger,.58f)+Y*.006f,.013f,.010f},{finger,.003f,.003f}},
            Y,g.skin(mix(ink.red,ink.joint,.35f),JOINT,24+side),12,3,.015f,.195f);
        g.comb(shortLeg,231+side,16,.17f,1.71f,.41f,.87f,.014f,.00091f,.74f,.62f);
        g.pin(finger+Z*.008f,finger-Z*.012f+Y*.004f,.0043f,.0004f,M(ink.horn,CHITIN),7);
        V hip=fore+X*(.091f*j)-Y*.023f;
        V k=mid+X*(.120f*j)-Y*.023f;
        V foot=turn+X*(.090f*j)-Y*.059f;
        g.sweep({{hip,.014f,.015f},{mix(hip,k,.42f)+X*(.015f*j),.017f,.023f},
             {k,.015f,.012f},{mix(k,foot,.51f),.012f,.010f},{foot,.003f,.003f}},
             Y,g.skin(mix(ink.flame,ink.joint,.64f),RUSSET,37+side),11,3,.012f,.173f);
        // Unequal, bifurcated pads and their corneous hook.
        float size=side<0?.58f:1.f;
        V a=tip+tangent*.009f+rim*(j*.012f);
        V b=a+(rim*(j*.017f)+tangent*.027f)*size;
        V pad=b+(tangent*.022f+down*.012f)*size;
        V beak=pad+(down*.017f-rim*(j*.007f)+tangent*.011f)*size;
        M grip=g.skin(mix(ink.rust,ink.bone,.35f),NAIL,92+side,.31f,.42f);
        auto hook=g.sweep({{a,.014f,.011f},{b,.018f*size,.012f*size},
                 {pad,.014f*size,.010f*size},{beak,.006f*size,.005f*size},
                 {beak+down*(.011f*size),.0007f}},rim,grip,13,3,.011f,.073f);
        g.comb(hook,927+side,17,1.92f,.52f,.27f,.74f,.007f,.00061f,.42f,.21f);
        g.pin(b,b-rim*(j*.011f)+tangent*.022f,.0062f*size,.0011f,grip,9);
    }
}
// Keep the cephalic shield of the shore animal, replacing only its hidden
// abdomen. This copies the shield construction in shore/hermit_rig.h.
inline void torso(coenobita::Animal& rig,float bare=1.f,float fear=0.f,float sway=0.f){
    using namespace coenobita;
    if(bare<=.0001f){rig.trunk();return;}
    curl(rig,sat(bare),sat(fear),clip(sway,-1.f,1.f));
    V B=rig.B,headF=rig.headF,headX=rig.headX,headY=rig.headY;
    auto& ink=rig.ink;
    auto face=[&](float x,float y,float z){return rig.face(x,y,z);};

    auto m=rig.skin(mix(ink.red,ink.dark,.25f),RUSSET,30,.35f,.37f);
    rig.sweep({{B-headF*.056f,.069f,.052f},{B,.112f,.074f},{face(0,-.022f,-.052f),.130f,.089f},
           {face(0,-.012f,.026f),.119f,.075f},{face(0,-.019f,.076f),.087f,.062f},
           {face(0,-.030f,.101f),.039f,.043f}},headX,m,22,3,.027f,.238f);
    auto top=rig.sweep({{face(0,.025f,-.142f),.052f,.020f},{face(0,.032f,-.088f),.118f,.047f},
                    {face(0,.042f,-.029f),.117f,.048f},{face(0,.040f,.015f),.104f,.040f},
                    {face(0,.045f,.059f),.064f,.024f},{face(0,.032f,.090f),.012f,.013f}},
                    headX,rig.skin(mix(ink.red,ink.flame,.15f),RUSSET,32,.28f,.43f),26,3,.015f,.220f);
    rig.spines(top,282,39,1.55f,1.41f,.17f,.90f,.0036f,.90f,ink.red);
    for(int j:{-1,1}){
        float a=j;
        V side=face(.085f*a,.011f,.047f);
        rig.berry(side,headX*.034f,headY*.049f,headF*.052f,rig.skin(ink.red,RUSSET,38+j),14,9);
        rig.sweep({{face(.043f*a,.058f,-.091f),.012f,.016f},{face(.070f*a,.055f,-.058f),.013f,.021f},
               {face(.092f*a,.035f,-.002f),.012f,.024f},{face(.109f*a,.027f,.048f),.017f,.020f},
               {face(.115f*a,.028f,.078f),.001f,.003f}},
              headY,rig.skin(mix(ink.rust,ink.flame,.36f),JOINT,44+j),12,2,.013f,.18f);
        for(int k=0;k<3;k++){
            float e=k*.022f;
            V p=face(a*(.079f-.005f*k),-.053f,-.067f+e);
            rig.berry(p,headX*.032f,headY*.029f,headF*.018f,rig.skin(mix(ink.bone,ink.joint,.63f),VENTRAL,59+j+k),10,6);
        }
    }
}
} // namespace covecrab
