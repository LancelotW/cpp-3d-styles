#pragma once
#include "tailoring.h"

namespace staff {
struct Brasswork {
    Carve k;
    static constexpr M gold{225,161,60,BRASS},old{187,110,36,BRASS},rim{245,198,103,BRASS},
                   silver{193,194,177,BRASS},black{36,29,24,LACQUER},well{56,34,21,MATTE};
    void pipe(V a,V b,float r,M material=gold,int count=12)const{
        rod(a,b,r,material,k.face(count,5),false);
    }
    void collar(V p,V axis,float radius,float thick,M material=silver)const{
        V h=unit(axis)*(.5f*thick);rod(p-h,p+h,radius,material,k.n(6,8,12,16),true);
    }
    void cup(const Frame& q,float r=.013f)const{
        V a=q.p,f=q.z;float t=r/.013f;
        k.tube({{a,r*.90f},{a+f*(.003f*t),r},{a+f*(.009f*t),r*.97f},
                {a+f*(.016f*t),r*.68f},{a+f*(.028f*t),r*.48f},{a+f*(.048f*t),r*.39f}},
               q.y,silver,17,2,.001f,.044f);
        collar(a+f*.007f,f,r*1.036f,.0027f*t,rim);
    }
    void flare(V start,V axis,V guide,float length,float throat,float radius,bool woodwind=false)const{
        V f=unit(axis),x=flat(guide,f),y=unit(cross(x,f));
        bool large=radius>.21f;
        int n=large?k.n(15,23,42,56):k.n(10,15,24,32),m=large?k.n(7,9,15,19):k.n(5,8,10,14);
        float roll=radius*(large?.017f:.031f),thickness=roll*.58f;
        auto mouth=[&](float u,float v,float d=0.f){
            float s=v*v,v4=s*s,v8=v4*v4;
            float angle=tau*u;
            float r=throat+(radius-throat)*(.080f*v+.115f*s+.254f*v4+.551f*v8*v)+d;
            return start+f*(length*v)+(x*cosf(angle)+y*sinf(angle))*r;
        };
        k.field(n,m,[&](float u,float v){return mouth(u,v);},[&](float u,float v,int i,int j){
            M m=woodwind?black:gold;
            return m*(.964f+.067f*speck(i,j,41)+.027f*sinf(u*tau*7+4*v));
        },.025f,true);
        k.field(n,m,[&](float u,float v){return mouth(u,v,-thickness);},[&](float u,float v,int i,int j){
            float colour=.34f+.67f*sstep(.17f,.96f,v)+.051f*sinf(7*tau*u+v);
            M inner=woodwind?black:dye(old,rim,.68f*sstep(.25f,.91f,v));
            return inner*(colour*(.982f+.033f*speck(i,j,73)));
        },.018f,true);
        V centre=start+f*length;
        k.ring(centre,x*radius,y*radius,roll,woodwind?silver:rim,n,k.n(0,0,6,8));
        collar(start,f,throat*1.094f,throat*.27f,woodwind?silver:rim);
        collar(start+f*(.010f*length),f,throat*.985f,.00088f,well);
        if(k.level>0){
            float v=large?.24f:.16f;
            k.seam([&](float u){return mouth(u,v,.00046f);},n,.00092f,woodwind?silver:old);
            k.seam([&](float u){return mouth(u,v+.023f,.00061f);},n,.00067f,woodwind?silver:rim);
            if(large){
                for(int j=0;j<7;j++){
                    float t=(j+.153f)/7.f;
                    k.seam([&](float a){return mouth(t,.27f+.70f*a,.00037f);},14,.00062f,old);
                }
            }
        }
    }
    // Each piston has two nickel bands, a stem, and a pearl face. The
    // return spring and fingertip use the same stroke, including pickups.
    V piston(V centre,V up,float half,float radius,float press)const{
        V a=centre+up*half,b=centre-up*half;
        int n=k.n(6,8,11,15);
        rod(a,b,radius,gold,n,true);
        for(float j:{-1.f,1.f}){
            V p=centre+up*(half*j);
            collar(p,up,radius*1.15f,.0057f,silver);
        }
        V pearl=a+up*(.028f-.0124f*press);
        pipe(a,pearl,radius*.33f,silver);
        collar(pearl,up,radius*.91f,.0054f,silver);
        collar(pearl+up*.0034f,up,radius*.72f,.0023f,M(240,224,192,IVORY));
        return pearl+up*.00445f;
    }
    void music(V anchor,V centre,V up,V right,float width)const{
        right=unit(right);up=flat(up,right);
        V normal=unit(cross(right,up));
        if(dot(normal,cameraPosition()-centre)<0)normal=-normal;
        V bottom=centre-up*(.316f*width);
        pipe(anchor,bottom,.0034f,silver,8);
        k.ring(bottom+up*.006f,right*.015f,up*.020f,.0023f,gold,k.n(7,9,16,24));
        M page{234,218,175,PAPER};
        auto paper=[&](float u,float v){
            return centre+(right*u+up*(.63f*v)+normal*(.016f*sq(u*2)-.026f*u*v))*width;
        };
        k.plane(k.n(3,5,9,13),3,[&](float a,float b){return paper(a-.5f,b-.5f);},page,.142f);
        if(k.level>0){
            for(int j=0;j<2;j++){
                auto score=[&](float a,float b){return paper(a,b)+normal*.00049f;};
                float H=.207f-.402f*j;
                for(int r=-2;r<=2;r++)k.seam([&](float u){return score(.866f*(u-.5f),H+.031f*r);},7,.00043f,inky);
                for(int i=0;i<8;i++){
                    float x=(i-3.54f)*.104f,y=H+.031f*(int(speck(i,j,17)*5)-2);
                    V p=score(x,y);
                    rect(p,right*.002f,up*.00147f,inky);
                    line(p+right*.00157f,p+right*.00157f+up*.0114f,.00051f,inky);
                }
            }
        }
        box(bottom+normal*.002f,right*.014f,up*.007f,normal*.003f,old);
    }
};
inline void Bandman::cornet()const{
    Brasswork b{k};auto& h=head.q;
    V axis=unit(h.z+h.y*(.050f+bar.tongue()*.011f));
    Frame z(mouth(),h.x,unit(cross(h.x,axis)),axis);
    V x=z.x,y=z.y,f=z.z;
    b.cup(z);
    k.tube({{z(0,0,.041f),.0068f},{z(-.003f,0,.087f),.007f},
             {z(-.021f,0,.125f),.0073f},{z(-.022f,-.003f,.266f),.0075f},
             {z(-.022f,-.015f,.306f),.0076f},{z(-.022f,-.041f,.323f),.0076f},
             {z(-.022f,-.073f,.313f),.0079f},{z(-.018f,-.087f,.282f),.008f},
             {z(-.012f,-.087f,.234f),.008f},{z(-.004f,-.066f,.222f),.008f}},
          x,b.gold,13,3,.001f,.03f);
    b.collar(z(-.014f,0,.106f),f,.0085f,.020f,b.silver);
    b.collar(z(-.022f,-.003f,.261f),f,.0097f,.012f,b.silver);
    b.collar(z(-.018f,-.087f,.267f),f,.0097f,.012f,b.silver);
    k.tube({{z(.001f,-.061f,.151f),.0082f},{z(.014f,-.084f,.118f),.0088f},
           {z(.033f,-.085f,.078f),.0092f},{z(.039f,-.064f,.056f),.0094f},
           {z(.038f,-.016f,.052f),.0095f},{z(.037f,.017f,.070f),.0097f},
           {z(.035f,.037f,.099f),.0101f},{z(.035f,.040f,.213f),.0115f}},
           x,b.gold,14,3,.001f,.031f);
    b.flare(z(.035f,.040f,.210f),unit(f+y*.021f),x,.205f,.0116f,.0801f);
    V keys[3];
    for(int i=0;i<3;i++){
        float t=.147f+i*.032f;
        keys[i]=b.piston(z(.002f,-.023f,t),y,.057f,.0127f,bar.valve(i));
        if(i<2)b.pipe(z(0,-.020f,t),z(0,-.019f,t+.037f),.009f);
        float dx=.038f+.009f*(i==2),dy=.049f-.007f*(i==1);
        k.tube({{z(.012f,-.014f,t),.0059f},{z(dx-.010f,-.011f,t),.0058f},
            {z(dx,-.017f,t),.006f},{z(dx,-dy,t),.006f},
            {z(dx-.012f,-dy-.007f,t),.0059f},{z(.01f,-dy-.007f,t),.0058f}},
            f,b.rim,10,2,.000f,.035f);
    }
    b.pipe(z(.035f,.038f,.112f),z(.001f,-.015f,.131f),.0034f,b.silver);
    b.pipe(z(.036f,.040f,.274f),z(-.022f,-.005f,.269f),.0034f,b.silver);
    b.pipe(z(-.022f,-.083f,.303f),z(-.022f,-.109f,.295f),.0034f,b.silver);
    k.ring(z(-.033f,.024f,.250f),f*.012f,y*.013f,.0026f,b.rim,k.n(8,11,17,24));
    keyboardHand(-1,z(-.071f,.044f,.174f),-x,-y,f,keys);
    grip(1,z(.028f,-.046f,.168f),f,x-Y*.29f,.024f);
}
inline void Bandman::clarinet()const{
    Brasswork b{k};
    float angle=-47.1f+1.2f*bar.beatLift;
    Frame z(mouth(),yaw-8.1f,angle,-2.5f);
    V x=z.x,y=z.y,f=z.z;
    M ebony{35,27,25,VARNISH},silver{202,205,195,BRASS};
    k.tube({{z(0,0,0),.0078f,.005f},{z(0,0,.014f),.0092f,.0074f},
            {z(0,.003f,.042f),.011f,.010f},{z(0,.001f,.073f),.0133f,.0138f},
            {z(0,0,.094f),.014f,.014f}},x,ebony,11,2,.01f);
    b.collar(z(0,0,.045f),f,.013f,.012f,silver);
    b.pipe(z(0,0,.078f),z(0,0,.551f),.0155f,ebony,16);
    b.flare(z(0,0,.536f),f,x,.119f,.0157f,.039f,true);
    for(float t:{.075f,.088f,.130f,.292f,.312f,.505f,.532f})
        b.collar(z(0,0,t),f,.0177f,.0044f,silver);
    for(float s:{-1.f,1.f}){
        b.pipe(z(.0166f*s,.007f,.123f),z(.0166f*s,.007f,.536f),.00155f,silver,7);
        if(k.level>0){
            for(int i=0;i<8;i++){
                float t=.149f+.046f*i;
                b.collar(z(.0166f*s,.007f,t),f,.0037f,.0048f,silver);
                V p=z(.009f*s,.014f,t+.017f);
                b.pipe(z(.0166f*s,.007f,t),p,.0019f,silver,7);
                b.collar(p,unit(x*s+y),.0045f,.0025f,silver);
            }
        }
    }
    for(int j=0;j<2;j++){
        float s=j?-1.f:1.f,t=j?.391f:.211f;
        V keys[3];
        for(int i=0;i<3;i++){
            float a=t+.037f*(i-1);V root=z(0,.0161f,a);
            float gap=.004f*(1-sstep(-.57f,.17f,sinf(4*pi*c.pose+.719f*i+j*1.6f)));
            b.collar(root,y,.0071f,.0039f,b.silver);
            b.collar(root+y*.0021f,y,.0039f,.0017f,b.black);
            keys[i]=root+y*(.004f+gap);
        }
        keyboardHand(int(s),z(s*.055f,.024f,t),x*s,-y,f,keys);
    }
}
inline void Bandman::trombone()const{
    Brasswork b{k};auto& h=head.q;
    V r=h.x,axis=unit(h.z-h.y*(.125f+.028f*bar.answer())),y=unit(cross(r,axis));
    Frame z(mouth(),r,y,axis);
    b.cup(z,.0158f);
    V offset=-r*.065f-y*.058f;
    V root=z(0,0,.055f),a=z(0,0,.146f);
    float extension=.236f+.263f*bar.answer();
    V brace=z(0,0,extension),tip=z(0,0,.556f+extension);
    for(int j=0;j<2;j++){
        V off=offset*float(j);
        b.pipe(root+off,tip+off,.0073f,b.silver);
        b.pipe(brace+off-axis*.029f,tip+off,.0091f,b.gold);
        b.collar(brace+off-axis*.025f,axis,.0101f,.015f,b.silver);
        b.collar(a+off,axis,.010f,.015f,b.rim);
    }
    V d=unit(offset);
    k.tube({{tip-axis*.034f,.0091f},{tip,.0091f},
            {tip+axis*.030f+d*.012f,.0091f},{tip+axis*.043f+offset*.50f,.0092f},
            {tip+axis*.030f+offset-d*.012f,.0091f},{tip+offset,.0091f},
            {tip+offset-axis*.034f,.0091f}},unit(cross(axis,offset)),b.gold,12,3,.001f,.041f);
    b.pipe(a,a+offset,.0061f,b.gold);
    b.pipe(brace,brace+offset,.0064f,b.silver);
    b.pipe(tip+axis*.043f+offset*.49f,tip+axis*.071f+offset*.49f,.0034f,b.silver);
    // Both legs of the slide stay coupled to one moving grip. The long
    // bell bow comes back behind the left ear, with its own counterweight.
    k.tube({{root+offset,.008f},{z(-.066f,-.059f,.032f),.0081f},
            {z(-.032f,-.061f,.017f),.0084f},{z(.075f,-.046f,.014f),.0089f},
            {z(.131f,-.037f,-.041f),.0091f},{z(.148f,-.031f,-.213f),.0098f},
            {z(.148f,-.012f,-.268f),.0099f},{z(.15f,.03f,-.293f),.010f},
            {z(.15f,.079f,-.278f),.0103f},{z(.15f,.107f,-.238f),.0106f},
            {z(.15f,.108f,-.178f),.0109f},{z(.15f,.103f,.094f),.0119f},
            {z(.140f,.098f,.242f),.0131f}},r,b.gold,13,3,.001f,.034f);
    b.flare(z(.140f,.098f,.228f),unit(axis-r*.077f),r,.306f,.0134f,.103f);
    b.pipe(z(.149f,-.032f,-.175f),z(.15f,.108f,-.175f),.0053f,b.silver);
    b.collar(z(.15f,.043f,-.176f),r,.0231f,.019f,b.old);
    b.pipe(z(.141f,.098f,.115f),a,.0064f,b.silver);
    b.collar(z(.149f,.108f,-.153f),axis,.0129f,.033f,b.silver);
    grip(-1,brace+offset*.61f,d,-r-Y*.11f,.009f);
    grip(1,mix(a,z(.141f,.098f,.115f),.43f),unit(z(.141f,.098f,.115f)-a),r-Y*.62f,.011f);
}
} // namespace staff
