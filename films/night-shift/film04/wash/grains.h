#pragma once
#include "location.h"
#include "bed.h"
// Pebble spray is emitted at the trailing edge of the compressed bed. An
// angular range of the crown strikes over several steps, so it leaves a fan
// of damp chips, a few bright single crystals and a denser low ridge.
namespace littoral {
inline void sift(Stage&g){
    honey::berm(g);
    struct Strike { float t,x,z,a,force,lift;int n; };
    constexpr Strike hits[]={
        {16.446f,12.65f,7.53f,-1.91f,1.36f,1.11f,186},
        {16.71f,10.84f,4.99f,-2.21f,.98f,.71f,127},
        {17.061f,9.32f,3.17f,-2.28f,.75f,.69f,124},
        {17.391f,10.38f,2.55f,-.94f,1.23f,.94f,176},
        {17.72f,11.50f,.76f,-1.17f,.78f,.72f,112},
        {18.149f,8.12f,1.86f,-2.63f,1.01f,1.13f,210},
        {18.154f,10.21f,.46f,-1.76f,.82f,.84f,161},
        {18.33f,9.25f,1.41f,-1.64f,.41f,.36f,65}
    };
    for(const auto &st:hits)if(g.s>=st.t){
        for(int i=0;i<st.n;i++){
            int seed=int(46*st.t);
            RNG r(key(i,seed,4622));
            float speed=r(.13f,1.f),burst=r();
            float w=(g.s-st.t-r(0.f,.094f)*(2-speed))/Sheet::rate;if(w<0)continue;
            float radius=r(.009f,.021f)+.044f*sq(r())+.046f*sq(sq(r()));
            float theta=st.a+r(-1.33f,1.33f)+.47f*burst;
            V dir=horizon(theta),across=cross(horizon(st.a),Y);
            V p=V(st.x,0,st.z)+across*r(-.53f,.56f)+dir*r(.15f,.56f);
            float push=st.force*(9.f+27.3f*speed)*r(.49f,1.24f);
            float v=st.lift*(3.f+33.8f*burst*speed)*r(.51f,1.57f);
            float end=2*v/981.f;
            float t=min(w,end);
            p+=dir*(push*t);
            float z=(v-490.5f*t)*t;
            float tail=1-expf(-max(0.f,w-end)*95.f);
            p+=dir*(tail*r(.02f,.48f)*push*.033f);
            z+=radius*(.48f+tail*r(-.96f,-.29f))+.045f*speed*sinf(PI*tail);
            p.y=ground(p.x,p.z)+honey::dent(p.x,p.z,g.s)+z;
            if(!g.visible(p,.3f))continue;
            M m(coast::limestone(r(),r()),SAND,i,.533f,.9f);
            m.c*=.768f;
            coast::grain(g,p,horizon(r()*TAU+t*39.f),radius,radius*r(.46f,.97f),radius*r(.57f,1.42f),m,r,5,true);
        }
    }
}
}
