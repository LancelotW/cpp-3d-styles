#include "continuity.h"
#include "specimen.h"

namespace tessera {
using namespace solaire;
struct P {
    float u=0,v=0;
    P operator+(P p)const{return{u+p.u,v+p.v};}
    P operator-(P p)const{return{u-p.u,v-p.v};}
    P operator*(float k)const{return{u*k,v*k};}
    float size()const{return sqrtf(u*u+v*v);}
};
inline P polar(float a){return {cosf(a),sinf(a)};}
inline float heading(P p){return atan2f(p.v,p.u);}
inline P rotated(P p,float a){return {cosf(a)*p.u-sinf(a)*p.v,sinf(a)*p.u+cosf(a)*p.v};}

// Each batch is sorted by hand, as a hotel gardener would sort his
// sweepings. No two laminae have the same tooth, curl or exact colour.
enum Dye { CLARET, MADDER, CHERRY, SCARLET, CITRUS, CARAMEL, HONEY, MAIZE, BISCUIT, PALE, BAY, SEPIA };
const int swatches[][5]={
    {0x45121d,0x4d1721,0x531a22,0x560e1b,0x45111e},
    {0x7a1220,0x701622,0x861622,0x741227,0x821326},
    {0xbe171b,0xb52619,0xc42011,0xbc1915,0xc8261d},
    {0xf23311,0xde260a,0xe43714,0xef2c13,0xe72710},
    {0xeb5715,0xf06c0e,0xe5570a,0xf06a1c,0xdf4908},
    {0xc8610a,0xbf560b,0xbc5116,0xca6f0d,0xbb5611},
    {0xf0950c,0xef8810,0xf8a017,0xed8318,0xec980a},
    {0xeab431,0xf8c23e,0xffbf26,0xefa825,0xf3b512},
    {0xe9b15f,0xf5bd69,0xe5a55b,0xf4bd6d,0xf8c979},
    {0xffdf9b,0xffe8af,0xffe4aa,0xffeba8,0xffdb95},
    {0x624424,0x79562a,0x725022,0x814e18,0x734517},
    {0x321820,0x37131a,0x431922,0x421619,0x37151b}
};
enum Species{MAPLE,ELM,OAK,WILLOW};
struct Found {
    P centre;
    float bearing,size,h,tilt,bank,curl;
    int paint,seed,type,kind;
};
struct Workshop {
    vector<Found> leaves;
    Rand rng{355863};
    void put(P p,float bearing,float r,int dye,int type=ELM,float h=0,int kind=0){
        int seed=rng.pick(1497827)+131;
        int c=october::tint(swatches[dye][rng.pick(5)],rng(.96f,1.043f),rng(-2.f,2.f));
        p=p+P{rng(-1,1),rng(-1,1)}*(r*.044f);
        float angle=bearing+rng(-.091f,.091f);
        leaves.push_back({p,angle,r*rng(.958f,1.043f),h+rng(.0001,.0012),
            rng(-.062f,.046f),rng(-.091f,.091f),rng(.08f,.41f),c,seed,type,kind});
    }
    void row(P a,P b,int n,int dye,float r,float turn=0,int species=ELM,float h=.007f){
        float dir=heading(b-a);
        for(int i=0;i<n;i++)put(a+(b-a)*((i+.5f)/n),dir+turn,r,dye,species,h);
    }
    void circ(P ctr,float radius,int n,float phase,int dye,float size,
            int species=ELM,float turn=halfpi,float h=.008f){
        for(int i=0;i<n;i++){
            float a=phase+tau*i/n;
            put(ctr+polar(a)*radius,a+turn,size,dye,species,h);
        }
    }
    void bed(){
        // Overlapping courses of elm and oak. The central rosette has
        // darker leaves laid in radiating ranks inside a scalloped rim.
        constexpr float du=.0473f, dv=.0632f;
        for(int j=-19;j<=19;j++){
            float v=j*dv;
            for(int i=-62;i<=62;i++){
                float u=(i+.5f*(abs(j)%2))*du;
                float x=abs(u),y=abs(v);
                if(x>2.917f)continue;
                float a=atan2f(v,u),rho=sqrtf(u*u+v*v);
                float s=sqrtf(sq((x-1.79f)/1.09f)+sq(v));
                int dye=SCARLET;
                if(x>2.69f||y>1.014f)dye=CLARET;
                else if(x>2.60f||y>.947f)dye=MADDER;
                else if(rho<.942f+.086f*cosf(8*a))dye=CLARET;
                else if(s<.632f)dye=MADDER;
                else if(y>.83f||x>2.47f)dye=CHERRY;
                else if(abs(v)<.14f)dye=CITRUS;
                if(rho<.62f)dye=CHERRY;
                float turn=halfpi+(i&1?.142f:-.142f);
                if(rho<.93f)turn=a;
                else if(s<.68f)turn=atan2f(v,x-1.79f)*(u<0?-1:1);
                int species=rng.pick(11)?ELM:OAK;
                float size=.049f;
                put({u,v},turn,size,dye,species,0);
            }
        }
    }
    void sun(){
        const P C{0,0};
        // The Sole's sun translated into a wind rose. A variegated
        // scallop surrounds sixteen long and sixteen short rays.
        for(int i=0;i<112;i++){
            float a=tau*i/112;
            float h=.951f+.072f*cosf(8*a)-.077f*pow4(sinf(a));
            float delta=-.576f*sinf(8*a)-.308f*sq(sinf(a))*sinf(a)*cosf(a);
            int hue=i%2?BISCUIT:PALE;
            put(polar(a)*h,a+halfpi-atan2f(delta,h),.050f,hue,ELM,.0085f);
            put(polar(a)*(h-.061f),a+.164f,.054f,MADDER,ELM,.008f);
        }
        for(int i=0;i<16;i++){
            float a=tau*i/16;
            P d=polar(a),e=polar(a+halfpi);
            float tip=(i%2?.816f:.955f)-.081f*pow4(sinf(a));
            for(int row=0;row<6;row++){
                float t=row/5.f;
                float y=lerp(.466f,tip-.069f,t);
                for(int k=-1;k<=1;k++){
                    if(row==5&&k)continue;
                    P pos=d*y+e*(k*(.051f-.016f*t));
                    float angle=a-k*lerp(.12f,.43f,t);
                    int dye=k==1?HONEY:k<0?PALE:MAIZE;
                    put(pos,angle,k?.056f:.076f,dye,row>2?WILLOW:ELM,.011f+.002f*t);
                }
            }
            for(int k:{-1,1}){
                P shoulder=d*(tip-.18f)+e*(k*.097f);
                put(shoulder,a-k*.808f,.087f,k<0?BISCUIT:MAIZE,WILLOW,.013f);
                put(shoulder-d*.113f,a-k*.62f,.072f,SCARLET,ELM,.0095f);
            }
            float b=a+pi/16;
            P mid=polar(b);
            put(mid*.785f,b,.078f,SCARLET,MAPLE,.009f);
            put(mid*.874f,b,.045f,CITRUS,ELM,.0095f);
            put(mid*.654f,b,.066f,CITRUS,WILLOW,.009f);
            put(mid*.585f,b,.042f,HONEY,ELM,.012f);
        }
        // A double cord of dark bay leaves, alternating ivory jewels
        // and a fluted sunflower centre. Build inwards in separate tiers.
        circ(C,.466f,42,0,SEPIA,.051f,ELM,halfpi,.013f);
        circ(C,.423f,44,0,BISCUIT,.041f,ELM,halfpi,.015f);
        circ(C,.383f,44,0,CLARET,.050f,ELM,halfpi,.016f);
        for(int k=0;k<24;k++){
            float a=tau*k/24;
            put(polar(a)*.385f,a,.037f,k%2?CITRUS:PALE,ELM,.022f);
            put(polar(a)*.310f,a,.061f,k%2?MAIZE:HONEY,ELM,.016f);
            put(polar(a)*.233f,a+.17f,.065f,k%2?HONEY:PALE,WILLOW,.020f);
        }
        circ(C,.167f,19,0,SEPIA,.046f,ELM,halfpi,.021f);
        circ(C,.121f,17,0,PALE,.049f,ELM,halfpi,.022f);
        circ(C,.067f,11,0,BISCUIT,.056f,ELM,.18f,.022f);
        put(C,-halfpi,.129f,SCARLET,MAPLE,.034f,1);
    }
    void flower(P ctr,float r,float a,int petal,int pip,int petals=8,float h=.010f){
        for(int i=0;i<petals;i++){
            float b=a+tau*i/petals;
            put(ctr+polar(b)*(r*.561f),b,r*.442f,petal,ELM,h);
        }
        put(ctr,a,r*.378f,pip,MAPLE,h+.007f);
    }
    void emblems(){
        for(float hand:{-1.f,1.f}){
            P c{1.809f*hand,0};
            // Two ogee cartouches. They are written as mirrored sweeps of
            // leaves, so the cusps and spurs keep their fine pointed tips.
            auto arc=[&](float a){
                P d=polar(a);
                float t=.728f-.144f*abs(sinf(2*a));
                return P{d.u*1.118f*t,d.v*t};
            };
            for(int k=0;k<78;k++){
                float a=tau*k/78;
                P p=arc(a),d=arc(a+.005f)-arc(a-.005f);
                float b=heading(d);
                put(c+p,b,.049f,CLARET,ELM,.007f);
                put(c+p*.917f,b,.049f,PALE,ELM,.011f);
                put(c+p*.838f,b,.049f,CARAMEL,ELM,.011f);
                put(c+p*.741f,b,.048f,SEPIA,ELM,.011f);
            }
            for(int k=0;k<8;k++){
                float a=tau*k/8;
                P d=polar(a),e=polar(a+halfpi);
                float tip=(k%2==0?.558f:.433f)*(k%4==0?1.11f:1);
                for(int i:{-1,1}){
                    put(c+d*(tip-.142f)+e*(.065f*i),a-i*.485f,.094f,HONEY,ELM,.011f);
                    put(c+d*(tip-.178f)+e*(.111f*i),a-i*.626f,.085f,CHERRY,WILLOW,.014f);
                }
                put(c+d*(tip-.105f),a,.094f,MAIZE,ELM,.015f);
                put(c+d*(tip-.023f),a,.071f,SCARLET,MAPLE,.018f);
            }
            circ(c,.249f,29,0,CHERRY,.046f,ELM,halfpi,.015f);
            circ(c,.193f,24,0,SEPIA,.052f,ELM,halfpi,.018f);
            flower(c,.225f,0,PALE,SCARLET,12,.021f);
            for(float sign:{-1.f,1.f}){
                for(int k=0;k<2;k++){
                    P ctr{(k?2.374f:1.161f)*hand,.705f*sign};
                    flower(ctr,.178f,0,CLARET,MAIZE,9);
                    for(int j=0;j<7;j++){
                        float a=(j-3)*.348f;
                        P p=ctr+P{(k?-.17f:.17f)*hand*cosf(a),.21f*sign*sinf(a)};
                        put(p,heading(p-ctr),.082f,j%2?MAIZE:BISCUIT,WILLOW,.008f);
                    }
                }
                put({1.79f*hand,.832f*sign},sign*halfpi,.101f,MAIZE,MAPLE,.009f);
                for(float k:{-1.f,1.f}){
                    put({(1.79f+.187f*k)*hand,.851f*sign},k*hand<0?pi-.41f*sign:.41f*sign,.092f,BISCUIT,ELM,.009f);
                    put({(1.79f+.295f*k)*hand,.839f*sign},k*hand<0?pi-.63f*sign:.63f*sign,.073f,MAIZE,WILLOW,.009f);
                }
            }
        }
    }
    void rim(){
        // Two square fillets. Each inner edge is scalloped by a run of
        // adjoined willow leaves. The outer row is a zipped laurel.
        for(float h:{-1.f,1.f}){
            row({-2.687f,h*.985f},{2.687f,h*.985f},90,MAIZE,.043f,.10f,ELM,.012f);
            row({-2.732f,h*1.026f},{2.732f,h*1.026f},94,SEPIA,.038f,.02f,ELM,.012f);
            row({-2.906f,h*1.222f},{2.906f,h*1.222f},102,MAIZE,.054f,.014f,ELM,.012f);
            row({-2.905f,h*1.269f},{2.905f,h*1.269f},99,MADDER,.048f,-.08f,ELM,.011f);
            for(int j=-49;j<=49;j++){
                float u=j*.0561f;
                for(int side:{-1,1}){
                    P p{u,h*1.125f+side*.041f};
                    put(p,(u>0?0:pi)+(u>0?1:-1)*side*.812f,.064f,
                        (abs(j)%6<3)?(side*h>0?CARAMEL:BISCUIT):(side*h>0?MAIZE:CITRUS),WILLOW,.010f);
                }
                if(j%3==0)put({u,h*1.124f},0,.034f,PALE,ELM,.013f);
            }
            for(int i=-5;i<=5;i++){
                P p{i*repeat,h*fringe};
                bool first=i==3&&h<0,last=i==0&&h>0;
                if(!first&&!last)put(p,h*halfpi,h>0?.117f:redSize,SCARLET,MAPLE,.0005f,1);
                // Slender fern leaves fan outwards to form the setting.
                for(float side:{-1.f,1.f}){
                    for(int j=0;j<3;j++){
                        P q=p+P{side*(.169f+j*.026f),h*(-.006f-.036f*j)};
                        put(q,h*(halfpi+side*(.27f-.35f*j)),.087f-.008f*j,
                            j==0?PALE:j==1?HONEY:CARAMEL,WILLOW,.002f);
                    }
                }
                if(i==5)continue;
                P q=p+P{.5f*repeat,-.039f*h};
                put(q,h*halfpi,.097f,MAIZE,ELM,.002f);
                put(q,h*halfpi,.058f,CHERRY,ELM,.009f);
            }
            for(int i:{-1,1}){
                row({h*(2.647f+.043f*i),-.999f},{h*(2.647f+.043f*i),.999f},34,
                    i<0?MAIZE:SEPIA,.047f,.06f,ELM,.012f);
            }
            row({h*2.935f,-1.264f},{h*2.935f,1.264f},42,MAIZE,.050f,-.06f,ELM,.009f);
            for(int j=-5;j<=5;j++){
                P q{2.793f*h,j*.218f};
                flower(q,.111f,0,j%2?BISCUIT:CHERRY,j%2?SCARLET:PALE,7,.013f);
            }
            for(int j=-20;j<=20;j++){
                float v=j*.0615f;
                float dir=h>0?0:pi;
                float arm=.035f*cosf(j*.5f*pi);
                put({3.026f*h,v},dir,.083f,abs(j)%2?CITRUS:MAIZE,OAK,.002f);
                for(float k:{-1.f,1.f}){
                    put({h*(3.149f+arm),v+k*.0135f},dir+h*k*.095f,.11f,
                        j%2?HONEY:PALE,WILLOW,.003f);
                }
            }
        }
    }
    Workshop(){leaves.reserve(10000);bed();sun();emblems();rim();}
};

// Fix each relief level by the largest footprint the leaf will ever
// have in this move. A vein cannot spring out or disappear in the crane.
static vector<unsigned char> relief(const Workshop& atelier,const string& shot){
    vector<unsigned char> ret(atelier.leaves.size(),0);
    for(int key=0;key<=(shot=="carpet"?124:0);key+=6){
        auto a=blocking(shot,startTime(shot)+key/24.f);
        Lens l(1998,1080,a.cam);
        for(size_t i=0;i<ret.size();i++){
            const auto& w=atelier.leaves[i];V p=floorAt(w.centre.u,w.centre.v,w.h);
            V q=l.view(p);float r=w.size*1.5f;
            if(q.z<=0||abs(q.x)>q.z*1024/l.f+r||abs(q.y)>q.z*663/l.f+r)continue;
            float d=l.f*w.size*2.f/q.z;
            int pass=d>122?2:d>64?1:0;
            if(shot=="place"&&d>269)pass=3;
            if(w.kind)pass=max(pass,2);
            ret[i]=max(int(ret[i]),pass);
        }
    }
    return ret;
}

void garden(Scene&s,float t){
    static const Workshop atelier;
    const auto a=blocking(s.shot,t);
    static std::array<vector<unsigned char>,6> ratings;
    auto& tiers=ratings[a.shot];
    if(tiers.empty())tiers=relief(atelier,s.shot);
    Lens lens(s.width,s.height,a.cam);
    int count=0;
    for(auto &w:atelier.leaves){
        V p=floorAt(w.centre.u,w.centre.v,w.h);
        V q=lens.view(p);
        // Retain an apron for cast and reflected shadows outside the frame.
        if(q.z<-.4f)continue;
        float cut=q.z/lens.f;
        if(abs(q.x)>.54f*s.width*cut+.33f||abs(q.y)>.63f*s.height*cut+.32f)continue;
        int lod=tiers[size_t(&w-atelier.leaves.data())];
        october::Blade(s,p,w.size,w.bearing,w.tilt,w.bank,w.curl,w.paint,w.seed,lod,w.type,w.h).draw();
        count++;
    }
    auto actor=[&](Position q,Position next,float r,int seed,int lod,int dye,bool airborne){
        size_t start=s.faces.size();
        october::Blade b(s,q.p,r,q.yaw,q.pitch,q.roll,q.curl,dye,seed,lod,0,.00016f);
        if(airborne)b.draw();else Specimen{b}.draw();
        if(airborne)seatStem(b,start,t);
        // During the spiral a vein on one edge can travel in the opposite
        // direction to the stalk. Give each facet its own exposure vector.
        if(length(q.p-next.p)+abs(q.yaw-next.yaw)+abs(q.pitch-next.pitch)+abs(q.roll-next.roll)>.000001f){
            october::Blade d(s,next.p,r,next.yaw,next.pitch,next.roll,next.curl,dye,seed,lod,0,.00016f);
            for(size_t i=start;i<s.faces.size();i++){
                const auto& g=s.faces[i];
                V p=(g.a+g.b+g.c)/3.f-b.origin;
                V q=d.origin-b.origin+(d.across-b.across)*dot(p,b.across)
                    +(d.along-b.along)*dot(p,b.along)+(d.normal-b.normal)*dot(p,b.normal);
                s.drifts.push_back({int(i),int(i+1),q/october::exposureStep});
            }
        }
    };
    actor(placement(t),placement(t+october::exposureStep),redSize,519,3,0xf1330a,false);
    if(s.shot=="inspection")actor(descent(t),descent(t+october::exposureStep),lastSize,741,3,0xe5080d,true);
    if(std::getenv("TIMING"))std::fprintf(stderr,"%d of %zu leaves | ",count,atelier.leaves.size());
}
}
