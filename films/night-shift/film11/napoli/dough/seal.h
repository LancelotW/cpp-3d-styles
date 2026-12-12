#pragma once
// Letter dies. A line is struck with a tapering, slightly blunt cutting tool.
// Distance is measured in cm on the plane of the die. Positive distances are
// outside the stroke. The same cutting map serves the bronze and the bread.
namespace baker::dough {
struct Die{
    static constexpr int density=252;
    static constexpr int W=1463,H=555;
    std::vector<float> field;
    float ox=0,oz=0,width=1,height=1,shear=0,tilt=0,gain=1;
    struct P{float x,z;};
    P local(float x,float z)const{
        return {ox+x*width+(z-.5f)*shear,oz+z*height+(x-.5f)*tilt};
    }
    void cut(P a,P b,float ra,float rb){
        float sx=a.x*density+(W-1)*.5f,sy=a.z*density+(H-1)*.5f;
        float dx=(b.x-a.x)*density,dy=(b.z-a.z)*density;
        float size=max(ra,rb)*density+17,denom=1.f/(dx*dx+dy*dy+.00001f);
        int i0=max(0,int(sx+min(0.f,dx)-size)),i1=min(W-1,int(sx+max(0.f,dx)+size));
        int j0=max(0,int(sy+min(0.f,dy)-size)),j1=min(H-1,int(sy+max(0.f,dy)+size));
        for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
            float x=i-sx,z=j-sy,t=clamp((x*dx+z*dy)*denom);
            float r=len(x-t*dx,z-t*dy)*(1.f/density)-mix(ra,rb,t);
            auto&d=field[j*W+i];d=min(d,r);
        }
    }
    void line(float x,float y,float a,float b,float r=.032f,float q=0){
        cut(local(x,y),local(a,b),r*gain,(q>0?q:r)*gain);
    }
    void stem(float x,float a=0,float b=1){
        line(x,a,x,b,.035f,.039f);
        float s=.035f/max(.06f,width);
        line(x-s,a,x+s,a,.021f,.014f);
        line(x-s,b,x+s,b,.017f,.022f);
    }
    void curve(P a,P b,P c,P d,float from=.032f,float to=.032f){
        P last=a;
        for(int i=1;i<=9;i++){
            float t=i/9.f,k=1-t,A=k*k*k,B=3*t*k*k,C=3*t*t*k,D=t*t*t;
            P p={A*a.x+B*b.x+C*c.x+D*d.x,A*a.z+B*b.z+C*c.z+D*d.z};
            line(last.x,last.z,p.x,p.z,mix(from,to,t-1.f/9),mix(from,to,t));last=p;
        }
    }
    void letter(char c){
        switch(c){
        case 'C':case 'G':
            curve({.98f,.132f},{.86f,-.07f},{.02f,-.124f},{.013f,.475f},.026f,.041f);
            curve({.013f,.475f},{.005f,1.02f},{.704f,1.145f},{1,.869f},.041f,.027f);
            line(.973f,.017f,.987f,.231f,.018f,.011f);
            if(c=='G'){line(.959f,.876f,.959f,.56f,.037f);line(.64f,.56f,1.05f,.56f,.026f);}
            break;
        case 'E':case 'L':
            stem(.053f);line(0,1,1,.99f,.033f,.025f);
            line(.99f,.876f,.997f,.999f,.013f,.022f);
            if(c=='E'){
                line(.012f,0,.988f,.013f,.029f,.022f);
                line(.978f,.0f,1,.14f,.019f,.012f);
                line(.07f,.477f,.87f,.47f,.026f,.024f);
                line(.851f,.401f,.878f,.555f,.015f,.014f);
            }
            break;
        case 'R':
            stem(.048f);line(.038f,0,.365f,-.003f,.028f);
            curve({.37f,0},{1.19f,-.012f},{1.175f,.487f},{.417f,.49f},.03f,.031f);
            line(.43f,.49f,.036f,.49f,.026f);
            line(.38f,.49f,1.0f,1.012f,.035f,.039f);
            line(.94f,.994f,1.11f,1.013f,.017f,.013f);
            break;
        case 'I':stem(.5f);break;
        case 'S':
            curve({.97f,.101f},{.73f,-.104f},{-.024f,-.04f},{.041f,.249f},.025f,.034f);
            curve({.041f,.249f},{.072f,.5f},{1.035f,.49f},{.964f,.762f},.036f,.038f);
            curve({.964f,.762f},{.961f,1.047f},{.282f,1.089f},{0,.877f},.037f,.024f);
            line(.01f,.789f,.024f,.98f,.011f,.016f);
            line(.93f,-.01f,.974f,.173f,.016f,.014f);break;
        case 'Q':
            curve({.499f,0},{-.156f,-.01f},{-.152f,.987f},{.487f,.98f},.03f,.035f);
            curve({.487f,.98f},{1.168f,.968f},{1.14f,.012f},{.499f,0},.037f,.031f);
            // Long, tapering cauda. The diamond point passes below the bowl.
            curve({.433f,.746f},{.672f,.703f},{.718f,.98f},{1.087f,1.079f},.027f,.044f);
            curve({1.087f,1.079f},{1.29f,1.134f},{1.428f,1.141f},{1.527f,1.067f},.044f,.016f);
            break;
        case 'A':
            line(0,1,.471f,0,.028f,.032f);
            line(.48f,.018f,1.006f,1.01f,.032f,.043f);
            line(.213f,.647f,.823f,.64f,.031f,.026f);
            line(-.079f,1,.112f,1,.02f,.015f);
            line(.86f,1,1.098f,1,.018f,.022f);break;
        case 'N':
            line(.032f,1,.029f,0,.029f,.027f);
            line(.029f,.013f,.969f,1,.037f,.037f);
            line(.969f,1,.979f,.01f,.026f,.029f);
            line(-.071f,0,.122f,0,.017f);line(.864f,0,1.09f,0,.017f);
            line(-.069f,1,.152f,1,.017f);break;
        case 'V':
            line(.018f,.004f,.525f,.998f,.041f,.037f);
            line(.525f,.998f,.981f,0,.027f,.026f);
            line(-.073f,0,.173f,0,.018f);line(.867f,0,1.069f,0,.016f);break;
        case '.':line(.20f,.525f,.92f,.451f,.045f,.026f);break;
        }
    }
    static float advance(char a){
        switch(a){
          case 'I':return .108f;case 'Q':return .693f;case 'S':return .575f;
          case 'E':case 'L':return .510f;case 'R':return .589f;case '.':return .123f;
          case 'A':case 'V':return .675f;default:return .624f;
        }
    }
    void row(const char*word,float extent,bool second){
        float count=0,total=0,gap=second?.276f:.222f;
        for(auto*s=word;*s;s++)total+=advance(*s)+(count++>0?gap:0);
        float k=extent/total,at=-extent*.5f+(second?.038f:-.022f);
        int i=0;
        for(auto*s=word;*s;s++,i++){
            float phase=(i+(second?6.51f:.41f))*3.79f;
            width=advance(*s)*k;ox=at;oz=(second?.098f:-.63f)+.011f*sinf(phase*2.17f);
            height=(second?.525f:.519f)+.014f*sinf(phase*1.81f);
            gain=1.f+.073f*cosf(phase*.87f);
            shear=.017f*sinf(phase*.63f)-.007f;
            tilt=.013f*sinf(phase*1.34f);
            letter(*s);
            at+=width+gap*k;
        }
    }
    Die():field(W*H,.12f){row("CELERIS.Q.GRANI",4.868f,false);row("VERI.SER",3.26f,true);}
    float sample(float x,float z)const{
        x=x*density+(W-1)*.5f;z=z*density+(H-1)*.5f;
        if(x<=0||z<=0||x>=W-1||z>=H-1)return .12f;
        int i=int(x),j=int(z);float u=x-i,v=z-j;
        const auto*p=&field[j*W+i];return mix(mix(p[0],p[1],u),mix(p[W],p[W+1],u),v);
    }
};
inline const Die& matrix(){static const Die die;return die;}
inline float moulding(float x,float z){
    return fabsf(cutout(x,z,2.577f,.825f,.085f))-.027f;
}
inline float mould(float x,float z){
    float pen=matrix().sample(x,z);
    return max(.102f*smooth(.019f,-.033f,pen),.064f*smooth(.018f,-.027f,moulding(x,z)));
}
}
namespace baker {
float relief(float x,float z){return dough::mould(x,z);}
}
