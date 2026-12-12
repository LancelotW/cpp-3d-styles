#pragma once
#include "quill.hpp"
#include "portrait.hpp"
#include "gesture.hpp"
#include "raiment.hpp"
#include "guides.hpp"
#include "../giants/halter.hpp"
namespace crowns::atelier {
inline void lord(const Act& p) {
    Cloth m(p);
    if(!bounds(-81.,-143.,93.,52.))return;
    ends(p,m);arm(p,true);
    {
       Place face(p.head,1.,p.pitch);tassel(p);
    }
    neckline(p);
    {
       P dx=vec(p.lean);
       Place posture({},dx,dx.perp()*(1.-p.heave/55.));
       drape(p,m);necklaces(p);sash(p,m);
    }
    {
       Place face(p.head,1.,p.pitch);faceArt(p);regalia(p);earDrops(p);
    }
}
}
namespace crowns {
inline void riders(const giants::Pose& g){
    if(g.calf||!ford::visible(g.seat,346.))return;
    auto p=mime::play(g);
    {
        P x=ford::vec(g.driveAngle);
        ford::Place side(g.driver,g.vectorToWorld(x),g.vectorToWorld(x.perp()));
        atelier::guide(p,g);
    }
    giants::silk::looseRein(g,ford::spin({7.281,-10.482*(1.-p.heave*.57/55.)},p.slaveLean));
    if(p.red&&p.t<mime::release)quill::paintQuill(mime::onHead(g,p),p.t,true);
    auto x=ford::vec(g.angle);
    ford::Place saddle(g.seat,g.vectorToWorld(x),g.vectorToWorld(x.perp()));
    atelier::lord(p);
}
inline void hands(const giants::Pose& g){
    if(g.calf||!ford::visible(g.seat,177.))return;
    auto p=mime::play(g);
    auto x=ford::vec(g.angle);
    ford::Place saddle(g.seat,g.vectorToWorld(x),g.vectorToWorld(x.perp()));
    atelier::leg(p);
    atelier::arm(p,false);
}
}
