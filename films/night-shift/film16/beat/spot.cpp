#include "gazette.h"
#include <algorithm>
#include <cstdio>
namespace gazette {
namespace {
using std::abs;
inline float clamp01(float a){return std::clamp(a,0.f,1.f);}
inline float tooth(float v){return v-std::floor(v)-.5f;}
inline float pattern(float x,float y){
    float u=tooth(.152158f*x+.05820f*y+.201f);
    float v=tooth(.152158f*y-.05820f*x-.109f);
    float d=u*u+v*v;
    return 3.14159f*d-std::max(0.f,d-.217f)*std::max(0.f,d-.217f)*7.1f;
}
inline C tone(C pale,C dark,float mass,float screen,float aa){
    return mix(pale,dark,clamp01(.5f+(mass-screen)*aa));
}
struct Patch {
    U8 r,g,b,tag;
    float z;
};
struct Press {
    const Page& p;
    const Frame& f;
    float aa;
    Press(const Page& page):p(page),f(p.f),
        aa(std::clamp(float(7.2*f.w/designW),1.45f,8.2f)){}
    C stamp(Sample q,float plate,V dir)const{
        float l=.249f*q.r+.643f*q.g+.108f*q.b;
        float scale=f.cam.focal*q.z;
        if(q.layer==Paper){
            if(p.shot==Air){
                // A red early sun is a single cut into the white of the page.
                double u=dir.x+.0804*dir.z,v=dir.y+.047*dir.z;
                if(u*u+v*v<.011664*dir.z*dir.z)return red;
            }
            return paper;
        }
        if(q.layer==Black){
            if(p.shot==Shoes||p.shot==Pass6){
                if(q.r>112&&q.g>90)return paper;
                if(l>74)return tone(blue,paper,.28f,plate,aa);
                if(l>53)return tone(ink,blue,.43f,plate,aa);
                if(q.r>78&&q.r>q.g*1.43f)return red;
            }
            return ink;
        }
        if(q.layer==Red){
            if(p.shot==Air)return ink;
            if(q.r<76&&scale>90)return ink;
            if(q.r<92&&scale>90)return tone(red,ink,.41f,plate,aa);
            return red;
        }
        if(q.layer==Wire){
            if(p.shot==Shoes||p.shot==Pass6){
                if(q.r>95&&q.r>1.68f*q.g)return red;
                if(l<55)return ink;
                if(l<91)return tone(ink,blue,.43f,plate,aa);
                if(l<131)return blue;
                if(l<169)return tone(paper,blue,.5f,plate,aa);
                return paper;
            }
            if(l<72)return ink;
            if(l<125)return deep;
            if(l<167)return blue;
            return l<193?tone(paper,blue,.41f,plate,aa):paper;
        }
        if(q.layer==River){
            if(scale<.52f)return tone(paper,blue,.742f*smooth(.19,.52,scale),plate,aa);
            return C(q.r,q.g,q.b);
        }
        if(q.layer==Uniform){
            if(scale>20.f&&q.r>q.g*1.18f){
                if(l>169)return paper;
                if(l>108)return blue;
                if(l>64)return tone(ink,blue,.68f,plate,aa);
                return ink;
            }
            if(q.r>133&&q.r>1.48f*q.g)return red;
            if(q.r>147&&q.r>1.17f*q.g)return paper;
            if(l<47)return ink;
            if(l<61)return tone(ink,blue,.31f,plate,aa);
            if(l<101)return blue;
            if(l<138)return tone(paper,blue,.42f,plate,aa);
            return paper;
        }
        if(q.layer==Towers){
            if(l<56)return ink;
            if(l<94)return tone(blue,ink,.71f,plate,aa);
            if(l<121)return blue;
            if(l<150)return tone(paper,blue,.69f,plate,aa);
            if(l<177)return tone(paper,blue,.22f,plate,aa);
            return paper;
        }
        // An island recedes by losing whole passes of ink. Keep little
        // signal lights, cabs and painted funnels in the front register.
        float far=smooth(.92,.26,scale);
        float distant=smooth(.45,.155,scale);
        if(q.r>122&&q.r>1.42*q.g+9&&q.g>q.b*.86&&scale>.417)return red;
        if(scale>.72&&l<51)return ink;
        if(scale>.86&&l<74)return tone(blue,ink,.56f,plate,aa);
        if(scale>1.67&&l>190&&q.r>q.g*1.15&&q.g>q.b*1.29)return red;
        float solid=clamp01((182.-l)*.0104f);
        float m=(.115f+.855f*solid)*(1.-.34f*far)*(1.-.85f*distant);
        if(l<81&&scale>.93)return blue;
        if(l>186&&scale>1.06)return paper;
        return tone(paper,blue,m,plate,aa);
    }
};
inline bool hero(int tag){return tag==int(Black)||tag==int(Red);}
}
vector<U8> pull(const Film& film,const Page& page){
    const Frame& f=page.f;
    int w=f.w,h=f.h,ss=film.ss,n=ss*ss;
    Press press(page);
    vector<Patch> sheet(w*h);
    float mx=designW/(w*ss),my=designH/(h*ss);
    for(int j=0;j<h;++j)for(int i=0;i<w;++i){
        float r=0,g=0,b=0,z=0;
        int tag=0;
        for(int dy=0;dy<ss;++dy){
            int y=j*ss+dy;
            const auto row=film.grain.data()+y*film.w+i*ss;
            for(int dx=0;dx<ss;++dx){
                int x=i*ss+dx;
                auto q=row[dx];
                float a=(x+.5f)*mx,d=(y+.5f)*my;
                float t=pattern(a,d);
                V dir=film.zero+film.dx*(x+.5)+film.dy*(y+.5);
                C c=press.stamp(q,t,dir);
                r+=c.r;g+=c.g;b+=c.b;
                if(q.z>z){z=q.z;tag=int(q.layer);}
            }
        }
        sheet[j*w+i]={channel(r/n),channel(g/n),channel(b/n),U8(tag),z};
    }
    vector<U8> rgb(size_t(w)*h*3);
    for(int j=0;j<h;++j)for(int i=0;i<w;++i){
        int k=j*w+i;
        const Patch& p=sheet[k];
        const auto& a=sheet[k-(i!=0)];const auto& b=sheet[k+(i<w-1)];
        const auto& c=sheet[k-w*(j!=0)];const auto& d=sheet[k+w*(j<h-1)];
        C col(p.r,p.g,p.b);
        float mag=float(w/designW);
        if(!hero(p.tag)){
            bool beside=hero(a.tag)||hero(b.tag)||hero(c.tag)||hero(d.tag);
            bool cross=a.tag==3||b.tag==3||c.tag==3||d.tag==3;
            float far=std::min({a.z,b.z,c.z,d.z});
            float near=std::max({a.z,b.z,c.z,d.z});
            if(page.shot==Air&&p.tag==0){}
            else if(beside&&p.z<near*.90f)col=mix(col,paper,std::min(1.f,mag*1.33f));
            else if(cross&&p.tag!=3&&p.z<near*.75f)col=mix(col,paper,std::min(.87f,mag));
            else if(p.z>0&&p.tag!=6){
                float tol=p.tag==1?.036f:.066f;
                float line=clamp01((1.-far/p.z-tol)*6.2f);
                float weight=p.tag==1?.68f:.98f;
                if(p.tag==1)weight*=smooth(.26,1.77,p.z*f.cam.focal);
                col=mix(col,ink,line*weight*std::min(1.f,.48f+.55f*mag));
            }
        }
        float rough=(float(random(i,j))-.5f);
        float glow=(float(random(i/2+97,j/3))-.5f);
        float density=1.f-std::min({col.r,col.g,col.b})/255.f;
        float grain=(rough*7.5f+glow*3.5f)*(.62f+.4f*density);
        if(rough>.493f&&density>.33f)grain+=14.f*glow+17.f;
        rgb[k*3]=channel(col.r+grain);rgb[k*3+1]=channel(col.g+grain);rgb[k*3+2]=channel(col.b+grain*.92f);
    }
    return rgb;
}
}
