#include "../camera.h"
#include "skin.h"
#if __has_include("../../dark/camera.h")
#include "../../dark/camera.h"
#endif
#include <ctime>
using namespace cetus;
float plain(float x,float z){return .019f*sinf(.53f*x+z)+.046f*sinf(.711f*x-.34f*z);}
Stage preview(string name,int w,int h,float t){
#if __has_include("../../dark/camera.h")
    for(int id=0;id<=dark::WINTER;id++){
        if(name!=dark::shots[id])continue;
        auto lens=dark::dive(id,w,h,t);
        float s=dark::starts[id]+t*(dark::lengths[id]-1)/24.f;
        Stage v(lens.c,s,id,t);v.whales.push_back(dark::whale(s));return v;
    }
#endif
    int i=blue::shotID(name);
    if(i>=0)return blue::stage(i,w,h,t);
    Pose p;p.s=9.1f;
    V eye(0,0,-16),target(0,0,0),up=Y;float lens=.94f;
    if(name=="peduncle"||name=="dorsum"||name=="port"){
        p.mode=MOTHER;p.s=161.f+4.5f*t;p.phase=.11f;
        V aim=p.spine(5.9f);
        if(name=="peduncle"){eye=aim+V(.48f,.24f,-6.71f);target=aim;lens=1.228f;}
        if(name=="dorsum"){eye=aim+V(1.131f,5.58f,-2.11f);target=aim;up=Z;lens=.924f;}
    }
    if(name=="mantle"){eye=V(-4.12f,4.031f,-.504f);target=V(-5.04f,.421f,0);up=Z;lens=.806f;}
    if(name=="chinfront"){eye={-10.211f,-.228f,-.147f};target={-6.11f,-.173f,0};lens=1.086f;}
    if(name=="socket"){eye={-3.71f,.624f,-3.29f};target=p.fin(-1,.093f);up=Y;lens=1.014f;}
    if(name=="tail"){eye=V(5.722f,2.52f,-.665f);target=V(5.972f,-.291f,0);up=Z;lens=.431f;}
    if(name=="dorsal"){eye={2.74f,1.671f,-3.716f};target=p.bend({2.371f,.891f,0});up=Y;lens=1.177f;}
    if(name=="plan"){eye={0,17,.01f};up=Z;}
    if(name=="belly"){eye={0,-17,.01f};up=-Z;}
    if(name=="back"){eye={-11,5.2f,-11};target={-1,0,0};lens=.79f;}
    if(name=="face"){eye={-6.62f,.69f,-4.1f};target={-4.6f,.045f,-.45f};lens=.77f;}
    if(name=="chin"){eye={-8.81f,-.49f,-2.51f};target={-5.3f,-.19f,-.21f};lens=.77f;}
    if(name=="orbit"){eye=p.eye()-Z*.448f+X*.071f;target=p.eye();lens=.708f;}
    if(name=="notch"){eye=p.notch()-V(.46f,3.61f,.82f);target=p.notch()+V(-.38f,0,1.363f);lens=.562f;up=-Z;}
    if(name=="seat"||name=="rim"){
        p.s=.32f;
        const Recruit& b=colony(false).shells[15];
        float dx,dy;
        BedPoint bed=b.m.frame(p,dx,dy);
        eye=bed.p+bed.n*(name=="seat"?.21f:.067f)+bed.along*(name=="seat"?.013f:.184f)-bed.across*.037f;
        target=bed.p+bed.n*.01f;lens=.673f;up=bed.across;
    }
    if(name=="wing"){eye=p.fin(-1,.49f)+V(-.41f,3.97f,.13f);target=p.fin(-1,.49f);up=-X;lens=.753f;}
    if(name=="ground"||name=="rot"){
        p.mode=BED;p.yaw=0;p.pitch=-.018f;p.roll=-.095f;p.floor=plain;
        p.s=name=="rot"?87+t*13.f:50+t*11.f;
        p.root={0,.97f+max(.0f,(54.86f-p.s)*1.27f),0};
        p.loss=name=="rot"?t:0;target={0,.99f,0};eye={-.55f,4.27f,-15.32f};lens=.851f;
    }
    Camera c(w,h,eye,target,lens,0,.5f,up);
    Stage k(c,p.s,-1,t);k.whales.push_back(p);return k;
}
inline unsigned char code(float q){
    q=max(.0f,q);
    return (unsigned char)(255.f*sqrtf(sat(q*(1.52f*q+1.29f)/(q*(1.52f*q+1.361f)+.782f)))+.49f);
}
int main(int argc,char**argv){
    if(argc<4)return 2;
    int w=atoi(argv[3]),h=int(roundf(1200.f*w/1824.f));
    Stage g=preview(argv[1],w,h,atof(argv[2]));
    const auto&c=g.cam;
    std::clock_t start=clock();
    Frame f(w,h);drawWhale(f,g);
    std::clock_t finish=clock();
    vector<ShadowTri> shadows;whaleShadow(g,shadows);
    fprintf(stderr,"%s %.3f   %zu shadows   %.4fs CPU shape+paint  %.4fs shade atlas\n",argv[1],g.s,shadows.size(),
            (finish-start)/double(CLOCKS_PER_SEC),(clock()-finish)/double(CLOCKS_PER_SEC));
    vector<unsigned char> film(w*h*3);
    V key=un(c.u*.841f-c.f*.546f-c.r*.643f),back=un(c.u*.733f+c.f*.814f+c.r*.411f);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        V ray=un(c.ray(x+.5f,y+.5f)),n=f.n(x,y);float z=f.z(x,y);
        V water=mix(V(.029f,.076f,.094f),V(.007f,.027f,.046f),y/float(h));
        V result=water;
        if(z<FAR-.1f){
            V P=c.p+c.ray(x+.5f,y+.5f)*z;
            V d=un(key-ray);
            float rim=sq(sq(1-sat(-dot(n,ray))));
            float diffuse=sat(dot(key,n)),side=sat(dot(n,back));
            float gloss=f.sheen(x,y);
            float spec=powf(sat(dot(n,d)),58.f)*gloss;
            V light=V(.18f,.213f,.251f)+V(.765f,.867f,.997f)*diffuse+V(.37f,.437f,.49f)*side;
            result=f.color(x,y)*light+V(.024f,.029f,.034f)*(spec*8.18f+rim*gloss*(.76f+2.31f*side));
            result=mix(result,water*1.07f,ss(1.f,27.f,len(P-c.p))*.216f);
        }
        int k=(x+y*w)*3;
        for(int i=0;i<3;i++)film[k+i]=code(result[i]);
    }
    return fwrite(film.data(),1,film.size(),stdout)==film.size()?0:1;
}
