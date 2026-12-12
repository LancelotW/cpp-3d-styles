#pragma once
#include "roil.h"
namespace water::pool {
// Emit concentric families of fluid parcels. Each family is a short
// pressure pulse with a different contact time, footprint and momentum.
// Keep the leading roll, stretched sheet and detached drops on the same
// trajectories. A new exposure can be visited without simulation history.
struct Spout {
    struct Pulse {
        float at,radius,up,out,feed,peel,finish;
    };
    static constexpr Pulse jump[2][4]={
        {{.0019f,.061f,1.75f,1.36f,.033f,.087f,.227f},
         {.0501f,.113f,2.653f,.727f,.083f,.069f,.286f},
         {.0793f,.092f,3.366f,.254f,.103f,.112f,.409f},
         {.1918f,.049f,2.517f,.227f,.127f,.166f,.471f}},
        {{.0019f,.090f,2.14f,1.631f,.047f,.113f,.318f},
         {.0776f,.179f,4.247f,.881f,.109f,.101f,.404f},
         {.1153f,.153f,5.061f,.417f,.144f,.122f,.496f},
         {.2468f,.093f,3.734f,.341f,.147f,.153f,.543f}}
    };
    // The knees come through the same hole as the cap. A much shorter
    // pressure history gives the two clean exhibition entries their small
    // separate kick at the toes.
    static constexpr Pulse recital[4]={
        {.0016f,.046f,1.316f,.769f,.029f,.051f,.186f},
        {.0296f,.136f,2.213f,.713f,.057f,.068f,.282f},
        {.0877f,.108f,1.699f,.428f,.048f,.042f,.234f},
        {.1763f,.047f,2.349f,.217f,.091f,.094f,.371f}
    };
    bool solo=false;
    int dad=0,part=0,sides=0,rows=0;
    float salt=0,t=0;
    Pulse pulse{};
    V centre;
    struct Thread {
        V radial;
        float theta,edge,fork,crest,speed,jet,curl,delay,lean;
    };
    struct Parcel {
        V p,v;
        float air,veil,lip,noise;
    };
    struct Crest {
        V p;
        float air,veil,lip,noise;
        FilmSample face,echo;
    };
    std::vector<Crest> grid;
    inline Thread seed(float theta)const{
        V n=around(theta);
        float q=theta+salt;
        float lobe=.74f+.205f*cosf(3*theta+salt)+.174f*cosf(7*theta-.65f*salt);
        float streak=.5f+.229f*sinf(11*q)+.211f*sinf(17*theta+2.48f*salt)+.109f*sinf(27*theta-.81f*salt);
        float narrow=sqr(std::max(.0f,cosf(13*theta+salt*.812f+.93f*cosf(3*theta+salt))));
        float drift=cloud(n.x*3.87f+salt,n.z*3.71f,3629+dad*32+part*13);
        float force=.621f+.258f*lobe+.234f*streak+.213f*(drift-.5f);
        float up=pulse.up*(force+.092f*narrow);
        float speed=pulse.out*(.58f+.317f*lobe+.41f*drift+.118f*streak);
        // The close sides of the two crowns meet as the cavities pinch.
        // Their transverse flux turns upward at the seam, then spills
        // across to form a single broken curtain.
        float inside=solo?0.f:ramp(-.36f,.96f,-n.z*sideOf(dad));
        speed*=1.f-(part==2?.635f:.43f)*inside;
        up*=1.f-.14f*inside-.078f*std::max(0.f,n.x);
        float delay=part==0?.0011f*(1+cosf(theta+salt)):
                    .009f*(1+cosf(3*theta+salt))+.007f*(1+sinf(8*theta+salt));
        if(solo)delay*=.49f;
        float lean=(solo?.148f:.212f)+.057f*sinf(2*theta+salt);
        return {n,theta,streak,narrow,drift,speed,up,lobe,delay,lean};
    }
    inline Parcel flight(const Thread& a,float u)const{
        float phi=a.theta;
        float bend=sinf(u*3.1415927f);
        float split=cloud(5.62f*a.radial.x+u*.73f+salt,6.71f*a.radial.z-u*1.23f+salt,733+part*17+dad*313);
        float corr=cloud(a.radial.x*19.18f+u*3.7f+salt,a.radial.z*17.4f+u*4.55f,957+part*17+dad*313);
        float spike=cloud(a.radial.x*41.71f+u*9.73f,a.radial.z*38.11f-u*10.3f+salt,74217);
        float launch=pulse.at+a.delay+pulse.feed*(1-u)*(.63f+.41f*split);
        float age=std::max(.0f,t-launch);
        float q=clip(u+.128f*bend*(split-.5f)+.081f*bend*(corr-.5f));
        float radial=a.speed*(.248f+.141f*q+.696f*q*q);
        float opening=pulse.radius*(.902f+.113f*a.curl+.076f*(split-.5f));
        float f=age/(1.f+.122f*age);
        float shift=solo?.051f:part==3?.095f:.121f;
        float r=opening+f*radial+shift*bend*(split-.529f)+.049f*bend*(spike-.5f)+.019f*(corr-.5f);
        float twist=phi+.23f*(corr-.5f)*bend+.118f*sinf(6*phi+salt)*bend+
                    .067f*sinf(17*q+3*phi+salt)*(.317f+.683f*q);
        V axis=around(twist);
        float rise=a.jet*(.061f+.939f*(.74f*q+.26f*q*q));
        rise*=1.f+.087f*bend*(spike-.5f);
        float lip=(rise*age-4.905f*age*age)/(1.f+.161f*age);
        float height=lip-.052f*(1-u)*(1-u);
        float loss=ramp(pulse.peel,pulse.finish,age);
        float ligament=ramp(.61f,.914f,a.edge*.76f+.43f*a.fork+.143f*a.crest);
        float tear=.42f*split+.363f*corr+.397f*spike+.08f*a.crest-.134f;
        float tail=loss*(.86f+.39f*u)+.288f*u*ramp(.063f,.194f,age);
        float film=1.f-ramp(tear-.101f,tear+.091f,tail);
        film=std::max(film,.61f*ligament*(1.f-ramp(.42f,.854f,loss))*(.59f+.41f*corr));
        film*=ramp(.0f,.016f,age)*ramp(-.072f,.018f,height)*(.287f+.417f*spike+.286f*corr);
        float edge=ramp(.814f,.983f,u)*(.47f+.62f*a.edge);
        float width=clip(.037f+.212f*(1-u)+.286f*split+.1f*corr+.151f*a.fork);
        float aerate=clip(width*(part==3?1.21f:part==2?.839f:.641f)+.219f*loss+
                           .123f*edge+.126f*sinf(3.91f*phi+u*6.2f)*bend);
        float peel=sideOf(dad)*(solo?.027f:part==2?.326f:.111f)*q;
        V drift=X*a.lean+Z*peel;
        V p=centre+axis*r+Y*height+drift*f;
        V velocity=(axis*radial+drift)/sqr(1.f+.122f*age);
        velocity+=Y*((rise-9.81f*age-.161f*4.905f*age*age)/sqr(1.f+.161f*age));
        return {p,velocity,aerate,film,edge,clip(.51f*split+.23f*corr+.49f*spike-.14f)};
    }
    void curtain(Lamellae& films){
        if(t<pulse.at||t>pulse.at+pulse.finish+.23f)return;
        grid.resize(sides*(rows+1));
        auto vertex=[&](int i,int k)->Crest&{
            i=i<0?i+sides:i>=sides?i-sides:i;
            return grid[i+k*sides];
        };
        for(int i=0;i<sides;i++){
            auto a=seed(turn*i/sides);
            for(int k=0;k<=rows;k++){
                auto p=flight(a,k/float(rows));
                auto&v=vertex(i,k);
                v.p=p.p;v.air=p.air;v.veil=p.veil;v.lip=p.lip;v.noise=p.noise;
            }
        }
        for(int i=0;i<sides;i++)for(int k=0;k<=rows;k++){
            auto&v=vertex(i,k);
            V radial=vertex(i+1,k).p-vertex(i-1,k).p;
            V rise=vertex(i,std::min(k+1,rows)).p-vertex(i,std::max(0,k-1)).p;
            V normal=unit(cross(radial,rise));
            v.face=films.front.sample(v.p,normal,v.air,v.veil,v.lip,v.noise);
            v.echo=films.reflection.sample(v.p,normal,v.air,v.veil,v.lip,v.noise);
        }
        auto face=[&](Crest&a,Crest&b,Crest&c){
            if(std::max({a.veil,b.veil,c.veil})<.02f)return;
            if(std::min({a.p.y,b.p.y,c.p.y})<-.181f)return;
            films.front.face(a.face,b.face,c.face);
            films.reflection.face(a.echo,b.echo,c.echo);
        };
        for(int k=0;k<rows;k++)for(int i=0;i<sides;i++){
            auto&a=vertex(i,k);auto&b=vertex(i+1,k);
            auto&c=vertex(i,k+1);auto&d=vertex(i+1,k+1);
            face(a,b,c);face(b,d,c);
        }
    }
    static inline void fly(Beads& o,V p,V v,float size,float opacity,float tint) {
        if(opacity<.006f||p.y<-.056f)return;
        float dx=dot(v,o.c.right),dy=dot(v,o.c.up);
        float track=sqrtf(dx*dx+dy*dy);
        float aspect=1.f+std::min(4.67f,track*.00247f/size);
        float energy=opacity*ramp(-.019f,.026f,p.y);
        o.drop(p,size,energy,tint,Beads::SPRAY,aspect,atan2f(dx,dy));
    }
    void pearls(Beads& o,const Roil& bed)const{
        if(t<=pulse.at)return;
        int number=solo?(part==0?141:173):part==3?169:part==2?311:part==0?113:227;
        for(int i=0;i<number;i++){
            Random rng{uint32_t(842383+36247*i+1728131*dad+924037*part)};
            float angle=turn*(i+rng())/number;
            auto a=seed(angle);
            float spray=rng();
            int count=int((solo?.479f:dad?1.3f:.847f)*((part==2?7:4)+9*spray+7*a.fork));
            float tendril=(.766f+.376f*rng())*(.813f+.233f*a.crest);
            for(int j=0;j<count;j++){
                float weight=rng();
                float r=.00098f+.0032f*weight*weight+.0067f*fourth(weight)*fourth(weight);
                float tip=rng();float u=1.f-tip*tip*.956f;
                float start=pulse.at+a.delay+pulse.feed*(1-u)*rng(.17f,1.31f)+rng(-.006f,.054f);
                float age=t-std::max(.002f,start);
                float speed=a.jet*(.53f+.624f*u)*rng(.79f,1.176f);
                float side=a.speed*(.61f+.531f*u)*rng(.611f,1.69f);
                float drag=.131f+.319f*(.0031f/r);
                float horizontal=age/(1.f+.46f*age*drag);
                float vertical=age/(1.f+.27f*age*drag);
                float phi=angle+rng.normal()*(.023f+.093f*tip);
                float initial=solo?rng(-.013f,.023f):rng(-.023f,.053f);
                float strength=rng(.379f,.842f);
                float shimmer=.153f+.676f*rng();
                float scatter=rng.normal();
                if(age<=0)continue;
                V outward=around(phi);
                float up=std::min(solo?3.331f:dad?7.04f:4.916f,speed*tendril);
                float rise=initial+vertical*(up-4.905f*age);
                V drift=outward*side+X*a.lean+Z*(sideOf(dad)*(solo?.028f:.131f)+scatter*(solo?.112f:.234f));
                if(r>.0053f && age>.067f && (i*17+j*23)%4==0){
                    float v0=up+initial*.27f*drag;
                    float end=(v0+sqrtf(std::max(0.f,v0*v0+19.62f*initial)))/9.81f;
                    if(age>end){
                        V q=centre+outward*pulse.radius+drift*(end/(1+.46f*end*drag));
                        float speed=(9.81f*end-up+.27f*drag*4.905f*end*end)/sqr(1.f+.27f*end*drag);
                        bed.contact(q,age-end,r,speed,rng.s);
                    }
                }
                if(rise<-.018f)continue;
                V p=centre+outward*pulse.radius+drift*horizontal+Y*rise;
                V v=drift/sqr(1.f+.46f*age*drag);
                v+=Y*((up-9.81f*age-.27f*drag*4.905f*age*age)/sqr(1.f+.27f*age*drag));
                float scale=solo?.713f:dad?1.f:.853f;
                fly(o,p,v,r*scale,strength*ramp(.003f,.027f,age),shimmer);
            }
        }
    }
    // The outer roll shreds into short streamers, then into successively
    // smaller beads. The daughters begin at their parent's position with
    // the same velocity. Only the fluid that has peeled away can separate.
    void unweave(Beads&o)const{
        if(part==0||t<pulse.at+.019f)return;
        int count=solo?(part==2?136:194):part==3?303:part==2?734:464;
        for(int i=0;i<count;i++){
            Random rng{uint32_t(688163+25169*i+183291*dad+11946*part)};
            float angle=turn*(i+rng())/count;
            auto a=seed(angle);
            V tangent=cross(a.radial,Y);
            float q=.91f*rng(),u=1.f-q*q;
            float birth=pulse.at+a.delay+pulse.feed*(1-u)+rng(.026f,.127f);
            float dt=t-birth;
            if(dt<=0)continue;
            auto film=flight(a,u);
            float speed=rng();
            float size=(.0038f+.0144f*sqr(speed)+.0091f*sqr(a.fork))*(solo?.586f:dad?1.188f:.906f);
            float steam=rng(.065f,.197f);
            float radius=size*(1.f-.56f*ramp(steam,.278f,dt));
            float point=rng(.167f,.793f);
            V speed0=tangent*(rng.normal()*.237f)+a.radial*rng(-.035f,.43f)+Y*rng(-.126f,.241f);
            V tip=film.p+speed0*dt;
            float rise=ramp(-.014f,.034f,tip.y);
            if(rise<=.0f&&film.v.y<0)continue;
            V v=film.v+speed0;
            float dx=dot(v,o.c.right),dy=dot(v,o.c.up);
            float track=sqrtf(dx*dx+dy*dy);
            float stretch=1.f+std::min(4.67f,track*.0083f/radius);
            float yield=ramp(.003f,.052f,dt)*ramp(.592f,.13f,dt)*rise;
            if(yield>.003f){
                o.drop(tip,radius,yield*rng(.431f,.879f),point,Beads::SHRED,stretch,atan2f(dx,dy));
            }else rng();
            float flyTime=dt-steam;
            int n=3+int(sqr(speed)*8);
            for(int k=0;k<n;k++){
                V delta=V(rng.normal(),rng.normal(),rng.normal())*rng(.071f,.613f);
                V d=delta*flyTime;
                V p=tip+d;
                V drift=v+delta;
                float r=size*rng(.167f,.617f);
                float life=ramp(.0f,.049f,flyTime)*rng(.377f,.914f);
                float colour=rng(.089f,.887f);
                if(flyTime>0&&p.y>-.025f)fly(o,p,drift,r,life,colour);
            }
        }
    }
    void nozzle(Beads& b,const Roil& bed,int actor,int i,float age){
        dad=actor;part=i;pulse=jump[dad][i];t=age;
        if(age<=pulse.at-.008f)return;
        salt=.371f+i*1.331f+dad*1.912f;
        centre=landing(dad)+X*(i==0?-.029f:i==1?.004f:i==2?.056f:.155f);
        float density=std::clamp(b.c.w/1360.f,.743f,1.31f);
        sides=int(density*(i==2?278:i==1?232:167));
        rows=int(density*(i==2?39:i==1?33:25));
        if(i==0){
            // Separate toe pads pierce the surface at the same exposure.
            // Their small outward lips meet before the hips arrive.
            pulse.radius*=.523f;pulse.out*=.769f;pulse.feed*=.748f;
            sides=std::max(56,2*sides/3);
            for(int k=0;k<2;k++){
                centre=bed.hit.swimmers[actor].contact[k]-X*(actor?.021f:.014f);
                salt+=k*1.077f;
                curtain(b.sheets);
                pearls(b,bed);
            }
            return;
        }
        curtain(b.sheets);
        pearls(b,bed);
        unweave(b);
    }
    void single(Beads& b,const Entry& e,const Daylight& day);
    void throwBoth(Beads&b,const Entry&e,const Daylight& day){
        if(e.age<.001f)return;
        b.sheets.begin(b.c);
        Roil bed{b,day,e.impact};
        for(int j=0;j<2;j++){
            bed.patch(j);
            for(int i=0;i<4;i++)nozzle(b,bed,j,i,e.age);
        }
    }
};
} // namespace water::pool
