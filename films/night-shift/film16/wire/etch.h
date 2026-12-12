#pragma once
#include "air.h"
namespace wire::etch {
// Etch two families of diagonal marks into the city. Their spacing is
// fixed on the masonry, and their thickness is measured on the page.
// Blend adjoining pitches at long distances, as fine banks fall below
// what the lens can resolve. A grazing view gives them back to the wash.
struct Crossings {
    V eye,ray0,dx,dy;
    static constexpr V red{.752,.411,-.863},blue{.327,-.659,.648};
    struct Family {double x=0,y=0;};
    Family first,second;
    Crossings(const Film&f):
       eye(f.f.cam.eye),ray0(f.zero),dx(f.dx*f.ss),dy(f.dy*f.ss),
       first{dot(dx,red),dot(dy,red)},second{dot(dx,blue),dot(dy,blue)}{}
    static double nib(double u,double v,double slope,double pitch,double pressure){
        double spacing=pitch/slope;
        if(spacing<2.25||spacing>13.8)return 0.;
        double x=u/pitch,y=v/pitch;
        double burr=sky::n2(x*.342,y*.055,59);
        double reach=smooth(-.731,.164,burr);
        x+=burr*.076+.027*sky::n2(x*1.073,y*.154,740);
        pressure+=.097*burr;
        double width=std::abs(x-std::floor(x+.5))*spacing;
        // The weight along a stroke is eroded by the tooth of the paper.
        double recess=pressure+.62;
        double mark=smooth(recess,recess-1.07,width);
        double keep=smooth(2.25,4.62,spacing)*smooth(13.8,6.04,spacing);
        return keep*reach*(mark-pressure*.96/spacing);
    }
    static double lay(V origin,V point,V direction,const Family& f,double wx,double wy,double wt,double salt){
        double q=dot(direction,point);
        double x=f.x*wt+wx*q,y=f.y*wt+wy*q;
        double slope=std::sqrt(x*x+y*y+1.e-13);
        if(slope>1.05||slope<.00054)return 0.;
        double pitch=.0174;
        while(slope>pitch/2.25&&pitch<2.21)pitch*=2.;
        double u=q+dot(direction,origin);
        double v=dot(origin+point,V{direction.z,direction.x,-direction.y});
        double pressure=.424+.164*salt;
        double fine=nib(u,v,slope,pitch,pressure);
        double medium=nib(u,v,slope,pitch*2.,pressure);
        double coarse=nib(u,v,slope,pitch*4.,pressure);
        return (fine+medium+coarse)*smooth(1.05,.39,slope)*smooth(.00054,.0012,slope);
    }
    double ink(int i,int j,float z,float west,float east,float north,float south,
                     float lum,float softness,float grain,float field)const{
        if(lum>211.f||lum<29.f||softness>.82f||z<.00056f||z>.224f)return 0.;
        float local=std::max({std::abs(west-z),std::abs(east-z),std::abs(north-z),std::abs(south-z)})/z;
        if(local>.011)return 0.;
        double d=1./z;
        V point=(ray0+dx*(i+.5)+dy*(j+.5))*d;
        double height=eye.y+point.y;
        if(height<concourse-1.9||height>northDeck+2.07)return 0.;
        double wx=.5*(west-east)*d,wy=.5*(north-south)*d;
        // Break a plane into passages of drawing. Several large quiet
        // areas give scale to the more closely worked passages.
        double dusk=smooth(211.,107.,lum)*smooth(29.,63.,lum);
        double shade=smooth(.011,.0019,local)*dusk*smooth(.00056,.00195,z)*(1.-softness);
        shade*=smooth(northDeck+2.07,northDeck+.15,height)*smooth(concourse-1.9,concourse-.32,height);
        shade*=smooth(.224,.178,z)*smooth(.82,.55,softness);
        double cloud=smooth(-.53,.52,field+.26*grain);
        double p=lay(eye,point,red,first,wx,wy,d,grain);
        double q=lay(eye,point,blue,second,wx,wy,d,grain);
        return -(p*(.47+.71*cloud)+q*.85*(1.-cloud))*shade*18.9;
    }
};
}
