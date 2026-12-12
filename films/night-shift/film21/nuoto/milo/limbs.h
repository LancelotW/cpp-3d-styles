#pragma once
#include "wrist.h"

namespace milo {
// Two hinges, one continuous carving. The cross-sections either side
// of the joint share the bend so a folded knee or a bent elbow never
// looks like two sticks pushed into a ball.
struct Chain {
    V top,middle,end,A,B;
    V axis,turnIn,across0;
    float side,k,upper,lower,theta,radius,trim,twist;
    Chain(V top,V middle,V end,V guide,V distal,float side,float k):
        top(top),middle(middle),end(end),A(safe(middle-top)),B(safe(end-middle)),side(side),k(k){
        upper=len(middle-top);lower=len(end-middle);
        across0=project(guide,A);
        axis=safe(cross(A,B),across0);
        turnIn=cross(axis,A);
        float cs=std::clamp(dot(A,B),-.999995f,1.f);
        theta=acosf(cs);
        // Form the bend with one rolling centre line. Parallel-transport
        // every section around it. A short overlap of two intersecting
        // cylinders leaves a sharp, black V at the inside of the elbow.
        float slope=tanf(.5f*theta);
        radius=k*(upper/k>.272f?.0662f:.0418f);
        trim=min(radius*slope,.413f*min(upper,lower));
        if(slope>.0001f)radius=trim/slope;
        V neutral=rot(across0,axis,theta/rad);
        V actual=project(distal,B);
        if(dot(neutral,actual)<0)actual=-actual;
        twist=atan2f(dot(cross(neutral,actual),B),dot(neutral,actual))/rad;
    }
    Hoop crossSection(float v,float width,float depth,float z=0,float x=0)const{
        float dist=(v-1)*(v<=1?upper:lower);
        float arcTurn=dist<0?0:theta;
        V centre=middle+(v<1?A:B)*dist;
        if(trim>.00001f&&abs(dist)<trim){
            arcTurn=theta*(.5f+.5f*dist/trim);
            centre=middle-A*trim+turnIn*radius-rot(turnIn,axis,arcTurn/rad)*radius;
        }
        V d=rot(A,axis,arcTurn/rad);
        V a=rot(rot(across0,axis,arcTurn/rad),d,twist*step(.754f,1.974f,v));
        V f=cross(a,d);
        centre+=a*(x*side*k)+f*(z*k);
        return {centre,a*(k*width),f*(k*depth)};
    }
};
inline void Maker::arm(int i)const{
    float s=side(i);const auto&g=limb;const Arm&a=p.arm[i];
    V segment=unit(a.elbow-a.root);
    V guide=p.chest.r;
    const V rest=-p.chest.u;
    // Carry the deltoid around the shoulder socket as the arm opens.
    if(dot(segment,rest)>-.82f)
        guide-=(rest+segment)*(dot(guide,segment)/(1+dot(rest,segment)));
    PalmSkin palmForm(*this,i);
    Carpus carpus(palmForm);
    V across=carpus.grain;
    float physique=who==2?.875f:who==1?.868f:.934f;
    Chain arm(a.root,a.elbow,a.wrist,guide,across,s,k*physique);
    auto ring=[&](float u,float r,float d,float z=0,float x=0){return arm.crossSection(u,r,d,z,x);};
    Hoop h[]={
        ring(-.166f,.00004f,.00004f,-.002f,-.006f),
        ring(-.132f,.023f,.027f,-.001f,-.004f),
        ring(-.069f,.0357f,.0381f,-.001f,-.002f),
        ring(.023f,.0403f,.0434f,0,-.001f),
        ring(.142f,.0405f,.0421f,.001f,.0011f),
        ring(.247f,.0369f,.0383f,.0006f,.0017f),
        ring(.371f,.0347f,.0371f,.0011f,.0007f),
        ring(.534f,.0334f,.0367f,.0017f,-.0011f),
        ring(.679f,.0311f,.0337f,.0002f,-.001f),
        ring(.821f,.0291f,.0302f,-.0014f,-.0004f),
        ring(.912f,.0283f,.0279f,-.0025f,0),
        ring(.976f,.0302f,.0286f,-.0027f,0),
        ring(1.032f,.0304f,.0296f,-.0027f,.001f),
        ring(1.091f,.0298f,.0296f,-.0015f,.001f),
        ring(1.186f,.0302f,.0317f,.001f,.0018f),
        ring(1.294f,.0303f,.0328f,.0021f,.001f),
        ring(1.435f,.0289f,.0303f,.0012f,-.0003f),
        ring(1.596f,.0251f,.0261f,.0004f,-.00072f),
        ring(1.773f,.0211f,.0217f,0,-.00025f)
    };
    // Let the deltoid begin underneath the clavicle, not at the pole
    // of a ball. The first cross sections travel out over the point of
    // the shoulder and join the upper arm over the next six centimetres.
    V out=p.chest.r*s,peak=p.chest.u,forward=p.chest.f;
    float raise=step(-.797f,.711f,dot(peak,segment));
    float ahead=dot(forward,segment);
    float acrossBody=step(.042f,-.516f,dot(out,segment))*step(.34f,.765f,ahead);
    V path=safe(out*(.753f-.118f*raise)+segment*.393f-peak*(.128f+.114f*raise)+forward*(.21f*acrossBody));
    V swivel=safe(cross(segment,path),arm.across0);
    float angle=acosf(std::clamp(dot(path,segment),-1.f,1.f))/rad;
    V bury=a.root-out*(k*(.035f-.003f*raise))+peak*(k*(.013f+.009f*raise));
    h[0].p=bury-forward*(.0049f*k);
    h[1].p=a.root-out*(.0219f*k)-segment*(.0141f*k)+peak*(.0061f*k)-forward*(.003f*k);
    h[2].p=a.root-out*(.0094f*k)-segment*(.0108f*k)+peak*(.003f*k)-forward*(.0015f*k);
    h[3].p+=(-out*.0021f+peak*.00184f-forward*.0011f)*k;
    float tilt[]={1.f,.769f,.394f,.085f};
    for(int j=0;j<4;j++){
        float q=angle*tilt[j];
        h[j].w=rot(h[j].w,swivel,q);
        h[j].d=rot(h[j].d,swivel,q);
    }
    h[1].w*=1.31f;h[1].d*=1.24f;
    h[2].w*=1.109f;h[2].d*=1.098f;
    h[3].w*=1.017f;h[3].d*=1.041f;
    float flex=step(.081f,1.847f,arm.theta);
    V hook=project(arm.turnIn,segment);
    float inward=atan2f(dot(hook,h[11].d),dot(hook,h[11].w));
    auto muscle=[&](float u,float v){
        float c=cosf(u),d=sinf(u);
        V local=arm.across0*c+cross(arm.across0,segment)*d;
        float outer=dot(local,out),top=dot(local,peak),front=dot(local,forward);
        float cap=gauss(v,3.741f,1.876f);
        float ventral=gauss(v,6.872f+.416f*outer,1.534f);
        float blade=gauss(v,5.347f,2.19f)*sq(sat(-front));
        float reach=.031f*cap*sat(top)+.048f*blade-.014f*step(.53f,.96f,abs(outer))*ventral;
        float shape=(.066f*sat(outer)+.052f*sat(top))*cap;
        shape+=.044f*gauss(v,4.19f+.602f*front,1.22f)*sq(sat(front));
        shape-=.033f*gauss(v,5.499f+.38f*front,.648f)*sq(sat(outer));
        shape+=.057f*blade+(.037f+.069f*flex)*ventral*sq(sat(front));
        shape+=.039f*gauss(v,7.322f,1.352f)*sat(-front);
        shape+=reach*raise;
        float hollow=cosf(u-inward),flank=sinf(u-inward);
        float joint=.12f*gauss(v,11.586f,.805f)*sq(sat(-hollow));
        joint+=.061f*gauss(v,11.19f+.137f*flank,.621f)*sq(flank);
        joint-=(.067f+.079f*flex)*gauss(v,11.56f,.968f)*sq(sat(hollow));
        joint-=(.016f+.022f*flex)*gauss(v,11.65f+.127f*flank,.244f)*sat(hollow);
        float palm=.054f*gauss(v,14.498f,1.74f)*sat(c*s)+.041f*gauss(v,15.1f,1.62f)*sq(sat(d));
        return shape+joint+palm+.062f*gauss(v,19.24f,.62f)*sq(c);
    };
    // The two axillary folds are skin, and pull up with the humerus.
    // Sweep an oblique section from the side of the rib cage into the
    // inner arm. Only its outside is seen. Both lips turn into the meat
    // of the shoulder before the vest passes over them.
    float wing=step(-.884f,-.127f,dot(segment,peak))*step(-.59f,-.08f,dot(segment,out));
    if(wing>.004f){
        Bodice coat(*this);
        float turn=.337f*ahead;
        float extent=5.27f+.938f*wing;
        Hoop row=interpolate(h,extent/18.f);
        V inward=project(coat.surface(s*(.5f*pi-turn),.824f)-row.p,segment);
        float beneath=atan2f(dot(inward,safe(row.d)),dot(inward,safe(row.w)));
        int width=g.n(45,13),steps=g.n(18,6);
        struct Fold {V root,a,b,tip;};
        std::vector<Fold> arc(width+1);
        for(int j=0;j<=width;j++){
            float angle=tau*(float(j)/width-.5f);
            float breadth=sinf(angle),outer=cosf(angle),deep=1-outer;
            float at=s*(.5f*pi-turn+(.486f-.133f*abs(ahead))*breadth*wing);
            float y=.881f-.077f*wing+.022f*sq(breadth)+.042f*deep;
            V join=coat.surface(at,y);
            V tangent=safe(coat.surface(at,y+.026f)-join,peak);
            V surface=safe(join-coat.axis(y).o,out);
            float end=beneath+s*1.108f*breadth*wing;
            V target=row.at(end,1+muscle(end,extent));
            V start=join-surface*k*(.00167f+.0217f*deep+.019f*(1-wing));
            V tip=target-inward*k*(.00142f+.0172f*deep+.024f*(1-wing));
            V tension=out*k*(.00296f*sq(breadth)-.0046f*deep-.0041f*gauss(breadth,0,.311f));
            V b0=start+tangent*k*(.036f+.006f*wing)+tension;
            V b1=tip-segment*k*(.0324f+.0087f*wing)+tension;
            arc[j]={start,b0,b1,tip};
        }
        g.grid(width,steps,[&](float u,float v){
            auto&q=arc[int(u*width+.5f)];
            return bez(q.root,q.a,q.b,q.tip,v);
        },[&](float u,float v,int a0,int b0){
            float dark=.12f+.33f*gauss(u,.501f,.128f)*gauss(v,.57f,.253f);
            return M{mix(skin.rgb,C{172,91,53},dark)*tintCut(a0,b0,12,.014f),skin.kind};
        },.044f,true,s<0);
    }
    carpus.cut(g,h,muscle,[&](float u,float v,int x,int y){
        float d=sinf(u),c=cosf(u);
        C tone=skin.rgb;
        tone=mix(tone,C{190,88,57},.47f*gauss(v,11.63f,1.34f)*(.44f+.56f*sat(-d)));
        tone=mix(tone,C{223,137,92},.31f*gauss(v,3.98f,2.34f));
        tone=mix(tone,C{234,172,119},.19f*sat(c*s)*gauss(v,16.25f,3.51f));
        tone=mix(tone,C{180,84,53},.20f*gauss(v,20.32f,.71f));
        return M{tone*tintCut(x,y,324,.019f),skin.kind};
    });
    if(g.quality>=2){
        float damp=max(.841f*p.act.sweat,p.act.wet);
        if(damp>.21f){
            Moisture water{g,c.eye};Chisel ch(13826+who*13+i*117);
            auto spot=[&](float theta,float joint){
                Hoop q=interpolate(h,joint/18.f);
                float u=joint/18.f;
                float mark=.0042f*sinf(5*theta+2.16f*u)+.0027f*cosf(8*theta+3.28f*u);
                return q.at(theta,1+muscle(theta,joint)+mark);
            };
            for(int j=0;j<g.count(41);j++){
                float angle=ch(-1.51f,1.42f)+(i?0.f:pi);
                float q=ch(1.69f,7.121f);
                float f=step(.117f,.904f,damp+ch(-.22f,.211f));
                float r=ch(.000451f,.00137f)*f;
                V n=spot(angle,q)-interpolate(h,q/18.f).p;
                water.on(spot,angle,q,r,ch(.88f,1.32f),ch(-.16f,.2f),n,skin.rgb,.727f);
            }
        }
        auto crease=[&](float a,float v,float w){
            auto q=interpolate(h,v/18.f);return q.at(a,1.012f+w);
        };
        float fold=inward;
        if(arm.theta>.43f)g.filament([&](float u){return crease(fold+(u-.5f)*1.14f,11.57f-.14f*sinf(u*pi),-.013f);},
             .00034f*k,.000064f*k,M(177,97,64,skin.kind),14);
    }
    digits(i);
}
inline void Maker::leg(int i)const{
    float s=side(i);const auto&g=limb;const Leg&l=p.leg[i];
    Chain leg(l.root,l.knee,l.ankle,p.hip.r,l.foot.r,s,k);
    auto ring=[&](float y,float w,float d,float z=0,float x=0){return leg.crossSection(y,w,d,z,x);};
    // The bare calf, heel and foot are cut from one continuous last.
    foot(i,true);
    // The short legs of the suit finish well above the knee, with two
    // hand-linked courses of ivory on a plain band of dark wool.
    Hoop shorts[]={
        ring(-.127f,.015f,.035f,-.002f,-.002f),ring(-.091f,.045f,.061f,-.004f,-.004f),
        ring(-.028f,.058f,.078f,-.005f,-.003f),ring(.043f,.0633f,.079f,-.003f,-.001f),
        ring(.112f,.0655f,.0773f,-.0006f,.0007f),ring(.212f,.0662f,.075f,.0019f,.001f),
        ring(.315f,.0645f,.0716f,.0022f,.001f),ring(.395f,.0624f,.0688f,.0029f,.0004f),
        ring(.469f,.0611f,.0663f,.003f),ring(.505f,.0601f,.0658f,.0033f),
        ring(.528f,.0602f,.0657f,.0033f),ring(.536f,.0596f,.0651f,.0031f),
        ring(.537f,.0556f,.061f,.0031f)
    };
    auto cloth=[&](float a,float v,float offset){
        Hoop q=interpolate(shorts,v);
        float fold=.018f*sinf(a*4+v*32)*gauss(v,.41f,.293f)*sq(sinf(a))+
                   .007f*sinf(11*a-v*4.71f)*gauss(v,.43f,.46f);
        return q.at(a,1+fold+offset);
    };
    g.grid(g.n(37,13),g.n(36,12),[&](float u,float v){return cloth(tau*u,v,0);},
        [&](float u,float v,int x,int y){return knit*(tintCut(x,y,428,.063f)*(1-.062f*p.act.wet));},.117f,true);
    for(int j=0;j<2;j++)g.seam([&](float u){
        return cloth(tau*u,.773f+.081f*j,.013f);},42,(j?.00163f:.00348f)*k,cream,g.quality>=2);
    g.seam([&](float u){return cloth(tau*u,.915f,.007f);},42,.0017f*k,M(knit.rgb*.87f,WOOL),g.quality>=2);
    float out=i?0:pi;
    g.seam([&](float u){return cloth(out+.021f*sinf(u*pi),.17f+.72f*u,.011f);},29,.0014f*k,M(knit.rgb*.72f,WOOL));
    if(g.quality>=2)g.seam([&](float u){return cloth(out+.031f,.21f+.65f*u,.009f);},45,.00047f*k,M(mix(milk,knit.rgb,.48f),LINEN),false,true);
}
} // namespace milo
