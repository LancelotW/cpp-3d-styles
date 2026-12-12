#pragma once
namespace cranes { namespace relief {
// The wrist does not rotate with the primaries. Each is projected separately
// from a flexing spar, then the long fingers fan from different knuckles.
// Planform coordinates are forward along the bird and outwards along its wing.
struct Wing {
    const Pose& bird;
    bool far;
    Pt spar[8]{};
    double opened,depth,rate,phase,tilt;
    Wing(const Pose&p,int side):bird(p),far(side!=0){
        opened=lim(p.wingOpen+(.028*std::sin(p.fan*4.84+side))*(p.wingOpen*(1-p.wingOpen))*4.);
        depth=far?-1.:1.;phase=p.fan+.24*side;
        rate=p.beat;
        tilt=(.14+.076*std::cos(phase*1.3))*(.83+.35*p.flight);
        double sideProjection=(.548+.064*p.flight+.079*std::cos(p.fan+.71)+.13*p.yaw);
        Pt pos={0,0};spar[0]=pos;
        for(int k=1;k<=7;k++){
            double u=(k-.5)/7.;
            double flex=p.flex*(.06+.92*u*u);
            double curl=.15*std::sin(phase*3.15+u*2.75)*u*u+.165*std::sin(u*pi);
            double a=rate+flex+curl-.079*depth+.051*std::cos(2.51*p.fan+u);
            double y=std::sin(a),z=std::cos(a);
            pos=pos+Pt{-depth*sideProjection*z, y+depth*z*tilt}*82.;
            spar[k]=pos;
        }
    }
    Pt at(double x,double s)const{
        double u=s/574.,d=std::max(0.,s/82.);int k=std::min(6,(int)d);
        Pt off=lerp(spar[k],spar[k+1],d-k);
        double w=sm(.012+.147*u,.80+.20*u,opened);
        double crimp=4*w*(1-w);
        double drift=crimp*(.85+u*.15);
        Pt spread={x+off.x-12*std::sin(u*pi)*bird.flex,-42.+off.y+(34-x)*(.083-.13*bird.flex-.05*std::sin(phase))};
        spread.y-=far?9.:0.;
        spread.x+=far?12.:0.;
        Pt fold={43.-.302*s+.47*(x-42.),-38.+s*.092+.13*(42-x)};
        Pt result=lerp(fold,spread,w);
        // Fold the wrist under the elbow before the tips have finished closing.
        result.x+=drift*(37*std::sin(pi*u)-161*u*u);
        result.y+=drift*(-96.*std::sin(pi*u)+83*u);
        return result;
    }
    Pt at(Pt a)const{return at(a.x,a.y);}
    Pt primaryTip(int i)const{
        constexpr Pt fingers[]={{-296,258},{-317,292},{-329,326},{-323,368},
            {-308,411},{-284,449},{-250,486},{-200,514},{-149,530},{-94,521},{-51,495},{-22,446}};
        Pt d=fingers[i];double u=i/11.;
        double pulse=std::sin(phase*7.16-2.14*u+depth*1.89);
        d.x+=8.7*std::sin(3.8*u+phase*2.61)*u+2.9*pulse-16.41*bird.flex*u;
        d.y+=3.8*pulse+3.63*std::cos(i*2.37+phase*7.66);
        double fan=sm(.127+.29*u,.722+.27*u,opened);
        auto finger=at(lerp(Pt{-158.-33.*u,291.+118.*u},d,fan));
        finger.x-=22.*std::sin(fan*pi)*u;
        finger.y+=29.*std::sin(fan*pi)*u+.017*bird.flex*(d.y-320.);
        return finger;
    }
    Pt secondaryTip(int i)const{
        double t=i/14.;
        Pt d={-170.-118*t-45*std::sin(t*pi)+3.9*std::sin(8.1*t),-15.+278*t+7.7*std::cos(t*8+phase*2.25)};
        d.x+=5.6*std::sin(t*6.-phase*4.)+std::sin(17.86*i)*3.46;
        return at(d);
    }
    double vane(double half,Pt a,Pt z,Pt prev,Pt next,double lower=1.)const{
        Pt n=(z-a).unit().perp();
        Pt delta=(next-prev)*.5;
        double proj=std::abs(delta.x*n.x+delta.y*n.y);
        return std::min(half,lower+.818*proj+2.94*sm(.1,.9,opened));
    }
    void solidForm(Ctx c)const{
        // Underprinting through the vane splits keeps light between only
        // the most distal fingers when the wind opens their fan.
        M(c,at(86,-4));Q(c,at(28,62),at(29,118));Q(c,at(82,213),at(71,246));
        Q(c,at(68,320),at(0,350));Q(c,at(-89,409),at(-174,388));
        Q(c,at(-241,358),at(-253,246));Q(c,at(-180,133),at(-148,4));L(c,at(72,-5));
        fill(c,far?0x9fbbc6:0xd8dfd5);solid(c);
        M(c,at(-42,6));Q(c,at(-89,81),at(-36,244));
        Q(c,at(-154,284),at(-269,247));Q(c,at(-199,72),at(-156,5));Q(c,at(-77,-14),at(-42,6));
        fill(c,far?0x213845:0x122231);solid(c);
    }
    void inner(Ctx c)const{
        Dice r(far?81329:81320);
        for(int i=0;i<=14;i++){
            double u=i/14.;
            Pt a=at(41.-55*std::sin(u*pi),32.+199.*u),z=secondaryTip(i);
            Pt b=at(-155-38*u,13+228*u+14*std::sin(pi*u));
            Pt prev=secondaryTip(i?i-1:0),next=secondaryTip(std::min(i+1,14));
            double w=vane(28,a,z,prev,next,6.45);
            auto cut=Quill(a,b,z,w,.39+u*.05);
            Ink pigment=far?blend(0x1e3949,0x344d5d,r(.1,.85)):blend(0x101c27,0x263e51,r(0,.71));
            cut.cut(c,pigment,far?0x9caea8:0x809599,340+53*i,24,.91,true);
            brush(c,cut.edge(.34,.35),cut.edge(.72,.7),cut.tip,r(.78,2.52),0x030f1b,.67);
            brush(c,cut.edge(.33,-.6),cut.edge(.68,-.8),cut.edge(.92,-.46),.89,0x9cabad,.58);
        }
    }
    void fingers(Ctx c)const{
        Dice r(far?7471:7131);
        // On the red-crowned crane the long primaries are white. The
        // strong ink-black panel is tucked INSIDE them, in the secondaries.
        for(int i=0;i<12;i++){
            double u=i/11.;
            Pt a=at(-41.+98*u,219.+89.*u),z=primaryTip(i);
            Pt prev=primaryTip(std::max(0,i-1)),next=primaryTip(std::min(11,i+1));
            Pt bow=lerp(a,z,.53)+Pt{.43,-.69}*(11+36*u)*(far?.67:1.)*(.84+bird.flex*.43);
            bow.y+=bird.flex*13.61*(.5+u);
            double w=vane(33.1-6.05*u,a,z,prev,next,4.98);
            if(i==0||i==11)w*=1.16;
            auto cut=Quill(a,bow,z,w,.51+.24*u);
            // A brush-dark edge on the narrow leading vane. It is broken
            // near the rachis, leaving bands of the unprinted paper white.
            Quill shade(a+Pt{0,1.9},bow+Pt{-2.,3.1},z+Pt{-.3,.9},w+1.3,.56+.228*u);
            fill(c,far?0x49667c:0x537180,.85);shade.path(c,156+31*i);solid(c);
            Ink cool=far?Ink(0x728f9d):Ink(0x9ab2ba);
            Ink warm=far?Ink(0xedead7):Ink(0xfffbe9);
            Ink plate=blend(cool,warm,r(.32,.63)+u*.26);
            cut.cut(c,plate,far?0x2f5268:0x385669,156+31*i,32,1.49);
            // Pale upper and shadowed lower half of each primary.
            fill(c,warm,far?.39:.64);M(c,a);
            Q(c,cut.edge(.34,.91),cut.edge(.67,.79));Q(c,cut.edge(.91,.68),z);Q(c,bow,a);solid(c);
            brush(c,cut.edge(.22,-.08),cut.edge(.72,-.15),z,2.35,0x38546b,.92);
            brush(c,cut.edge(.34,.22),cut.edge(.76,.49),z,3.23,0xffefd4,.96);
            brush(c,cut.edge(.45,-.92),cut.edge(.84,-1.16),cut.edge(.986,-1.04),2.14,0x314c5d,.96);
            double split=r(.58,.83);
            brush(c,cut.edge(split,-.99),cut.edge(split+.03,-.66),cut.edge(split+.081,-.12),2.84,0x6a8285,.84);
            brush(c,cut.edge(split-.013,-.93),cut.edge(split+.023,-.56),cut.edge(split+.081,-.12),1.93,0xfbf2d8,.92);
            if(i>4){
                fill(c,0x486477,.6);for(int j=0;j<7;j++){
                    double v=r(.66,.955);
                    nick(c,cut.edge(v,r(-.16,.26)),cut.edge(v+.02,r(.37,.61)),
                         cut.edge(v+.041,r(.69,.84)),r(.36,.98));}solid(c);
            }
        }
    }
    void cover(Ctx c)const{
        M(c,at(77,-13));C(c,at(56,33),at(19,81),at(33,135));
        Q(c,at(80,202),at(71,257));Q(c,at(55,327),at(5,358));
        Q(c,at(-86,354),at(-162,262));C(c,at(-123,162),at(-75,59),at(-99,-11));
        Q(c,at(4,-46),at(77,-13));
        fill(c,far?0xc9d6d2:0xf1f1e2);solid(c);
        Dice r(far?8171:8572);
        for(int rank=0;rank<3;++rank){
            int count=rank==0?20:17;
            for(int i=0;i<count;i++){
                double u=i/double(count-1),arm=std::sin(1.21*pi*u);
                double h=rank*.5,front=54.-25.*std::sin(1.82*pi*u);
                double y=5.+(270.+6*h)*u;
                Pt a=at(front-13.+h*12.,y);
                Pt z=at(-111.-53*u-18.*std::sin(u*4.6)+104*h+r(-8.,7.),
                       y+(11+40*u)*(1-h)+r(-5,6)+36*u*u);
                Pt b=lerp(a,z,.55)+Pt{r(-4,4),r(-8,9)}+Pt{arm*3.,-4.};
                double width=r(13.6,20.5)*(.49+.51*opened);
                Ink pigment=blend(far?Ink(0x98afba):Ink(0xc5d4d2),far?Ink(0xf0ecdc):Ink(0xfffbea),.45+.28*h+r(-.15,.24));
                Quill q(a,b,z,width,.39);
                q.cut(c,pigment,far?0x324d60:0x456673,267+53*rank+19*i,rank==0?17:9,1.45-h*.29);
            }
        }
        // The alula, leading-edge wash, wrist crest and tiny coverts.
        fill(c,far?0xe0e3d6:0xfffae7);
        M(c,at(83,-11));Q(c,at(19,82),at(48,159));Q(c,at(97,232),at(50,318));
        C(c,at(44,330),at(19,336),at(-2,338));
        Q(c,at(38,236),at(2,182));Q(c,at(-56,63),at(-41,12));Q(c,at(7,-18),at(83,-11));solid(c);
        for(int j=0;j<57;++j){
            double u=r(0,1),v=r(.05,.9),s=304*u;
            Pt a=at(62.-39*std::sin(2*pi*u)-28*v,s),z=at(-6.-20*v-41*std::sin(u*pi),s+r(7.,38.));
            brush(c,a,lerp(a,z,.54)+Pt{-3.,r(-3.,4.)},z,r(.5,2.03),j%5?0x587983:0xfffae6,r(.34,.81));
        }
        for(int j=0;j<4;++j){
            Pt a=at(49.-8*j,228.+7*j),z=at(-7.-5.7*j,343.-6.6*j);
            Quill(a,lerp(a,z,.48)+Pt{8,-6},z,8.31,.49).cut(c,far?0xe1e3d5:0xfdf6e4,0x6d8a90,749+j,6,.84);
        }
    }
    void paint(Ctx c)const{
        if(opened<=.053)return;
        solidForm(c);inner(c);fingers(c);cover(c);
    }
};
inline Pt wingEnd(const Pose&p,int n){
    if(p.wingOpen<.08)return p.world({-210.,67.});
    return p.world(Wing(p,n).primaryTip(8));
}
} }
