#pragma once
#include "hands.h"

namespace milo {
// The same last accounts for the contact on the plank, the milled
// .018-metre rungs and the last transfer to the hot paving stones.
struct Last {
    const Maker&w;
    const Bench&b;
    const Leg&leg;
    const Basis&q;
    int i;
    float s,k,grip,pad;
    Last(const Maker&w,int i):w(w),b(w.feet),leg(w.p.leg[i]),q(leg.foot),i(i),
        s(side(i)),k(w.m.sole/.145f),grip(leg.grip),pad(leg.load){}
    struct Index {float d,w,low,high,shift;};
    inline static constexpr Index profile[]={
        {-.046f,.0011f,.021f,.023f,0},
        {-.043f,.0139f,.009f,.039f,-.0004f},
        {-.035f,.0229f,.0029f,.055f,-.0006f},
        {-.023f,.0279f,.00026f,.068f,-.0012f},
        {-.009f,.0301f,0,.073f,-.0015f},
        {.004f,.0304f,.00021f,.070f,-.0013f},
        {.017f,.0299f,.00182f,.0642f,-.0008f},
        {.031f,.0292f,.00442f,.0564f,-.0007f},
        {.047f,.0297f,.00544f,.0473f,.0007f},
        {.061f,.0334f,.0038f,.0401f,.0014f},
        {.074f,.0371f,.00119f,.0348f,.0019f},
        {.084f,.0397f,0,.0314f,.0016f},
        {.096f,.0409f,.00014f,.0288f,.0009f},
        {.105f,.0376f,.00096f,.0264f,-.0019f},
        {.112f,.0332f,.00262f,.0226f,-.0054f},
        {.117f,.0243f,.0057f,.018f,-.0106f},
        {.12f,.0064f,.0083f,.014f,-.0141f}
    };
    Index station(float u)const{
        constexpr int n=int(sizeof(profile)/sizeof(Index));
        float v=(n-1)*sat(u);int i=min(n-2,int(v));
        auto&a=profile[max(0,i-1)],&b=profile[i],&c=profile[i+1],&d=profile[min(n-1,i+2)];
        auto h=[&](float Index::*member){return herm(b.*member,c.*member,.5f*(c.*member-a.*member),.5f*(d.*member-b.*member),v-i);};
        return {h(&Index::d),h(&Index::w),max(0.f,h(&Index::low)),h(&Index::high),h(&Index::shift)};
    }
    V at(float across,float up,float z)const{return q(across*k*s,up*k,z*k);}
    V shell(float angle,float f,float rise=0)const{
        auto a=station(f);
        float cx=cosf(angle),sy=sinf(angle);
        float medial=sat(-cx),cushion=gauss(a.d,.038f,.032f);
        float width=a.w*(1+.026f*pad*gauss(a.d,.088f,.031f));
        float x=a.shift+cx*width;
        float low=a.low*(1+.37f*(1-pad));
        low+=cushion*medial*.0126f;
        low-=min(low,.00196f*cushion*sat(cx));
        float high=a.high+.0041f*cushion*medial-.00271f*pad*gauss(a.d,.092f,.024f);
        float h=(high-low)*.5f;
        float y=(low+high)*.5f+h*(sy<0?-powf(-sy,.48f):sy);
        y+=.00261f*gauss(a.d,.087f,.027f)*gauss(cx,-.45f,.35f)*sat(sy);
        y+=.00183f*gauss(a.d,-.004f,.021f)*gauss(cx,.68f,.31f)*sat(sy);
        if(b.quality>=2&&sy>.27f){
            // A little relief over the four extensor tendons, just high
            // enough for sunlight to pick out on a tense, loaded foot.
            float tension=step(.053f,.083f,a.d)*step(.112f,.095f,a.d);
            for(int j=0;j<4;j++){
                float line=(j-1.68f)*(.0064f+.0092f*step(.058f,.109f,a.d));
                y+=(.00089f+.00042f*grip)*gauss(x,line,.00284f)*tension*sy;
            }
        }
        return at(x+cx*rise,y+sy*rise,a.d);
    }
    // A flexible last. Each meridian starts on the thigh, rolls over
    // the knee, follows the tibia, rounds either the heel or the instep
    // and runs through to the toes. Front and back travel different
    // distances when the heel lifts. There is no cut across the ankle.
    void instep(bool whole)const{
        Chain link(leg.root,leg.knee,leg.ankle,w.p.hip.r,q.r,s,w.k);
        auto ring=[&](float y,float x,float d,float z=0,float shift=0){
            return link.crossSection(y,x,d,z,shift);
        };
        Hoop h[]={
            ring(.36f,.0556f,.064f,.0018f),ring(.476f,.0564f,.0617f,.003f),
            ring(.565f,.054f,.059f,.0033f),ring(.717f,.0483f,.0529f,.002f),
            ring(.813f,.0445f,.0476f,.0011f),ring(.895f,.0424f,.0444f,.00116f),
            ring(.956f,.0421f,.0436f,.00149f),ring(.998f,.0417f,.0431f,.00172f),
            ring(1.047f,.0411f,.0422f,.0011f),ring(1.105f,.0398f,.0393f,-.00077f),
            ring(1.172f,.0386f,.0397f,-.0039f,.0011f),ring(1.269f,.0393f,.0432f,-.0066f,.001f),
            ring(1.393f,.0402f,.0443f,-.0079f,.0004f),ring(1.524f,.0366f,.0394f,-.0071f,-.0006f),
            ring(1.631f,.0314f,.0335f,-.0054f,-.001f),ring(1.755f,.0266f,.0286f,-.0038f,-.0008f),
            ring(1.846f,.0236f,.0254f,-.0032f),ring(1.91f,.0231f,.0243f,-.0022f)
        };
        // The kneecap travels over the femoral condyles. Use the
        // direction of the bend through a crouch and the natural line
        // of the leg as it straightens, without ever flipping the pole.
        float bend=step(.068f,1.812f,link.theta);
        V cleft=rot(link.turnIn,link.axis,link.theta/(2*rad));
        V anterior=safe(mix(safe(h[7].d),-cleft,step(.118f,1.188f,link.theta)));
        float capAngle=atan2f(dot(anterior,safe(h[7].w)),dot(anterior,safe(h[7].d)));
        float flex=step(.14f,2.15f,link.theta);
        auto muscle=[&](float c,float d,float row){
            float phi=capAngle*gauss(row,7.34f,3.16f);
            float x=c*cosf(phi)-d*sinf(phi),z=d*cosf(phi)+c*sinf(phi);
            float inside=sat(-s*x),outside=sat(s*x),front=sat(z),back=sat(-z);
            float vastus=gauss(row,4.838f-.482f*outside,1.13f);
            float adductor=.058f*gauss(row,3.78f,1.63f)*inside*sq(back);
            float thigh=(.042f+.033f*bend)*vastus*gauss(x*s,-.623f,.35f)*front;
            thigh+=.037f*gauss(row,3.16f,1.62f)*sq(outside)+.024f*gauss(row,3.524f,1.42f)*front;
            float patella=6.929f-.216f*bend+.075f*x*s;
            float pat=gauss(x,-.061f*s,.589f)*gauss(row,patella,1.421f);
            float knee=(.066f+.014f*bend)*pat*front;
            knee+=.035f*gauss(row,7.092f-.281f*x*s,1.09f)*sq(x);
            knee-=.047f*gauss(row,8.49f,.816f)*gauss(x,-.063f*s,.84f)*front;
            knee+=.026f*gauss(row,9.398f,.703f)*gauss(x,.029f*s,.343f)*front;
            float crease=gauss(row,7.37f+.184f*x-.267f*x*x,.366f);
            float hollow=gauss(row,7.188f,1.31f)*gauss(x,-.039f*s,.621f);
            float pit=-(.046f+.093f*flex)*sq(back)*hollow-(.009f+.049f*flex)*crease*sq(back);
            pit+=.039f*gauss(abs(x),.642f,.171f)*back*gauss(row,6.39f,1.39f);
            float shin=.046f*gauss(x,-.149f*s,.222f)*front*gauss(row,13.04f,3.03f);
            shin+=.0358f*gauss(x,.414f*s,.339f)*front*gauss(row,11.9f,1.784f);
            float calf=(.064f+.017f*grip)*gauss(x,-.416f*s,.387f)*back*gauss(row,12.18f,1.456f);
            calf+=.045f*gauss(x,.434f*s,.384f)*back*gauss(row,11.579f,1.58f);
            calf-=.021f*gauss(x,0,.174f)*back*gauss(row,10.56f,1.64f);
            float cord=.068f*gauss(row,16.152f,2.24f)*gauss(x,.048f,.352f)*back;
            cord-=.025f*gauss(abs(x),.529f,.172f)*back*gauss(row,16.29f,1.376f);
            return thigh+adductor+knee+pit+shin+calf+cord;
        };
        // Rear contour from the Achilles insertion round to the arch.
        struct Station {float rearHeight,rearZ,width,axis;};
        constexpr Station shape[]={
            {74.4f,-29.1f,24.4f,.66f},{62.7f,-32.8f,25.1f,.42f},
            {48.5f,-39.5f,26.4f,.19f},{32.2f,-45.4f,27.8f,.07f},
            {17.1f,-44.6f,28.9f,0.f},{5.28f,-37.4f,29.6f,0.f},
            {.43f,-21.8f,30.2f,0.f},{.04f,-4.5f,30.5f,0.f},
            {1.23f,13.4f,30.3f,0.f},{4.62f,35.4f,31.4f,0.f}
        };
        V up=safe(leg.knee-leg.ankle),right=safe(h[17].w),front=safe(h[17].d);
        V toeStart=at(.0014f,.0401f,.061f);
        V first=h[17].p+h[17].d;
        float distance=len(toeStart-first);
        V m0=safe(first-h[16].p-h[16].d)*(1.087f*distance);
        V m1=safe(q.f-q.u*.483f)*(1.097f*distance);
        bool facing=dot(right,q.r)>=0;
        float mirror=facing?1.f:-1.f;
        constexpr int rows=36;
        const int start=whole?0:17;
        int quality=max(b.quality,w.limb.quality);
        Bench loft{quality};
        int sectors=loft.n(43,12);
        int divide=quality<2?1:quality>=3?3:2;
        std::vector<std::array<V,rows> > curves(sectors);
        for(int a=0;a<sectors;a++){
            auto&samples=curves[a];
            float angle=tau*(float(a)/sectors-.5f);
            float c=cosf(angle),d=sinf(angle),outside=c*s*mirror;
            for(int j=start;j<18;j++){
                float v=j;
                float detail=muscle(c,d,v);
                float mark=.0042f*sinf(5*angle+.099f*v)+.0027f*cosf(8*angle+.157f*v);
                samples[j]=h[j].p+(h[j].w*c+h[j].d*d)*(1+detail+mark);
            }
            for(int j=0;j<10;j++){
                const auto&r=shape[j];
                float u=(j+1.f)/11.f;
                V top=mix(first,toeStart,ease(u))+(m0*(1-u)-m1*u)*(u*(1-u));
                float height=.001f*r.rearHeight;
                float z=.001f*r.rearZ;
                V rear=at(-.0009f,height,z);
                V swung=leg.ankle+(up*(height-.062f)+front*z)*k;
                rear=mix(rear,swung,r.axis);
                V wide=safe(mix(right,q.r*mirror,step(.01f,.62f,u)));
                float ankle=.00347f*sq(sq(c))*gauss(j,1.068f+.447f*outside,.864f);
                float heel=.00083f*gauss(j,4.37f,1.58f)*pad;
                float width=(r.width*.001f+ankle+heel)*k;
                V pos=mix(rear,top,.5f+.5f*d)+wide*(c*width);
                float sole=step(.31f,.796f,u);
                if(d<0){
                    float low=powf(-d,.48f)+d;
                    pos-=q.u*(.5f*dot(top-rear,q.u)*low*sole);
                    float arch=.0125f*gauss(z,.038f,.033f)*sat(-outside);
                    float edge=min(height,.00195f*gauss(z,.038f,.032f)*sat(outside));
                    pos+=q.u*((arch-edge)*k*sole*sqrtf(-d));
                }
                pos+=q.u*(.00182f*k*gauss(outside,-.58f,.289f)*sat(d)*gauss(u,.65f,.34f));
                pos+=q.f*(k*.00138f*sat(-d)*gauss(u,.051f,.111f)*gauss(c,.008f,.27f));
                samples[j+18]=pos;
            }
            float theta=atan2f(d,outside);
            for(int j=28;j<rows;j++)samples[j]=shell(theta,(j-19)/16.f);
        }
        auto meridian=[&](int a,float t){
            auto&samples=curves[a%sectors];
            V p=interpolate(samples.data()+start,rows-start,t);
            if(t*(rows-start-1)+start>21){
                float h=dot(q.u,p-q.o);
                if(h<0)p-=q.u*h;
            }
            return p;
        };
        auto skin=[&](float u,float v,int x,int y){
            float angle=(u-.5f)*tau,c=cosf(angle),d=sinf(angle);
            float station=start+(rows-1-start)*v;
            float offset=station-17;
            C tone=w.skin.rgb;
            float phi=capAngle*gauss(station,7.34f,3.16f);
            float knee=c*sinf(phi)+d*cosf(phi),flank=c*cosf(phi)-d*sinf(phi);
            tone=mix(tone,C{191,94,61},.339f*gauss(station,6.83f,1.836f)*(.36f+.64f*sat(knee)));
            tone=mix(tone,C{238,157,112},.304f*gauss(station,6.744f,1.02f)*sq(sat(knee))*gauss(flank,0,.52f));
            tone=mix(tone,C{173,87,57},.206f*gauss(station,7.32f+.15f*flank,.586f)*sat(-knee));
            tone=mix(tone,C{171,86,59},.139f*gauss(station,8.51f,.536f)*sat(knee)*gauss(flank,.21f*s,.481f));
            tone=mix(tone,C{238,167,109},.21f*gauss(station,13,3.9f)*gauss(c,.12f,.28f)*sat(d));
            tone=mix(tone,C{198,100,66},.29f*gauss(offset,2.11f+.36f*c*s,1.37f)*sq(c));
            tone=mix(tone,C{169,83,52},.27f*step(2.81f,1.49f,station));
            tone=mix(tone,C{218,117,80},.38f*gauss(offset,5.6f,2.61f)*sat(-d));
            tone=mix(tone,C{231,158,116},.62f*sat(-d)*step(4,8,offset));
            tone=mix(tone,C{203,94,65},.33f*gauss(offset,14,1.49f)*(.51f+.49f*sat(-d)));
            tone=mix(tone,C{163,79,51},.19f*gauss(offset,10.12f,2.31f)*sat(-c*s));
            return M{tone*tintCut(x,y,35,.024f),w.skin.kind};
        };
        loft.grid(sectors,(rows-1-start)*divide,[&](float u,float v){
            return meridian(int(u*sectors+.5f),v);
        },skin,.058f,true);
    }
    void toe(int j)const{
        static constexpr float across[]={-.0268f,-.0076f,.0072f,.0203f,.0318f};
        static constexpr float start[]={.1004f,.1037f,.1013f,.0982f,.0922f};
        static constexpr float end[]={.145f,.142f,.1355f,.1291f,.1196f};
        static constexpr float half[]={.01131f,.00817f,.00712f,.00642f,.00566f};
        float x=across[j],z=start[j],len=end[j]-z;
        float r=half[j],dx=(j-1.7f)*(.00116f+.0017f*leg.fan);
        float squeeze=grip*(.87f+.09f*j);
        float hang=squeeze*(j==0?.0081f:.0067f);
        float mid=.0031f+.0062f*squeeze;
        if(q.o.x>-10.1f)hang*=j<2?.89f:.49f;
        if(q.o.y<.40f&&q.o.x< -15.5f)hang=0;
        auto P=[&](float u,float extra=0.f){
            float up=blend(.0135f,r*.93f+.00044f,step(.08f,.77f,u));
            up+=mid*gauss(u,.442f,.203f)-hang*step(.60f,.97f,u);
            up+=.0025f*(1-pad)*gauss(u,.7f,.32f);
            return at(x+u*dx,up+extra,z+len*u);
        };
        float h=r*(j==0?.95f:1.03f);
        auto ring=[&](float t,float w,float d){
            V f=unit(P(t+.009f)-P(t-.009f));
            V up=project(q.u,f);
            return Hoop{P(t),q.r*(r*w*k),up*(h*d*k)};
        };
        Hoop profile[]={ring(-.19f,.78f,.79f),ring(.00f,1.011f,1.05f),
            ring(.221f,.944f,1.023f),ring(.397f,.948f,1.001f),ring(.56f,.91f,.92f),
            ring(.689f,.982f,.964f),ring(.814f,.976f,.942f),ring(.911f,.846f,.831f),
            ring(.971f,.528f,.505f),ring(1.f,.067f,.078f)};
        auto T=[&](float a,float v,float offset=0.f){
            Hoop p=interpolate(profile,v);V pos=p.at(a,1+offset);
            float local=dot(pos-q.o,q.u);
            float floor=-hang*step(.558f,.91f,v);
            if(local<floor)pos+=q.u*(floor-local);
            // Flatten the soft undersides where they bear on the curved
            // nosing of the board, letting only the free tips curl over.
            if(q.o.y>9.94f&&q.u.y>.32f&&pos.x>=-15.198f&&pos.x< -9.2f){
                float x=max(0.f,pos.x+9.217f);
                float surface=9.983f+sqrtf(max(0.f,.017f*.017f-x*x));
                pos.y=max(pos.y,surface-.00016f);
            }
            if(q.o.y<.4f&&pos.x<-15.47f)pos.y=max(pos.y,.15989f);
            return pos;
        };
        b.grid(b.n(j?15:20,j?7:16),b.n(j?19:24,j?9:18),[&](float u,float v){return T(u*tau,v);},
            [&](float u,float v,int x,int y){
                float rosiness=.14f+.21f*step(.43f,.88f,v)+.23f*sat(-sinf(u*tau));
                return M{mix(w.skin.rgb,C{207,100,72},rosiness)*tintCut(x,y,71+j,.037f),w.skin.kind};
            },.141f,true);
        if(b.quality<1)return;
        auto nail=[&](float u,float v){
            float x=2*u-1;
            float a=.5f*pi+.714f*x;
            float f=blend(.583f+.037f*x*x,.831f-.049f*x*x,v);
            return T(a,f,.059f+.038f*sinf(pi*v));
        };
        b.grid(b.n(j?10:16,5),b.n(8,3),nail,[&](float u,float v,int x,int y){
            return M{mix(C{227,147,108},C{248,200,157},.33f+.46f*step(.698f,.92f,v)),w.skin.kind};
        },.048f);
        if(b.quality>=2){
            b.filament([&](float t){return nail(.032f+.94f*t,.031f);},
                    .00037f*k,.00021f*k,M(176,82,52,PAINT),12);
            b.filament([&](float t){return T(.724f+t*1.655f,.368f+.036f*sinf(t*pi),.017f);},
                .00039f*k,.00017f*k,M(188,94,62,w.skin.kind),12);
            if(j<2)b.seam([&](float t){return nail(.148f+.706f*t,.902f);},12,.00023f*k,M(246,197,154,IVORY));
        }
    }
};
inline void Maker::foot(int i,bool whole)const{
    Last last(*this,i);last.instep(whole);for(int j=0;j<5;j++)last.toe(j);
}
} // namespace milo
