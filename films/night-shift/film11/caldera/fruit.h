#pragma once
// One fig has been opened. The receptacle and its seeds follow the same
// distorted profile as the peel, with many smaller scars inside.
inline void figSurface(Texel&t){
    float u=t.u*TAU,v=t.v;
    int id=t.m.seed;
    float narrow=noise(t.u*62.31f,v*16.87f,id);
    float local=fb(t.u*17.f,v*7.74f,id+671);
    float pore=noise(t.u*139.f,v*99.7f,id+37);
    float tint=h(id,6);
    float bloom=ss(.46f,.827f,.71f*local+.29f*narrow);
    float furrow=cosf(13.f*u+2.4f*local+2.81f*v);
    float tear=ss(.51f,.85f,.58f*narrow+.42f*local)*ss(.931f,.619f,v);
    V dust=rgb(197,184,128);
    t.c*=.633f+.497f*local+.22f*narrow+.069f*furrow;
    t.c=mix(t.c,dust,(.103f*bloom+.11f*tear)*(.523f+1.f*tint));
    t.c=mix(t.c,V(.041f,.017f,.012f),ss(.84f,.96f,pore)*.841f);
    float fleck=ss(.791f,.901f,narrow)*ss(.671f,.878f,pore);
    t.c+=V(.384f,.29f,.12f)*fleck;
    t.rough=.293f+.218f*bloom+.18f*local;
    t.n+=V(narrow-.5f,furrow*.49f,pore-.5f)*.159f;
    t.thin=.106f;
}
inline void figCore(Texel&t){
    float d=abs(t.u-.5f)*2.f;
    float v=t.v;
    float x=t.u+.017f*sinf(v*17.65f),u=x-.5f;
    float a=noise(x*37.37f,v*57.3f,t.m.seed);
    float n=fb(x*17.4f,v*11.03f,t.m.seed+217);
    float b=noise(x*28.39f,v*49.69f,t.m.seed+173);
    float rim=ss(.721f,.891f,d+.181f*(n-.5f)+ss(.813f,.977f,v)*.461f);
    float streak=.5f+.5f*sinf(15.6f*atan2f(v-.407f,u)+5.73f*n+3.1f*b);
    float pit=ss(.579f,.151f,sq(u*2.6f)+sq((v-.409f)*2.12f));
    t.c=mix(rgb(176,55,32),rgb(223,122,77),n);
    t.c*=1.f-.471f*pit+.18f*(a-.5f);
    t.c+=rgb(242,178,108)*(.731f*ss(.613f,.897f,b)*ss(.377f,.84f,streak));
    V pith=rgb(234,197,132)*(.735f+.4f*n);
    t.c=mix(t.c,pith,rim);
    t.c=mix(t.c,rgb(81,56,31),ss(.914f,1.f,d));
    t.n+=V(a-.5f,b-.5f,streak-.5f)*.26f;
    t.rough=.243f+.283f*rim;t.thin=.118f;
}
inline void foreFig(Stage&g,V p,V up,V right,float radius,int id,V colour,bool split=false){
    up=un(up);right=un(right-up*dot(right,up));
    V front=un(cross(right,up));
    V cam=V(-.377f,0,.926f);
    if(dot(front,cam)<0)front=-front;
    float tilt=.342f*(h(id,7)-.5f),bend=(h(id,24)-.5f)*.21f;
    float tall=1.024f+.216f*h(id,37);
    M skin(colour,POTTERY,id,0,0,figSurface);
    M core(rgb(193,87,59),POTTERY,id,0,0,figCore);
    float a0=TAU*h(id,17);
    auto radial=[&](float a,float v){
        float t=sat(v),y=2*t-1;
        float radius0=powf(sat(1-y*y),.424f);
        float neck=1.203f-.57f*t-.232f*ss(.524f,.896f,t);
        float rot=.019f*sinf(a*13.f+v*3.791f+a0)+.038f*sinf(5.f*a-v*2.046f)+.056f*sinf(3*a+a0);
        return max(0.f,radius0*neck*(1+rot)+.153f*ss(.831f,1.f,t));
    };
    auto center=[&](float v){
        return p+(up*((2*v-.861f)*tall)+right*(tilt*v*v)+front*(bend*v*v))*radius;
    };
    auto pos=[&](float u,float v){
        float a=u*TAU;
        float r=radial(a,v);
        return center(v)+(right*cosf(a)+front*(.924f*sinf(a)))*(r*radius);
    };
    int n=split?18:26,lat=15;
    auto vertex=[&](float u,float v){
        V k=pos(u,v);
        V normal=un(cross(pos(u+.003f,v)-pos(u-.003f,v),pos(u,v+.006f)-pos(u,v-.006f)));
        if(v<.01f)normal=-up;
        return PN{k,normal,u,v};
    };
    vector<PN> prev(n+1),curr(n+1);
    for(int j=0;j<=lat;j++){
        float v=j/float(lat);
        for(int i=0;i<=n;i++){
            float u=float(i)/n;
            if(split)u=.5f+.5f*u;
            curr[i]=vertex(u,v);
            if(i>0&&j>0){
                g.facet(prev[i-1],prev[i],curr[i],skin);
                g.facet(prev[i-1],curr[i],curr[i-1],skin);
            }
        }
        prev.swap(curr);
    }
    if(split){
        auto point=[&](float u,float v){
            V a=pos(.5f,v),b=pos(1.f,v);
            float r=4.f*u*(1-u);
            float high=.071f*sinf(15.47f*u+3.71f*v)-.137f*ss(.58f,.216f,sq(u-.5f)+sq(v-.46f));
            V q=mix(a,b,u)+front*(r*high*radius);
            return PN{q,un(front+right*(.14f*cosf(19.3f*u))+.07f*up*sinf(v*29.81f)),u,v};
        };
        for(int i=0;i<13;i++)for(int j=0;j<lat;j++){
            float u=i/13.f,v=j/float(lat);
            PN A=point(u,v),B=point(u+1.f/13,v),C=point(u+1.f/13,v+1.f/lat),D=point(u,v+1.f/lat);
            g.facet(A,B,C,core);g.facet(A,C,D,core);
        }
        RNG grain(key(id,25));
        for(int i=0;i<79;i++){
            float x=grain(.171f,.839f),v=grain(.16f,.773f);
            PN r=point(x,v);
            float s=grain(.0004f,.0012f);
            g.oval(r.p+front*(.00033f),right*s*.67f,up*s,front*s*.44f,M(rgb(228,169,92)*grain(.686f,1.23f),POTTERY,id+i),5,3);
        }
    }
    V tip=center(1);
    g.cyl(tip-up*.004f,tip+up*(radius*.31f)+right*(radius*.127f),radius*.129f,
        M(rgb(118,87,44),TRUNK,id),7,.064f*radius);
}
inline void tableFruit(Stage&g,V p){
    oilBowl(g,p,.122f,.187f,8937,2);
    V right=V(-.9262f,0,-.377f),back=V(.377f,0,-.9262f);
    auto at=[&](float x,float y,float z){return p+right*x+Y*y+back*z;};
    V green=rgb(139,141,65),purple=rgb(91,52,63);
    RNG r(327411);
    for(int i=0;i<12;i++){
        float a=TAU*i/12.f;
        float x=cosf(a)*.118f,z=sinf(a)*.114f;
        V q=at(x,r(.104f,.117f),z);
        if(x<.057f&&x>-.039f&&z<-.056f)continue;
        V up=Y*r(.52f,.96f)+back*r(-.68f,.84f)+right*r(-.98f,.93f);
        V col=r.test(.418f)?purple:green;
        foreFig(g,q,up,right,r(.029f,.036f),76+229*i,col*r(.82f,1.21f));
    }
    auto f=[&](float x,float y,float z,float side,float forward,float rad,V col,int id,bool split=false){
        foreFig(g,at(x,y,z),Y+right*side+back*forward,right,rad,id,col,split);
    };
    // A tear in the dark ripe fig exposes lighter tissue at the very edge.
    f(-.013f,.127f,-.133f,-.91f,.35f,.041f,purple,471,true);
    f(.041f,.121f,-.119f,.88f,.04f,.032f,mix(purple,green,.38f),482);
    f(-.089f,.137f,-.053f,.427f,.61f,.034f,green,292);
    f(-.074f,.144f,.047f,-.894f,.33f,.035f,purple*.832f,186);
    f(-.024f,.147f,.042f,.182f,.667f,.035f,green*.933f,185);
    f(.047f,.128f,.091f,.221f,-.51f,.037f,green*.748f,187);
    f(.096f,.145f,.001f,.55f,.894f,.034f,purple*1.29f,438);
    f(.047f,.136f,-.041f,.271f,-.428f,.034f,green*.926f,343);
    f(-.029f,.142f,-.051f,-.553f,-.49f,.032f,green*1.1f,331);
    f(.022f,.184f,.009f,-.221f,.48f,.04f,green*1.08f,396);
    f(-.047f,.188f,-.012f,-.681f,-.31f,.033f,purple,151);
    f(.072f,.179f,-.059f,.921f,.437f,.032f,green,146);
    // Tiny folded bronze lugs have been driven through the lip.
    M copper(rgb(181,133,72),BRONZE,462,0,0,oxidized);
    for(float d:{-1,1}){
        V pin=at(.18f*d,.097f,0);
        g.cyl(pin-right*(.013f*d),pin+right*(.019f*d),.0076f,copper,11,.011f);
        V e=pin+right*(d*.022f);
        V a=e+back*.041f;
        for(int i=1;i<=24;i++){
            float u=i*TAU/24.f;
            V b=e+back*(.041f*cosf(u))+(right*(d*.43f)-Y*.82f)*(.031f*sinf(u));
            g.cyl(a,b,.0031f,copper,7,-1,false);a=b;
        }
    }
}
