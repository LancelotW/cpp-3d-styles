#pragma once
#include "hide.h"
namespace vigil {

// The iris is seen a little below the exposed corneal surface. Its
// upper flap partly masks the pupil. Moving the globe changes the parallax
// of this opening with respect to the sky reflected on the outer surface.
inline V aqueous(const FilmPoint&fp,V p,V view,V c,float energy,const State& pose,const Caustics& sea){
    V normal=norm(fp.n);
    float x=p.x-pose.lookX,y=p.y-pose.lookY;
    float a=x/22.84f,b=y/17.89f,r=sqrtf(a*a+b*b);
    float glass=step(1.19f,.93f,r);
    float depth=1.31f+3.71f*max(0.f,1-r*r);
    float inv=depth/max(.61f,view.z);
    float j=x-view.x*inv+.115f*pose.lookX,k=y-view.y*inv+.126f*pose.lookY;
    float u=j/20.21f,v=k/15.97f,rr=sqrtf(u*u+v*v);
    float angle=atan2f(v,u);
    float scallop=fb(1.81f*j,2.03f*k+38.3f);
    float grain=n(j*4.37f+.49f*k,k*4.17f-.72f*j);
    float rim=rr+.018f*scallop+.01f*grain;
    float iris=step(1.055f,.941f,rim);
    float near=step(1.62f,1.029f,r);
    float blood=fb(.266f*j,.363f*k+.18f*scallop);
    float dark=.637f+.123f*blood+.124f*scallop+.031f*grain;
    V white=lerp(rgb(49,43,38),rgb(19,23,26),near)*dark;
    white=lerp(white,rgb(16,18,18),.67f*bell((rim-1.02f)/.112f));
    float vein=n(j*.143f+122.7f,k*.617f+.813f*blood+.36f*scallop);
    white*=1-.45f*step(.824f,.98f,vein)*(1-near);
    // Two scales of radial fibres meet at a rough collarette. A narrow
    // band of compressed tissue travels over the top of the aperture.
    float pwidth=10.83f*(1-.046f*step(2.62f,3.64f,pose.t)+.061f*pose.slack);
    float pupX=j/pwidth;
    float hood=1.871f*bell(pupX/.526f);
    float dy=k+.72f+hood*step(-2.11f,3.26f,k);
    float pupil=sqrtf(sq(pupX)+sq(dy/7.17f))+.021f*scallop+.009f*grain;
    float black=step(1.047f,.977f,pupil);
    float curl=.024f*fb(u*2.93f+3.1f,v*2.12f)+.044f*rr*rr;
    float phase=angle+curl+.0052f*scallop;
    float si=sinf(phase),co=cosf(phase);
    // Wrapped fibre coordinates keep the iris continuous at the meridian.
    float rays=fb(co*(18.8f+rr*1.94f),si*(18.8f+rr*1.94f)+41.63f);
    float thin=n(co*(69.f+rr*4.06f)+.48f*rays,si*(69.f+rr*4.06f)-.37f*rays);
    float comb=n(co*(132.4f+rr*6.53f)-.313f*rays,si*(132.4f+rr*6.53f));
    float lace=step(.17f,.71f,.43f*rays+.416f*thin+.28f*comb+.37f*scallop);
    float top=step(-.82f,.712f,v);
    float collarette=bell((pupil-1.331f-.093f*rays-.051f*scallop)/.164f);
    float amber=cap(.35f+.39f*rays+.114f*thin+.15f*comb+.211f*scallop+.272f*collarette+.095f*grain);
    V ring=lerp(rgb(32,28,24),rgb(87,72,54),amber);
    float strand=step(.04f,.69f,n(u*4.76f+.43f*rays,v*4.8f+.15f*thin));
    float band=bell((rr-.73f-.051f*rays)/.063f);
    ring=lerp(ring,rgb(105,90,65),.289f*band*strand);
    ring=lerp(ring,rgb(43,46,40),.12f*strand*step(.64f,1.03f,rr));
    ring*=.54f+.36f*step(.403f,.993f,rr)+.24f*collarette+.16f*lace+.08f*grain;
    ring*=1-.75f*step(.799f,1.033f,rim);
    ring=lerp(ring,rgb(17,17,15),.87f*bell((pupil-1.034f)/.104f));
    ring=lerp(ring,rgb(6,9,9),black);
    float nl=cap(dot(normal,sea.sun));
    V colour=white*(V(.165f,.244f,.348f)*c.y+V(1.45f,1.465f,1.411f)*(.83f*c.x*energy*nl));
    float inside=energy;
    if(inside>3.23f)inside=3.23f+5.51f*(1-expf((3.23f-inside)/5.51f));
    V inner=ring*(V(.254f,.326f,.364f)*(.63f+.37f*c.y)+V(1.243f,1.357f,1.062f)
                 *((.167f+.832f*c.x)*(.238f+.76f*inside)*(.53f+.47f*nl)));
    inner*=.98f-.79f*top;
    colour=lerp(colour,inner,iris);
    // A fine reflected crescent is a piece of the broken ceiling. Its
    // sharpest parts disappear beneath the heavy lid before the iris does.
    float mu=cap(dot(normal,view));
    V reflected=normal*(2*mu)-view;
    float distort=fb(.21f*x+.243f*pose.t,.373f*y-.319f*pose.t);
    // Resolve the compressed upper field in the curved corneal epithelium.
    reflected=norm(reflected+V(.027f*distort,.111f*glass+.025f*distort,.0f));
    V window=sea.window(reflected,.018f);
    float vin=.43f+.57f*c.y;
    float gloss=(.0485f+.068f*fourth(1-mu))*(.115f+.885f*glass);
    float overhead=cap(.172f+.74f*c.z+.183f*c.x);
    float soleil=dot(reflected,sea.sun);
    float front=expf(min(0.f,(soleil-1)*164.f));
    float flash=step(.93f,6.23f,lum(window));
    float glint=front*(.013f+.25f*flash)*(.263f+.737f*energy);
    float sky=(.61f+.39f*overhead)*vin;
    colour+=window*(gloss*sky)+V(.81f,1.01f,1.04f)*(glint*sky*(.23f+.77f*c.x));
    colour+=V(.0017f,.0046f,.0059f)*(bell((r-.89f)/.234f)*(.51f+.42f*scallop));
    return colour;
}
} // namespace vigil
