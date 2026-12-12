#include "mantle.hpp"
#include "head.hpp"
namespace wire {
V birdAt(double t){return gull::shoulder(t);}
V gull::eyeAt(double t,int side){return Actor(t).eye(side);}
void paintGull(Canvas& c,const Frame& f){
    // Surveyed envelope at maximum span is 0.81 m. Leave margin for
    // the nib, the final small plume and handles between exposures.
    if(!c.visible(birdAt(f.t),.91))return;
    gull::Actor a(f.t);
    gull::Brush brush(c,f,a);
    gull::Plumage body(brush);
    gull::Wing wings[2]={gull::Wing(brush,-1),gull::Wing(brush,+1)};
    gull::Rudder tail(brush);
    gull::Sun sun(a,f.sun);
    if(brush.film>.003){
        sun.sheet(38,22,[&](double u,double v){return body.at(mix(-224,245,u),v*tau);});
        for(const auto&w:wings)for(int face:{-1,1})
            sun.sheet(26,14,[&](double v,double u){return w.r.sheet(26*v,u,face);});
        brush.stencil=&sun;
    }
    body.volume();
    body.burr();
    body.contour();
    gull::Head(body).face();
    tail.draw(body);
    for(const auto& wing:wings){
        wing.draw();
        gull::Dressing mantle(wing,body);
        mantle.draw();
        gull::Saddle(mantle).draw();
    }
}
}
