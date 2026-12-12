#pragma once
// The last seven hundred metres of a collapsing ash column.
// All the positions below are metres and the currents have material clocks.
// In a vertical section through a head, particles rise on the forward face,
// move back over the crown, and descend in the gap behind the head.
struct Swell {
    V p,r;
    float t,ax,az;
    unsigned id;
    // A train of smaller shear instabilities in front of each advancing wave.
    // Their leading edge is not a contour of the large parent volume.
    void roll(Bank& v,int n,float strength=1.f)const{
        v.ball(p,r,ax,az,strength);
        RNG rand(id*113393u+14661u);
        for(int i=0;i<n;i++){
            float x=(i+rand(.097f,.883f))/n*2.f-1.f;
            float a=t*rand(.79f,1.31f)+rand(-4.1f,3.7f);
            float m=rand(.715f,1.036f);
            float radius=sqrtf(1.f-.82f*x*x)*m;
            V u(x,radius*sinf(a),-radius*cosf(a));
            V h=u*r; h.x+=h.y*ax;h.z+=h.y*az;
            V c=p+h;
            float size=rand(.276f,.569f);
            V b=r*V(rand(.912f,1.41f),rand(.823f,1.213f),rand(.784f,1.13f))*size;
            float bx=ax+rand(-.381f,.324f),bz=az+rand(-.41f,.378f);
            v.ball(c,b,bx,bz,strength*.91f);
            // A ribbon of entrained air leaves the exposed surface behind
            // rather than a set of detached stationary clumps.
            int count=rand.i(3)+2;
            float phi=rand(-1.63f,1.17f)+t*.714f;
            for(int j=0;j<count;j++){
                float loc=(j+rand(.18f,.76f))/count*2.f-1.f;
                float z=a+phi+1.3f*loc;
                V d(loc*.89f,.842f*sinf(z),-.842f*cosf(z));
                V q=b*d*rand(.682f,.988f);
                q.x+=q.y*bx;
                q.z+=q.y*bz;
                v.ball(c+q,b*V(rand(.36f,.6f),rand(.362f,.735f),rand(.387f,.661f)),
                    bx+rand(-.29f,.29f),bz+rand(-.34f,.34f),strength*.809f);
            }
        }
    }
};
inline void current(Bank& v){
    float s=v.clock;
    // The back edge rises in separate, slumping columns. The wider gaps
    // between their heads make it possible to see them overtake one another
    // below the high shadow. No detachment along the lower margin.
    struct Spur {float x,h,span,trail,phase;};
    static const Spur ridges[]={
        {-755,182,192,176,.6f},{-533,202,162,286,.87f},
        {-356,307,192,189,-.77f},{-118,241,195,246,.15f},
        {123,382,183,238,-3.4f},{297,234,168,284,1.3f},{480,323,228,223,.27f}};
    int j=0;
    for(auto lift:ridges){
        RNG g(5417u+525331u*(++j));
        float start=lift.phase;
        float w=sin(.547f*s+start);
        float width=lift.span;
        float z=v.front+lift.trail+34.f*w+.22f*verge(lift.x,s)-22.f;
        float x=lift.x+17.f*sinf(start+.475f*s)-3.66f*s;
        float base=groundHeight(z);
        float high=lift.h*(.88f+.176f*w);
        V r(width*1.196f,.593f*high,width*.871f);
        V p(x,base+.364f*high,z+29.f);
        v.ball(p,r,.031f,.34f);
        float tilt=g(-.34f,.22f);
        v.ball(p-X*width*.25f+Z*85,r*V(1.52f,.89f,1.26f),.21f,.49f);
        float roll=s*g(.309f,.458f)+start;
        V top=p+V(.16f*width*w,.33f*high,.16f*width);
        Swell{top,r*V(.784f,.661f,.732f),roll,tilt,.281f+w*.216f,4137u+U(j)}.roll(v,13);
        V strut=p+V(.37f*width,.092f*high,-.31f*width);
        Swell{strut,r*V(.52f,.638f,.631f),.86f*roll+.56f,.15f*tilt,.21f,5591u+U(j)}.roll(v,11,.96f);
    }
    // Distinct sectors of the faster part of the flow slip past one another.
    // Half way up its face the fine fraction has separated from the coarse
    // bed. The former rolls over, the latter is still running downhill.
    for(int i=-11;i<=9;i++){
        RNG g(U(1289307+i*34303));
        float a=s*g(.422f,.73f)+g(0,TAU);
        float dx=12.9f*sinf(a*.717f);
        float x=i*57.94f+g(-22,17)+dx-1.98f*s;
        float r=g(39.f,73.f)+8.4f*sinf(a);
        float incline=verge(x,s);
        float sky=44.f*gaussian((x+99.f)/112.f)+11.f*gaussian((x-208.f)/161.f);
        float y0=r*g(.616f,1.148f)+r*.315f*sinf(a)+sky*.6f;
        float z=v.front+.54f*incline+g(37,75)+.94f*r-10.4f*cosf(a);
        float y=groundHeight(z)+y0;
        V size(r*g(1.11f,1.61f),r*g(1.03f,1.522f)+sky*.49f,r*g(1.06f,1.34f));
        V p(x,y,z);
        Swell{p,size,a,-.067f+.26f*sinf(a),.18f+.314f*cosf(a),U(7894+i)}.roll(v,9);
        V tail=p+V(g(-27,23),-y0*.74f,-r*.37f);
        v.ball(tail,size*V(1.32f,.724f,.861f),.14f,.31f);
    }
    // The leading ranks emerge on a much smaller scale. Their eyes only
    // rise a few metres above the roof ridges. A flattened extension of
    // each projects under the wake of its neighbours.
    for(int i=-29;i<=28;i++){
        RNG g(U(3365532+i*17333));
        float a=s*g(.722f,1.39f)+g(0,TAU);
        float x=i*20.856f+g(-8,8)-1.92f*(s-7)+3.43f*cosf(a*.719f);
        float reach=verge(x,s);
        float r=g(11.3f,29.6f)*(1.f+.157f*sinf(a));
        float z=v.front+reach+g(-2.3f,9.1f)+r*1.234f+3.11f*cosf(a);
        float y=groundHeight(z)+r*g(.784f,1.21f)+r*.179f*sinf(a);
        V size(r*g(1.01f,1.58f),r*g(.791f,1.48f),r*g(.893f,1.211f));
        float temper=.239f+.417f*sinf(a);
        Swell{V(x,y,z),size,a,g(-.17f,.32f),temper,U(8517+i)}.roll(v,8);
        V pad(x,groundHeight(z)-.91f,z+29.f);
        v.ball(pad,V(39.f,34.57f,54.f),.238f,.22f);
        float nose=g(5.9f,13.86f);
        float crest=v.front+reach-nose*.47f+.8f*sin(.83f*a);
        V at(x+4*sin(a),groundHeight(crest)+nose*.56f,crest+4);
        v.ball(at+Z*15.f,V(21.f,nose,19.f),.368f,.531f);
        Swell{at,V(nose*1.36f,nose*1.15f,nose*.949f),a*1.763f,.04f,.18f*cosf(a*1.682f),U(8798+i)}.roll(v,6,.784f);
    }
}
