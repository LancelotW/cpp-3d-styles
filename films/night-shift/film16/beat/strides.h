#pragma once
#include "edition.h"
namespace gazette::beat {
struct Blues:Litho {
    const Leg& f;int idLeg;double size;
    Blues(const Litho& l,int i):Litho(l),f(o.leg[i]),idLeg(i),size(o.scale){}
    struct Row{double q,width,depth,fore,side,pleat;};
    static constexpr Row stride[]={
        {-49.,81.,102.,-5.,0.,.37},{-8.,89.,117.,-7.,-1.,.31},{30.,94.,116.,-7.,-3.,.35},
        {64.,99.,116.,-6.,-.9,.66},{123.,101.,111.,-2.,0.,.39},{172.,96.,102.,3.,.4,.45},
        {232.,88.,96.,6.,1.,.52},{323.,81.,89.,6.,.2,.46},{378.,78.,87.,4.,-.4,.57},
        {406.,77.,87.,2.2,-.1,.68},{425.,74.,86.,5.,-.6,.87},{446.,76.,82.,4.,0.,.66},
        {462.,70.,82.,4.,.3,1.24},{477.,69.,79.,3.,-.6,1.26},{497.,72.,78.,-2.,1.3,.72},
        {543.,72.,81.,-5.,.4,.41},{589.,71.,80.,-5.,0.,.44},{667.,68.,73.,-4.,.2,.39},
        {746.,67.,71.,-1.,.0,.42},{784.,67.,72.,1.,-.51,.64},{812.,72.,76.,3.,.2,.75},
        {825.,72.,78.,8.,-.2,.99},{839.,66.,75.,5.,-2.,1.37},{855.,69.,79.,11.,-2.,1.28},
        {878.,69.7,83.,14.,.1,.66},{891.,70.,84.,15.,.0,.47}
    };
    static constexpr int m=std::size(stride);
    void slacks()const{
        double scale=wireless?1.061:(call?.956:.992);
        V u=norm(f.knee-f.hip),v=norm(f.ankle-f.knee);
        double j=idLeg?1.:-1.;
        auto net=[&](int i,double a,double high=0.){
            Row row=stride[i];
            double t=row.q;
            V m=t<443.?mix(f.hip,f.knee,t/443.):mix(f.knee,f.ankle,(t-443.)/437.);
            V axis=norm(mix(u,v,smooth(353.,504.,t)));
            V shape=norm(mix(o.Rt,f.across,smooth(183.,708.,t)));
            V side=plane(shape,axis),forward=norm(cross(axis,side));
            if(dot(forward,o.F)<0)forward=-forward;
            double x=sin(a),z=cos(a);
            V n=norm(side*x+forward*z);
            double crease=(4.6*sin(6.*a+.71+.008*t)+3.4*sin(9.*a-.0064*t+1.74)*sin(.057*t)+
               2.3*sin(13.*a-.0104*t))*row.pleat;
            double dart=5.61*pow(max(.0,1.-sq(x/.31)),2.)+3.71*cos(4.*a)*sin(.38*t/41.);
            V p=m+side*((j*row.side+x*(scale*row.width+crease+high))*.001)+
                 forward*((row.fore+z*(row.depth*scale+crease+dart+high))*.001);
            p+=axis*((5.2*sin(3.*a-t*.0045)+3.4*cos(6.*a+t*.035))*row.pleat*.001);
            double value=14.+63.*smooth(-.133,.637,dot(key,n)-.091*x+.12*cos(4.*a))+4.*crease+23.*smooth(.137,.0,abs(x));
            value-=24.*smooth(.14,-.38,x*j)*smooth(384.,107.,t);
            if(t>799.)value-=17.*sin(t*.217+a*.51);
            return Daub{p,grey(clamp(value,8.,102.))};
        };
        turn([&](int i,double r){return net(i,r);},far?10:31,m-1,far?.0:1.26,true);
        if(far)return;
        for(int i=3;i<m-1;i++){
            double r=j*1.47;
            ribbon(net(i,r,1.32).p,net(i+1,r,1.32).p,.0073,.0072,K,.61);
            ribbon(net(i,r-.044*j,1.27).p,net(i+1,r-.044*j,1.27).p,.00216,.0021,T,.76);
            if(i>4&&i<20){
                double d=.081*sin(i*.143+.42*j);
                ribbon(net(i,d,2.12).p,net(i+1,d,2.12).p,.00211,.00176,i<9||i>13?B:N,.63);
            }
        }
        for(int i:{10,12,13,20,22}){
            V a=net(i,-.37,1.62).p,b=net(i+1,.17,2.72).p,e=net(i+2,.89,1.3).p;
            wedge(a,b,e,.00034,.0071,.00134,K,.58,8);
        }
    }
    void leather()const{
        // The lifted toe and heel are measured from the recorded print.
        constexpr double form[][5]={
           {-74.,30.,42.,-8.,119.},{-68.,39.,46.,-35.,169.},
           {-38.,44.,58.,-51.,186.},{0.,43.,61.,-52.,192.},{32.,41.,57.,-51.,191.},
           {66.,45.,49.,-45.,185.},{98.,49.,38.,-28.,168.},{136.,51.,27.,-17.,130.},
           {161.,48.,24.,-13.,93.},{177.,40.,19.,-8.,79.},{189.,25.,13.,-2.,56.},{196.,8.,6.,0.,49.}};
        // A separate heel, waist, welt and turned toe. At every phase
        // seat the lowest part of the boot on the animated print, even
        // when only the front of the sole, or only the heel, is loaded.
        struct Last{double z,width,base,welt;};
        static constexpr Last outline[]={
           {-77.,3.,-84.,-61.},{-73.,25.,-87.,-62.},{-66.,39.,-87.,-62.},
           {-38.,44.,-87.,-62.},{-7.,44.,-87.,-62.},{7.,43.,-87.,-62.},
           {9.5,42.,-74.,-62.},{29.,40.,-72.,-62.},{56.,42.,-79.,-63.},
           {78.,47.,-85.,-66.},{103.,51.,-87.,-68.},{131.,53.,-87.,-69.},
           {151.,51.,-86.,-69.},{176.,43.,-82.,-66.},{191.,23.,-76.,-61.},
           {197.,3.,-72.,-57.}};
        double low=100.;
        for(auto e:outline)low=min(low,f.axis.y*e.z+f.up.y*e.base);
        V origin=f.ankle;
        origin.y=f.step.print.y+.000096+size*(f.step.rise-low*.001);
        auto at=[&](double x,double y,double z){
            V v=origin+size*.001*(f.axis*z+f.across*x+f.up*y);
            v.y=max(v.y,northDeck+.000096);return v;
        };
        auto edge=[&](Last e,int side,double u){
            double shift=(idLeg?-3.1:3.1)*smooth(98.,196.,e.z);
            return at(shift+side*(e.width-1.31*(1.-u)),mix(e.base,e.welt,u),e.z);
        };
        for(int i=1;i<int(std::size(outline));i++){
            Last a=outline[i-1],b=outline[i];
            quad(edge(a,-1,0.),edge(b,-1,0.),edge(b,1,0.),edge(a,1,0.),K);
            quad(edge(a,-1,1.),edge(b,-1,1.),edge(b,1,1.),edge(a,1,1.),K);
            for(int side:{1,-1}){
                V r=edge(a,side,1.),s=edge(b,side,1.);
                quad(edge(a,side,0.),r,s,edge(b,side,0.),K);
                if(!far){
                    ribbon(r,s,.003,.003,side==-1?N:B,.48);
                    ribbon(edge(a,side,.81),edge(b,side,.81),.00251,.00241,N,.43);
                }
            }
        }
        for(Last e:{outline[0],outline[std::size(outline)-1]})
            quad(edge(e,-1,0.),edge(e,-1,1.),edge(e,1,1.),edge(e,1,0.),K);
        constexpr int count=std::size(form);
        auto boot=[&](int i,double t){
            auto q=form[i];
            double width=q[1],height=q[2];
            double y=mix(-69.43+12.*smooth(120.,196.,q[0]),height-23.-21.*smooth(49.,125.,q[0]),.5+.5*power(cos(t),.775));
            double x=width*power(sin(t),.811)+(idLeg?-3.1:3.1)*smooth(98.,196.,q[0]);
            double s=13.+47.35*lake((t-.63)/.45,(q[0]-125.)/47.);
            if(y< -62.)s=9.;
            return Daub{at(x,y,q[0]),grey(s)};
        };
        turn(boot,far?10:19,count-1,far?.0:1.36,true);
        if(far)return;
        for(int j:{-1,1})for(int q=1;q<count-1;q++){
            auto a=form[q],b=form[q+1];
            ribbon(at(j*a[1]*.88,-61.7,a[0]),at(j*b[1]*.88,-61.7,b[0]),.003,.003,K,.63);
        }
        for(int k=0;k<4;k++){
            V a=at(-19.,28.-6.*k,59.+12.*k),b=at(18.,24.-6.*k,65.+12.*k);
            ribbon(a,b,.00373,.00326,B,.64);
        }
        wedge(at(6.,-12.,142.),at(33.,-23.,153.),at(43.,-39.,159.),.00121,.0032,.00021,T,.74);
    }
    void draw()const{if(alive(f.knee,.66))slacks();if(alive(f.ankle,.23))leather();}
};
}
