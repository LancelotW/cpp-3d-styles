#pragma once
#include "blocking.h"
namespace wire::twins {
struct Dye {
    C occlusion,shadow,day,rim;
};
constexpr Dye cavalry{0x20232f,0x2c3344,0x3c4b5a,0x998c76},
              worsted{0x222434,0x2e3447,0x3e4d61,0x8b8b80},
              patent{0x1e1e26,0x29262a,0x464041,0xa0866b},
              felt{0x212730,0x303749,0x475067,0x877b68},
              skinA{0x502f32,0x7d4537,0xbc7351,0xf5be7d},
              skinB{0x703b37,0xaf6047,0xdf9265,0xffd99c},
              looseHair{0x211d25,0x30252a,0x51362e,0x9a5d37},
              woodstock{0x2a2228,0x49312b,0x64402f,0xb07341},
              chambray{0x444859,0x627383,0x94a0a8,0xf0dbad},
              gilded{0x6f4937,0xa1693c,0xdbac5c,0xffecad},
              leather{0x221f29,0x322f34,0x58473c,0x98806c};
inline V reject(V v,V n){return norm(v-n*dot(v,n));}
// A pattern cutter's sections. Positive depth faces the audience. A little
// pleating at each ring keeps the silhouette from looking too machine-made.
struct Section{
    double y,across,depth,fore=0,side=0,pleat=0,bank=0;
};
struct Ring {
    V o,x,z;
    double pleat=0;
    bool pressed=false;
    V p(double a,double emboss=0.)const{
        double rx=sin(a),rz=cos(a);
        double k=1.+pleat*(.44*sin(6*a+.834)+.24*cos(7*a)+.69*cos(3*a+.562));
        V q=o+x*(rx*k)+z*(rz*k)+norm(x*rx+z*rz)*emboss;
        if(pressed){
            // Compressed wool fans out on the sill under his weight.
            double d=q.y-northRise-.00051;
            double pressure=.5*(sqrt(d*d+.000015)-d)*smooth(span+.461,span+.374,q.x);
            q.y+=pressure;
            q.z+=(q.z-o.z)*pressure*3.76;
        }
        return q;
    }
};
struct Cut {
    const Studio& s;
    Canvas& c;
    const Officer& o;
    const Dye& complexion;
    const Dye& hair;
    const bool leader;
    const double a;
    double at;
    int detail;
    Cut(const Studio& studio,const Officer& officer):
        s(studio),c(s.c),o(officer),complexion(o.captain?skinA:skinB),
        hair(o.captain?looseHair:woodstock),leader(o.captain),a(o.scale){
        at=s.scale(o.face);
        detail=at>91?2:at>28?1:0;
    }
    C pigment(Dye ink,V n,double light,double occlude)const{
        double h=dot(s.sun,n);
        double sky=sat(.45+n.y*.53+h*.17);
        C grey=mix(ink.occlusion,ink.shadow,.17+.78*sky);
        C brown=mix(grey,ink.day,light*(.74*smooth(.044,.228,h)+.26*smooth(.163,.859,h)));
        double rim=smooth(.79,1.,h)* .449*light;
        C fruit=mix(brown,ink.rim,rim);
        return mix(ink.occlusion,fruit,occlude);
    }
    // Joins one pair at a time so that cuffs and bent knees may share a
    // plane without being constrained to the same frame as the elbow.
    void join(Ring b,Ring d,Dye colour,int count=14,double shine=1.,double left=1.,
              double right=1.,double edge=.60,double start=-pi,double finish=pi)const{
        V prev=b.p(start),next=d.p(start);
        V before;
        int inside=0;
        for(int i=0;i<=count;i++){
            double phase=mix(start,finish,(i+1.)/count);
            V p=b.p(phase),q=d.p(phase);
            V along=q+next-p-prev,around=p+q-prev-next;
            V n=norm(cross(around,along));
            if(dot(n,p+q+prev+next-(b.o+d.o)*2.)<0)n=-n;
            int front=dot(n,s.eye-(p+q+prev+next)*.25)>-.0005;
            if(i<count&&front){
                C lo=pigment(colour,n,shine,left);
                C hi=pigment(colour,n,shine,right);
                if(detail){
                    auto polish=[&](const Ring& ring,double theta,V tangent,double fade,C mid){
                        V path=ring.x*std::cos(theta)-ring.z*std::sin(theta);
                        V radial=norm(cross(path,tangent));
                        if(dot(radial,n)<.0)radial=-radial;
                        return mix(mid,pigment(colour,radial,shine,fade),.779);
                    };
                    double initial=mix(start,finish,i/double(count));
                    C c0=polish(b,initial,next-prev,left,lo),c1=polish(b,phase,q-p,left,lo);
                    C c2=polish(d,phase,q-p,right,hi),c3=polish(d,initial,next-prev,right,hi);
                    c.quad(prev,p,q,next,c0,c1,c2,c3);
                }else c.quad(prev,p,q,next,lo,lo,hi,hi);
                double z=dot(s.sun,n);
                if(detail&&z>.67&&edge>.4&&len2(q-p)>.0035){
                    double paint=clamp(1.5*(z-.67),.0,.42);
                    c.nib(p,mix(p,q,.62),edge,.1,colour.rim.alpha(paint),.12);
                }
            }
            if(i&&front!=inside&&edge>0.&&detail){
                double k=dot(before+n,s.sun);
                C hit=k>1.21?colour.rim.alpha(.81):colour.occlusion.alpha(.85);
                c.nib(prev,next,edge*.94,edge,hit,.267);
            }
            prev=p;next=q;
            inside=front;before=n;
        }
    }
    static Ring ring(Basis b,Section r){
        return {b.p(r.side,r.y,r.fore),b.u*r.across+b.v*(r.bank*r.across),
            b.w*r.depth,r.pleat};
    }
    void loft(Basis b,std::initializer_list<Section> g,Dye colour,int n=16,double shine=1.,
              double line=.62)const{
        if(!detail)n=min(n,10);else if(detail<2)n=min(n,14);
        auto Q=ring(b,*g.begin());
        for(auto it=g.begin()+1;it!=g.end();++it){
            auto W=ring(b,*it);
            join(Q,W,colour,n,shine,1.,1.,line);
            Q=W;
        }
        auto T=ring(b,*g.begin());
        V u=norm(b.v);
        if(dot(Q.o-T.o,u)<0)u=-u;
        if(dot(u,s.eye-Q.o)>0)s.plate(Q.o,Q.x,Q.z,pigment(colour,u,shine,1.),n);
        if(dot(u,s.eye-T.o)<0)s.plate(T.o,T.x,T.z,pigment(colour,-u,shine,1.),n);
    }
    void trace(const Ring& r,double start,double stop,double diameter,C k,double bias=.17,int n=13)const{
        V p=r.p(start);
        for(int i=1;i<=n;i++){
            V q=r.p(mix(start,stop,i/double(n)));
            c.pen(p,q,diameter,k,bias);p=q;
        }
    }
    void button(V p,V u,V v,C base,double radius=.007)const{
        s.plate(p,u*radius,v*radius,base,9,.31);
        c.dot(p+v*radius*.39-u*radius*.31,radius*.43,cream,.66);
        c.nib(p-u*radius*.51-v*radius*.54,p+u*radius*.77-v*radius*.48,.75,.34,ink,.41);
    }
    void officerLeg(int i)const{
        auto& l=o.leg[i];int side=i?1:-1;
        V thigh=norm(l.knee-l.hip),shin=norm(l.ankle-l.knee);
        V u=norm(l.across+o.S),kneeDir=norm(thigh+shin);
        auto fabric=[&](V p,V v,double x,double z,double fold=0,double offset=0.){
            V r=reject(u,v),f=reject(cross(r,v),v);
            if(dot(f,l.axis)<0)f=-f;
            return Ring{p+f*(offset*a),r*(x*a),f*(z*a),fold};
        };
        double mass=leader?1.:1.124;
        Ring hip=fabric(l.hip-thigh*.058,thigh,.085*mass,.102*mass,.038);
        Ring inseam=fabric(l.hip+thigh*.031,thigh,.098*mass,.111*mass,.019,-.005);
        Ring full=fabric(mix(l.hip,l.knee,.29),thigh,.095*mass,.102*mass,.05,.003);
        Ring lean=fabric(mix(l.hip,l.knee,.771),thigh,.077,.089,.04,.003);
        Ring pleat=fabric(mix(l.hip,l.knee,.95),kneeDir,.075,.084,.073);
        Ring knee=fabric(l.knee,kneeDir,.073,.078,.027,.005);
        Ring notch=fabric(mix(l.knee,l.ankle,.064),kneeDir,.067,.077,.085,-.003);
        Ring calf=fabric(mix(l.knee,l.ankle,.352),shin,.070,.081,.041,-.009);
        Ring crease=fabric(mix(l.knee,l.ankle,.789),shin,.069,.073,.062,-.003);
        Ring kink=fabric(mix(l.knee,l.ankle,.904),shin,.072,.082,.048,.002);
        Ring hem=fabric(l.ankle+l.up*.004,l.up,.069,.084,.049,.012);
        int n=detail?12:9;
        join(hip,inseam,cavalry,n,.73);join(inseam,full,cavalry,n,.82,.79);
        join(full,lean,cavalry,n,.96);join(lean,pleat,cavalry,n,.87);
        join(pleat,knee,cavalry,n,.97);join(knee,notch,cavalry,n,.76);
        join(notch,calf,cavalry,n,.8);join(calf,crease,cavalry,n,.91);
        join(crease,kink,cavalry,n,.8);join(kink,hem,cavalry,n,.87);
        if(detail){
            double angle=1.481*side;
            c.path({full.p(angle),lean.p(angle),pleat.p(angle),knee.p(angle),
                    notch.p(angle),calf.p(angle),crease.p(angle),kink.p(angle),hem.p(angle)},.0055,C(0x282327,.83));
            double stripe=angle-.043*side;
            c.hatch({full.p(stripe),lean.p(stripe),pleat.p(stripe),knee.p(stripe),
                    notch.p(stripe),calf.p(stripe),crease.p(stripe)},.533,C(0xb4a18c,.65),.32);
            trace(hem,-pi,pi,.82,cavalry.occlusion);
            c.nib(lean.p(.21*side),full.p(-.01),1.2,.17,pewter.alpha(.49),.41);
            c.nib(notch.p(.143*side),calf.p(.016),.93,.25,C(0xb4a791,.72));
            c.nib(calf.p(.016),crease.p(.12*side),.6,.22,C(0xb4a791,.53));
            for(int q=0;q<4;q++)
                c.nib(pleat.p(side*(.83+.131*q)),notch.p(side*(.21+.08*q)),.67,.15,black.alpha(.79),.48);
            c.nib(crease.p(-1.37),kink.p(-.65),.29,1.38,black.alpha(.68));
            c.nib(knee.p(-.77),notch.p(-.21),.55,1.41,black.alpha(.68));
        }
        Basis shoe{l.ankle,l.across*a,l.up*a,l.axis*a};
        loft(shoe,{{-.083,.049,.133,.061},{-.067,.052,.138,.061},{-.059,.051,.137,.061}},
               patent,14,.58,.84);
        loft(shoe,{{-.061,.051,.136,.06},{-.043,.053,.131,.058},{-.023,.05,.113,.048},
                   {.019,.047,.07,.011},{.044,.045,.057,.006}},patent,14,1.);
        if(detail){
            c.nib(shoe.p(-.028,-.036,.164),shoe.p(.029,-.031,.162),1.18,.3,C(0xdfcba3,.77),.56);
            c.nib(shoe.p(-.04,-.031,.123),shoe.p(.021,-.031,.135),.82,.29,black,.26);
            for(int i=0;i<4;i++)
                c.nib(shoe.p(-.022,-.012+.006*i,.098-.009*i),shoe.p(.024,-.010+.006*i,.094-.008*i),.79,.32,ink,.4);
        }
    }

    void uniform()const{
        V A=(o.neck-o.hip)/(.576-.005*(!leader));
        double broad=leader?1.:1.14,deep=leader?1.:1.219;
        Basis b{o.hip,o.S*(broad*a),A,o.A*(deep*a)};
        auto at=[&](double x,double y,double z){return b.p(x,y,z);};
        constexpr Section cut[]={
            {-.024,.181,.131,-.004,0,.029},{.039,.181,.135,.002,0,.023},
            {.082,.169,.128,.001,0,.018},{.128,.169,.133,.005,0,.011},
            {.199,.167,.126,.001,0,.054},{.244,.178,.137,.004,0,.014},
            {.347,.19,.145,.008,0,.021},{.427,.208,.147,.008,0,.025},
            {.501,.22,.127,.002,0,.014},{.535,.212,.108,.0},
            {.559,.157,.091,-.004},{.579,.08,.079,-.001}
        };
        auto garment=[&](double x,double y,double relief=.004){
            int k=1;
            while(k+1<int(std::size(cut))&&cut[k].y<y)k++;
            auto l=cut[k-1],r=cut[k];
            double u=sat((y-l.y)/(r.y-l.y));
            double phi=asin(clamp(x/mix(l.across,r.across,u),-.999,.999));
            return mix(ring(b,l).p(phi,relief),ring(b,r).p(phi,relief),u);
        };
        // Trousers, belt and the skirt of the uniform above it.
        loft(b,{{-.072,.145,.086,-.005},{-.023,.173,.128,-.01,0,.02},
                {.072,.164,.127,-.005},{.136,.165,.114,.0}},cavalry,18,.79);
        Ring previous=ring(b,cut[0]);
        for(int i=1;i<int(std::size(cut));i++){
            auto to=ring(b,cut[i]);
            join(previous,to,worsted,detail?22:10,1.,.98,1.,.84);
            previous=to;
        }
        // Little stacks of brushwork around the waist and under the arms.
        if(detail){
            for(int j:{-1,1}){
                for(int f=0;f<6;f++){
                    double y=.189+f*.0167;
                    V A=garment(j*(.151-.003*f),y+.034),
                      B=garment(j*(.118-.003*f),y+.009),
                      C0=garment(j*(.05+.008*f),y-.007);
                    c.nib(A,B,1.15,.51,C(0x282535,.8),.53);
                    c.nib(B,C0,.58,.19,black.alpha(.63),.53);
                    c.nib(A+o.B*.003,B+o.B*.003,.73,.13,pewter.alpha(.47),.61);
                }
                for(int f=0;f<6;f++){
                    double x=.177-.0062*f;
                    V p=garment(j*x,.441-.006*f),d=garment(j*(x-.019),.423-.005*f);
                    c.nib(p,d,.38,1.03,C(0x191e31,.59),.73);
                }
            }
        }
        auto belt=Section{.115,.178,.143,.005};
        Ring beltTop=ring(b,belt),beltLow=ring(b,{.065,.18,.144,.003});
        join(beltLow,beltTop,patent,22,.86);
        for(int j:{-1,1}){
            // Two detachable belt pouches and the little Sam Browne keepers.
            Basis caseB=b.spun(-j*.95);
            s.block(caseB,{.0,.081,.171},{.083,.092,.048},leather.shadow,.33,.51);
            s.block(caseB,{.0,.109,.198},{.087,.038,.019},leather.day,.51,.43);
            button(caseB.p(0,.098,.212),caseB.u,caseB.v,bronze,.006);
            c.line(beltLow.p(j*1.445),beltTop.p(j*1.445),.016,ink);
            c.line(beltLow.p(j*.48),beltTop.p(j*.48),.015,leather.day);
        }
        s.block(b,{0,.092,.152},{.077,.037,.014},bronze,.57,.55);
        c.nib(at(-.028,.104,.161),at(.029,.104,.161),1.36,.77,cream);
        c.nib(at(0,.107,.161),at(0,.079,.161),1.46,.3,ink);
        if(detail){
            trace(beltTop,-pi,pi,.76,C(0xafa088,.67));
            trace(beltLow,-pi,pi,.79,leather.occlusion);
            for(int j:{-1,1}){
                // Rings of bunching cloth where belt and abdomen meet.
                for(int k=0;k<4;k++){
                    V P=at(j*(.076+.018*k),.12,.132-.006*k);
                    V Q=at(j*(.103+.016*k),.185+.004*k,.103-.012*k);
                    c.nib(P,Q,1.33,.172,C(0x191d29,.71));
                    c.nib(P+b.u*.004,Q+b.u*.004,1.02,.27,C(0xb2a388,.49));
                }
            }
        }
        // A turned-down poplin collar. The points straddle the knot
        // and the tie lies on the front of the shirt all the way down.
        V collarL=garment(-.073,.546,.01),collarR=garment(.073,.546,.01);
        c.quad(collarL,collarR,garment(.049,.471,.009),garment(-.048,.471,.009),chambray.day,.37);
        c.tri(garment(.049,.471,.009),garment(-.048,.471,.009),
              garment(.002,.351,.011),chambray.shadow,.44);
        auto knotL=garment(-.023,.549,.029),knotR=garment(.023,.549,.029);
        auto knotB=garment(-.014,.507,.028),knotC=garment(.014,.507,.028);
        V mid=mix(knotL,knotR,.52)+o.A*.013;
        c.tri(knotL,mid,knotB,patent.day,patent.shadow,patent.occlusion,.61);
        c.quad(mid,knotR,knotC,knotB,patent.shadow,patent.occlusion,patent.occlusion,patent.shadow,.65);
        c.quad(knotB,knotC,garment(.021,.393,.021),garment(-.019,.393,.021),patent.shadow,.59);
        c.quad(garment(-.019,.393,.021),garment(.021,.393,.021),
               garment(.014,.336,.019),garment(-.013,.336,.019),patent.occlusion,.647);
        c.nib(knotB,garment(-.006,.421,.023),1.09,.32,patent.day,.68);
        if(!leader){
            c.line(garment(-.019,.426,.029),garment(.021,.426,.029),.005,bronze,.78);
            c.nib(garment(-.016,.429,.03),garment(.006,.429,.03),1.11,.19,nickel,.83);
        }
        for(int j:{-1,1}){
            V A=garment(j*.086,.554,.016),B=j<0?knotL:knotR,C0=garment(j*.052,.476,.029);
            V fold=garment(j*.052,.546,.025);
            c.tri(A,fold,C0,chambray.shadow,chambray.day,chambray.shadow,.64);
            c.tri(fold,B,C0,chambray.day,chambray.rim,chambray.day,.72);
            c.nib(B,C0,.31,1.07,ink.alpha(.7),.81);
            c.nib(fold,C0,.75,.14,cream.alpha(.61),.86);
            V outer=garment(j*.112,.481,.012),lower=garment(j*.071,.459,.012);
            V tooth=garment(j*.102,.434,.011),point=garment(-.008,.272,.014);
            c.quad(A,outer,lower,C0,worsted.day,worsted.day,worsted.shadow,worsted.shadow,.67);
            c.quad(C0,lower,tooth,point,worsted.shadow,worsted.day,worsted.day,worsted.shadow,.9);
            c.nib(C0,point,1.14,.41,C(0x1d2333,.9),.94);
            c.nib(outer,lower,.83,.27,cream.alpha(.79),.81);
            c.nib(tooth,point,.92,.48,slate,.95);
            // Flap pockets following the curvature of the ribcage.
            Basis breast=b.off(.105*j,.352,.135).spun(-.45*j);
            C flap=add(worsted.day,j>0?0:6.);
            s.block(breast,{0,-.015,.002},{.105,.083,.013},worsted.shadow,.4,.22);
            c.quad(breast.p(-.055,.035,.011),breast.p(.055,.035,.011),
                   breast.p(.05,.011,.014),breast.p(-.052,.011,.014),flap,.59);
            c.tri(breast.p(-.052,.012,.014),breast.p(.05,.012,.014),
                   breast.p(.0,-.003,.016),flap,.62);
            button(breast.p(0,.006,.019),breast.u,breast.v,bronze,.0061);
            if(j<0){
                // A hand-stamped scalloped shield. No lettering at this scale.
                V p=breast.p(.004,.072,.022),u=breast.u,v=breast.v;
                c.quad(p-.027*u+.024*v,p+.027*u+.024*v,p+.02*u-.015*v,p-.02*u-.015*v,gilded.day,.68);
                c.tri(p-.02*u-.014*v,p+.02*u-.014*v,p-.034*v,gilded.day,.7);
                s.plate(p+.009*v,u*.019,v*.022,bronze,11,.85);
                s.plate(p+.004*v,u*.013,v*.014,cream,10,1.);
                c.nib(p-.023*u+.021*v,p+.022*u+.021*v,1.2,.82,white,1.05);
            }else c.line(breast.p(-.032,.06,.02),breast.p(.029,.06,.02),.009,nickel,.91);
        }
        c.path({garment(-.009,.291),garment(-.012,.218),garment(-.012,.126)},.004,black,.64);
        for(int i=0;i<4;i++)button(garment(.002,.169+.072*i,.0125),o.S,o.B,gilded.day,.0076);
        // The nape runs into the hair. Two muscles turn with the chin,
        // and the folded back of the coat covers the root of the neck.
        V throat=o.face-o.head.v*.042-o.head.w*.021;
        Ring base{o.neck-o.B*.058+o.A*.016,o.S*(.081*a),o.A*(.072*a)};
        Ring middle{mix(base.o,throat,.613),o.S*(.061*a),o.A*(.062*a)};
        Ring summit{throat,o.head.u*.057,o.head.w*.062};
        Dye neckTone{mix(complexion.occlusion,complexion.shadow,.636),
                     mix(complexion.shadow,complexion.day,.359),complexion.day,complexion.rim};
        join(base,middle,neckTone,20,.961,.771,.971);
        join(middle,summit,neckTone,20,.936,.971,.794);
        s.plate(summit.o,summit.x,summit.z,complexion.shadow,17);
        for(int j:{-1,1}){
            V underEar=summit.p(j*1.417),clavicle=middle.p(j*.679);
            c.nib(underEar,clavicle,1.11,.25,complexion.shadow.alpha(.69),.419);
            c.nib(underEar+o.A*.005,clavicle+o.A*.004,.25,.813,complexion.day.alpha(.54),.62);
        }
        Ring bridge{mix(base.o,middle.o,.694),o.S*(.073*a),o.A*(.079*a)};
        Ring outer{base.o,o.S*(.088*a),o.A*(.096*a)};
        join(outer,bridge,chambray,21,.803,1.,1.,.43,.436,tau-.436);
        trace(bridge,.436,tau-.436,.777,C(0x322b34,.79),.25,19);
        Ring collarTop=ring(b,{.583,.096,.084,.0,.0,.041});
        Ring collarBase=ring(b,{.526,.146,.127,-.002,.0,.026});
        join(collarBase,collarTop,worsted,16,.924,1.,1.,.533,1.153,tau-1.153);
        c.quad(bridge.p(-.437),bridge.p(.437),knotR,knotL,patent.day,patent.shadow,patent.shadow,patent.occlusion,.598);
        c.nib(bridge.p(-.437),bridge.p(.437),.937,.469,worsted.occlusion,.695);
        for(int j:{-1,1}){
            V tip=garment(j*.052,.476,.029),outerFold=garment(j*.09,.543,.014);
            V a=bridge.p(j*.456),b0=bridge.p(j*1.238),low=j<0?knotL:knotR;
            c.quad(a,b0,outerFold,low,chambray.day,chambray.day,chambray.shadow,chambray.rim,.66);
            c.tri(outerFold,low,tip,chambray.day,chambray.rim,chambray.day,.694);
            c.nib(a,low,1.003,.351,chambray.occlusion,.827);
            c.nib(low,tip,.563,1.121,chambray.occlusion,.857);
            c.nib(b0,outerFold,.428,1.01,worsted.occlusion,.819);
            c.nib(b0,tip,1.2,.322,chambray.shadow,.878);
            c.nib(a,tip,1.01,.523,chambray.rim.alpha(.573),.895);
        }
        for(int j:{-1,1}){
            V p=at(j*.093,.572,.002),q=at(j*.204,.542,.004);
            c.quad(p-o.A*.035,p+o.A*.034,q+o.A*.032,q-o.A*.037,worsted.day,.7);
            c.nib(p+o.A*.034,q+o.A*.033,.46,1.11,nickel,.98);
            button(p,o.A,o.S,gilded.day,.008);
        }
    }
    void sleeve(int i)const{
        const auto& h=o.hand[i];
        double j=i?1.:-1.,size=a*(leader?1.:1.09);
        V arm=norm(h.elbow-h.anchor),lower=norm(h.wrist-h.elbow);
        V fore=norm(arm+lower),outside=norm(o.S*j+o.A*.057);
        V right=reject(outside,arm),right2=reject(right,lower);
        auto section=[&](V m,V n,double x,double z,double twist=0.){
            V r=reject(mix(right,right2,.5),n);
            V d=norm(cross(n,r));
            return Ring{m,r*(x*size),d*(z*size),twist};
        };
        Ring bud=section(h.anchor-arm*.058,arm,.026,.04);
        Ring cap=section(h.anchor-arm*.028,arm,.072,.076,.021);
        Ring pitch=section(h.anchor+arm*.028,arm,.087,.095,.014);
        Ring seam=section(mix(h.anchor,h.elbow,.33),arm,.078,.088,.044);
        Ring crease=section(mix(h.anchor,h.elbow,.71),arm,.069,.078,.059);
        Ring elbow=section(h.elbow,fore,.071,.077,.026);
        Ring fold=section(mix(h.elbow,h.wrist,.18),lower,.069,.081,.066);
        Ring cuff=section(mix(h.elbow,h.wrist,.82),lower,.06,.062,.055);
        Ring hem=section(h.wrist-.021*lower,lower,.056,.054,.018);
        Ring wrist=section(h.wrist+.002*lower,lower,.049,.048);
        if(h.style==Rail)wrist.pressed=hem.pressed=cuff.pressed=true;
        int n=detail?12:8;
        // Cap the armhole even as a raised sleeve turns towards the lens.
        V shoulder=h.anchor+o.B*.002-o.S*(j*.032);
        Ring shoulderTop{shoulder+o.B*.058,o.S*(.057*size),o.A*(.074*size)};
        Ring shoulderMid{shoulder+o.B*.024,o.S*(.091*size),o.A*(.098*size)};
        Ring shoulderBase{shoulder-o.B*.071,o.S*(.083*size),o.A*(.101*size)};
        join(shoulderBase,shoulderMid,worsted,n,.972,1.,1.,.273);
        join(shoulderMid,shoulderTop,worsted,n,.88,1.,1.,.347);
        s.plate(shoulderTop.o,shoulderTop.x,shoulderTop.z,worsted.day,n);
        V strap=shoulderTop.o+o.B*.003;
        V throat=o.neck+o.S*(.086*j)+o.B*.008;
        c.quad(strap-o.A*.029,strap+o.A*.037,throat+o.A*.033,throat-o.A*.035,
               worsted.day,worsted.shadow,worsted.day,worsted.day,.364);
        c.nib(strap+o.A*.036,throat+o.A*.036,.873,.459,C(0xa39986),.491);
        button(throat+o.S*(.011*j)+o.B*.006,o.A,o.S,gilded.day,.0073);
        s.plate(bud.o,bud.x,bud.z,worsted.shadow,n);
        join(bud,cap,worsted,n,.83);join(cap,pitch,worsted,n,.95);
        join(pitch,seam,worsted,n,.93);join(seam,crease,worsted,n,.9);
        join(crease,elbow,worsted,n,.85,.87,.84);join(elbow,fold,worsted,n,.94,.81);
        join(fold,cuff,worsted,n);join(cuff,hem,worsted,n,.93);
        join(hem,wrist,chambray,n,.76);
        if(detail){
            trace(pitch,-pi,pi,.65,ink.alpha(.66));
            trace(hem,-pi,pi,.89,black);
            trace(wrist,-pi,pi,.61,pewter);
            c.nib(seam.p(1.244),crease.p(1.42),.94,.28,ink);
            c.nib(crease.p(.671),elbow.p(1.139),1.45,.25,C(0x151a25,.83));
            // The sleeve seam kicks outward and then falls towards his cuff.
            for(int side:{-1,1}){
                double theta=1.42*side;
                V a=seam.p(theta),b=crease.p(theta+.09),d=elbow.p(theta+.03);
                V e=fold.p(theta+.19),f=cuff.p(theta-.045),g=hem.p(theta-.053);
                c.nib(a,b,.38,1.12,black.alpha(.75),.47);
                c.nib(b,d,1.21,.43,black.alpha(.82),.46);
                c.nib(d,e,.87,1.18,black.alpha(.73),.48);
                c.nib(e,f,1.32,.61,black.alpha(.86),.51);
                c.nib(f,g,.57,.33,ink,.52);
                c.nib(fold.p(theta+.23),cuff.p(theta-.003),1.1,.33,pewter.alpha(.64),.52);
                for(int q=0;q<5;q++){
                    double k=.397+.183*q;
                    V a=mix(fold.p(k),cuff.p(k),.29-.025*q);
                    V b=fold.p(k+.92);
                    c.nib(a,b,.26,1.01,ink.alpha(.74),.48);
                    V h=norm(arm+lower)*.0027;
                    c.nib(a+h,b+h,.15,.57,pewter.alpha(.49),.54);
                }
            }
            c.nib(fold.p(.73),elbow.p(.321),.45,1.19,ink);
            c.nib(fold.p(1.121),cuff.p(1.39),1.08,.26,pewter.alpha(.57));
            c.nib(fold.p(-.481),cuff.p(-.31),.39,1.23,ink);
            c.nib(fold.p(.109),cuff.p(.43),.45,1.22,ink);
            for(int r=0;r<4;r++)
                c.nib(crease.p(1.492+.088*r),elbow.p(1.28+.083*r),.39,.69,C(0x201c27,.67));
            // Embroidered sleeve patch. Its binding has to follow the
            // cylinder of the sleeve, right round the turning arm.
            auto patch=[&](double x,double y){
                double w=1.571+x*.518;
                return mix(seam.p(w,.0041),crease.p(w,.0047),.019+.713*y);
            };
            for(int u=0;u<12;u++){
                double a=-1.+u/6.,b=a+1./6.;
                double h=1.-.393*abs(a),g=1.-.393*abs(b);
                V l=patch(a,.0),r=patch(b,.0),v=patch(b,g),q=patch(a,h);
                c.quad(l,r,v,q,0x202939,.54);
                c.line(l,r,.0043,0xc5a165,.66);c.line(q,v,.0043,0xc5a165,.66);
                if(!u)c.line(l,q,.0041,0x9f7748,.72);
                if(u==11)c.line(r,v,.0041,0xc5a165,.72);
            }
            for(int l=0;l<6;l++){
                double x=-.493+l*.164,y=x+.164;
                double t=.731-.307*abs(x),u=.731-.307*abs(y);
                c.quad(patch(x,.244),patch(y,.244),patch(y,u),patch(x,t),C(0x777868),.834);
                c.line(patch(x,.247),patch(y,.247),.0028,nickel,.989);
                c.line(patch(x,t),patch(y,u),.0024,bronze,.996);
            }
            c.nib(patch(.0,.628),patch(.0,.279),1.39,.724,cream,1.09);
            c.nib(patch(-.317,.41),patch(.321,.438),.743,1.073,0x584337,1.19);
            c.nib(patch(-.527,.154),patch(.462,.157),.762,1.071,nickel,1.12);
            V snap=mix(cuff.p(1.48),hem.p(1.55),.55);
            c.dot(snap,.0065,gilded.day);
            c.dot(snap-right2*.001+Y*.002,.0032,cream,.54);
        }
    }

    void fingers(int i)const{
        auto& h=o.hand[i];double sign=i?1.:-1.;
        V d=norm(h.tip-h.wrist),back=h.up;
        V thumb=norm(cross(d,back))*(-sign);
        double k=a*(leader?1.:1.04);
        Basis b{h.wrist,thumb*k,d*k,back*k};
        if(h.style==Handset){
            V pos=b.p(-.012,.074,-.031);
            V up=norm(Y+o.F*(.08+.175*o.radio)+o.S*(.082-.213*o.radio));
            Basis base{pos,reject(o.S,up),up,reject(o.F,up)};
            s.block(base,{0,.001,0},{.069,.183,.062},C(0x292932),.55,.81);
            s.block(base,{.0,.036,-.034},{.059,.082,.01},C(0x373942),.6,.61);
            c.nib(base.p(-.038,-.073,.021),base.p(-.038,.084,.021),.57,.91,slate,.45);
            c.nib(base.p(-.035,.084,-.027),base.p(-.035,.083,.023),.41,1.4,nickel,.52);
            c.dot(base.p(-.035,.066,-.011),.0068,0xa55e46,.65);
            s.block(base,{.011,.096,.00},{.022,.012,.023},C(0x272630),.3);
            c.line(base.p(-.022,.086,.012),base.p(-.029,.294,.009),.006,C(0x34323d));
            c.line(base.p(-.022,.086,.012),base.p(-.023,.128,.012),.013,C(0x2f2830));
            for(int e=0;e<5;e++)
                c.line(base.p(-.023,.019+e*.009,-.042),base.p(.019,.019+e*.009,-.042),.004,C(0x181e26));
            c.dot(base.p(.017,.068,-.043),.006,C(0xbe6745),.4);
            auto p=[&](double x,double y,double z){return base.p(x,y,z);};
            const C moulding=0x171e26;
            s.block(base,{-.0354,.063,.0},{.004,.042,.048},0x252b34,.586,.346);
            for(int j=0;j<6;j++){
                double y=.048+j*.0059;
                c.line(p(-.0383,y,-.018),p(-.0383,y,.018),.0028,moulding,.348);
                c.nib(p(-.0389,y+.0018,-.017),p(-.0389,y+.0018,.018),.436,.239,0x867c6b,.419);
            }
            s.block(base,{-.038,.031,-.014},{.008,.011,.017},0xb9472d,.613,.453);
            s.block(base,{-.039,.031,.011},{.008,.011,.019},0x151c26,.775,.376);
            c.line(p(-.0361,.087,-.033),p(-.0361,.087,.032),.0033,0xc9ad79,.432);
            s.tube(p(.01,.1,0),p(.01,.117,0),.009,0x363138,8);
            c.line(p(.013,.118,.004),p(.006,.118,-.004),.0028,0xb9ae91);
            // The hand rolls round the front edge of the handset. The
            // thumb rests on the switch, just below the louvred speaker.
            auto heel=h.wrist;
            Ring wrist{heel,base.u*.031,base.w*.027};
            Ring pad{p(-.039,-.05,-.023),base.u*.024,base.w*.043,.041};
            Ring fingers{p(-.042,-.018,-.009),base.u*.018,base.w*.044,.022};
            Ring head{p(-.042,.001,-.006),base.u*.015,base.w*.028};
            join(wrist,pad,complexion,16,.923,.751,.937);
            join(pad,fingers,complexion,17,.91,.916,.994);
            join(fingers,head,complexion,16,.97);
            s.plate(head.o,head.x,head.z,complexion.day,14);
            for(int j=0;j<4;j++){
                double y=.0082-j*.0178,w=.00933-.000416*j;
                V knuckle=p(-.049,y-.006,.013-.003*j);
                V joint=p(-.041,y+.0013,.031-.002*j);
                V turn=p(-.022,y+.0012,.039-.0011*j);
                V fingertip=p(.003-.004*j,y,.037);
                c.taper(knuckle,joint,2.3*w,2.1*w,complexion.day,.14);
                c.taper(joint,turn,w*2.11,w*1.96,mix(complexion.day,complexion.rim,.236),.177);
                c.taper(turn,fingertip,w*2.,w*1.64,complexion.day,.151);
                c.nib(knuckle-base.v*w*.969-base.u*.007,joint-base.v*w-base.u*.005,
                      .71,.36,complexion.shadow,.345);
                c.nib(joint-base.v*w,turn-base.v*w,.616,.462,complexion.shadow,.397);
                c.nib(knuckle+base.v*.005-base.u*.006,joint+base.v*.007-base.u*.005,
                      .379,.871,mix(complexion.rim,cream,.266),.439);
            }
            V anchor=p(-.038,-.043,-.036),knuckle=p(-.047,-.003,-.034),tip=p(-.048,.022,-.017);
            c.taper(anchor,knuckle,.0392,.0288,complexion.day,.207);
            c.taper(knuckle,tip,.0287,.0217,complexion.day,.229);
            c.nib(tip-base.u*.009-base.v*.003,tip-base.u*.009+base.v*.003,
                 1.597,1.811,mix(complexion.rim,cream,.513),.351);
            c.nib(knuckle-base.u*.011,tip-base.u*.011,1.141,.183,complexion.rim,.4);
            return;
        }
        loft(b,{{-.021,.03,.029},{.007,.033,.027},{.036,.042,.025,-.003},
                {.079,.043,.021,-.004},{.093,.036,.016,-.005}},complexion,12,1.,.56);
        double lengths[]={.077,.086,.078,.063};
        if(!detail){
            c.taper(b.p(0,.085,0),b.p(.004,.152,-.033*h.fold),.064,.047,complexion.day,.16);
            return;
        }
        for(int m=0;m<5;m++){
            bool big=m==4;
            double x=big?.038:.0315-.0206*m;
            double y=big?.031:.086-.00181*sq(m-1);
            double z=big?-.013:-.004;
            double wide=big?.0119:.0092+.00035*(3-m);
            double side=big?.47+.21*h.spread:(1.34-m)*(.196*h.spread+.039);
            double tuck=h.fold*(big?.57:1.+m*.18);
            if(h.style==Rail)tuck=.153;
            if(h.style==Handset)tuck=big?.97:1.55;
            double scale=big?.073:lengths[m];
            V p=b.p(x,y,z),base=p;
            V dir=d;
            Ring prev{p,thumb*wide,back*wide};
            for(int j=0;j<3;j++){
                double angle=(big?.32-.17*j:.054+.051*j)+(j==0?.64:j==1?1.61:2.33)*tuck;
                if(h.style==Rail)angle=.108+j*.02;
                double spread=big?side*(1.-.49*j)-.46*tuck:side;
                dir=norm(d*cos(angle)+thumb*spread-back*sin(angle));
                double length=scale*(j==0?.423:j==1?.316:.259);
                V q=p+dir*(length*k);
                double rad=wide*k*(j==2?.63:j==1?.8:.9);
                Ring now{q,reject(thumb,dir)*rad,norm(cross(thumb,dir))*rad*(-sign)};
                if(dot(now.z,prev.z)<0)now.z=-now.z;
                join(prev,now,complexion,8,.95,.83,.94,.26);
                if(!j&&detail>1){
                    c.nib(q+now.x*.65+now.z*.71,q-now.x*.47+now.z*.85,.38,.13,complexion.occlusion,.28);
                    c.nib(p+prev.z,base-d*.034+back*.016,.5,.13,complexion.rim.alpha(.85),.25);
                }
                if(j==2){
                    s.plate(q,now.x,now.z,complexion.day,8,.06);
                    c.nib(q+now.z-dir*.012,q+now.z-dir*.002,1.29,.59,mix(complexion.day,cream,.49),.18);
                    c.nib(q-now.z*.43,q+now.x*.62,.62,.21,complexion.shadow,.48);
                }
                p=q;prev=now;
            }
        }
    }
    void portrait()const;
    void cap()const;
    void paint()const{
        officerLeg(0);officerLeg(1);uniform();
        for(int i=0;i<2;i++){sleeve(i);fingers(i);}
        portrait();cap();
    }
};
} // namespace wire::twins
