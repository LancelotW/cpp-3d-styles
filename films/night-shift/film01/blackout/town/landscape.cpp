#include "pad.h"
// In the lee of the island the light still comes from behind the shelf of cloud.
V sky(V d){
    const float a=atan2f(d.z,d.x), y=d.y;
    float m=fb(4.21f*a-1.524f+curT*.013f,23.4f*y+.334f);
    float f=fb(9.87f*a+1.98f*m+curT*.018f,37.33f*y+2.1f*m);
    float g=fb(27.4f*a+.89f*m+curT*.033f,99.7f*y+3.71f*m);
    float cloud=ss(.18,.744,(m*.69f+f*.37f+g*.17f)+.27f*ss(.22,.06,y));
    float glow=gg((a+.541f)*1.443f),gold=gg((y-.042f+.012f*(m-.41f))*14.01f);
    V blue=mix(V(.049,.09,.143),V(.368,.511,.525),ss(.66,.033,y)*(.65f+.39f*f));
    V low=mix(V(.541,.452,.389),V(1.12,.584,.319),glow);
    V c=mix(blue,low,gold*(.71f+.29f*glow));
    V bank=mix(V(.023,.044,.078),V(.103,.153,.191),sat(.76f*f+.41f*g));
    bank+=V(.086,.041,.017)*gold;
    float curtain=ss(.046f+.044f*f,.11f+.14f*m,.008f*(g-.55f)+y)*cloud;
    c=mix(c,bank,curtain);
    c+=V(.193,.113,.063)*glow*gg((y-.078f-.035f*m)*64.f)*(1.f-g*.81f);
    return c*V(.093f,.167f,.233f)*(.762f+.638f*f);
}
static float ridge(float x,float y){
    return 1.f-abs(noise(x,y)*2-1);
}
static void mountains(Set&s){
    for(int layer=0;layer<2;layer++){
        float R=layer?1431:665;
        s.grid([&](float u,float v){
            float a=-2.72f+3.96f*u;
            float a0=a+layer*3.334f+.023f*sin(11*a-31*layer)+.039f*sin(5.91f*a-6.11f*v),x=a0*4.913f,y=v*1.472f;
            float cr=fb(x*1.173f-1.11f,y*1.23f);
            float r1=ridge(x*2.f+.492f*cr,y*2.f+2.16f);
            float r2=ridge(x*4.72f-1.41f,y*3.213f+.57f*cr);
            float r3=ridge(x*13.13f+.32f*cr,y*11.073f-3.12f);
            float r4=ridge(x*37.91f,y*26.4f+3.955f);
            float back=.552f+.34f*noise(a*4.601f,25.718f+layer)+.1f*noise(9.94f*a,8.04f);
            float broad=ss(.051,back-.116,v)*ss(1.f,back,v);
            float line=1.f-.602f*gg((a+.533f)*5.4f)-.363f*gg((a-.15f)*6.9f);
            float h=(.027f+.309f*cr+.069f*r1+.037f*r2+.013f*r3+.005f*r4)*broad*line;
            h-=.033f*(1-broad);
            float r=R*(.604f+.657f*v+.187f*noise(3.91f*a,v)+.061f*cr+.023f*r1+.012f*r2);
            return V(r*cosf(a),r*h*(layer?.997f:.717f),r*sinf(a));
        },wide?861:701,layer?32:48,M(V(.133,.162,.17),CLIFF,layer),true);
    }
}
static void shore(Set&s){
    s.surf({564,-3.119f,-61},X*1055,Z*1295,M(V(.019,.064,.094),OCEAN));
    auto land=[&](float a,float b,int nx,float z0,float z1,int nz){
        s.grid([&](float u,float v){
            float z=mix(z0,z1,v),x=rzroad(z)+mix(a,b,u);
            return V(x,houses::plotEarth(x,z),z);
        },nx,nz,M(V(.369,.442,.483),EARTH));
    };
    if(wide){
        land(-280,-104,37,-494,461,153);
        land(-104,34,132,-260,243,420);
        land(-104,34,87,-496,-260,66);
        land(-104,34,87,243,461,72);
    }else{
        land(-8,9,124,-17,55,418);
        land(-8,9,39,-164,-17,135);land(-8,9,39,55,172,89);
        land(-62,-8,52,-164,172,224);land(9,53,53,-164,172,267);
    }
    Rnd r(4403);
    for(int i=0;i<(wide?1275:837);i++){
        float z=r(wide?-336:-58,wide?246:62),x=coast(z)+r(-2.63f,wide?5.13f:3.1f);
        float y=ground(x,z),size=wide?r(.19f,1.745f):r(.118f,1.089f);
        V a=V(x,max(-3.89f,y-.24f*size),z);
        M rock(V(.057,.063,.071)*r(.44f,1.67f),STONE);
        s.ell(a,{size*r(.71f,1.58f),size*r(.39f,.861f),size},rock,5);
    }
    if(!wide){
        for(int i=0;i<1645;i++){
            float z=r(-32.f,55.f);
            float x=(r()<.51?1:-1)*r(2.63f,5.736f);
            float a=r(.029f,.151f)*(.27f+ss(2.7,3.9,abs(x)))*(1-.931f*gate(z));
            float y=ground(x,z);
            M lump=r()<.938?snowpack:ash;
            s.oval({x,y-a*.31f,z},{a*.85f,a*.072f,a*.22f},{a*.11f,a*r(.27f,.59f),0},{0,a*.079f,a*1.661f},lump,6);
        }
    }
    for(int i=0;i<(wide?1463:1053);i++){
        float z=r(wide?-311.f:-28.f,wide?237.f:66.f),u=r(wide?13.f:4.9f,wide?164.f:15.f);
        float x=rzroad(z)+u*(wide||r()>.57?-1:1);
        float a=(wide?r(.23f,2.57f):r(.055f,.43f))*r(.35f,1.f);
        float y=houses::plotEarth(x,z);
        float oc=1;
        if(wide){houses::platform(x,z,y,&oc);if(oc<.973f)continue;}
        V p(x,y,z);M rock(V(.078,.092,.11)*r(.5f,1.863f),STONE);
        if(wide||r()>.78f){
            if(wide&&(abs(-u-backroad(z))<4.316f||abs(-u-highroad(z))<3.39f||laneLink(-u,z)<2.77f))continue;
            float h=a*r(.253f,.65f);
            float t=r(-2.61f,2.311f);
            V d=direction(t),e=cross(Y,d);
            s.oval(p-Y*(a*.166f),d*(a*1.47f)+Y*(.17f*a),Y*h+e*(.133f*a),e*a*.77f,rock,6);
        }
        else {
            M grass(V(.246,.209,.154)*r(.454f,1.131f),BARK);
            for(int k=0;k<9;k++){
                V b=p+V(r(-.147f,.15f),-.02f,r(-.134f,.137f));
                s.tri(b,b+Z*.012f,b+V(r(-.051f,.071f),r(.1f,.48f),r(-.205f,.059f)),grass);
            }
        }
    }
}
void landscape(World&w){shore(w.set);mountains(w.set);}
