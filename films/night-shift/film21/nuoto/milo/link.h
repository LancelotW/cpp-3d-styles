#pragma once
#include "together.h"
namespace milo {
struct BoneTip {V a,b,c,tip,out;float radius;};
struct SmallHand {BoneTip digit[5];};
// All five metacarpal marks are in the child's hand, with the palm
// inward and the span increasing from index to little finger.
inline SmallHand knuckles(const Arm&a){
    SmallHand result{};
    const V F=a.dir,I=project(a.palm,F),T=safe(cross(F,I));
    auto P=[&](float x,float f,float y){return a.wrist+T*x+F*f+I*y;};
    constexpr float x[]={.0216f,.00749f,-.00704f,-.0209f};
    constexpr float starts[]={.0688f,.071f,.0684f,.0624f};
    constexpr float r[]={.00722f,.00761f,.00715f,.00628f};
    constexpr float l0[]={.02291f,.026f,.02426f,.01981f};
    constexpr float l1[]={.01639f,.01791f,.01674f,.01372f};
    constexpr float l2[]={.01471f,.01609f,.01544f,.01261f};
    // The index arches back into his father's thumb while the other
    // pads turn over the far edge of the palm. Each bends on its own.
    constexpr float angle1[]={-.147f,.106f,.097f,.047f};
    constexpr float angle2[]={.038f,.529f,.477f,.484f};
    constexpr float angle3[]={.523f,1.027f,1.134f,1.05f};
    constexpr float compliance[]={.137f,.294f,.205f,.154f};
    float firm=a.pressure;
    for(int i=0;i<4;i++){
        float fan=((1.5f-i)*.112f+.013f)*.33f;
        auto ray=[&](float flex){return safe(F*cosf(flex)+I*sinf(flex)+T*fan);};
        V start=P(x[i],starts[i],.00014f);
        float press=firm*compliance[i];
        V mid=start+ray(angle1[i]+.052f*press)*l0[i];
        V end=mid+ray(angle2[i]+.101f*press)*l1[i];
        V tip=end+ray(angle3[i]+.147f*press)*l2[i];
        result.digit[i]={start,mid,end,tip,project(-I+F*1.34f,safe(tip-end)),r[i]};
    }
    V a0=P(.0092f,.0164f,.0069f),a1=P(.0266f,.0231f,.0116f);
    V a2=P(.0437f,.0255f,.0183f);
    V a3=P(.0568f-.0011f*firm,.03856f+.00043f*firm,.0273f);
    result.digit[4]={a0,a1,a2,a3,project(T-I*.45f,safe(a3-a2)),.0098f};
    return result;
}
} // namespace milo
