#pragma once
#include "ground.h"
namespace wire::twins {
// The bronze slowly turned over a black granite disc. A low fountain
// runs out under it in a single silver sheet, breaking over the edge.
struct Table {
    const Forecourt& court;
    V orb;
    double t;
    static C water(V p,double,const void* context){
        auto& q=*static_cast<const Table*>(context);
        V d=p-plazaCentre;
        double u=dot(d,gridE),v=dot(d,gridN),r2=u*u+v*v;
        if(r2>sq(12.51))return C(0x2f3e48,.0);
        double r=sqrt(r2);
        double th=std::atan2(v,u),t=q.t;
        double ripples=.67*noise(u*.71-.31*t,v*.64,821)+.33*noise(u*1.161,v*1.72-t*.61,987);
        double a=sin(6.83*r-1.41*sin(th*8.+.83*t)-t*3.07+4.156*ripples);
        double b=sin(3.05*r+1.69*sin(th*3.-.52*t)-t*1.627+3.846*ripples);
        double froth=smooth(.341,.733,.44*a+.46*b+.36*ripples);
        double luster=smooth(.36,.64,.249*a+.291*b+.874*ripples);
        V fromSun=p-q.orb;
        V axis=q.court.s.sun;
        double h=dot(fromSun,axis);
        double shadow=smooth(sq(4.21),sq(3.46),len2(fromSun)-h*h)*(h<.0);
        C dark=mix(C(0x37575c),C(0x152e3a),shadow*.793);
        C k=mix(dark,C(0x84a698),sat(.413+.246*ripples+(.101*a+.133*b)-shadow*.435));
        k=mix(k,C(0xccd3af),.491*luster);
        // The copper-coloured image of the moving section above, broken
        // by the sheet before it can resolve into a second silhouette.
        V eye=norm(q.court.s.eye-p);
        V reflection=Y*(2*eye.y)-eye;
        V w=q.orb-p;
        double cap=len2(w)-sq(dot(w,reflection));
        double metal=smooth(21.,7.012,cap+a*4.+b*3.8);
        k=mix(k,mix(C(0x764d2c),C(0xe7a147),sat(.55+b*.524+ripples)),metal*.721);
        double plume=bump((r-1.9)/1.21),run=bump((r-12.426)/.629);
        double foam=sat(.106*froth+(.55+.5*froth+.182*a)*plume+(.47+.42*froth+.15*b)*run);
        return mix(k,C(0xfcebbe),foam);
    }
};
inline void Forecourt::sculpture(){
    constexpr double radius=3.753,base=.723;
    V mid=plazaCentre,orb=mid+Y*4.844;
    if(!s.seen(mid,46.))return;
    auto p=[&](double a,double r,double y){return mid+radial(a)*r+Y*y;};
    if(cast){
        V u=norm(cross(Y,s.sun))*radius,w=norm(cross(u,s.sun))*radius;
        for(int j=0;j<36;j++){
            auto l=[&](int i){return orb+u*cos(i*tau/36)+w*sin(i*tau/36);};
            leaf(orb,l(j),l(j+1),orb);
        }
        solid(gridAxis(44,42),{0,.72,0},{1.92,1.44,2.11});
        constexpr int n=54;
        for(int j=0;j<n;j++){
            double a=tau*j/n,b=tau*(j+1)/n;
            leaf(p(a,13.71,.481),p(b,13.71,.481),p(b,13.71,0),p(a,13.71,0));
        }
        return;
    }
    if(!s.seen(mid,16.1))return;
    auto ring=[&](double r,double width,double low,double y,C side,C top,int n=112){
        for(int j=0;j<n;j++){
            double a=tau*j/n,b=tau*(j+1)/n;
            double light=.5+.5*dot(radial((a+b)*.5),s.sun);
            C cut=add(top,(hash(j,int(r*17))-.5)*11.);
            c.quad(p(a,r,low),p(a,r,y),p(b,r,y),p(b,r,low),add(side,light*24.));
            c.quad(p(a,r-width,y),p(a,r,y),p(b,r,y),p(b,r-width,y),cut);
            if(j%3==0||r<4.6)c.line(p(a,r-width,y),p(a,r,y),.055,C(0x624c41,.68),.087);
        }
    };
    ring(14.926,.626,.0,.112,0x5d5353,0xb49774);
    ring(14.306,.641,.0,.242,0x766156,0xd3b986);
    ring(13.716,.585,.131,.482,0x55444a,0xe0bf89);
    s.plate(mid+.243*Y,gridE*13.187,gridN*13.187,0x243640,104);
    s.tube(mid+.242*Y,mid+(base-.012)*Y,12.482,0x35424c,116,false);
    Table table{*this,orb,s.f.t};
    c.surface(p(-pi*.75,17.716,base),p(-pi*.25,17.716,base),
              p(pi*.25,17.716,base),p(pi*.75,17.716,base),Table::water,&table);
    R drops(20,613);
    for(int i=0;i<196;i++){
        double a=tau*i/196.+drops(-.009,.01);
        double phase=s.f.t*drops(.9,1.75)+drops(0.,tau);
        double level=.234+.194*(.5+.5*cos(phase*2.51));
        double r=12.657+.127*sin(phase);
        double hot=.69+.31*sin(phase*1.53);
        C head=mix(C(0x7a9d96),C(0xf6f0ce),hot);
        c.taper(p(a,12.414,base+.057),p(a+.002,r,level),drops(.078,.263),.06,head,.089);
        c.line(p(a-.014,r,.281),p(a+.009,r,.29),.109,head.alpha(.76),.123);
        if(i%3==1){
            double phi=a+.16*s.f.t;
            double low=.94+.149*cos(phase*6.08);
            c.taper(p(phi,1.316,.772),p(phi+.024,1.657,low),.184,.117,C(0xffefcc,.82));
            c.taper(p(phi+.024,1.657,low),p(phi+.011,2.16,.76),.126,.064,0xf7eac2);
        }
    }
    double t=s.f.t*tau/900.;
    s.tube(p(0,0,base-.016),p(0,0,1.51),1.162,0x5e3e2b,23);
    ring(1.328,.283,base,.986,0x754531,0xbe792d,26);
    // Fifty-two separately cast skins. The drawing follows welds, folded
    // into nested crescents toward the top and offset near the shoulder.
    // The polished round boss sits in front of a torn, recessed collar.
    V view=norm(s.eye-orb),spec=norm(view+s.sun);
    auto bronzeWash=[&](V n,double tone){
        double key=dot(n,s.sun);
        double value=sat(.487+key*.621+.178*n.y+.212*tone);
        C shadow=mix(C(0x4b2b20),C(0x9b501b),sat(n.y+.093));
        C colour=mix(shadow,C(0xffb632),smooth(.196,.982,value));
        colour=add(colour,11.2*tone);
        double rim=bump(dot(n,view)*4.5);
        colour=mix(colour,C(0x6f391d),rim*.609);
        colour=mix(colour,C(0xffdf6e),.453*bump((1.-dot(n,spec))*5.07));
        return mix(colour,C(0xfff8c3),bump((1.-dot(n,spec))*19.7));
    };
    constexpr int cols[]={8,12,14,11,7};
    constexpr double lat[]={-pi*.5,-.656,-.178,.341,.982,pi*.5};
    constexpr double longitude[]={0.,.317,.721,.361,.577};
    auto vector=[&](int row,double u,double v){
        double a=u*tau/cols[row]+t+longitude[row];
        a+=.177*sin(2.*a+row*.51)+.183*(v-.5)*cos(row*2.73);
        auto seam=[](double a,int j){
            return lat[j]+cos(lat[j])*(.097*sin(3.*a+.651*j)+.089*cos(2.*a-1.181*j));
        };
        double b=mix(seam(a,row),seam(a,row+1),v);
        return radial(a)*cos(b)+Y*sin(b);
    };
    // Continuity resides in the sphere under the bronze plates.
    s.plate(orb-view*.11,norm(cross(view,X))*(radius-.028),
           norm(cross(view,cross(view,X)))*(radius-.028),0x74411e,57);
    for(int row=0;row<5;row++)for(int i=0;i<cols[row];i++){
        double tone=hash(i,row,1998)-.44,delta=radius+.112*tone;
        double face=(row==3&&i%3==2)?.961:1.;
        auto pt=[&](double a,double b){return orb+vector(row,i+a,b)*(delta*face);};
        int faces=row==4?5:4;
        for(int j=0;j<faces;j++)for(int k=0;k<4;k++){
            double u=j/double(faces),v=(j+1.)/faces,l=k*.25,r=(k+1)*.25;
            V n=vector(row,i+.5*(u+v),.5*(l+r));
            if(dot(n,view)<-.277)continue;
            V a=pt(u,l),b=pt(v,l),d=pt(u,r),e=pt(v,r);
            C dye=bronzeWash(n,tone);
            c.quad(a,b,e,d,dye);
            if(!j){
                c.pen(a,d,row>2?.62:.463,C(0x663514,.92),.16);
                c.pen(mix(a,b,.229),mix(d,e,.229),.35,C(0xffdc75,.86),.18);
            }
            if(!k)c.pen(a,b,row==4?.856:.476,C(0x5b341a,.89),.232);
        }
    }
    V centre=norm(radial(4.618+t)+Y*.782),axis=norm(cross(centre,Y)),across=cross(centre,axis);
    V boss=orb+centre*(radius-.042);
    s.plate(boss,axis*1.217,across*1.217,0x4b2b1f,28,.111);
    s.plate(boss+centre*.053,axis*1.036,across*1.036,0xc47a22,26,.12);
    s.plate(boss+centre*.137,axis*.786,across*.786,0x704226,22,.134);
    s.plate(boss+centre*.186,axis*.672,across*.672,0xf1ac40,19,.145);
    c.line(boss+centre*.21-axis*.477+across*.162,boss+centre*.21+across*.467,
           .187,C(0xffeb9a),.204);
}
} // namespace wire::twins
