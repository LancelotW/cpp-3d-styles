#pragma once
#include "horn.h"

namespace staff {
inline void Bandman::euphonium()const{
    Brasswork b{k};
    Frame p(mouth(),yaw-7.f,1.72f+bar.beatLift*.54f,-6.f+1.39f*bar.swing);
    V x=p.x,y=p.y,z=p.z;
    b.cup(p,.0171f);
    k.tube({{p(0,0,.048f),.0081f},{p(-.009f,0,.092f),.0086f},
            {p(-.070f,-.018f,.112f),.0086f},{p(-.129f,-.048f,.116f),.0091f},
            {p(-.145f,-.093f,.125f),.0092f},{p(-.135f,-.155f,.144f),.0094f},
            {p(-.105f,-.173f,.151f),.0098f},{p(-.052f,-.172f,.153f),.0104f}},
        z,b.gold,13,3,.001f,.028f);
    // Three compact valve bows nested into the larger folded branch.
    V buttons[3];
    for(int i=0;i<3;i++){
        float a=.030f-.039f*i,H=.329f-.039f*i;
        buttons[i]=b.piston(p(a,-.179f,.154f),y,.066f,.016f,bar.valve(2-i));
        V c=p(a,-.152f,.154f);
        if(i<2)b.pipe(c,c-x*.038f,.0121f,b.old);
        float d=.213f-.023f*i;
        k.tube({{p(a,-.191f,.148f),.0104f},{p(a-.009f,-.211f,d),.0104f},
               {p(a-.014f,-H+.013f,d),.0103f},{p(a-.002f,-H,d),.0105f},
               {p(a+.018f,-H-.001f,d),.0106f},{p(a+.033f,-H+.018f,d),.0107f},
               {p(a+.033f,-.211f,d),.0106f},{p(a+.022f,-.176f,.154f),.0106f}},
               z,b.rim,11,2,.001f,.027f);
        b.collar(p(a-.012f,-.222f,d),y,.0121f,.0141f,b.silver);
    }
    k.tube({{p(.036f,-.184f,.160f),.0121f},{p(.086f,-.199f,.177f),.0133f},
            {p(.109f,-.246f,.177f),.0134f},{p(.104f,-.338f,.173f),.0141f},
            {p(.081f,-.374f,.169f),.0144f},{p(.032f,-.389f,.166f),.0148f},
            {p(-.061f,-.388f,.160f),.0157f},{p(-.102f,-.363f,.151f),.0157f},
            {p(-.111f,-.315f,.142f),.0161f},{p(-.112f,-.242f,.141f),.0164f},
            {p(-.099f,-.193f,.141f),.0171f},{p(-.063f,-.160f,.139f),.0179f}},
            z,b.gold,14,3,.001f,.033f);
    k.tube({{p(-.063f,-.160f,.139f),.018f},{p(-.073f,-.102f,.12f),.0183f},
            {p(-.122f,-.085f,.109f),.0188f},{p(-.158f,-.115f,.105f),.0191f},
            {p(-.165f,-.235f,.112f),.0202f},{p(-.163f,-.381f,.120f),.0222f},
            {p(-.120f,-.446f,.125f),.023f},{p(-.039f,-.469f,.130f),.024f},
            {p(.068f,-.461f,.127f),.026f},{p(.133f,-.427f,.123f),.029f},
            {p(.159f,-.348f,.119f),.031f},{p(.152f,-.183f,.112f),.034f},
            {p(.143f,-.083f,.108f),.039f}},z,b.gold,16,3,.002f,.024f);
    b.flare(p(.143f,-.089f,.108f),unit(y+x*.153f+z*.214f),x,.331f,.0389f,.144f);
    for(float a:{-.37f,-.261f}){
        b.pipe(p(-.162f,a,.119f),p(.147f,a,.12f),.0052f,b.silver);
        b.collar(p(.151f,a,.119f),y,.0331f,.010f,b.rim);
    }
    b.collar(p(-.163f,-.328f,.116f),y,.0239f,.024f,b.silver);
    keyboardHand(-1,p(-.032f,-.071f,.217f),z,-y,-x,buttons);
    grip(1,p(.153f,-.295f,.118f),y,x+z*.46f,.035f);
    if(k.level>0)b.music(p(-.125f,-.115f,.104f),p(-.151f,-.076f,.287f),unit(y+z*.19f),x,.158f);
}
inline void Bandman::helicon()const{
    Brasswork b{k};
    Frame p(mouth(),yaw-5.f,-.63f+.31f*bar.beatLift,1.8f+.77f*bar.swing);
    V x=p.x,y=p.y,z=p.z;
    b.cup(p,.0191f);
    // The circular bass is carried on the player's left shoulder. Its
    // upper bow passes behind his collar and the lower bow in front of
    // the apron. The neck then turns up and back into the flaring bell.
    k.tube({{p(.143f,-.322f,.185f),.0201f},{p(.223f,-.313f,.162f),.0211f},
           {p(.277f,-.250f,.084f),.0224f},{p(.298f,-.183f,-.076f),.0237f},
           {p(.291f,-.140f,-.235f),.0258f},{p(.21f,-.063f,-.342f),.0267f},
           {p(.054f,-.033f,-.376f),.027f},{p(-.130f,-.064f,-.351f),.0281f},
           {p(-.278f,-.176f,-.256f),.0296f},{p(-.345f,-.331f,-.098f),.0311f},
           {p(-.335f,-.481f,.024f),.0324f},{p(-.236f,-.596f,.119f),.0339f},
           {p(-.053f,-.652f,.175f),.0344f},{p(.147f,-.625f,.172f),.0359f},
           {p(.281f,-.530f,.158f),.0368f},{p(.349f,-.373f,.103f),.0373f},
           {p(.345f,-.212f,-.042f),.0384f},{p(.276f,-.084f,-.163f),.0395f},
           {p(.143f,-.026f,-.266f),.0409f},{p(-.025f,.004f,-.287f),.0425f},
           {p(-.183f,.061f,-.251f),.0436f},{p(-.238f,.187f,-.194f),.0461f},
           {p(-.226f,.298f,-.098f),.0482f},{p(-.217f,.329f,-.041f),.0505f}},
            z,b.gold,22,4,.0024f,.034f);
    V bend=p(-.218f,.319f,-.063f),dir=unit(z*.894f+y*.368f+x*.124f);
    b.flare(bend,dir,x,.399f,.0504f,.312f);
    b.collar(bend+dir*.034f,dir,.0571f,.018f,b.rim);
    for(int j=0;j<4;j++){
        float a=tau*j/4;V axis=flat(x,dir),up=unit(cross(axis,dir));
        V n=axis*cosf(a)+up*sinf(a);
        b.collar(bend+dir*.034f+n*.061f,n,.008f,.012f,b.silver);
    }
    // Leadpipe, overlapping tuning slides and the silver piston cages.
    k.tube({{p(0,0,.040f),.0087f},{p(-.012f,-.006f,.099f),.0091f},
            {p(-.076f,-.019f,.150f),.0093f},{p(-.165f,-.053f,.172f),.0096f},
            {p(-.190f,-.083f,.175f),.0102f},{p(-.187f,-.127f,.171f),.0105f},
            {p(-.148f,-.155f,.163f),.0113f},{p(-.070f,-.153f,.159f),.0119f}},
            z,b.gold,12,3,.001f,.021f);
    V buttons[3];
    for(int j=0;j<3;j++){
        float a=-.074f+.047f*j;
        buttons[j]=b.piston(p(a,-.186f,.161f),y,.068f,.0184f,bar.valve((j+1)%3));
        float bottom=.446f-.049f*j,d=.218f-.031f*j;
        k.tube({{p(a-.003f,-.216f,.154f),.0121f},
                {p(a-.019f,-.252f,d),.0128f},{p(a-.019f,-bottom+.033f,d),.013f},
                {p(a-.008f,-bottom+.010f,d),.0131f},{p(a+.017f,-bottom,d),.0131f},
                {p(a+.040f,-bottom+.013f,d),.0137f},{p(a+.046f,-bottom+.033f,d),.014f},
                {p(a+.046f,-.251f,d),.0141f},{p(a+.019f,-.185f,.154f),.0143f}},
              z,b.rim,13,3,.001f,.038f);
        b.collar(p(a-.020f,-.268f,d),y,.0153f,.016f,b.silver);
        b.collar(p(a+.046f,-.282f,d),y,.0166f,.015f,b.silver);
    }
    k.tube({{p(.026f,-.172f,.16f),.0154f},{p(.107f,-.183f,.16f),.0161f},
        {p(.154f,-.229f,.16f),.0165f},{p(.161f,-.403f,.157f),.0171f},
        {p(.139f,-.477f,.162f),.0178f},{p(.078f,-.504f,.164f),.0182f},
        {p(-.080f,-.506f,.15f),.0187f},{p(-.164f,-.472f,.147f),.0192f},
        {p(-.182f,-.403f,.140f),.0196f},{p(-.172f,-.287f,.139f),.0199f},
        {p(-.119f,-.258f,.138f),.0203f},{p(.009f,-.261f,.134f),.0203f},
        {p(.116f,-.272f,.131f),.0204f},{p(.146f,-.325f,.185f),.0209f}},
        z,b.gold,15,3,.003f,.031f);
    b.pipe(p(-.245f,-.570f,.104f),p(-.136f,-.477f,.150f),.0081f,b.silver);
    b.pipe(p(.133f,-.478f,.162f),p(.252f,-.543f,.149f),.0081f,b.silver);
    b.pipe(p(-.334f,-.368f,-.065f),p(-.170f,-.364f,.145f),.0076f,b.silver);
    b.collar(p(.162f,-.407f,.158f),y,.020f,.027f,b.silver);
    keyboardHand(-1,p(-.102f,-.080f,.227f),z,-y,x,buttons);
    grip(1,p(.162f,-.347f,.163f),y,x+z*.74f,.0241f);
}
} // namespace staff
