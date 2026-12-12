#pragma once
#include "image.h"
namespace pompeii {
namespace threshold {
// The runner is outside this room. This rough body model goes only to the
// light's camera. Its profile changes as the skull turns on the moving neck.
struct Man {
    Pen p;
    float clock,s,phase,turn,crossing;
    V hip,shoulder,ear;
    explicit Man(Scene& body,float t):p(body),clock(t),s(t-65.f){
        phase=pi*((s-.162f)/.321f+.021f*sinf(9*s));
        turn=smooth(.472f,.859f,s)*(1-smooth(1.073f,1.419f,s));
        // Shorten the stride and hesitate just long enough to look back.
        float x=159.731f-160.221f*s+43.318f*smooth(.27f,1.392f,s);
        float lev=1.71f*cosf(2*phase-2.87f)-.83f*cosf(phase)+2.4f*turn;
        hip={x,9.16f+lev,1.83f*cosf(phase-.66f)};
        shoulder=hip+V(-16.481f+7.871f*turn+.874f*sinf(phase),47.66f+2*turn,2.28f*sinf(phase-.51f));
        ear=shoulder+V(-6.47f+4.97f*turn,17.097f-.881f*sinf(2*phase-2.49f),3.683f*turn);
        crossing=.621f*turn+.144f*sinf(phase+.31f);
        tunic();head();for(int hand:{-1,1})arm(hand);
    }
    static void link(const Pen&p,V a,V b,float w,float k){
        auto q=p.shift(along(a,b-a));float r=length(b-a);
        q.revolve(w,0,k,r,shadow,13);q.bulb({},V(w),shadow,12,7);q.bulb({0,0,r},V(k),shadow,12,7);
    }
    void head(){
        float yaw=-2.833f+2.612f*turn+.111f*sinf(phase+.88f);
        V ear0=ear+V(2.801f*turn,-.938f*turn,-1.54f*turn);
        link(p,shoulder+V(.138f,-1.44f,.12f),ear0+V(.88f,-4.12f,-.19f),8.087f,5.47f);
        auto q=p.shift(at(ear0)*ry(yaw)*rz(-.174f+.228f*turn+.073f*sinf(phase-1.68f)));
        // y, front of jaw or brow, nape, half-width.
        V last[24];
        for(auto g:std::initializer_list<std::array<float,4>>{
            {-10.87f,7.792f,5.081f,1.85f},{-10.13f,8.821f,1.224f,3.713f},
            {-8.83f,9.322f,-1.951f,4.997f},{-7.491f,9.003f,-4.582f,5.669f},
            {-6.617f,8.991f,-6.234f,6.411f},{-5.87f,9.471f,-7.786f,6.831f},
            {-5.189f,9.234f,-8.813f,7.035f},{-4.382f,9.651f,-8.972f,7.261f},
            {-3.267f,8.86f,-9.817f,7.53f},{-1.846f,8.596f,-10.391f,7.737f},
            {.18f,8.683f,-10.555f,7.779f},{1.824f,8.335f,-10.596f,7.66f},
            {3.082f,9.19f,-10.27f,7.51f},{4.198f,9.132f,-9.604f,7.321f},
            {6.836f,8.406f,-8.966f,6.849f},{9.007f,6.317f,-7.161f,5.273f},
            {10.417f,4.218f,-4.814f,3.461f},{11.119f,.81f,-1.694f,1.36f}}){
            V ring[24];
            for(int k=0;k<24;k++){
                float a=tau*k/24;
                ring[k]={.5f*(g[1]+g[2])+.5f*(g[1]-g[2])*cosf(a),g[0],g[3]*sinf(a)};
            }
            if(g[0]>-10.81f)for(int k=0;k<24;k++){
                int n=(k+1)%24;q.quad(last[k],last[n],ring[n],ring[k],shadow);
            }
            for(int k=0;k<24;k++)last[k]=ring[k];
        }
        q.bulb({.12f,6.91f,-.18f},{7.71f,4.56f,6.41f},shadow,22,13);
        // Nose and its underside. A little of the broken beard at the chin.
        q.bulb({8.584f,-.492f,0},{1.671f,2.513f,1.891f},shadow,16,9);
        link(q,{8.406f,2.11f,0},{10.34f,-1.583f,-.045f},.799f,.926f);
        link(q,{10.406f,-1.408f,-.02f},{8.306f,-2.226f,0},.861f,1.233f);
        q.bulb({8.641f,-8.35f,.173f},{.861f,1.451f,2.661f},shadow,11,8);
        for(int i:{-1,1})q.bulb({-1.67f,-.26f,7.237f*i},{1.512f,2.73f,1.161f},shadow,13,10);
        Rand r{8690457};
        for(int k=0;k<171;k++){
            float a=r(-pi,pi),e=r(.533f*cosf(a)-.026f,1.527f);
            V u{cosf(a)*cosf(e),sinf(e),sinf(a)*cosf(e)};
            V b=u*V(9.74f,10.871f,7.44f)+V(-.913f,.264f,0);
            float v=r(.615f,1.421f);
            q.bulb(b,{v*.906f,v,v*1.142f},shadow,7,5);
            if(k%8==0&&u.x<-.31f){
                V f{r(-2.7f,-.91f),r(.2f,2.361f)*sinf(phase-.31f+k*.031f),r(-.87f,.73f)};
                q.rope(b,b+u*.541f,b+f*.536f+Y*.946f,b+f,.234f,shadow,6,4);
            }
        }
    }
    void tunic(){
        V last[44];
        const int sections=29;
        for(int j=0;j<=sections;j++){
            float u=float(j)/sections,y=-44.2f+u*97.233f;
            float waist=fall(y-4,2.161f),chest=fall(y-36,16);
            V centre=mix(hip,shoulder,sat(y/47.66f));
            centre.y=hip.y+y+2*turn*smooth(0,48,y);
            float tail=smooth(4,-45,y),sk=1-smooth(47.1f,57.3f,y);
            float w=(13.694f+2.819f*chest-2.917f*waist+9.46f*tail)*sk;
            float breadth=(17.131f+4.44f*chest-2.845f*waist+8.29f*tail)*sk;
            float turnShoulder=lerp(-.13f*sinf(phase),crossing,smooth(1,45,y));
            V now[44];
            for(int k=0;k<44;k++){
                float angle=tau*k/44;
                float folded=.724f*sinf(angle*7+2.1f*u+.62f*sinf(phase))+.542f*sinf(11*angle+2.3f*u);
                float crumple=.593f*sinf(.432f*y+angle*2+.441f*phase)*fall(y-8.5f,9.71f);
                V a={cosf(angle)*(w+folded+crumple),tail*.913f*folded,sinf(angle)*(breadth+.69f*folded)};
                a.x+=tail*(6.1f+8.04f*cosf(phase+.783f)*sinf(angle)+1.763f*sinf(y*.28f-2*phase));
                a.y+=tail*(4.15f*cosf(phase+.472f)*sinf(angle)+1.418f*sinf(6.2f*angle-.38f*phase));
                now[k]=centre+ry(turnShoulder).vec(a);
            }
            for(int k=0;k<44;k++){
                int n=(k+1)%44;
                if(j)p.quad(last[k],last[n],now[n],now[k],shadow);
                if(j==0||j==sections)p.tri(centre,now[k],now[n],shadow);
            }
            for(int k=0;k<44;k++)last[k]=now[k];
        }
        for(int sign:{-1,1}){
            float stride=phase+(sign==1?0:pi);
            V knee=hip+V(29*sinf(stride),-37.1f+5.704f*cosf(stride),sign*10.677f);
            link(p,hip+V(0,0,9.701f*sign),knee,11.2f,6.4f);
            link(p,knee,knee+V(22+17*cosf(stride),-34,sign*3),6.32f,3.98f);
            V root=shoulder+V(5.638f,-1.14f,sign*5.982f);
            V a=root+V(9.32f,-10.174f,0),end=root+V(18.61f+4.71f*sinf(phase),-17.261f+2.818f*sinf(2*phase+sign*.314f),2.095f*sign);
            int strips=26;
            V l,r;
            for(int i=0;i<=strips;i++){
                float u=float(i)/strips;
                V c=bezier(root,a,mix(a,end,.61f)+V(0,6,-1),end,u);
                c.y+=.932f*sinf(11.26f*u-2*phase+sign)*u;
                float width=.631f+4.241f*(1-u);
                V off=norm(V(0,cosf(7.328f*u+.12f*phase),sinf(7.328f*u+.12f*phase)))*width;
                if(i)p.quad(l,r,c+off,c-off,shadow);
                l=c-off;r=c+off;
            }
        }
    }
    void arm(int sign){
        float stride=phase+(sign==1?0:pi)-.617f,back=sinf(stride);
        auto trunk=ry(crossing);
        V root=shoulder+trunk.vec({.284f,-1.59f,16.518f*sign});
        float open=sign==1?smooth(.544f,.997f,s)*(1-smooth(1.066f,1.561f,s)):0;
        // At the glance only the nearer arm reaches back. The far
        // arm recoils towards the chest, and then resumes the run.
        float guard=sign<0?smooth(.621f,.844f,s)*(1-smooth(1.09f,1.434f,s)):0;
        float a=lerp(-.039f+.824f*back,1.084f+.195f*sinf(phase*.913f),open);
        a=lerp(a,.124f+.11f*back,.86f*guard);
        V d{sin(a),-cos(a),sign*.208f+.561f*open};
        V elbow=root+norm(d)*30.647f+V(.141f,0,sign*3.f*turn);
        float b=a-1.488f+.137f*sinf(stride+.275f)+.286f*max(0.f,back);
        b=lerp(b,-2.491f+.113f*cosf(stride),guard*.912f);
        V ordinary=norm(V(sinf(b),-cosf(b),-.223f*sign+guard*1.38f));
        V block=norm(V(.446f+.081f*back,.88f,.278f));
        V limb=norm(mix(ordinary,block,open)+V(.217f,.651f,3.471f)*(open*(1-open)));
        V wrist=elbow+limb*25.256f;
        link(p,root,elbow,6.37f,4.17f);
        link(p,elbow,wrist,4.371f,2.787f);
        V sleeve=mix(root,elbow,.413f);
        auto fold=p.shift(along(root,elbow-root));
        fold.revolve(8.91f,-.57f,8.067f,12.934f,shadow,18);
        p.bulb(root,{9.171f,7.98f,8.263f},shadow,15,8);
        p.bulb(sleeve,{7.262f,5.211f,7.683f},shadow,16,9);
        V alongHand=norm(limb+V(-.071f,.082f+.293f*open,.071f*sign));
        V right=norm(cross(Z,alongHand));
        V knuckle=wrist+alongHand*8.14f;
        link(p,wrist,knuckle,2.671f,3.451f);
        for(int j=0;j<4;j++){
            float mid=j-1.349f;
            V start=knuckle+right*1.464f*mid;
            V up=norm(alongHand+right*((.128f+.184f*open)*mid+.037f*open));
            V phalanx=start+up*(4.202f-.46f*abs(mid));
            V tip=phalanx+norm(up-right*(.712f*(1-.85f*open)+.161f*j)-Z*sign*.31f)*(3.31f-.18f*j);
            link(p,start,phalanx,1.029f,.822f);
            link(p,phalanx,tip,.842f,.63f);
        }
        link(p,wrist+alongHand*3.214f,wrist+alongHand*7.829f-right*4.52f,1.953f,1.213f);
    }
};
class Passage {
    static constexpr int W=1344,H=896;
    static constexpr float mag=6.2f;
    vector<float> curtain;
    static V projected(V p){
        // Oblique firelight from the far side of the covered walk.
        float u=p.x+.123f*p.z,v=p.y-.054f*p.z;
        return {(u+50.f)*mag,(v+15.f)*mag,1};
    }
    static void spread(vector<float>&a,vector<float>&b,int w,int h,int r){
        for(int y=0;y<h;y++){
            const float* p=a.data()+y*w;
            float sum=0;
            for(int i=0;i<=r;i++)sum+=p[i];
            for(int x=0;x<w;x++){
                b[x*h+y]=sum/(2*r+1);
                if(x+r+1<w)sum+=p[x+r+1];
                if(x>=r)sum-=p[x-r];
            }
        }
    }
public:
    explicit Passage(float t){
        if(t>=66.941f||t<64.9f)return;
        curtain.resize(W*H);
        vector<float> sub(W*H);
        Scene film;film.faces.reserve(36000);
        // Direct shutter integration on the projected surface, including
        // moving hair and the trailing hand at the end of the turn.
        for(int k=-4;k<=4;k++){
            std::fill(sub.begin(),sub.end(),0.f);film.groups.clear();film.faces.clear();
            Man him(film,t+k*.001898f);
            for(auto&f:film.faces)
                fill<true>(sub,nullptr,W,H,projected(f.a),projected(f.b),projected(f.c),0);
            for(int i=0;i<W*H;i++)curtain[i]+=sub[i]*(1.f/9.f);
        }
        for(int blur:{2,3,3}){
            spread(curtain,sub,W,H,blur);
            spread(sub,curtain,H,W,blur);
        }
    }
    float blocked(float x,float y)const{
        if(curtain.empty())return 0;
        V p=projected({x,y,0});
        int u=int(p.x),v=int(p.y);
        if(u<0||u>=W-1||v<0||v>=H-1)return 0;
        const float *base=curtain.data()+v*W+u;
        return sat(lerp(lerp(base[0],base[1],p.x-u),lerp(base[W],base[W+1],p.x-u),p.y-v));
    }
};
}
}
