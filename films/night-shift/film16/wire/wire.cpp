#include "anchorage.h"
#include "stays.h"
namespace wire {
namespace rig {
static void stays(Canvas&p,const Frame&f){
    for(int end:{0,1})for(int sign:{-1,1}){
        Guy guy(f,end,sign);
        V hang=guy.hang,a=guy.a,b=guy.b;
        bool prior=false,wasSteep=false;
        for(int j=0;j<Guy::steps;++j){
            V A=guy.at(j/double(Guy::steps)),B=guy.at((j+1.)/Guy::steps);
            if(!p.visible((A+B)*.5,.46)){prior=false;continue;}
            auto l=p.project(A),r=p.project(B);
            double d=.004*(l.k+r.k);
            C twine(0x4f4340,.58+.38*smooth(.7,2.,d));
            double width=max(.59,l.k*.008);
            p.ruling(A,B,width,max(.59,r.k*.008),twine,.08);
            bool steep=abs(l.y-r.y)>abs(l.x-r.x);
            // A nearly end-on brace can pass through a right angle in the
            // drawing. Close the tiny mitre where the scan axis changes.
            if(prior&&steep!=wasSteep)p.speck(A,.5*width,twine,.08);
            prior=true;wasSteep=steep;
            if(d>.92)p.ruling(A+Y*.0025,B+Y*.0025,.00193*l.k,.00193*r.k,
                C(0xdac090,.38*smooth(.92,1.76,d)),.13);
        }
        if(p.visible(a,.21)){
            // Bracing stays attach below a narrow unbroken walking surface.
            p.line(a,hang-Y*.007,.015,0x403738);
            p.line(a-X*.038,a+X*.038,.022,0x423a3c);
            p.line(a-X*.030+Y*.003,a+X*.028+Y*.003,.011,0xc49962);
            for(int i:{-1,1}){
                V q=hang+X*(.019*i);
                p.line(q-Y*.006,q+Z*(.012*sign)-Y*.024,.0078,0x56463f);
                p.dot(a+X*(i*.022)+Z*(.006*sign),.0052,0x282630);
            }
        }
        if(!p.visible(b-Y*.40,1.10))continue;
        double deck=end?northDeck:southDeck;
        V c={b.x,deck,b.z};
        // A cleat on a pair of iron flats. The two ends return through
        // a small open turnbuckle and around a thimble.
        p.box(c+V{-.14,0,-.135},c+V{.14,.066,.135},0x735e4b,0x443538,0x44373d);
        V d=norm(a-b),w=norm(cross(d,Y));
        for(int j:{-1,1}){
            V q=c+w*(.054*j);
            p.line(q,b+w*(.020*j),.058,0x3d3940);
            p.line(q+Z*.014,b+w*(.020*j)+Z*.014,.012,0xc49259);
            p.dot(q+Y*.078,.028,0x524239);
            p.line(b+d*.105,b+d*.202+w*(j*.031),.024,0x53413a);
            p.line(b+d*.202+w*(j*.031),b+d*.48+w*(j*.031),.016,0x4d4141);
            p.line(b+d*.48+w*(j*.031),b+d*.532,.023,0x5f4f45);
        }
        p.line(b,b+d*.137,.037,0x4c4340);
        p.line(b+d*.47,b+d*.68,.035,0x584843);
        p.line(b+d*.497+Y*.011,b+d*.653+Y*.011,.012,0xdba667);
        p.dot(b,.048,0x5d5245);
        p.dot(b+Y*.015,.031,0xc5985f);
    }
}

struct Rib {
    V centre,radial,tangent,binormal;
};
struct Crown { V pos;C c;double facing; };
static C metal(double n,double half,double edge,double age,double shade){
    double light=sat(.295+.65*n+.21*age);
    double spec=smooth(.79,1.012,half)*(.31+.34*age);
    double key=smooth(.21,-.02,edge);
    C c=mix(C(0x262532),C(0x9e917c),light);
    c=mix(c,C(0xffe4ae),spec);
    c=mix(c,C(0x181c24),key*.76);
    return cold(c,.71*shade);
}
static void strand(Canvas&p,const Frame&f,const Cast&oc,V a,V b,double scale,double lo,double hi){
    // Six strands, each with its own helical centreline. The outer wires
    // are laid the opposite way to the strand and shine independently as
    // one shoe rolls through the plane of the light.
    V t=norm(b-a),u=norm(cross(Z,t)),v=cross(t,u);
    constexpr double lay=tau/.153,core=.00662,tube=.003745;
    double width=scale*2*cableRadius;
    double lift=smooth(5.1,9.6,width);
    // Retain identical knots through the pull away. The underside of a shoe
    // can introduce a new bend anywhere between fixed samples, but must not
    // shift a single fine counterlaid highlight along the adjacent steel.
    constexpr int count=34,rings=10;
    V grid[count+1];
    int steps=0;
    grid[0]=a;
    for(int j=1;j<count;++j){
        double x=mix(lo,hi,j/double(count));
        if(x>a.x+1.e-9&&x<b.x-1.e-9)grid[++steps]=mix(a,b,(x-a.x)/(b.x-a.x));
    }
    grid[++steps]=b;
    double visibility=smooth(16.,39.,width);
    double ca[rings+1],sa[rings+1];
    for(int i=0;i<=rings;++i){ca[i]=std::cos(tau*i/rings);sa[i]=std::sin(tau*i/rings);}
    for(int h=0;h<6;++h){
        Rib last{};
        Crown ring[rings+1],previous[rings+1];
        double phase=0;
        for(int j=0;j<=steps;++j){
            V axis=grid[j];
            double turn=axis.x*lay+h*tau/6;
            V n=u*std::cos(turn)+v*std::sin(turn);
            Rib q{axis+n*core,n,norm(t+cross(t,n)*(lay*core)),{}};
            q.binormal=cross(q.tangent,n);
            V eye=norm(f.cam.eye-q.centre),half=norm(eye+f.sun);
            double age=noise(axis.x*81.,3*h+17);

            for(int i=0;i<=rings;++i){
                V N=q.radial*ca[i]+q.binormal*sa[i];
                double face=dot(N,eye);
                V pos=q.centre+N*tube;
                C c=metal(dot(N,f.sun),dot(N,half),face,age,oc.shade(pos));
                ring[i]={pos,c.alpha(lift),face};
                if(j&&i){
                    auto& A=previous[i-1];auto& B=previous[i];
                    auto& C=ring[i];auto& D=ring[i-1];
                    if(max({A.facing,B.facing,C.facing,D.facing})>-.063)
                        p.quad(A.pos,B.pos,C.pos,D.pos,A.c,B.c,C.c,D.c,.002);
                }
            }
            double next=-axis.x*179.8+h*1.303;
            if(j&&visibility>0&&dot(n,eye)>-.31){
                for(int s=0;s<9;++s){
                    double from=phase+s*tau/9,to=next+s*tau/9;
                    V U=last.radial*std::cos(from)+last.binormal*std::sin(from);
                    V V0=q.radial*std::cos(to)+q.binormal*std::sin(to);
                    double nearSide=dot(V0,eye);
                    if(nearSide<-.12)continue;
                    V E=last.centre+U*.003781,F=q.centre+V0*.003781;
                    double occ=oc.shade((E+F)*.5);
                    double sun=dot(V0,f.sun);
                    double glint=smooth(.52,.986,dot(V0,half));
                    double value=noise(F.x*206,17*s+h);
                    double gain=visibility*smooth(-.1,.18,nearSide);
                    C edge=wash(C(0x211e29),14.*sun+21.*value);
                    p.line(E,F,.00077,edge.alpha(gain*(.56+.34*age)),.033);
                    V off=cross(q.tangent,V0)*.00052;
                    C wash=mix(C(0x605a55),C(0xffe7bb),sat(.27+.46*sun+.24*glint+.17*value));
                    wash=cold(wash,.68*occ);
                    p.taper(E+off,F+off,.00062,.00051,wash.alpha(.91*gain),.053);
                    double flash=smooth(.34,.47,glint)*smooth(.36,.50,value);
                    if(flash>0.)
                        p.taper(E+off,F+off,.00019,.00073,C(0xfff2cb,gain*flash*glint*(1.-occ)),.092);
                }
            }
            phase=next;last=q;
            std::copy_n(ring,rings+1,previous);
        }
    }
}
}
void paintWire(Canvas&p,const Frame&f){
    using namespace rig;
    Cast occlusion(f);
    Saddle(p,f,occlusion,false).draw();Saddle(p,f,occlusion,true).draw();
    stays(p,f);
    // Keep the helical mesh tied to the two buildings. Only the piece
    // carrying the load needs an extra vertex. No span crosses a bearing
    // or the little angle under the performer's sole.
    struct Part {V a,b; double ka,kb,lo,hi;};
    std::vector<Part> pieces;
    pieces.reserve(762);
    double pressure=std::clamp(f.load.x,0.,span);
    V previous=cable(-2.195,f);
    auto pin=[&](double x,double lo,double hi){
        if(x-previous.x<1.e-9)return;
        V next=cable(x,f);
        if(p.visible((previous+next)*.5,.071))pieces.push_back({previous,next,p.project(previous).k,p.project(next).k,lo,hi});
        previous=next;
    };
    auto rope=[&](double x0,double x1,int n){
        for(int i=1;i<=n;++i){
            double x=mix(x0,x1,i/double(n));
            double lo=previous.x;
            if(lo<pressure&&pressure<x)pin(pressure,lo,x);
            pin(x,lo,x);
        }
    };
    rope(-2.195,0.,36);
    rope(0.,span,688);
    rope(span,span+2.195,36);
    auto width=[](double k){
        double d=max(1.05,k*.0209);
        return d*(1.-.052*smooth(5.,11.,d));
    };
    for(auto& piece:pieces){
        p.ruling(piece.a,piece.b,width(piece.ka),width(piece.kb),0x22212a,.002);
    }
    for(auto& piece:pieces){
        double k=(piece.ka+piece.kb)*.5,wt=k*.0209;
        double w=smooth(1.58,4.1,wt)*(1.-smooth(5.3,9.,wt));
        if(w>.001){
            V edge=.0061*Y;
            p.ruling(piece.a+edge,piece.b+edge,.0057*piece.ka,.0057*piece.kb,C(0xaf9778,w*.77),.19+.0018*k);
        }
    }
    for(auto& [a,b,ka,kb,lo,hi]:pieces){
        double k=(ka+kb)*.5;
        if(k*.0209>5.1)strand(p,f,occlusion,a,b,k,lo,hi);
    }
}
}
