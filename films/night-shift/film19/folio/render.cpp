#include "script.hpp"
#include "../court/giants/giants.hpp"
namespace coda {
using namespace ford;
inline float sa(float x){return std::clamp(x,0.f,1.f);}
inline float q(float x){return x*x;}
inline float glide(float lo,float hi,float x){float a=sa((x-lo)/(hi-lo));return a*a*(3.f-2*a);}
inline float ridge(float x){return 1.f/(1.f+x*x);}
inline float mottle(float x,float y){
    return press.n(.085f*x,.076f*y)+.64f*press.n(.168f*x-36.f,.203f*y)+.31f*press.n(.432f*x,.61f*y);
}
struct Marks{
    float x,y,time,energy;
};
struct Field{
    int w,h;
    float t,scale;
    float river;
    std::vector<float> calf,script;
    std::vector<Marks> circles;
    void set(int width,int height,int ix){
        circles.clear();w=width;h=height;t=(ix+.5f)/24.f;scale=w/2048.f;
        double now=130.043+1.479*t;
        double span=1517.-58.*step(.52,5.62,t);
        View v;v.set(Shot::memory,ix);v.calf=true;
        river=1004.f;v.lens({0.,16.-(river-656.)*span/2048.},span);
        auto a=giants::pose(now,RED,true),b=giants::pose(now,BLUE,true);
        begin(v,width,height,3,bare);
        giants::body(a);giants::body(b);giants::weave(a,b);
        for(auto g:{a,b})for(int j=0;j<4;j++){
             auto foot=g.foot[j];
             if(foot.y>=12.f){
                 auto p=v.film(foot);
                 circles.push_back({float(p.x),float(p.y-river-9)*.42f,float(g.gait[j].cycle),.35f});
             }
        }
        coda::write();
        calf.assign(w*h,0.f);script.assign(w*h,0.f);
        for(int y=0,k=0;y<h;y++)for(int x=0;x<w;x++,k++){
            auto p=page.raster.data()+3*y*page.w+x*3;
            int animal=0,l=0;
            for(int i=0;i<3;i++,p+=page.w)for(int j=0;j<3;j++){
                if(p[j]==quill)l++;
                else if(p[j]!=bare)animal++;
            }
            calf[k]=animal*(1.f/9);script[k]=l*(1.f/9);
        }
    }
    float get(const std::vector<float>&mask,float x,float y)const{
        int i=int(x),j=int(y);if(x<0||y<0||i>=w-1||j>=h-1)return 0;
        x-=i;y-=j;
        auto p=&mask[i+w*j];
        return (p[0]*(1.f-x)+p[1]*x)*(1.f-y)+(p[w]*(1.f-x)+p[w+1]*x)*y;
    }
    void finish()const{
        std::vector<unsigned char> film(w*h*3);
        const float kx=.31f*sinf(t*.431f-.542f),ky=.237f*cosf(t*.24f+1.68f),sun=.781f+.054f*sinf(t*.775f);
        for(int y=0,k=0;y<h;y++){
            float v=(y+.5f)/scale,V=v/656.f-1.f;
            float d=v-river,wet=glide(-46.f,145.f,d);
            float wave=2.69f*sinf(.053f*v-2.23f*t)+1.244f*cosf(.149f*v-1.328f*t);
            for(int x=0;x<w;x++,k++){
                float u=(x+.5f)/scale,U=u/1024.f-1.f;
                float relief=press.n(.0121f*u,.035f*v),pool=press.n(.0037f*u,.0045f*v);
                float slosh=press.n(.004f*u+.217f*t,.013f*v+.33f*t);
                float tickle=press.n(.014f*u-.081f*t,.167f*v+.714f*t);
                float vert=press.n(.0086f*u+.17f*t,.131f*v-.29f*t);
                float oil=mottle(u,v);
                // These are the joins between hammered squares, almost
                // invisible until the angle of their reflection changes.
                float X=(u+.092f*v+8.f*pool+1.03f*oil)*.0031f;
                float Y=(v-.08f*u+3.f*relief+.93f*oil)*.00318f;
                int s=int(floorf(X)),l=int(floorf(Y));
                float g=std::min(abs(X-s-.5f),abs(Y-l-.5f));
                float seam=ridge(371.f*g);
                float metal=press.n(s,l);
                float n0=U*.764f+V*.244f+.281f-kx+.066f*relief+.035f*metal+.11f*pool+.091f*slosh+.017f*oil;
                float n1=V-.277f*U-.314f+ky+.027f*metal+.062f*slosh+.021f*relief+.038f*oil;
                float facet=std::max(ridge(3.74f*n0),.795f*ridge(3.92f*n1));
                float centre=sa(1.f-.482f*U*U-.413f*V*V);
                float tooth=press.n(u*.871f,v*.947f);
                float fibre=.421f*press.n(u*.267f,v*.486f)+.57f*press.n(u*.46f,v*.263f);
                float grain=.748f*tooth+.559f*fibre+.346f*oil;
                float scratch=glide(.84f,1.263f,.571f*oil+.421f*tooth+.381f*fibre);
                float back=156.f+27.f*centre+29.f*facet+7.29f*metal+6.3f*relief+4.17f*pool;
                float sheen=15.3f*ridge(17.1f*n1)+13.1f*ridge(11.1f*n0);
                float gold=back+sheen+grain*(8.9f+8.1f*facet)-scratch*35.4f-5.3f*seam;
                float r=48.f+gold*.914f;
                float j=-19.4f+gold*.972f;
                float b=-105.7f+gold*.912f;
                b+=19.7f*facet+7.61f*sheen*.13f+4.f*metal;b+=4.23f*tooth;
                r-=wet*10.07f;j-=wet*6.033f;b+=wet*.726f;
                float wiggle=.173f*tooth+.226f*fibre+.213f*oil;
                float du=x+scale*wiggle,dv=y+scale*(.17f*oil-.241f*tooth);
                float ink=get(script,du,dv);
                float below=d+1.22f*slosh+1.86f*vert+.721f*tickle+.68f*wave;
                float shadow=get(calf,du,dv)*glide(2.f,-1.f,below);
                float inkShift=0;
                if(d< -40.f&&v>64.f&&v<765.f){
                   float glint=get(script,du-.71f*scale,dv-1.2f*scale);
                   inkShift=glint-ink;
                   r+=14.f*inkShift;j+=17.f*inkShift;b+=24.f*inkShift;
                }
                if(d>-52.f){
                    float waver=0;
                    for(auto mark:circles){
                       float a=mark.time;
                       float dx=(u-mark.x)*.133f;
                       if(abs(dx)>26)continue;
                       float dy=(d-mark.y)*.713f,rad=sqrtf(dx*dx+dy*dy);
                       waver+=ridge((rad-12.45f*a)*1.8f)*glide(.995f,.59f,a)*(.75f+.21f*vert);
                    }
                    float k=glide(-24.f,30.f,d);
                    float distortion=glide(-2.f,123.f,d);
                    float dis=wave+10.53f*tickle+9.84f*vert;
                    float offset=(.273f+distortion*2.08f)*(dis+.73f*waver);
                    float water=k*(.483f*vert+1.163f*tickle+.562f*slosh);
                    float memo=.0f;
                    if(below>-.5f){
                        float ycost=d*(1.02f+.164f*slosh)+(.83f+6.16f*distortion)*(tickle+vert);
                        float mirror=(river-ycost)*scale;
                        memo=get(calf,du+scale*offset,mirror);
                        float dissolve=glide(229.f,4.f,d)*sa(.79f-.522f*water);
                        memo*=dissolve;
                        float spec=41.f*k*glide(.58f,.981f,water)*glide(336.f,67.f,d);
                        float a=.998f-.719f*sa(memo);
                        r=r*a+spec+5.14f*water;j=j*a+spec+6.51f*water;b=b*a+spec+13.39f*water;
                    }
                    float riverInk=sa(waver)*glide(39.f,-1.f,d);
                    r+=riverInk*24.f;j+=riverInk*36.f;b+=riverInk*56.f;
                }
                if(shadow>.0001f){
                    float coat=sa(shadow-scratch*.31f);
                    float f=27.f+5.372f*grain+.05f*(v-960.f)+7.361f*facet;
                    r+=coat*(f+16.f-r);j+=coat*(f-1.7f-j);b+=coat*(f+1.43f-b);
                }
                if(ink>.0001f){
                    float f=28.1f+5.502f*grain+.041f*back+3.71f*relief+2.1f*pool;
                    float coat=sa(ink-scratch*.43f);
                    r+=coat*(f+28.1f-r);j+=coat*(.51f*f-j);b+=coat*(.66f*f-b);
                }
                film[3*k]=Press::byte(r);film[3*k+1]=Press::byte(j);film[3*k+2]=Press::byte(b);
            }
        }
        if(fwrite(film.data(),1,film.size(),stdout)!=film.size())std::exit(2);
    }
};
}
int main(int argc,char**argv){
   if(argc!=7||std::strcmp(argv[1],"memory")||atoi(argv[4])!=168)return 1;
   coda::Field f;
   for(int i=atoi(argv[5]),i1=i+atoi(argv[6]);i<i1;i++){
      f.set(atoi(argv[2]),atoi(argv[3]),i);f.finish();
   }
}
