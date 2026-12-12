#pragma once
#include "polisher_wear.h"
namespace officina {
inline Mat signalGlass(int dark,int bright,float light,float glow,float rough=.192f,float metal=.064f){
    auto channel=[&](int q){int d=(dark>>q)&255,b=(bright>>q)&255;return (int)(d+(b-d)*light+.5f);};
    return Mat((channel(16)<<16)|(channel(8)<<8)|channel(0),rough,metal,glow*light,COLOURGLASS);
}
// Moulded amber optic. The grooves are triangular prisms of unequal pitch.
// On each groove a set of finer radial flutes refracts and divides the hot
// filament. Their radiance is integrated into the material of the facets.
inline void fresnel(const Jig& head,float on) {
    struct Cut {float z,r,depth;};
    static constexpr Cut lens[]={
        {.0652f,.0490f,.27f},{.0675f,.0481f,.61f},{.0683f,.0472f,.98f},
        {.0676f,.0457f,.22f},{.0704f,.0445f,.60f},{.0717f,.0413f,.92f},
        {.0710f,.0401f,.19f},{.0731f,.0389f,.63f},{.0744f,.0359f,.90f},
        {.0736f,.0346f,.28f},{.0755f,.0329f,.67f},{.0764f,.0292f,.93f},
        {.0757f,.0277f,.33f},{.0773f,.0264f,.65f},{.0781f,.0232f,.94f},
        {.0775f,.0217f,.34f},{.0790f,.0205f,.73f},{.0794f,.0164f,.97f},
        {.0788f,.0152f,.40f},{.0803f,.0141f,.81f},{.0811f,.010f,.94f},
        {.0816f,.005f,1.f},{.0818f,.000f,1.f}
    };
    int n=head.lod(28,64,136);
    auto point=[&](int i,int k){
        int j=i%n;float a=tau*j/n;
        const auto& d=lens[k];
        float h=(j%2?.00026f:-.00016f)*std::min(1.f,d.r/.014f);
        return V(d.r*cos(a),d.r*sin(a),d.z+h);
    };
    for(int i=0;i<n;i++) {
        float ang=tau*(i+.5f)/n;
        float vane=.84f+.16f*rand64(5002+i/2);
        float reflector=.85f+.135f*cos(2*ang-.47f)+.084f*cos(5*ang+1.13f);
        V p=point(i,0),q=point(i+1,0);
        for(int k=1;k<(int)std::size(lens);k++) {
            V u=point(i,k),v=point(i+1,k);
            float r=(lens[k].r+lens[k-1].r)*.5f;
            float hot=std::exp(-r*r*1670.f),prism=lens[k].depth;
            float strength=(.41f+.64f*prism)*vane*reflector*
                (.95f+.054f*cos(9*ang+.25f*k)+.045f*rand64(i+2113*k));
            float filament=.14f*hot*(1+cos(ang*2-.3f));
            auto channel=[](float c){return std::clamp((int)(c+.5f),0,255);};
            auto rgb=[&](float a,float b,float c){return (channel(a)<<16)|(channel(b)<<8)|channel(c);};
            int off=rgb(65+91*strength+17*hot,23+40*strength+9*hot,9+13*strength);
            int lit=rgb(244+18*prism,77+52*prism+70*hot+64*filament,6+9*prism+35*hot);
            Mat m=signalGlass(off,lit,on,(.49f+1.51f*prism+2.05f*hot+filament)*strength,
                              .102f+.043f*(1-prism),.12f);
            if(lens[k].r<.00001f)head.tri(p,q,u,m);
            else head.quad(p,q,v,u,m);
            p=u;q=v;
        }
    }
}
// The braided flex draws through the porcelain gland at the far end of
// the saddle travel. Solve the free arc rather than stretching the wire.
inline void flex(const Jig& j,V port,V out) {
    V gland={.081f,.3568f,-.004f};
    j.spin(gland,U,{{-.002f,.0159f,black},{.0019f,.0158f,black},
        {.0022f,.0145f,zinc},{.0038f,.0145f,satin},{.0044f,.0129f,chrome},
        {.005f,.0106f,bone},{.010f,.0105f,bone},{.012f,.0092f,bone},
        {.0122f,.008f,bronze},{.0139f,.008f,brass},{.0175f,.0066f,iron},
        {.0176f,.0f,black}},j.lod(9,14,22));
    j.rod(port-out*.003f,port+out*.006f,.0123f,black,j.lod(8,14,20));
    j.rod(port+out*.004f,port+out*.011f,.0103f,brass,6);
    j.rod(port+out*.010f,port+out*.016f,.0074f,zinc,12);
    V a=port+out*.015f,d=gland+U*.0166f;
    auto point=[&](float u,float h){
        float v=1-u;
        V b=a+out*h+U*(.55f*h),c=d+U*(h*1.02f)-F*(.365f*h);
        return a*(v*v*v)+b*(3*v*v*u)+c*(3*v*u*u)+d*(u*u*u);
    };
    float payout=0;
    if(j.s.shot=="one"||j.s.shot=="dismay"||j.s.shot=="resign"){
        float u=std::clamp((length(a-d)-.081f)/.103f,0.f,1.f);
        payout=.074f*u*u*(3-2*u);
    }
    float lo=.001f,hi=.15f;
    for(int k=0;k<13;k++){
        float h=.5f*(lo+hi),l=0;V start=a;
        for(int i=1;i<=18;i++){
            V end=point(i/18.f,h);l+=length(end-start);start=end;
        }
        if(l<.136f+payout)lo=h;else hi=h;
    }
    int m=j.lod(10,17,26);
    V pts[28];for(int i=0;i<=m;i++)pts[i]=point(i/(float)m,lo);
    j.cable(pts,m+1,.00468f,Mat(0x1E221F,.46,.21,0,FABRIC),j.lod(6,9,13));
    if(j.quality) {
        V spiral[146];
        for(int side:{0,1}){
            int steps=j.lod(22,35,75);
            V normal=F;
            for(int i=0;i<=steps;i++){
                float k=i/(float)steps,v=side==0?.149f*k:1-.151f*k;
                V p=point(v,lo),t=norm(point(v+.0004f,lo)-point(v-.0004f,lo));
                V r=norm(cross(t,normal));normal=cross(r,t);
                spiral[i]=p+wave(normal,r,k*6.25f*tau)*(.0051f-.0003f*k);
            }
            j.cable(spiral,steps+1,.00082f,side==0?zinc:bronze,j.lod(3,4,6));
        }
    }
}
inline void indicator(const Jig& j,const Pose& pose) {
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
    auto &joins=j.s.joints;
    joins.socket=int(j.s.faces.size());
    if(j.quality){
        for(int i=0;i<56;i++){
            V r=wave(X,N,i*tau/56);
            j.orient(base+r*.0811f+U*.0137f,r*.00145f,cross(r,U)*.0021f,U*.00175f,i%8==0?brass:bronze);
        }
    }
    // A directional spun-metal marine binnacle, with a cast hood, a
    // concentric Fresnel optic and a short luminous tell-tale slot aft.
    float incline=pose.incline;
    V axial=N*cos(incline)-U*sin(incline),top=U*cos(incline)+N*sin(incline);
    const float rise=.068f+pose.jack;
    const V pivot=base+U*rise+N*(.025f+pose.overhang);
    if(j.s.shot=="one"||j.s.shot=="dismay"||j.s.shot=="resign"){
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
    }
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
