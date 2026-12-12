#pragma once
#include "body.hpp"

namespace wire::gull {
struct Rudder {
    const Brush& b;
    const Actor& a;
    Basis mount;
    double spread;
    explicit Rudder(const Brush& B):b(B),a(b.a),mount(a.spine){
        mount.p=mm(a.spine,-137.,-6.8,0.);
        mount.bank(-.35*a.bank+.033*std::sin(b.t*3.68+.43));
        mount.pitch(.008-.085*std::sin(2.53*b.t-.52)-.094*a.beat.w*std::sin(a.beat.phase-.72));
        mount.yaw(.101*a.bank+.047*std::sin(3.1*b.t+.321)-.05*a.look);
        spread=sat(.074+.62*std::abs(a.bank)+.38*a.beat.w*(1.-.54*std::sin(a.beat.phase))
                +.13*a.look+.09*std::sin(b.t*3.1)+.048*std::sin(b.t*1.31));
    }
    // Twelve oblong steering feathers. At the tip they separate and
    // flex independently. A thin crescent of ivory rolls over each quill.
    V pinion(int j,double u,double f,int face)const{
        double t=std::sin((j+.42)*2.25);
        double n=sat((u-.929-.018*t)/(.071-.018*t));
        double l=mix(.5,f,std::sqrt(sat(1-n*n)));
        double s=(j+l-6)/6.;
        double fan=82.+spread*58.;
        double e=std::abs(s);
        double x=-u*(182.6-5.8*e*e-jet(e)*spread*41.3+1.1*std::sin(4*s+1.4));
        double z=(27.*(1.-u)+fan*u)*s;
        double y=(4.25*std::sin(u*pi)-4.5*u)-(5.8+3*spread)*s*s*u;
        double edge=.125+.875*std::sqrt(sat(6.62*(1.-e)));
        y+=face*(.7+2.7*(1-u)+1.2*std::sin(pi*l))*edge-.72*e;
        y+=u*u*(.91*std::sin(9.1*s+4.7*b.t)+.86*std::sin(17*s-6.5*b.t+.39));
        return mm(mount,x,y,z);
    }
    static double jet(double u){return u*u*(1+.21*(1-u));}
    void fan()const{
        static constexpr double row[]{0,.2,.38,.49,.60,.72,.86,.932,.962,.987,1};
        int n=b.k<87?2:5,m=int(std::size(row));
        for(int face:{-1,1})for(int j=0;j<12;++j){
            Point edge[2][6];
            for(int i=0;i<m;++i){
                double u=row[i];
                auto p=edge[i%2],q=edge[1-i%2];
                for(int l=0;l<=n;++l){
                    double f=l/double(n),v=(j+f)/6.-1.;
                    V at=pinion(j,u,f,face);
                    double cast= (1.-smooth(.22,.74,u))*(1.-.32*std::abs(v));
                    double d=sq(2*f-1);
                    C white=b.down(mount.u*face,.035,cast*.26+d*.065,.18);
                    C c=mix(white,C(face>0?0xFFF8E1:0xF0E0C9),smooth(.58,.99,u)*.6);
                    double shade0=2.8*std::sin(j*4.1+.2)-2.7*d+3.1*std::sin(u*8+.22*j);
                    p[l]={at,b.cast(fix(shade(c,shade0)),at,mount.u*face)};
                    if(i&&l)b.tile(q[l-1],q[l],p[l],p[l-1]);
                    if(i&&face>0&&(l==0||l==n)&&(u>.89||j==0||j==11))
                        b.c.quad(q[l].p,p[l].p,pinion(j,u,f,-1),pinion(j,row[i-1],f,-1),mix(q[l].c,p[l].c,.5)*.95);
                }
            }
            if(b.fine<.05)continue;
            auto quill=[&](double frac,double a,double c,double w,C colour){
                b.pen([&](double f){return pinion(j,mix(a,c,f),frac,face);},11,w,colour,.27);
            };
            quill(.037,.21,.99,1.02,C(0x546775,(.49+.14*dice(773+j))*b.fine));
            quill(.13,.50,.96,.75,C(ivory,.91*b.fine));
            quill(.489,.37,.968,.83,C(0x637E8A,(.32+.14*dice(332+j))*b.fine));
            quill(.548,.43,.955,.62,C(ivory,.92*b.fine));
            b.pen([&](double f){return f<.5?pinion(j,.915+.17*f,.0,face):
                pinion(j,1.-.17*(f-.5),1.,face);},9,.8,C(lineBlue,.76*b.fine),.27);
        }
    }
    void cover(const Plumage& body)const{
        if(b.fine<.02)return;
        // A short white fan breaks the join of rump and rudder. Each
        // blade grows out of the skin and comes to rest on a rectrix.
        for(int f:{-1,1})for(int j=0;j<12;++j){
            double g=(j-5.5)/6.;
            double x0=mix(-102.,-155.,hash(j+772))+.7*std::sin(j);
            double end=.661+.063*hash(j+793)+.059*(1.-g*g);
            double tone=.32+.24*hash(271*j+61);
            auto point=[&](double u,double v){
                double tap=std::sqrt(sat(1-sq(sat((u-.79)/.21))));
                double dr=(v-.5)*tap;
                double theta=.968*(g+.312*dr);
                double angle=f>0?theta:pi-theta;
                V p=body.at(mix(x0,-216.,u),angle);
                V q=pinion(j,mix(.117,end,u),.5+1.64*dr,f);
                V lift=norm(mix(a.spine.u,mount.u,u));
                return mix(p,q,smooth(.03,.947,u))+lift*(f*(.00122+
                    (.0063+.0015*std::sin(v*pi))*std::sin(pi*u)));
            };
            Point row[2][5];
            for(int k=0;k<=10;++k){
                auto x=row[k%2],y=row[1-k%2];
                double t=k/10.;
                for(int l=0;l<=4;++l){
                    double v=l/4.;
                    V p=point(t,v),n=norm(mix(a.spine.u,mount.u,t))*f;
                    C q=b.down(n,f>0?.57*(1.-smooth(.16,.63,t)):0.,.019+.095*sq(2*v-1),.14);
                    q=mix(q,C(paper),.59*smooth(.47,.91,t));
                    q.a=b.fine*smooth(.015,.37,t)*(.93-.12*std::abs(g));
                    x[l]={p,b.cast(q,p,n)};
                    if(l&&k)b.tile(y[l-1],x[l-1],x[l],y[l],.17);
                }
            }
            b.pen([&](double u){return point(.31+.68*u,.02);},8,.82,C(0x40566C,tone*b.fine),.41);
            b.pen([&](double u){return point(.41+.58*u,.51);},8,1.16,C(ivory,.77*b.fine),.46);
        }
    }

    // The two last rows slip down the flank. A spread tail can be
    // considerably wider than the rump, exposing their soft fringes.
    void flanks(const Plumage& body)const{
        if(b.film<.02)return;
        for(int s:{-1,1})for(int i=0;i<8;++i){
            int id=261+i*371+s*32;
            int j=s>0?11:0;
            double g=(i+.5)/8.,start=-105.-33*hash(id+84);
            double end=.50+.099*hash(id+862)+.071*std::sin(g*pi);
            auto at=[&](double u,double z){
                double width=std::sqrt(sat(1-sq(sat((u-.74)/.26))));
                double v=g+width*(2*z-1)*(.109+.034*dice(id+53));
                V p=body.at(mix(start,-199.,u),s*mix(2.36,.75,v));
                double w=mix(.093,end,u);
                double r=.018+.26*sq(v-.53)+.36*smooth(.69,.98,u);
                V q=mix(pinion(j,w,s>0?1.-r:r,-1),pinion(j,w,s>0?1.-r:r,1),v);
                double h=std::sin(pi*u);
                return mix(p,q,smooth(.035,.93,u))
                    +a.spine.r*(s*(.00072+.0091*h)*(1.-.35*sq(2*v-1.)))
                    +mount.u*((2*v-1)*(.00072+.0023*h));
            };
            Point row[2][5];
            for(int k=0;k<=12;++k){
                double u=.5-.5*std::cos(k*pi/12.);
                auto p=row[k%2],q=row[1-k%2];
                for(int l=0;l<=4;++l){
                    double z=l*.25;
                    V here=at(u,z),normal=norm(a.spine.r*s+mount.u*(g*3.-1.5));
                    C base=b.down(normal,.053+.18*smooth(.47,.95,g),.035+.061*sq(2*z-1.),.21);
                    base=mix(base,C(0xFFF8E0),.42*smooth(.44,.93,u));
                    C c=b.cast(base,here,normal).alpha(b.film*smooth(.018,.32,u)*.97);
                    p[l]={here,c};
                    if(k&&l)b.tile(q[l-1],p[l-1],p[l],q[l],.23);
                }
            }
            b.pen([&](double u){return at(.21+.777*u,.92);},11,.94,
                  C(i%2==0?ivory:lineBlue,b.film*(i%2==0?.72:.35)),.44);
            b.pen([&](double u){return at(.13+.803*u,.47);},9,.81,C(0xFFFAE9,b.film*.73),.43);
        }
    }

    // Rolling sections make the scales of the folded feet pick up a
    // brief coral glint between the tail and the rising secondaries.
    void joint(V p,V q,double a0,double a1,int grooves,unsigned light)const{
        V dx=norm(q-p),dz=norm(cross(dx,a.spine.u)),dy=cross(dz,dx);
        auto pos=[&](double u,double v){
            V n=dy*std::cos(v)+dz*std::sin(v);
            double radius=mix(a0,a1,u)*(.94+.092*std::cos(tau*u));
            return mix(p,q,u)+n*radius;
        };
        if(b.k<124){b.c.taper(p,q,a0*2,a1*2,C(0xC28B77));return;}
        Point row[2][11];
        for(int j=0;j<=4;++j){
            double u=j*.25;
            auto x=row[j%2],y=row[1-j%2];
            for(int i=0;i<=10;++i){
                double v=tau*i/10.;
                V n=dy*std::cos(v)+dz*std::sin(v);
                C c=mix(C(0x784745),C(light),smooth(-.64,.75,dot(b.sun,n)));
                c=mix(c,C(0xFFC18F),.37*sat(std::abs(dot(n,a.spine.u))-.47));
                V at=pos(u,v);
                x[i]={at,b.cast(c,at,n,.62)};
                if(i&&j)b.tile(y[i-1],x[i-1],x[i],y[i]);
            }
        }
        if(b.k>298)for(int i=1;i<=grooves;++i){
            double u=(i+.17*dice(i+grooves))/(1.+grooves);
            b.pen([&](double t){return pos(u+.038*(t-.5),.23+2.74*t);},7,
                .62,C(0x6B3D38,b.film*.49),.47);
            b.pen([&](double t){return pos(u-.022+.038*(t-.5),.46+2.32*t);},7,
                .51,C(0xFFE6B2,b.film*.61),.47);
        }
    }
    void feet()const{
        if(b.k<42)return;
        for(int s:{-1,1}){
            // The ankle is nearly lost in the scarf of the underparts.
            // The three pink anterior toes lie folded against the fan.
            double fold= .42+.25*std::sin(3.17*b.t+s*.12)+.18*a.beat.w*std::sin(a.beat.phase+.45*s);
            double recoil= .09*std::sin(2.42*b.t+.52*s)+.054*a.beat.w;
            auto p=[&](double x,double y,double z){return mm(a.spine,x,y+recoil*(x+150.)*.5,s*z);};
            V heel=p(-131,-38,29),ankle=p(-200,-33.-4*fold,29.6+3*fold);
            V h=p(-152,-42.3,30);
            joint(heel,h,.0081,.0066,3,0xDFAB94);
            b.c.dot(h,.00617,C(0xCA826A));
            joint(h,ankle,.0065,.0049,7,0xDDA08B);
            b.c.dot(ankle,.0055,C(0xB97968));
            double d=10.1+5.43*fold;
            V mid[3],tip[3];
            for(int i=0;i<3;++i){
                mid[i]=p(-226+1.2*(i-1),-33.-4*fold+1.4*i,29.6+3*fold+(i-1)*d*.63);
                tip[i]=p(i==1?-259:i==0?-248:-252,-29.-4*fold+2.1*i,31.+4*fold+(i-1)*d);
            }
            for(int i=0;i<2;++i){
                V m=mix(mix(tip[i],tip[i+1],.47),ankle,.15)-a.spine.u*.0023;
                C shade0(0x955A55),light(0xE4AB92),base(0xC58570);
                b.c.tri(ankle,mid[i],mid[i+1],base,light,shade0);
                b.c.tri(mid[i],mid[i+1],m,light,base,shade0);
                b.c.tri(mid[i],tip[i],m,light,base,shade0);
                b.c.tri(mid[i+1],m,tip[i+1],base,shade0,light);
            }
            for(int i=0;i<3;++i){
                joint(ankle,mid[i],.00286,.0023,3,0xDAA085);
                joint(mid[i],tip[i],.00223,.0018,3,0xEDB296);
                V d=norm(tip[i]-mid[i]);
                b.c.taper(tip[i],tip[i]+d*.0044+a.spine.u*.001,.0032,.0014,C(0x694747));
                b.c.taper(tip[i]+d*.0043+a.spine.u*.001,tip[i]+d*.0051+a.spine.u*.0032,.0014,.00014,C(0x413239));
                b.nib(mid[i],tip[i],.89,.23,C(0xF8CCAC,.85),.49);
            }
        }
    }
    void draw(const Plumage& body)const{fan();feet();cover(body);flanks(body);}
};
}
