#pragma once
#include "polisher_signal.h"
#include "choreography.h"
// From the original Hôtel Sole beacon. It now swings about two side
// trunnions on top of the existing geared turntable. The extension of
// the little saddle gives the rolled edge of the hood room to nod.
namespace officina {
inline void searchlight(const Jig& j,const lamplight::Gesture& g,lamplight::Parts& joins) {
    const Pose& pose=g.p;
    V base={-.045f,.3567f,.035f};const int n=j.lod(24,44,76);
    V N={sin(pose.turret),0,cos(pose.turret)},X={cos(pose.turret),0,-sin(pose.turret)};
    float b=pose.light;
    Mat darkGlass=signalGlass(0x3D1809,0xE95908,b,.93f);
    Mat band=signalGlass(0x6D2D0A,0xFF760D,b,1.26f);
    Mat honey=signalGlass(0x963A0F,0xFF9923,b,1.74f,.133f);
    j.spin(base,U,{
        {-.0025f,.099f,soot},{-.0003f,.100f,black},{.0026f,.0998f,graphite},
        {.0041f,.096f,zinc},{.0043f,.094f,chrome},{.0057f,.0925f,nickel},
        {.0061f,.0847f,satin},{.006f,.0805f,iron},
        {.0088f,.0794f,iron},{.0107f,.0803f,nickel},{.0118f,.0815f,brass},
        {.0155f,.0809f,bronze},{.0162f,.0786f,iron},
        {.0181f,.0762f,iron},{.019f,.076f,nickel},{.022f,.0753f,chrome},
        {.0246f,.0719f,zinc},{.026f,.062f,iron},{.026f,.0f,iron}
    },n);
    // A fixed indexed spindle, with quarter-turn slotted fasteners and a
    // captive phosphor-bronze straight-cut ring gear under the moving lens.
    for(int i=0;i<7;i++) {
        V q=wave(R,F,i*tau/7.f+.18f);
        j.screw(base+q*.0892f+U*.0064f,U,.00365f,1.33f*i,zinc,false);
    }
    joins.socket=int(j.s.faces.size());
    if(j.quality){
        for(int i=0;i<56;i++){
            V r=wave(X,N,i*tau/56);
            j.orient(base+r*.0811f+U*.0137f,r*.00145f,cross(r,U)*.0021f,U*.00175f,i%8==0?brass:bronze);
        }
    }
    // A directional spun-metal marine binnacle, with a cast hood, a
    // concentric Fresnel optic and a short luminous tell-tale slot aft.
    const float incline=g.tilt;
    const float rise=g.rise();
    V pivot=base+U*rise+N*g.advance();
    // A nested jack behind the trunnions. The dark oil wipers stay on
    // the brass socket when the narrow nickel piston springs up through it.
    int rings=j.lod(18,34,53);
    j.spin(base,U,{
        {.0221f,.0425f,petrol},{.0264f,.0424f,iron},{.0271f,.0421f,nickel},
        {.0286f,.0408f,brass},{.0291f,.0394f,bronze},{.0301f,.0389f,bronze},
        {.0318f,.0388f,brass},{.0321f,.0367f,satin},{.0331f,.0366f,graphite},
        {.0336f,.0342f,black},{.033f,.0327f,iron}
    },rings);
    float lower=.0385f+(rise-.068f)*.292f;
    j.rod(base+U*.018f,base+U*lower,.0329f,petrol,rings);
    j.spin(base+U*lower,U,{
        {-.0091f,.0331f,iron},{-.0088f,.0335f,brass},{-.0071f,.0335f,bronze},
        {-.0067f,.0334f,chrome},{-.0058f,.033f,petrol},{-.0036f,.033f,petrol},
        {-.0027f,.0335f,brass},{-.0021f,.034f,nickel},{.0001f,.0335f,satin},
        {.0008f,.0324f,iron},{.0015f,.0289f,graphite},{.0011f,.0273f,black}
    },rings);
    j.rod(base+U*(lower-.012f),base+U*(rise-.0261f),.0277f,satin,rings);
    if(rise>.088f){
        for(int i=0;i<5;i++){
            float f=rise-.0294f-i*.0039f;
            if(f<lower-.004f)break;
            j.rod(base+U*f,base+U*(f+.00063f),.0278f,i%2?iron:chrome,rings);
        }
    }
    joins.arm=int(j.s.faces.size());
    for(float sign:{-1.f,1.f}){
        V side=X*sign;
        V a=pivot+side*.0608f;
        V foot=base+U*.021f+side*.0581f+N*.015f;
        V axis=norm(a-foot);
        V end=foot+axis*.033f,cap=a-axis*.013f;
        j.bar(foot,end,.022f,.00675f,side,bronze);
        j.bar(end-axis*.006f,end+axis*.00021f,.0238f,.0076f,side,nickel);
        j.bar(end-axis*.004f,end-axis*.0012f,.0239f,.00783f,side,brass);
        j.bar(end-axis*.002f,cap+axis*.003f,.0161f,.0058f,side,satin);
        j.bar(cap-axis*.0027f,a,.0216f,.007f,side,bronze);
        j.bar(cap-axis*.0026f,cap-axis*.0013f,.0223f,.0073f,side,brass);
        if(j.quality){
            V cap=foot+axis*.0112f;
            j.screw(cap+side*.00346f,side,.00534f,sign*.788f,brass,true);
            j.bar(foot+axis*.0172f+side*.0035f,foot+axis*.0245f+side*.0035f,.0029f,.00031f,side,iron);
        }
        j.rod(a-side*.006f,a+side*.0053f,.0112f,nickel,18);
        j.screw(a+side*.0054f,side,.0081f,sign*1.179f,brass,true);
    }
    V axial=N*cos(incline)-U*sin(incline),top=U*cos(incline)+N*sin(incline);
    joins.optics=int(j.s.faces.size());
    Jig head(j,pivot,X,top,axial);
    head.spin({},F,{
        {-.077f,.0f,iron},{-.076f,.016f,iron},{-.073f,.027f,iron},
        {-.069f,.0375f,petrol},{-.062f,.045f,petrol},{-.053f,.050f,petrol},
        {-.043f,.053f,petrol},{-.033f,.055f,petrol},
        {-.030f,.0555f,zinc},{-.026f,.056f,chrome},{-.023f,.056f,chrome},
        {-.021f,.0557f,iron},{-.020f,.0556f,darkGlass},
        {-.016f,.0555f,band},{-.014f,.0557f,honey},
        {-.010f,.0558f,band},{-.009f,.056f,darkGlass},
        {-.008f,.0561f,iron},{-.007f,.0566f,nickel},{-.006f,.0564f,chrome},
        {-.003f,.0568f,bone},{.020f,.0582f,bone},{.040f,.0593f,bone},
        {.049f,.0597f,bone},{.051f,.059f,iron},
        {.0525f,.060f,satin},{.0545f,.0612f,nickel},{.0585f,.0617f,chrome},
        {.062f,.0611f,nickel},{.064f,.0605f,satin},{.0655f,.059f,nickel},
        {.0665f,.057f,chrome},{.067f,.0552f,nickel},
        {.0665f,.0528f,zinc},{.065f,.0513f,iron},
        {.065f,.0502f,black},{.0652f,.049f,darkGlass}
    },n);
    fresnel(head,b);
    signalWear(head);
    joins.wire=int(j.s.faces.size());
    flex(j,pivot+X*.0481f-top*.010f-axial*.046f,
         norm(X*.93f-top*.16f-axial*.31f));
    joins.visor=int(j.s.faces.size());
    // The shade is deliberately cut high enough to show the curved lens
    // in a three-quarter view. Folded and rolled at the cut front edge.
    V a,c,lip[74];int steps=j.lod(12,28,48);
    for(int i=0;i<=steps;i++){
        float q=(i/(float)steps-.5f)*2.80f;
        V r=wave(U,R,q);
        float depth=.060f+.034f*powf(max(.0f,cos(q)),1.20f);
        V v=r*.0625f+F*.054f,w=r*(.0629f+.004f*(depth-.060f)/.034f)+F*depth;
        if(i)head.quad(a,c,w,v,nickel);
        lip[i]=w;a=v;c=w;
    }
    head.cable(lip,steps+1,.0013f,chrome,j.lod(4,6,8));
    for(int h:{-1,1}){
        head.screw({h*.058f,.000f,.031f},R*h,.0048f,h*.69f,nickel,true);
        head.screw({h*.054f,-.024f,.057f},norm(V(h,-.43,0)),.00265f,.17f,nickel,false);
    }
    if(j.quality) {
        // Fan of short seams sunk into the tail of the glass collar and
        // a finely beaded inner lens ring whose edges catch the key light.
        for(int i=0;i<34;i++){
            V q=wave(R,U,i*tau/34.f);
            head.orient(q*.0555f-F*.0148f,q*.00056f,cross(q,F)*.00063f,F*.004f,i%3?band:honey);
        }
        for(int i=0;i<54;i++){
            V q=wave(R,U,i*tau/54.f);
            head.orient(q*.0462f+F*.068f,q*.00135f,cross(q,F)*.00083f,F*.00032f,i%3?band:honey);
        }
    }
}
} // namespace officina
