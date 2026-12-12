#pragma once
#include "epibionts.h"
namespace cetus {

// Crowns are built as six uneven compartments. Each folds back three
// times. Alternating light and dark ribs belong to the radial shell wall.
// The yellow-grey opercular membrane is well below the broken rim.
template<class Sink>struct Coronula:Features<Sink>{
    using F=Features<Sink>;
    using F::sink;using F::g;using F::p;using F::baby;using F::macro;
    using F::close;using F::shadow;using F::see;using F::pixels;
    using F::tri;using F::sheet;using F::surface;
    Coronula(Sink&sink,const Stage&g,const Pose&p):F(sink,g,p){}
    // An irregular raised collar of epidermis grows between the folds.
    // Follow the fillet over the rolling surface rather than wrapping
    // a planar contact shadow across both faces of the foil.
    void seat(const Recruit&b,const BedPoint&bed,float du,float dv,float keep,int n){
        if constexpr(shadow)return;
        int nr=b.vacant?10:n<14?5:8;
        float turn=TAU*h(b.id,65);
        float r=b.radius*keep;
        int region=(int(b.m.field)<<16)|b.id;
        float e=.0031f;
        V slope=(b.m.shift(0,e).point(p)-b.m.shift(0,-e).point(p))/(2.f*e*p.scale);
        float sy=dot(slope,bed.across),sx=dot(slope,bed.along);
        if(abs(sy)<.12f*dv)sy=copysignf(dv*.12f,sy);
        sheet(nr,n,[&](int i,int j){
            float f=i/float(nr),a=TAU*j/n;
            float t=b.vacant?1.68f*f:.753f+.932f*f;
            float rag=.082f*sinf(3*a+turn)+.061f*sinf(7*a-.91f*turn);
            float rad=t*r*(1+rag),x=cosf(a)*rad,y=sinf(a)*rad;
            auto site=[&](float x,float y){
                return b.m.shift((x-y*sx/sy)/du,y/sy);
            };
            Mooring m=site(x,y);
            if(m.field==WING&&rad>.005f){
                float inv=rad*p.scale/max(.0002f,len(m.point(p)-bed.p));
                float geodesic=clip(.154f+.825f*inv,.612f,1.146f);
                m=site(x*geodesic,y*geodesic);
            }
            V point=m.point(p);
            float h=(.128f+.074f*sinf(5*a+turn)+.047f*sinf(17*a-turn))*bell((t-1.07f)/.226f)
                   +.046f*bell((t-1.319f)/.091f)-.073f*ss(1.411f,1.618f,t);
            if(b.vacant)h=.109f*bell((t-.978f)/.159f)+.042f*bell(t/.807f)-.081f*ss(1.321f,1.615f,t);
            V orig=point+bed.n*(h*r*p.scale);
            V pos=orig;
            if(!b.vacant){
                V ledge=bed.p+(bed.along*x+bed.across*y+bed.n*(r*(.033f+.79f*h)))*p.scale;
                pos=mix(ledge,orig,ss(.839f,1.349f,t));
            }
            V blend=0;
            if(t>1.123f){
                float sx,sy;blend=m.frame(p,sx,sy).n*ss(1.123f,1.453f,t);
            }
            return Vertex{pos,blend,{m.u,m.v,t}};
        },Ink(b.vacant?HEALED:CUFF,b.m.side,region),true);
    }
    // Sample the wall at growth changes rather than spacing the rows evenly.
    // Upper-wall erosion produces a small irregular scallop at each septum.
    void shell(const Recruit&b){
        const auto&m=b.m;
        int id=b.id,k=m.side;
        bool fin=m.field==WING,hero=macro&&fin&&k<0;
        float keep=ss(.837f+.134f*h(id,973),.18f+.216f*h(id,57),p.loss);
        if(p.loss>.164f){
            float margin=m.field==HIDE?p.margin(m.u,m.v,m.side):
                foilLimit(m.u,.5f-.5f*cosf(m.v),sinf(m.v),m.side,m.field==TAIL)-p.loss;
            keep*=ss(.002f,.137f,margin);
        }
        if(keep<.012f)return;
        if constexpr(shadow){
            if(b.vacant||b.radius<(hero?.0125f:.0201f))return;
        }
        V pt=m.point(p);
        float radius=b.radius*keep,sw=2*radius;
        if(!see(pt,(fin?3.11f:2.42f)*radius))return;
        float dia=pixels(pt,sw);
        if(!shadow&&dia<.56f)return;
        float du,dv;
        BedPoint bed=m.frame(p,du,dv);
        if(len2(bed.n)<.32f)return;
        float rad=radius*p.scale;
        // Reject only after accounting for the full height of a tilted wall.
        if(!shadow&&dot(bed.n,un(g.cam.p-pt))<-.875f&&m.field==HIDE)return;
        // Keep a fixed sampling lattice throughout a close passage. Even
        // on the far side of a moving crest, its fluting should never
        // swap from one set of subdivisions to another as it turns.
        bool portrait=close&&m.field==HIDE&&k<0&&((p.mode==FALLEN&&p.s<17.f)||
                                 (p.mode==BED&&p.s>69.97f&&p.s<79.f));
        float detail=hero?b.radius*4520.f:portrait?b.radius*1740.f:dia;
        if constexpr(!shadow){
            bool contact=hero?b.radius>.0031f||b.vacant:detail>5.67f;
            if(contact)seat(b,bed,du,dv,keep,detail>55.f?44:detail>27.f?32:detail>14.f?19:12);
            if(b.vacant)return;
        }
        RNG rng(key(id,391));
        float turn=rng(-PI,PI),worn=rng(.0f,1);
        float ht=rad*rng(.697f,1.205f);
        float aspect=rng(.807f,1.046f);
        float twist=rng(-.132f,.096f);
        float lean=rng(.012f,.161f);
        float slant=rng(-.141f,.185f);
        float major=rng(-.034f,.064f);
        float arch=rng(.051f,.127f);
        float chip=rng(-PI,PI);
        V s=bed.along*cosf(turn)+bed.across*sinf(turn);
        V t=bed.across*cosf(turn)-bed.along*sinf(turn);
        V up=bed.n+s*lean+t*slant;
        auto local=[&](float a,float x,float y){
            float bury=.081f+.055f*worn;
            return bed.p-bed.n*(bury*rad)+up*(ht*y)+(s*(x*cosf(a))+t*(aspect*x*sinf(a)))*rad;
        };
        if constexpr(shadow){
            int n=hero?10:6,nv=hero?4:2;
            sheet(nv,n,[&](int i,int j){
                float q=i/float(nv),a=TAU*j/n;
                float r=i==nv?0:1.f-.141f*q;
                float y=i==0?-.21f:i==nv?.88f:.689f+q*.339f;
                return Vertex{local(a,r,y),0,{a,q,0}};
            },Ink(PLATE,k,id),true);
            return;
        }
        int nc=detail>97?144:detail>54?108:detail>27?72:detail>14?42:detail>7?24:detail>3?12:8;
        if(hero)nc=max(nc,b.radius>.016f?108:b.radius>.007f?66:18);
        constexpr float wall[14][2]={
            { .641f,-.51f},{.921f,-.143f},{1.041f,.107f},{1.033f,.361f},
            {1.009f,.596f},{.959f,.767f},{.917f,.898f},{.833f,.974f},
            {.711f,1.012f},{.603f,.977f},{.521f,.889f},{.477f,.762f},
            {.434f,.556f},{.367f,.286f}
        };
        constexpr int shortWall[]={0,3,6,8,10,13};
        constexpr int lowWall[]={0,5,8,13};
        int nv=detail>19.f?13:detail>6.f?5:3;
        auto stratum=[&](int row,float u){
            float q=row/13.f,theta=TAU*u;
            float y=wall[row][1],r=wall[row][0];
            float rift=6.f*theta+.524f*sinf(3.f*theta+turn)+.375f*sinf(5.f*theta-turn);
            float channel=bell(tooth(.5f+rift/TAU)/.084f);
            float flute=3.f*rift+.486f*sinf(7*theta+turn)+.39f*sinf(theta*11.f-turn)+.43f*sinf(2.f*theta+4.f*y);
            float fold=ss(-.84f,1.f,cosf(flute));
            float bevel=ss(.246f,.633f,q);
            float salt=1+.061f*sinf(3*theta+turn)+.042f*sinf(5*theta-.85f*turn)+
                    .024f*sinf(9*theta+1.4f*turn)+major*cosf(theta*2);
            r*=salt*(1-.133f*channel-.053f*fold+.019f*sinf(theta*33.f+y*2.56f));
            r*=1-.04f*bevel*sinf(theta*4+turn);
            float damage=(.088f+.209f*worn)*q4(sq(sat(.5f+.5f*cosf(theta-chip))));
            float seam=.13f*channel+.071f*fold-.063f*cosf(6.0f*theta-.522f);
            y+=bevel*(arch*sinf(4*theta+turn)+.0181f*sinf(15*theta-turn)-seam-damage+
                     .026f*sinf(29.f*theta+turn)*(.3f+.7f*worn));
            float strut=ss(.105f,.237f,q)*(1-channel*.871f)*(1-.412f*fold);
            return Vertex{local(theta+twist*y,r,y),0,{u,q,strut}};
        };
        sheet(nv,nc,[&](int i,int j){
            int row=nv==13?i:nv==5?shortWall[i]:lowWall[i];
            return stratum(row,j/float(nc));
        },Ink(PLATE,k,id),true);
        if constexpr(!shadow){
            // Harvest an attachment from the very same folded wall
            // as the one seen by the lens. A tangent circle misses some
            // of the deeply eroded flutes by several millimetres.
            auto wallFoot=[&](float angle,float row){
                float phi=angle-turn;
                float theta=atan2f(sinf(phi)/aspect,cosf(phi))-.47f*twist;
                float col=fr(theta/TAU)*nc;
                int i=int(row),j=int(col);
                auto onRow=[&](int r){
                    return mix(stratum(r,j/float(nc)).p,stratum(r,(j+1)/float(nc)).p,col-j);
                };
                return mix(onRow(i),onRow(i+1),row-i);
            };
            tenants(*this,b,bed,du,dv,rad,wallFoot);
        }
        int nt=nc>39?36:nc>16?17:10;
        int nr=detail>=17.f?5:2;
        sheet(nr,nt,[&](int i,int j){
            float r=i/float(nr),a=TAU*j/nt;
            float x=r*cosf(a),z=r*sinf(a);
            float y=.559f-.157f*sq(r)+.021f*sinf(7*a)*r;
            y+=.045f*ss(.1f,.48f,abs(x))-.056f*bell(x/.092f);
            return Vertex{local(a,.505f*r,y),0,{x,z,r}};
        },Ink(PIT,k,id),true);
        if(detail<19.f)return;
        for(int side:{-1,1}){
            int nx=7,ny=9;
            sheet(nx,ny,[&](int i,int j){
                float a=i/float(nx),c=j/float(ny),z=(a-.523f)*1.19f;
                float taper=powf(max(0.f,sinf(a*PI)),.69f);
                float x=side*(.034f+.323f*c*taper+.048f*a);
                float y=.526f+.103f*taper*(1-c*c)+.048f*bell((c-.19f)/.164f);
                V pos=bed.p-bed.n*((.081f+.055f*worn)*rad)+up*(ht*y)+(s*x+t*z)*(.504f*rad);
                return Vertex{pos,0,{x,z,c}};
            },Ink(SCUTE,k,id));
        }
    }
    void all(){
        this->portrait();
        if(baby||p.loss>.982f)return;
        for(const auto&b:colony(p.mode==MOTHER).shells)shell(b);
    }
};
}
