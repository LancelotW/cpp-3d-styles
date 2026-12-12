#pragma once
#include "sail.hpp"
#include "body.hpp"
namespace wire::gull {

struct Dressing {
    const Wing& wing;
    const WingRig& r;
    const Brush& b;
    const Plumage& plumage;
    const Actor& actor;
    int s;
    explicit Dressing(const Wing& w,const Plumage& p):wing(w),r(w.r),b(w.b),plumage(p),actor(b.a),s(w.side){}

    // At the limit of resolution the underside of a wing is a single
    // dark incision following the elbow, with a lamp of white at the root.
    void distance()const{
        double q=1-smooth(65,255,b.k);
        if(q<=.001)return;
        double far=1-smooth(27,78,b.k);
        V pt=r.sheet(.12,0,+1);
        for(int i=1;i<=26;++i){
            V end=r.sheet(i,.001,+1);
            double u=i/26.;
            double w=1.12-.29*u+.41*far;
            b.c.nib(pt,end,w,w-.035,C(0x172C40,.88*q),.40);
            pt=end;
        }
        for(int i=1;i<=9;++i){
            V end=r.sheet(26.,i/9.,1);
            b.c.nib(pt,end,1.23,.99,C(0x162534,.99*q),.42);
            pt=end;
        }
        V a=r.point(0,.51,.996,-1);
        for(int j=1;j<26;++j){
            V c=r.point(j,.51,.996,-1);
            b.c.nib(a,c,.77,.78,C(0x27374B,q*(.48+.20*far)),.21);
            a=c;
        }
        if(s>0){
            V p=actor.spine(.169,.009,0),d=actor.spine(-.16,-.025,0);
            b.c.nib(p,d,1.38,.87,C(lineDark,q*.86),.31);
            b.c.nib(mm(actor.skull,48,0,0),actor.spine(.044,.025,0),1.50,.79,C(ivory,.96*q),.67);
        }
    }

    static double endShape(double u,double start,double sharp){
        double f=sat((u-start)/(1-start));
        return std::sqrt(sat(1.-std::pow(f,sharp)));
    }
    // The three sets of coverts tilt out from one another and meet in
    // broken arcs running the breadth of the arm. Their arrangement is
    // recognisably different from the stiff, longer flight feathers.
    void shingle(int face,int rank,int id,double centre,double width,double from,double to,double rake)const{
        int seed=(rank+1)*1975+id*311+s*812+face*16381;
        double tone0=dice(seed+17),dark=dice(seed+22),silence=hash(seed+332);
        double hand=smooth(15,24,centre);
        double lay=smooth(0.,.9,hand);
        double lift=(.23+rank*.74)*(.58+.43*hash(seed+36))*(1.-.18*hand);
        double y0=.2+.75*rank;
        double ripple=.19*std::sin(actor.t*6.71+.8*centre+.31*s);
        double wet=1.-.38*rank+.28*tone0;
        double crest= .61+.19*hash(seed+219);
        double tip=1.95+.47*dice(seed+716);
        double bend=.14*dice(seed+206)+.17*rake;
        auto uv=[&](double t,double v){
            double p=(2*v-1)*endShape(t,crest,tip)*(.82+.18*std::sin(t*2.65));
            double mid=centre+rake*(t-.55)+bend*4*t*(1-t);
            double span=std::clamp(mid+width*p,.05,25.989);
            double u=mix(from,to,t)+p*(.016+.024*hand)*(1.-.7*t);
            double d= (y0+lift*(.7+.27*std::sin(pi*t))+.51*(1.-p*p)+.16*ripple)
                   *(.49+.51*smooth(.0,.34,t));
            return V{span,std::max(.002,u),d};
        };
        auto at=[&](double u,double v){
            V p=uv(u,v);return r.sheet(p.x,p.y,face,p.z);
        };
        // Light is picked up on one side of every curving vane, and
        // its opposite edge carries a little pool of spent blue wash.
        double inky=(face>0?1.:.65)*(.38+.23*wet+.14*dice(seed+838))*b.film;
        V middle=at(.61,.48);
        V nor=norm(cross(at(.8,.49)-at(.27,.49),at(.53,.87)-at(.53,.13)))*double(face*s);
        double facing=dot(b.facing(middle),nor);
        if(facing<-.58)return;
        C root=b.down(nor,face>0?.953:.055,.045+.017*rank,.14);
        C tipC=b.down(nor,face>0?(rank?.77:.86):.012,.0,.23);
        double sun=dot(nor,b.sun);
        double value=(face>0?1.:.8)*(.76+.11*silence);
        double age=(1-smooth(16,25,centre))*.47;
        root=shade(root,4.4*dark-1.9*rank);
        tipC=shade(tipC,4.6*tone0+2.75*dark-2.6*rank);
        tipC=mix(tipC,C(0xFFE8B5),.23*sat(sun+.24)*(.8+age));
        double shadow=(.52-.18*rank)*(.83+.49*dice(seed+731));
        // A displaced penumbra belongs to the wing, under the free edge.
        if(rank<2&&inky>.03){
            b.pen([&](double f){
                double a=std::sin(pi*f),u=.65+.35*a,v=f<.5?.013:.987;
                V p=uv(u,v);
                return r.sheet(p.x,p.y+.011+.005*a,face,.17+.7*rank);
            },10,1.91+.72*silence,C(0x3A5368,inky*shadow),.24,.12,.22);
        }
        static constexpr double knots[]{0,.235,.48,.665,.78,.89,.957,.993,1.};
        Point bands[2][5];
        for(int j=0;j<int(std::size(knots));++j){
            double u=knots[j];
            auto prev=bands[1-j%2],next=bands[j%2];
            for(int i=0;i<=4;++i){
                double v=i/4.,p=2*v-1;
                V pt=at(u,v);
                double score= -6.*p*p+(4.9+1.7*tone0)*p+2.2*std::sin(7.*u+.49*id)+2.7*dark;
                C q=shade(mix(root,tipC,smooth(.34,1.,u)),score);
                double alpha=b.film*value*smooth(.0,.29,u);
                if(centre>22)alpha*=1-.51*lay;
                q.a=sat(alpha*.94);
                next[i]={pt,b.cast(fix(q),pt,nor)};
                if(i&&j)b.tile(prev[i-1],next[i-1],next[i],prev[i],.085);
            }
        }
        if(inky<.025)return;
        double glint=.52+.34*std::sin(.71*id-2.7*dark);
        b.pen([&](double u){return at(.17+.781*u,.36+.15*u);},6,
            .61+.3*silence,C(lineBlue,.58*inky),.29,.23,.04);
        if(shine(seed))b.pen([&](double u){return at(.32+.638*u,.51+.08*u);},6,
            .83+.31*silence,C(ivory,inky*(.67+.3*tone0)),.32,.34,.1);
        b.pen([&](double f){return at(.34+.645*f,.027);},7,.81+.31*silence,
            C(0x374F62,inky*(.53+.53*silence)),.31,.04,.28);
        // Break a scallop with dry white just where it lifts.
        if(silence>.23)b.pen([&](double f){return at(.591+.395*f,.952);},6,
            .63+.51*glint,C(0xFFFFE8,inky*(.63+.36*glint)),.39,.09,.24);
        if(rank==0&&b.close>.016){
            for(int i=0;i<3;++i){
                double off=.38+.43*hash(seed+482+17*i);
                b.pen([&](double f){return at(off+.129*f,.46+f*(i==1?-.411:.478));},3,
                  .58,C((i==2)?0xF5F3DF:lineBlue,b.close*inky*.65),.39);
            }
        }
    }
    static bool shine(int i){return hash(i+390)>.27;}
    void coverts(int face)const{
        if(b.film<.018)return;
        for(int rank=0;rank<3;++rank){
            int count=rank==0?25:rank==1?30:34;
            double step=rank==0?1.:rank==1?.81:.68;
            double start=rank==0?.71:rank==1?.49:.64;
            for(int i=0;i<count;++i){
                int seed=i*231+rank*5861+face*72+s*613;
                double y=start+step*i+.07*dice(seed);
                double palm=smooth(13,24,y);
                double span=std::sin(.376*y-1.6);
                double end=(rank==0?.572:rank==1?.384:.207)+.038*dice(seed+2);
                end+=.036*span-.18*palm/(1+.59*rank)-.038*bell(y,1.,3.3);
                if(face<0)end+=.024;
                double begin=rank==0?.183:rank==1?.069:.013;
                begin=std::max(.009,begin+.014*dice(seed+3)-.058*palm/(1.+rank));
                double rake=(.38+.12*dice(seed+4))*(1-2*bell(y,13,4.9))+.35*palm;
                double width=step*mix(.505,.632,hash(seed+5));
                shingle(face,rank,i,y,width,begin,end,rake);
            }
        }
    }
    // At the wrist three narrow feathers turn across the regular rows.
    void alula(int face)const{
        if(b.close<.01)return;
        for(int j=2;j>=0;--j){
            double z0=14.98+.21*j,z1=23.18-.67*j;
            auto p=[&](double u,double v){
                double s=mix(z0,z1,u),q=.008+.041*j+.142*std::pow(u,1.65);
                q+=.025*(2*v-1)*std::sin(pi*std::pow(u,1.46));
                double lift=3.25+.87*(2-j)+4.6*u*r.w*r.recovery;
                return r.sheet(s,std::max(q,.001),face,lift*(.32+.68*std::sin(.71*pi*u)));
            };
            double alpha=(face>0?.63:.23)*b.close;
            V normal=norm(cross(p(.7,.5)-p(.5,.5),p(.6,.2)-p(.6,.8)))*double(s*face);
            C base=b.cast(b.down(normal,face>0?1.:.30,.13,.16),p(.58,.5),normal);
            C a=shade(base,-4).alpha(alpha),q=shade(base,14).alpha(alpha);
            for(int i=0;i<16;++i){double u=i/16.,v=(i+1)/16.;
                b.c.quad(p(u,0),p(v,0),p(v,1),p(u,1),q,q,a,a,.19);}
            b.pen([&](double u){return p(u,.932);},16,1.01,C(lineDark,alpha*.85),.49);
            b.pen([&](double u){return p(u,.18);},16,.92,C(ivory,alpha),.43);
        }
    }
    // Keep the sweep of the leading edge quiet. A little contour work
    // on the upper arm gives way to a few handfuls of bright hairs.
    void weather(int face)const{
        if(b.film<.02)return;
        for(int i=0;i<216;++i){
            int seed=1281+17*i+s*67+face*443;
            double si=1+22.7*hash(seed+5),u=.008+.5*std::pow(hash(seed+61),2.1);
            double dv=(.02+.081*hash(seed+231))*(1.-.39*smooth(18,26,si));
            double ds=.29*dice(seed+11)+.39*smooth(9,19,si);
            double rise=.23+1.75*smooth(.55,.023,u);
            C colour=hash(seed+82)<.46?C(ivory,.64):C(lineBlue,.36);
            b.pen([&](double f){return r.sheet(si+ds*f,u+dv*f,face,rise);},4,.39+.53*hash(seed+58),
                    colour.alpha(b.film*hash(seed+29)),.41,.21,.026);
        }
    }
    void draw()const{
        distance();
        for(int face:{+1,-1}){coverts(face);alula(face);weather(face);}
    }
};
}
