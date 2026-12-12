#include "pad.h"
namespace {
const V renderColours[]={V(.378,.049,.025),V(.539,.189,.069),V(.032,.134,.162),V(.619,.563,.452),V(.361,.396,.316),V(.489,.265,.066),V(.113,.235,.207),V(.148,.167,.184),V(.254,.038,.012)};
const V roofColours[]={V(.043,.064,.061),V(.131,.081,.063),V(.093,.123,.143),V(.055,.059,.063),V(.253,.063,.037),V(.124,.154,.173)};
struct House{
    Set&s;
    V p,U,D;
    Rnd r;
    float W,L,E,G;
    bool fine;
    M paint,trim,roof;
    House(Set&ss,float x,float z,float yaw,float w,float l,float e,float g,int index,int colour,bool detail)
    :s(ss),p(x,ground(x,z)+.167f,z),U(direction(yaw)),D(cross(direction(yaw),Y)),r(index*781975+16977),
     W(w*.5f),L(l*.5f),E(e),G(g),fine(detail),
     paint(renderColours[colour%9]*r(.761f,1.07f),CLADDING,r(.106f,.173f),r(1,9)),
     trim(r()>.21f?V(.66,.621,.504):V(.193,.163,.099),PEEL),
     roof(roofColours[r.i(6)],ROOFING,r(.08f,.159f),r(.41f,.713f)){
        if(wide&&x<rzroad(z)-16.f)p.y+=.057f;
    }
    V P(float a,float b,float c)const{return p+U*a+Y*b+D*c;}
    void box(float a,float b,float c,float u,float v,float d,M m){
        s.box(P(a,b,c),U*u,Y*v,D*d,m);
    }
    void window(V q,V u,V d,float w,float h,bool candle=false){
        bool dim=candle&&r()<.092f;
        M glass(dim?V(.541,.226,.081):V(.045,.079,.097),COLDGLASS,dim?1.f:0.f,r(.14f,.86f));
        s.surf(q+d*.039f,u*(w*.5f+.126f),Y*(h*.5f+.139f),ash);
        s.surf(q+d*.057f,u*(w*.5f+.092f),Y*(h*.5f+.093f),trim);
        s.surf(q+d*.069f,u*(w*.5f),Y*(h*.5f),glass);
        s.surf(q+d*.079f,u*.026f,Y*(h*.5f),trim);
        s.surf(q+d*.081f+Y*(h*.163f),u*(w*.5f),Y*.025f,trim);
        if(fine){
            s.box(q+d*.094f-Y*(h*.5f+.063f),u*(w+.31f),Y*.072f,d*.162f,trim);
            s.box(q+d*.161f-Y*(h*.5f+.018f),u*(w+.17f),Y*.048f,d*.074f,snowpack);
            s.box(q+d*.093f+Y*(h*.5f+.078f),u*(w+.27f),Y*.058f,d*.143f,trim);
            for(float side:{-1.f,1.f})s.box(q+u*(side*(w*.5f+.062f))+d*.082f,u*.088f,Y*(h+.157f),d*.118f,trim);
            if(dim)s.light(q+d*.12f,{1.4,.498,.136},.3f,1.17f);
        }
    }
    void build(){
        houses::add(p,U,D,W,L);
        // Poured concrete and tar skirt under the painted, upright boards
        box(0,-1.164f,0,W*2-.153f,3.089f,L*2-.137f,M(V(.199,.213,.201),STONE));
        box(0,E*.5f+.11f,0,W*2,E-.22f,L*2,paint);
        box(0,.244f,0,W*2+.064f,.119f,L*2+.087f,ash);
        for(int j:{-1,1}){
            s.tri(P(-W,E,L*j),P(W,E,L*j),P(0,E+G,L*j),paint);
            if(fine||!wide){
                for(int k:{-1,1})box(W*k,E*.5f+.12f,L*j,.107f,E-.14f,.119f,trim);
            }
            if(fine){
                for(float a=-W+.11f;a<W-.029f;a+=paint.a){
                    float h=E+(1-abs(a)/W)*G-.342f;
                    box(a,.29f+.5f*h,L*j,.033f,h,.047f,M(paint.c*r(.823f,1.07f),CLADDING,paint.a,paint.b));
                }
                for(float a=-L+.077f;a<L;a+=paint.a)box(W*j,E*.5f+.116f,a,.043f,E-.273f,.034f,paint);
            }
        }
        float w=W+.26f,l=L+.247f,up=G+.26f*G/W;
        for(int j:{-1,1}){
            V slope=U*(w*j)-Y*up,normal=unit(U*(up*j)+Y*w);
            s.box(P(0,E+G,0)+slope*.5f+normal*.033f,slope,D*(2*l),normal*.135f,roof);
            if(fine)for(float k=-l;k<l;k+=roof.a){
                V a=P(0,E+G,k)+normal*.107f;
                s.line(a,a+slope,.019f,roof,4);
            }
            for(int k:{-1,1}){
                V a=P(0,E+G,l*k);
                s.box(a+slope*.5f+D*(k*.031f),slope*1.012f,D*.091f,normal*.206f,trim);
            }
            V e=P(w*j,E+G-up,0);
            s.box(e,D*(2*l),Y*.147f,U*.143f,ash);
            if(fine){
                s.cyl(e-D*l,e+D*l,.071f,iron,7);
                V pipe=P((W+.072f)*j,.044f,L-.132f),a=e+D*(L-.132f);
                s.cyl(pipe,pipe+Y*(E-.462f),.05f,lead,7);s.cyl(pipe+Y*(E-.462f),a,.051f,lead,7);
                for(int b=0;b<23;b++){
                    V t=e+D*r(-l,l);
                    s.cyl(t,t-Y*r(.09f,.352f),r(.009f,.027f),M(V(.522,.595,.627),FROST),4,.001f);
                }
            }
        }
        s.cyl(P(0,E+G+.072f,-l-.027f),P(0,E+G+.072f,l+.027f),.113f,lead,6);
        float k=E+G;
        if(r()<.87f){
            float x=r(-.52f,.52f)*W,z=r(-.75f,.75f)*L,h=k+r(.28f,1.35f);
            M flue(V(.143,.13,.124),TIMBER);
            if(r()<.51f){
                box(x,(E+h)*.5f,z,.576f,h-E,.501f,flue);
                box(x,h+.048f,z,.658f,.123f,.629f,lead);
                for(int u:{-1,1})s.cyl(P(x+.139f*u,h,z),P(x+.139f*u,h+.37f,z),.103f,ash,6);
            }else{
                s.cyl(P(x,E,z),P(x,h,z),.143f,lead,7);
                s.cyl(P(x,h,z),P(x,h+.099f,z),.25f,ash,7,.047f);
                if(fine)for(int j:{-1,1})s.line(P(x,h-.267f,z),P(0,E+G,z+j*1.184f),.014f,iron);
            }
        }
        if(fine||r()<.337f){
            float a=.471f*W,b=-.611f*L;
            V mast=P(a,E+G+.167f,b);
            s.line(mast-Y*2.32f,mast+Y*1.82f,.029f,iron);
            s.line(mast+Y*1.79f-U*.72f,mast+Y*1.79f+U*.73f,.02f,iron);
            for(int i=-3;i<4;i++)s.line(mast+Y*1.807f+U*(i*.178f)-D*.39f,mast+Y*1.807f+U*(i*.178f)+D*.39f,.012f,steel);
        }
        if(W>2.1f){
            float dx=-.49f*W;
            M door(renderColours[r.i(9)]*.57f,CLADDING,.124f,5.f);
            box(dx,1.341f,L+.047f,1.161f,2.264f,.097f,trim);
            box(dx,1.309f,L+.103f,.954f,2.142f,.055f,door);
            if(fine){
                window(P(dx,1.796f,L+.105f),U,D,.583f,.51f);
                s.cyl(P(dx+.397f,1.267f,L+.134f),P(dx+.397f,1.267f,L+.219f),.043f,lead,7);
                box(dx,2.54f,L+.238f,1.591f,.103f,.673f,roof);
                box(dx,2.625f,L+.239f,1.607f,.069f,.688f,snowpack);
                for(int j=0;j<3;j++)box(dx,.203f-.132f*j,L+.28f+j*.254f,1.423f,.197f,.393f,weathered);
            }
            window(P(W*.38f,1.56f,L),U,D,min(1.52f,W*.53f),1.102f,true);
        }else window(P(0,1.49f,L),U,D,1.13f,.904f,true);
        if(G>1.58f)window(P(0,E+.475f,L),U,D,min(1.042f,W*.411f),.78f);
        for(int sign:{-1,1})for(int i=0;i<(L>3.61f?3:2);i++){
            float z=L*(L>3.61f?-.628f+.628f*i:-.482f+.964f*i);
            window(P(sign*W,1.573f,z),D,U*sign,min(1.612f,L*.429f),1.053f,true);
        }
    }
};
void poleline(Set&s,float offset,float first,float last,float step,int idx){
    Rnd r(idx+8712);V previous[7];int index=0;
    for(float z=first;z<last;z+=step){
        float x=rzroad(z)+offset+r(-.41f,.34f),y=ground(x,z);
        V p(x,y-.21f,z),a=p+V(r(-.19f,.14f),r(6.26f,7.281f),r(-.241f,.103f));
        M pole(V(.118,.078,.044),TIMBER);
        s.cyl(p,a,.13f,pole,8,.084f);
        V ux=unit(V(1,0,-(rzroad(z+1)-rzroad(z))));
        s.box(a-Y*.207f,ux*2.055f,Y*.127f,Z*.123f,ash);
        int count=wide?3:6;
        for(int i=0;i<count;i++){
            V b=a+ux*((i%3-1)*.873f)-Y*(i>2?.809f:.072f);
            if(i==4)b-=Y*.44f;
            if(i==3&&!wide)s.box(a-Y*.966f,ux*2.047f,Y*.108f,Z*.103f,ash);
            if(!wide){
                s.cyl(b-Y*.112f,b+Y*.081f,.039f,iron,6);
                s.cyl(b-Y*.031f,b+Y*.038f,.078f,M(V(.179,.252,.238),GLASS),7,.048f);
            }
            if(index>0){
                V c=previous[i];
                s.cable(c,mix(c,b,.48f)-Y*(i<=2?.945f:1.556f),b,wide?.026f:.0163f,wire,wide?7:14,4);
            }
            previous[i]=b;
        }
        if(!wide){
            V end=a-Y*1.85f-X*1.612f;
            s.line(a-Y*2.135f,end,.049f,iron);
            s.cyl(end-Y*.128f,end,.236f,ash,10,.113f);
            s.ell(end-Y*.156f,{.175f,.083f,.131f},M(V(.206,.241,.232),GLASS),8);
            V cabinet=p+Y*2.151f;
            s.box(cabinet,{.302,.615,.452},M(V(.142,.152,.127),PEEL));
            s.box(cabinet-X*.16f,{.046,.511,.407},M(V(.122,.111,.082),METAL));
            s.box(cabinet+Y*.318f,{.397,.043,.533},iron);
            s.box(cabinet+Y*.35f,{.412,.026,.53},snowpack);
            for(int i=0;i<4;i++)s.box(cabinet+Z*.23f+Y*(.026f+i*.041f),{.126f,.017f,.016f},ash);
            s.cyl(cabinet-X*.19f+Z*.129f,cabinet-X*.227f+Z*.129f,.027f,lead,7);
            V a0=cabinet-Y*.278f-X*.077f;
            s.cable(a0,a0+V(-.114f,-.412f,.064f),a0+Y*(-.832f),.018f,wire,6);
            s.line(a0+Y*(-.832f),p+Y*.058f-X*.091f,.021f,wire,6);
            s.cable(a-Y*.19f,a+V(.61,-2.391,-.327),p+Y*2.303f,.027f,wire);
            for(int i=0;i<4;i++)s.cyl(p+Y*(.327f+.086f*i),p+Y*(.379f+.086f*i),.14f,rust,6);
        }
        index++;
    }
}
void fence(Set&s,float x,float a,float b,int seed){
    Rnd r(seed);
    V q;
    for(int j=0;j<=int((b-a)/1.541f);j++){
        float z=a+j*1.541f;
        V p(x+r(-.084f,.079f),ground(x,z),z),u=p+V(r(-.051f,.137f),r(.748f,1.128f),r(-.074f,.078f));
        s.beam(p-Y*.21f,u,.122f,.132f,weathered);
        if(j)for(int i=0;i<3;i++){
            V g=Y*(.11f+.258f*i);s.cable(q-g,(q+u)*.5f-g-Y*.081f,u-g,.011f,iron,4,3);
        }
        q=u;
    }
}
void boat(Set&s,V p,float a,float L,int seed){
    Rnd r(seed);V u=direction(a),d=cross(u,Y);
    auto P=[&](float x,float y,float z){return p+(u*x+Y*y+d*z)*L;};
    auto shape=[&](float x,float v){
        float b=.165f*sqrtf(sat(1-sq((x+.137f)/.637f)));
        return P(x,.026f+.107f*v+.064f*powf(abs(2*x),3.f),b*(.351f+.66f*v));
    };
    M hull(renderColours[r.i(9)],PEEL);
    for(int k:{-1,1}){
        for(int j=0;j<12;j++){
            float a=j/12.f-.5f,b=a+1.f/12;
            auto h=[&](float x,float y){V t=shape(x,y);return k==1?t:t-d*(dot(t-p,d)*2);};
            s.quad(h(a,-.63f),h(b,-.63f),h(b,.777f),h(a,.777f),hull);
            s.quad(h(a,.777f),h(b,.777f),h(b,1),h(a,1),white);
            s.quad(h(a,.57f),h(b,.57f),h(b,.675f),h(a,.675f),tar);
            if(k>0){
                V c=h(a,1),f=h(b,1);
                s.quad(c,f,f-d*(2*dot(f-p,d)),c-d*(2*dot(c-p,d)),weathered);
            }
        }
    }
    s.box(P(-.073f,.186f,0),u*(.283f*L),Y*(.157f*L),d*(.224f*L),white);
    s.box(P(-.073f,.218f,0),u*(.291f*L),Y*(.076f*L),d*(.235f*L),M(V(.013,.029,.026),COLDGLASS));
    s.box(P(-.073f,.273f,0),u*(.341f*L),Y*(.022f*L),d*(.26f*L),hull);
    s.cyl(P(.119f,.11f,0),P(.119f,.652f,0),.008f*L,weathered,6,.004f*L);
    s.line(P(.119f,.577f,-.109f),P(.119f,.577f,.109f),.043f,iron);
    s.line(P(.119f,.613f,0),P(.432f,.17f,0),.022f,iron);
    s.line(P(.119f,.61f,0),P(-.47f,.17f,0),.023f,iron);
    for(int i=0;i<4;i++)s.ell(P(-.321f+i*.15f,.092f,-.172f),{.158,.217,.151},i%2?rust:white,6);
}
void docks(Set&s){
    Rnd r(8114);int n=wide?10:4;
    for(int j=0;j<n;j++){
        float z=(wide?-223.f:-68.f)+j*(wide?43.73f:38.67f);
        float x=coast(z)-2.38f;
        if(wide&&abs(z+43)<21.1f)continue;
        float L=r(11.4f,28.14f),h=-1.692f;
        s.box({x+L*.5f,h,z},{L,.483f,3.23f},weathered);
        V rise=V(x-3.747f,ground(x-3.747f,z)+.164f,z),top=V(x+1.86f,h+.231f,z);
        s.beam(rise,top,2.33f,.26f,weathered,Y);
        if(wide)s.box({x+L*.5f,h+.246f,z},{L,.093f,1.97f},snowpack);
        for(int i=0;i<L/3.47f;i++)for(int k:{-1,1}){
            V p(x+3.47f*i,h,z+1.524f*k);
            s.cyl(p-Y*3.13f,p+Y*.62f,.194f,ash,5);
            s.cyl(p+Y*.613f,p+Y*.669f,.193f,snowpack,5);
        }
        if(j%3!=0)boat(s,V(x+L-2.53f,-3.122f,z-4.03f),1.57f+r(-.12f,.09f),r(6.9f,12.16f),j*19);
        if(j%2==0)boat(s,V(x+L+24.47f,-3.122f,z+6.3f),r(-.171f,.312f),r(9.42f,16.14f),176+j);
    }
}
void street(Set&s){
    Rnd r(1775);
    float addr[][7]={{11.8,-26,7.814f,6.52f,3.168f,2.193f,6},{10.124f,-17.8f,5.981f,7.94f,3.271f,2.78f,0},{12.801f,-4.733f,6.63f,8.462f,3.291f,2.62f,3},{13.71f,5.91f,7.26f,8.924f,2.87f,2.72f,2},{9.88f,17.751f,7.328f,7.15f,3.163f,2.34f,0},{14.19f,28.654f,6.184f,8.58f,3.09f,3.49f,5},{10.8f,37.439f,6.246f,8.23f,2.714f,2.048f,6},{13.15f,50.61f,8.08f,9.12f,2.611f,2.94f,7}};
    for(int j=0;j<8;j++){auto &a=addr[j];House(s,a[0],a[1],r(-.091f,.087f),a[2],a[3],a[4],a[5],j,int(a[6]),true).build();}
    for(int j=0;j<17;j++){
        float z=-96.f+j*10.51f;
        float x=r(19.31f,24.33f);
        if(j==8||j==9||j==11||j==14)continue;
        House(s,x,z,r(-.36f,.53f)+(j%2?0:1.59f),r(4.89f,7.509f),r(6.311f,8.974f),r(2.3f,4.33f),r(1.96f,3.032f),139+j,r.i(9),false).build();
    }
    for(int j=-7;j<9;j++)if(j<=-3||j>=5)House(s,r(8.1f,13.f),j*11.137f,r(-.54f,.321f),r(4.089f,6.64f),r(5.1f,7.98f),r(2.04f,3.161f),r(1.821f,3.02f),180+j,r.i(9),false).build();
    poleline(s,4.865f,-86.21f,87.12f,21.318f,1);
    poleline(s,18.2f,-82.671f,87.4f,22.53f,2);
    fence(s,4.93f,-31.6f,-17,3);fence(s,5.112f,-11.1f,.54f,4);fence(s,4.613f,13.417f,24.537f,5);fence(s,5.418f,34.52f,39.083f,6);
    for(int j=0;j<35;j++){
        float z=r(-23,49),x=r(5.512f,7.65f);if(gate(z)>.39f)continue;
        V p(x,ground(x,z),z);
        if(j%3==0){
            M drum(r()<.62f?V(.398,.091,.026):V(.036,.137,.17),PEEL);
            s.cyl(p-Y*.094f,p+Y*.83f,.293f,drum,14);
            for(float y:{.181f,.46f,.791f})s.cyl(p+Y*y,p+Y*(y+.037f),.31f,iron,14);
            s.cyl(p+Y*.833f,p+Y*.874f,.298f,snowpack,12);
        }else if(j%3==1){
            for(int i=0;i<4;i++)for(int k=0;k<7-i;k++){
                V b=p+Y*(.182f*i+.051f)+Z*(.19f*k-.613f+.093f*i);
                s.cyl(b-X*r(.417f,.631f),b+X*.523f,.101f,weathered,7);
            }
        }else{
            for(int i=0;i<2;i++){
                V b=p+Y*(i*.389f+.106f);
                s.box(b,{.763f,.387f,.575f},ash);
                for(int k=0;k<4;k++)s.box(b-X*.386f+Y*(k*.086f-.131f),{.038f,.071f,.592f},weathered);
            }
        }
    }
}
#include "village.inc"
void settlement(Set&s){
    Rnd r(5517);
    for(int row=0;row<1;row++){
        for(int i=0;i<49;i++){
            float z=-352.18f+i*(row>=2?14.431f:13.853f)+r(-1.881f,2.63f);
            float a=atanf(.5f*(rzroad(z+1.f)-rzroad(z-1.f)));
            float x=rzroad(z)+(row==0?12.88f:row==1?-13.89f:row==2?-34.531f:-54.33f)+r(-1.44f,1.741f);
            if(row==0&&x+5.f>coast(z)-3.71f)continue;
            if(row==1&&i%4!=0)continue;
            if(row>1&&r()<.477f)continue;
            if(r()<.129f)continue;
            if(row>=1&&i%3==0)a+=3.14159f;
            float size=r(.743f,1.133f);
            House(s,x,z,a+r(-.335f,.315f),r(5.391f,7.831f)*size,r(6.57f,10.371f)*size,r(2.36f,4.03f)*size,r(1.81f,3.56f)*size,1797+i+row*57,r.i(9),false).build();
        }
    }
    poleline(s,6.714f,-303,285,21.336f,76);
    upperTown(s);
}
}
void architecture(World&w){
    Set&s=w.set;houses::reset();
    if(wide)settlement(s);else street(s);
    docks(s);
}
