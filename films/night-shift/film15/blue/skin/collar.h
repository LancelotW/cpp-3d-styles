#pragma once
namespace cetus {

// A fold at the axilla turns a broad oval on the flank into the high
// aspect-ratio foil. A short cubic follows the skin tangent at its root
// and meets the blade with the same position and derivative. End points
// of the joint are resampled as the shoulder rotates or the flank sinks.
struct Axilla {
    V a=0,b=0,c=0,d=0,normal=0;
    static constexpr float span=.217f;
    Axilla()=default;
    Axilla(const Pose&p,int side,float u,float face){
        float r=2.f*sqrtf(max(.0f,u*(1.f-u)))*face;
        float cross=u-.448f;
        float high=p.local(p.fin(side,.051f,u,face)).y+.182f;
        float damage=ss(.176f,.632f,p.loss);
        float x=-1.969f+cross*(1.203f-.339f*damage)+.041f*r-.117f*damage;
        float y=-.182f-.081f*cross+.24f*r+.288f*high-.172f*damage;
        auto lat=[](float x,float y){return skinArc(profile(x),y);};
        float t=lat(x,y);
        normal=un(p.section(x).across*side+p.section(x).up*(1.11f*y));
        a=p.skin(x,t,side)-normal*(.0161f*p.scale);
        float sx=x-.387f*cross+.014f*r,sy=y-.167f*r-.017f;
        float round=.049f+.024f*sq(r)+.009f*r;
        b=p.skin(sx,lat(sx,sy),side)+normal*(round*p.scale);
        if(damage>.0f){
            // A still-covered humerus pulls the joint down as the bulk
            // diminishes. The remaining folds bridge the socket until
            // the last thin covering parts and settles in the sediment.
            b+=p.axis(V(-.061f,-.168f,side*.169f))*damage;
            float drop=ss(.453f,.744f,p.loss);
            a.y-=.661f*drop;
            b.y-=.53f*drop;
        }
        d=p.cover(side,span,u,face);
        constexpr float e=.0024f;
        V slope=(p.cover(side,span+e,u,face)-p.cover(side,span-e,u,face))*(.5f/e);
        c=d-slope*(span/3.f);
    }
    V line(float t)const{
        float q=t/span,r=1-q;
        return a*(r*r*r)+b*(3*q*r*r)+c*(3*q*q*r)+d*(q*q*q);
    }
};
}
