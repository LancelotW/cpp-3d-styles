#pragma once
#include "polisher_body.h"
namespace officina {
// The upper die is separate from the rubber-mounted pressed steel deck.
// Back and front have unlike draw depths. The top is locally flat where
// the service hatch and polished brass drive spindle are secured.
constexpr float upperDegree=3.52f;
constexpr Mold die[]={
    {.189f,.247f,-.283f,.212f,wine},
    {.192f,.254f,-.290f,.221f,wine},
    {.197f,.259f,-.298f,.227f,ox},
    {.205f,.262f,-.302f,.229f,ox},
    {.218f,.2622f,-.3024f,.228f,ox},
    {.267f,.2586f,-.298f,.220f,ox},
    {.290f,.254f,-.293f,.211f,ox},
    {.310f,.248f,-.287f,.200f,ox},
    {.326f,.240f,-.279f,.187f,ox},
    {.338f,.2305f,-.271f,.173f,ox},
    {.3465f,.219f,-.261f,.160f,ox},
    {.3525f,.204f,-.248f,.145f,ox},
    {.3558f,.187f,-.229f,.132f,ox},
    {.3567f,.165f,-.214f,.117f,ox},
    {.3569f,.136f,-.194f,.101f,ox}
};
inline Mold shellAt(float h) {
    int i=1;while(i<14&&h>die[i].y)i++;
    auto& a=die[i-1];auto& b=die[i];float k=(h-a.y)/(b.y-a.y);
    return {h,a.rx+k*(b.rx-a.rx),a.tail+k*(b.tail-a.tail),a.nose+k*(b.nose-a.nose),b.m};
}
inline V frontAt(float x,float y,float offset=0) {
    Mold a=shellAt(y);return {x,y,(a.nose+a.tail)*.5f+(a.nose-a.tail)*.5f*Jig::edge(x/a.rx,upperDegree)+offset};
}
inline V sideAt(int side,float z,float y,float offset=0) {
    Mold a=shellAt(y);float q=(2*z-a.nose-a.tail)/(a.nose-a.tail);
    return {side*(a.rx*Jig::edge(q,upperDegree)+offset),y,z};
}
inline V backAt(float x,float y,float offset=0) {
    Mold a=shellAt(y);return {x,y,(a.nose+a.tail)*.5f-(a.nose-a.tail)*.5f*Jig::edge(x/a.rx,upperDegree)-offset};
}

inline void chassis(const Jig& j) {
    int N=j.lod(36,64,104);
    j.stamp({
        {.046f,.198f,-.262f,.178f,soot},{.053f,.230f,-.284f,.190f,soot},
        {.105f,.242f,-.309f,.207f,iron},{.143f,.240f,-.304f,.218f,iron}
    },3.5f,N);
    j.stamp({
        {.092f,.270f,-.307f,.256f,iron},
        {.096f,.280f,-.319f,.262f,satin},
        {.103f,.292f,-.325f,.271f,zinc},
        {.108f,.296f,-.328f,.274f,nickel},
        {.113f,.296f,-.328f,.274f,nickel},
        {.116f,.298f,-.331f,.277f,soot},
        {.120f,.302f,-.335f,.281f,graphite},
        {.131f,.302f,-.335f,.281f,black},
        {.134f,.299f,-.332f,.278f,black},
        {.135f,.296f,-.329f,.275f,iron},
        {.137f,.298f,-.331f,.277f,nickel},
        {.141f,.298f,-.331f,.277f,chrome},
        {.144f,.294f,-.326f,.272f,chrome},
        {.147f,.286f,-.318f,.264f,zinc}
    },3.83f,N);
    // A deep old-ivory cast motor cradle with a returned edge and a thin
    // shadow gap beneath the red hot-dip hood.
    j.stamp({
        {.141f,.277f,-.309f,.256f,iron},
        {.146f,.287f,-.317f,.265f,bone},
        {.152f,.288f,-.318f,.266f,cream},
        {.167f,.286f,-.316f,.261f,bone},
        {.179f,.282f,-.312f,.253f,bone},
        {.188f,.275f,-.306f,.240f,bone},
        {.191f,.268f,-.300f,.232f,bone},
        {.193f,.257f,-.292f,.220f,bone},
        {.194f,.248f,-.286f,.216f,iron}
    },3.68f,N);
    j.stamp({
        {.190f,.2653f,-.3003f,.230f,iron},{.194f,.2658f,-.3015f,.2306f,soot},
        {.1955f,.2659f,-.3025f,.2316f,zinc},{.198f,.2657f,-.3025f,.2316f,nickel},
        {.200f,.2615f,-.2995f,.229f,chrome}
    },upperDegree,N,false);
    j.stamp({die[0],die[1],die[2],die[3],die[4],die[5],die[6],die[7],
        die[8],die[9],die[10],die[11],die[12],die[13],die[14]},upperDegree,N);
    // Fine brass piping worked into the rubber belt around the plinth.
    if(j.quality)j.stamp({
        {.119f,.3017f,-.3347f,.2807f,black},{.1208f,.3024f,-.3354f,.2814f,graphite},
        {.1221f,.3028f,-.3358f,.2818f,graphite},{.1227f,.3022f,-.3352f,.2812f,soot}
    },3.83f,N,false);
    for(int side:{-1,1}) {
        // Constant-pressure suitcase latch, hook and pivot mounted at the
        // edge of the split casting. Pressed flat, with two round ears.
        V a=sideAt(side,.096f,.213f,.003f);
        V b={side*.279f,.170f,.100f};
        V n=norm(V(side,.015,.23));
        j.bar(a,b,.031f,.005f,n,iron);
        j.bar(a+n*.002f,b+n*.006f,.025f,.006f,n,satin);
        j.rod(a-F*.017f+n*.004f,a+F*.017f+n*.004f,.0041f,chrome,j.lod(6,8,11));
        j.bar(a+(b-a)*.27f+n*.007f,b+n*.011f,.016f,.004f,n,nickel);
        j.rod(b-F*.012f+n*.009f,b+F*.012f+n*.009f,.0031f,zinc,8);
        if(j.quality)j.screw(a+n*.004f+U*.008f,n,.0038f,.8f);
    }
}
inline void radiator(const Jig& j) {
    // Seven individually drawn, rear-facing cooling slots per side, each
    // cut on the curved metal and shaded by a swaged cherry-coloured lip.
    for(int side:{-1,1}){
        for(int k=0;k<7;k++){
            float z=-.177f+k*.0235f,y=.227f,h=.043f+.016f*sinf((k+1)*pi/9);
            int m=j.lod(2,4,7);
            V a,b;
            std::array<V,10> edge;
            for(int i=0;i<=m;i++){
                float u=(float)i/m,h0=y+h*u,zz=z+.017f*u;
                float w=.0057f*(.56f+.44f*std::sin(pi*u));
                V c=sideAt(side,zz-w,h0,.0026f),d=sideAt(side,zz+w,h0,.0025f);
                if(i)j.quad(a,c,d,b,soot);
                a=c;b=d;
                edge[i]=sideAt(side,zz+w+.0016f,h0,.0032f+.0024f*std::sin(pi*u));
            }
            j.cable(edge.data(),m+1,.0037f,garnet,j.lod(4,6,8));
            if(j.quality==2) {
                for(int i=0;i<=m;i++)edge[i].x+=.00335f*side;
                j.cable(edge.data(),m+1,.00046f,Mat(0xCE5E45,.29,.39,0,ENAMEL),4);
            }
        }
        // A single shallow cast ridge on the forward shoulder.
        std::array<V,15> ridge;
        for(int i=0;i<=14;i++) {
            float t=i/14.f; ridge[i]=sideAt(side,-.000f+.158f*t,.239f+.031f*t,.0014f);
        }
        j.cable(ridge.data(),15,.0032f,nickel,j.lod(4,6,9),.28f);
        if(j.quality) {
            for(auto& a:ridge)a.y-=.011f;
            for(int i=0;i<=14;i++)ridge[i]=sideAt(side,ridge[i].z,ridge[i].y,.0015f);
            j.cable(ridge.data(),15,.0016f,brass,5,.45f);
        }
        for(float f:{-.200f,.15f}) {
            V p=sideAt(side,f,.2136f,.001f);
            j.screw(p,norm(V(side,.03f,f*2.7f)),.0049f,f*13.f,zinc);
        }
    }
}
inline void wingedEmblem(const Jig& j) {
    // No words on the machine. A kiln-fired oval flanked by die-cast wings.
    for(int side:{-1,1}){
        for(int k=0;k<3;k++){
            float x0=.022f,x1=.141f-k*.022f;
            int n=j.lod(5,9,15);
            V a,b,pa;
            for(int i=0;i<=n;i++){
                float q=i/(float)n,x=side*(x0+(x1-x0)*q);
                float y=.268f-.0116f*k+.021f*q+.003f*q*q;
                float w=.00415f*(1-.80f*q);
                V c=frontAt(x,y-w,.0038f),d=frontAt(x,y+w,.0038f),e=frontAt(x,y,.0068f);
                if(i){j.quad(a,c,e,pa,satin);j.quad(pa,e,d,b,nickel);}
                a=c;b=d;pa=e;
            }
        }
    }
    V p=frontAt(0,.257f,.002f),n=norm(V(0,.19,1));
    j.spin(p,n,{{-.002f,.027f,iron},{.001f,.0308f,iron},{.003f,.0314f,zinc},{.005f,.0308f,chrome},
        {.006f,.0286f,chrome},{.0063f,.0265f,brass},{.006f,.0252f,bronze},
        {.0076f,.0246f,petrol},{.0085f,.017f,petrol},{.0091f,.0f,petrol}},j.lod(17,26,43));
    // Repeated inverted V in nickelled brass, like an architect's monogram.
    V c=p+n*.010f,v=norm(V(0,1,-.19));
    for(int sign:{-1,1}){
        j.bar(c+R*(sign*.014f)-v*.01f,c+v*.013f,.0033f,.0018f,n,brass);
        j.bar(c+R*(sign*.0066f)-v*.01f,c+v*.001f,.0028f,.0017f,n,nickel);
    }
    // Narrow air intake, curved with the front casting. Its slot sits in
    // shadow and exposes only the bent-over tips of its separations.
    for(int i=0;i<26;i++) {
        float x=(i-13)*.011f,b=x+.011f;
        V p1=frontAt(x,.2134f,.0018f),p2=frontAt(x,.2214f,.0018f);
        V p3=frontAt(b,.2214f,.0018f),p4=frontAt(b,.2134f,.0018f);
        j.quad(p1,p2,p3,p4,iron);
        if(j.quality||i%2==0)j.bar(p1+F*.0007f,p2+F*.0007f,.002f,.001f,F,zinc);
    }
}
inline void handle(const Jig& j) {
    const int sides=j.lod(8,12,18);
    for(int side:{-1,1}){
        V h=backAt(.165f*side,.267f,.002f),f=norm(V(side*.37f,.13f,-1));
        j.rod(h-f*.006f,h+f*.004f,.020f,iron,sides);
        j.rod(h+f*.002f,h+f*.011f,.017f,nickel,sides);
        j.wire({h+f*.003f,{side*.178f,.270f,-.303f},{side*.18f,.276f,-.313f},
            {side*.18f,.301f,-.33f},{side*.179f,.321f,-.342f},
            {side*.177f,.328f,-.346f},{side*.170f,.334f,-.349f},
            {side*.159f,.337f,-.350f},{side*.130f,.337f,-.350f}},
            .0097f,nickel,sides);
        j.rod({side*.126f,.337f,-.350f},{side*.141f,.337f,-.350f},.0148f,chrome,sides);
        j.rod({side*.121f,.337f,-.350f},{side*.126f,.337f,-.350f},.0134f,bronze,sides);
    }
    j.spin({0,.337f,-.350f},R,{{-.123f,.010f,iron},{-.122f,.0148f,tobacco},
        {-.115f,.0168f,tobacco},{-.094f,.0169f,tobacco},{-.071f,.0152f,tobacco},
        {.071f,.0152f,tobacco},{.094f,.0169f,tobacco},{.115f,.0168f,tobacco},
        {.122f,.0148f,tobacco},{.123f,.010f,iron}},sides);
    if(j.quality) {
        for(int i=-7;i<=7;i++) {
            float v=i*.0094f;
            j.rod({v,.337f,-.350f},{v+.0014f,.337f,-.350f},.0156f,Mat(0x43271A,.394,.14,0,LEATHER),sides);
        }
    }
    // Framed motor screen and removable rear grating.
    for(int i=0;i<18;i++){
        float a=(i-9)*.013f,b=a+.013f;
        j.quad(backAt(a,.214f,.0028f),backAt(b,.214f,.0028f),backAt(b,.278f,.0028f),backAt(a,.278f,.0028f),soot);
        if(j.quality)j.bar(backAt(a,.214f,.0035f),backAt(a,.278f,.0035f),.0022f,.0031f,-F,iron);
    }
    for(int i=0;i<6;++i) {
        V row[13]; for(int k=0;k<=12;k++)row[k]=backAt(.0197f*(k-6),.213f+i*.0131f,.0065f);
        j.cable(row,13,(i==0||i==5)?.0031f:.00235f,i==0||i==5?nickel:zinc,j.lod(4,5,7));
    }
    for(int i:{-1,1}) {
        V p=backAt(.12f*i,.213f,.004f),q=backAt(.12f*i,.279f,.004f);
        j.rod(p,q,.0031f,nickel,7);
        j.screw(backAt(.132f*i,.244f,.002f),norm(V(.15*i,.1,-1)),.005f,.96f*i);
    }
}
inline void service(const Jig& j) {
    V c={-.151f,.3551f,-.146f};
    j.spin(c,U,{{-.004f,.038f,soot},{.001f,.038f,iron},{.0024f,.0368f,chrome},
        {.004f,.0351f,nickel},{.004f,.030f,nickel},{.0037f,.029f,black},
        {.004f,.0268f,petrol},{.005f,.0f,petrol}},j.lod(14,24,34));
    for(int k=0;k<14;k++){
        float a=k*.326f-2.12f;
        V r=wave(F,R,a);
        j.bar(c+r*.022f+U*.0051f,c+r*(k%3?.0196f:.0162f)+U*.0051f,.0014f,.0014f,U,bone);
    }
    j.bar(c+U*.006f-R*.005f,c+U*.006f+R*.016f-F*.006f,.0021f,.0013f,U,garnet);
    j.rod(c+U*.005f,c+U*.0074f,.0043f,brass,10);
    for(int k=0;k<2;k++){
        V stud={-.083f,.357f,-.146f+.035f*k};
        j.rod(stud-U*.0013f,stud+U*.0035f,.0115f,bronze,12);
        j.rod(stud+U*.0035f,stud+U*.0075f,.008f,nickel,10);
        j.rod(stud+U*.006f,stud+U*.022f-F*.006f,.0027f,zinc,9);
        j.rod(stud+U*.017f-F*.0045f,stud+U*.026f-F*.008f,.0046f,black,10);
    }
}
} // namespace officina
