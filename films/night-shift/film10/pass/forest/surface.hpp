#pragma once
namespace forest {
enum Surface : int {
    BEAM=1, PIER, POLE, CONCRETE, BASALT, BARK, SOIL, DECK, ENAMEL, REFLEX, CURB, FERRO, STEEL, STAIRS, GRAVEL, RIPPLE, SPRING, SEDGE, OUTLET
};
inline Mat painted(V base,int tag,float rough=.38f,float metal=.14f,float coat=.32f){
    return Mat(base,rough,metal,coat,V(),K_RAIL,tag);
}
inline Mat mineral(V base,int tag,float wet=.33f){
    return Mat(base,.63f,0,wet,V(),K_WALL,tag);
}
inline Mat marker(V base,bool retro=true){
    return Mat(base,.38f,.015f,.29f,V(),K_RAIL,retro?REFLEX:ENAMEL);
}
inline void surface(const Scene&s,const Hit&h,Mat&m,V&n){
    V p=h.p;
    float x=p.x,y=p.y,z=p.z;
    float focus=smooth(.05f,.006f,h.pixel);
    if(m.tag==SPRING){
        // The reflecting pool is sheltered. Only fine rain, reflected
        // alder boughs and the ripple of the slow current disturb its skin.
        float agitation=n2(8.93f*x+.52f*s.time,13.07f*z-1.02f*s.time,921);
        float fold=n2(18.14f*x+agitation,7.21f*z-.47f*s.time,347);
        float ripple=0;
        n=UP+V((agitation-.5f)*.043f,0,(fold-.5f)*.056f);
        for(int j=0;j<2;j++){
            float u=x*(j?2.13f:2.68f)+.44f*j,v=z*(j?2.29f:2.68f)+.17f*j;
            int a=int(floorf(u)),b=int(floorf(v));
            float age=fract(s.time*(j?1.67f:1.19f)+hash(a,b,687+j));
            V d=V(fract(u)-.5f+(hash(a,b,114+j)-.5f)*.21f,0,fract(v)-.5f+(hash(a,b,552+j)-.5f)*.21f);
            float l=len(d);
            float r=(l-age*.383f)*35.f;
            float wind=pulse(r)*sq(1-age);
            n+=norm(d)*(.186f*wind*r);
            ripple+=wind;
        }
        n=norm(n);
        V reflected=n*(2*dot(h.view,n))-h.view;
        float h=3.16f/std::max(.13f,reflected.y);
        float a=x+h*reflected.x,b=z+h*reflected.z;
        float trees=fb(a*.43f,b*.53f,814)*.67f+n2(a*1.7f,b*2.1f,184)*.33f;
        float overhang=fb(x*.69f,z*.38f,711);
        float opening=smooth(.31f,.77f,.56f*trees+.44f*overhang+.062f*(fold-.46f));
        float shore=smooth(6.03f,6.87f,x)*smooth(8.67f,7.46f,x);
        float canopy=smooth(-18.f,-5.f,z)*(.49f+.51f*shore);
        float shine=(.27f+.73f*canopy)*opening;
        m.emit+=V(.0013f,.0031f,.0037f)+V(.0106f,.0236f,.0351f)*shine;
        m.emit+=V(.014f,.023f,.028f)*ripple*(.38f+.69f*canopy);
        float copper=pulse((z+.27f*x-2.3f+agitation*.83f)*.58f)*smooth(.5f,.93f,fold+.19f*agitation);
        m.emit+=V(.023f,.009f,.002f)*copper;
        m.rough=.235f+.079f*fold;
        return;
    }
    if(m.tag==RIPPLE){
        float f=n2(3.65f*x-2.37f*s.time,5.49f*z,54);
        float curl=n2(2.13f*x-s.time*2.5f,4.23f*z+f,29);
        float caustic=n2(1.18f*x-s.time*.58f,1.64f*z+f*.26f,791);
        float drift=n2(7.11f*x-4.29f*s.time,9.42f*z+curl*.7f,114);
        float step=pulse((x+334.2f)*1.11f)+pulse((x+326.48f)*1.7f)+pulse((x+316.3f)*.58f);
        float spec=smooth(.61f,.89f,.42f*curl+.3f*f+.19f*drift+.09f*caustic);
        float foam=smooth(.46f,.91f,drift*.42f+f*.58f)*step;
        n=norm(UP+V((f-.5f)*.75f+.17f*step,0,(curl-.5f)*.86f));
        m.emit=m.emit*(.44f+1.23f*caustic)+V(.031f,.071f,.102f)*spec+V(.039f,.058f,.068f)*foam;
        return;
    }
    if(m.kind==K_RAIL){
        float u=x*.83f+z*1.16f, v=y;
        float salt=n2(u*57.f+x*19,v*117.f+z*13,882);
        float weather=n2(x*1.87f+z*3.19f,y*1.91f,138);
        float run=n2(u*13.f-z*4.62f,v*3.66f+x*.41f,552);
        float spot=smooth(.787f,.97f,.32f*weather+.37f*salt+.31f*run);
        if(m.tag==BEAM){
            Road q=road(h.station);
            float v=dot(p-q.p,q.u),station=h.station+dot(p-q.p,q.f);
            float grime=n2(station*.884f,v*26.5f,335);
            float hatch=n2(station*16.14f,v*237.f,611);
            float splice=fabsf(fract((station-.037f)*.25f+.5f)-.5f)*4;
            float line=pulse((v-.516f)*51.f)+pulse((v-.701f)*48.f);
            float lip=pulse((v-.607f)*27.6f);
            float mud=lip*(.19f+.5f*grime)+.31f*smooth(.121f,.028f,splice);
            float worn=n2(station*3.98f,v*158.f,1336);
            float saltRock=smooth(.655f,.871f,.63f*worn+.37f*hatch)*focus;
            m.base*=.864f+.137f*line+.091f*grime-.31f*mud;
            m.base=mix(m.base,V(.273f,.201f,.138f),.28f*mud+.41f*saltRock);
            m.rough=std::clamp(m.rough+.106f*mud+.052f*(hatch-.5f)-.087f*line,.201f,.53f);
            m.coat=.56f+.22f*line;
        }
        if(m.tag==REFLEX){
            float light=0;
            for(const Car&car:s.car){
                V v=h.p-car.point(0,.61f,1.96f);
                float along=dot(v,car.f);
                if(along<.3f||along>138.f)continue;
                float lat=dot(v,car.r);
                float t=smooth(.8f,.39f,std::abs(dot(v,car.u))/(2.f+along*.11f));
                t*=smooth(.65f,.128f,std::abs(lat)/(1+along));
                float match=sat(dot(-norm(v),h.view));
                float back=sq(sq(sq(sq(match))));
                light+=car.lights*t*(.12f+1.33f*back)*smooth(132,28,along);
            }
            m.emit+=m.base*(.0041f+light*.87f)*(.85f+.25f*salt);
            m.base*=.85f+.18f*weather+.11f*salt;
            return;
        }
        m.base*=.79f+.24f*weather+.1f*salt-(m.tag==BEAM?.15f:.047f)*smooth(.6f,.83f,run);
        if(m.tag==BEAM||m.tag==PIER||m.tag==FERRO||m.tag==POLE){
            float pit=spot*.87f+.21f*smooth(.656f,.84f,.61f*weather+.39f*run);
            m.base=mix(m.base,V(.14f,.058f,.015f),pit);
            m.rough+=pit*.24f;
            float wet=.82f+.18f*weather;
            float bead=smooth(.73f,.97f,salt)*focus;
            m.coat=m.coat*wet+.42f*bead;
            n=norm(n+V((run-.5f)*.035f,(salt-.5f)*(.018f+.11f*bead),(weather-.5f)*.04f));
        }
        return;
    }
    if(m.tag==BARK){
        float u=x*.71f+z*.27f;
        float warp=(n2(x*2.8f+z*4.8f,y*1.2f,71)-.5f)*.093f;
        float w=n2(u*31.f+warp*31,y*1.47f,411);
        float a=n2(z*87.f-x*26.f+warp*5.f,y*4.7f,716);
        float f=n2(x*118.f-z*177.f,y*15.74f,755);
        float b=.26f+w*.88f+.31f*a+.32f*f;
        m.base*=b*(1.f-.58f*smooth(.28f,.129f,a*.7f+w*.3f));
        float lichen=smooth(.68f,.875f,.65f*n2(x*7-z*9,y*4,58)+.35f*f);
        m.base=mix(m.base,V(.066f,.079f,.035f),lichen*.69f);
        n=norm(n+V(a-.5f,(f-.5f)*.32f,w-.5f)*.34f);
        m.rough+=.17f*(w-.5f);
        return;
    }
    float u=std::abs(n.x)>std::abs(n.z)?z:x;
    float v=y+(std::abs(n.y)>.71f?(std::abs(n.x)>std::abs(n.z)?x:z):0);
    if(m.tag==CONCRETE){
        Road q=road(h.station);
        float ds=dot(p-q.p,q.f)/std::max(.76f,1-h.x*q.curve);
        u=h.station+ds;
        v=y-q.p.y-ds*q.f.y;
    }
    float grain=n2(u*134.f,v*137.f,871);
    float peb=n2(u*31.2f+v*.54f,v*46.f,334);
    float pelt=n2(u*3.66f,v*3.74f,7);
    float wet=n2(u*.947f,v*.61f,458);
    float rust=n2(u*4.36f,v*.71f,174);
    float rough=grain*.38f+peb*.36f+pelt*.26f;
    m.base*=.34f+grain*.28f+peb*.29f+pelt*.4f+wet*.37f;
    m.rough=std::clamp(m.rough+.34f*(rough-.5f)-.104f*wet,.2f,.87f);
    if(m.tag==CONCRETE||m.tag==DECK||m.tag==CURB||m.tag==STAIRS){
        float a=u+.0041f*grain+.0044f*peb,b=v+.0054f*peb;
        if(m.tag==CONCRETE){
            // Mortared stone pitching in a staggered diamond bond.
            float l=(a+b*.91f)*1.36f,r=(a-b*.91f)*1.36f;
            float A=std::abs(fract(l+.5f)-.5f),B=std::abs(fract(r+.5f)-.5f);
            float gap=std::min(A,B);
            float edge=smooth(.004f,.047f,gap);
            float rise=smooth(.019f,.043f,gap)*smooth(.09f,.041f,gap);
            float unit=hash(int(floorf(l)),int(floorf(r)),36);
            float wetGap=std::abs(fract((u+.03f)*.125f+.5f)-.5f)*8;
            float deposit=haze(wetGap*3.6f);
            float shade=1-.43f*smooth(.52f,.0f,v);
            float streak=n2(u*6.13f,v*.56f,164);
            float run=smooth(.41f,.86f,.43f*streak+.31f*rust+.26f*wet);
            float weathering=smooth(.48f,.85f,.67f*streak+.33f*grain)*smooth(.92f,.19f,v);
            float saltTrail=fb(u*2.24f+peb*.038f,v*.81f,784);
            float waterline=smooth(.52f,.81f,.39f*streak+.38f*saltTrail+.23f*peb);
            float decay=smooth(.32f,.79f,saltTrail*.63f+.37f*wet);
            m.base*=shade*(1-.27f*deposit-.33f*run)*(.91f+.22f*saltTrail-.21f*waterline);
            m.base=mix(m.base,V(.073f,.062f,.035f),decay*.43f*smooth(.64f,.06f,v));
            m.coat+=.087f*waterline;
            m.base=mix(m.base,V(.035f,.033f,.017f),.69f*weathering);
            m.coat=std::min(.95f,m.coat+.22f*run+.16f*deposit);
            m.rough=std::max(.37f,m.rough-.088f*run);
            m.base*=(.74f+.44f*unit)*(.22f+.78f*edge+.21f*rise);
            float dx=(fract(l)<.5f?1.f:-1.f)*rise;
            float dy=(fract(r)<.5f?1.f:-1.f)*rise;
            V side=norm(cross(n,UP));n=norm(n+side*((dx+dy)*.26f)+UP*((dx-dy)*.26f));
            float algae=smooth(.51f,.82f,.5f*rust+.21f*pelt+.29f*wet+.06f*(1-edge));
            m.base=mix(m.base,V(.021f,.031f,.014f)*(.5f+.62f*grain),algae*.85f);
        }
        if(m.tag==CURB&&fabsf(h.x)<4.92f){
            float seam=std::abs(fract(h.station*.5013f+.5f)-.5f);
            float grime=smooth(.46f,.78f,.59f*rust+.41f*peb);
            m.base*=(.42f+.58f*smooth(.0012f,.0067f,seam))*(1-.19f*grime);
            m.coat+=grime*.16f;
        }
        if(m.tag==DECK){
            float gap=std::min(std::abs(fract(a*.417f)-.5f),std::abs(fract(b*.842f)-.5f));
            m.base*=.63f+.37f*smooth(.001f,.013f,gap);
        }
        float leak=smooth(.55f,.86f,.6f*rust+.4f*peb);
        m.base*=1-.38f*leak;
        m.coat+=leak*.22f;
        n=norm(n+V((grain-.5f)*.143f,(peb-.5f)*.137f,(pelt-.5f)*.12f));
    }else{
        float light=n2(u*.32f,v*.4f,315);
        if(m.tag==BASALT||m.tag==SOIL||m.tag==SEDGE||m.tag==OUTLET){
            float leaf=n2(x*9.87f+z*6.32f,z*12.21f-y*8.27f,95);
            float marbling=fb(x*.73f+z*.83f,y*1.39f-z*.52f,17);
            m.base*=.38f+.61f*marbling+.19f*leaf;
            m.coat*=.44f+.48f*marbling;
            m.rough=std::max(m.rough,.52f+.18f*leaf);
        }
        if(m.tag==SEDGE||m.tag==OUTLET||(m.tag==SOIL&&x< -4.68f&&fabsf(z-7.12f)<1.62f)){
            float band=m.tag==SEDGE?smooth(-.21f,-.69f,y):smooth(.84f,.19f,fabsf(z-7.12f));
            float rain=band*(.44f+.56f*wet);
            m.base*=.76f-.43f*rain;
            m.rough=.47f-.23f*rain+.13f*(peb-.5f);
            m.coat=.37f+.45f*rain;
        }
        float moss=smooth(.38f,.79f,.43f*light+.31f*pelt+.26f*peb);
        if(m.tag!=GRAVEL)m.base=mix(m.base,V(.033f,.056f,.026f)*(.41f+rough),moss*.73f);
        m.base*=.55f+.69f*light+.26f*peb;
        n=norm(n+V((peb-.5f)*.38f,(grain-.5f)*.31f,(pelt-.5f)*.35f));
    }
}
} // namespace forest
