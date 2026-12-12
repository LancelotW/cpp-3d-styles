#pragma once
#include "axis.h"
namespace vesuvio {
#ifndef ASH_FILE
#define ASH_FILE ".ash/advance.bin"
#endif

struct Fields{
    static constexpr int nx=248,ny=72,nz=104,plane=nx*nz,count=plane*ny;
    static constexpr V margin=V(-517,-5,-116),step=V(5.87f,4.47f,4.2f);
};
struct Streets{
    static constexpr int nx=450,ny=74,nz=103,plane=nx*nz,count=plane*ny;
    static constexpr V margin=V(-253,-2.56f,-177),step=V(2.28f,1.28f,2.05f);
};
template<class D> struct Space:D{
    using D::nx;using D::ny;using D::nz;using D::plane;using D::count;using D::margin;using D::step;
    static constexpr V inv=V(1.f/step.x,1.f/step.y,1.f/step.z);
    static constexpr int skip=4,nsteps=216/skip+1;
    static constexpr float interval=skip/24.f;
    static inline V point(int x,int y,int z){
        return V(x,y,z)*step+margin;
    }
    static inline int at(int x,int y,int z){return x+z*nx+y*plane;}
    static inline vec field(const vec* data,V p){
        int x=p.x,y=p.y,z=p.z;
        return eight(data+at(x,y,z),nx,plane,p.x-x,p.z-z,p.y-y);
    }
    static inline V clamp(V p){
        return {clip(p.x,.0001f,nx-1.0001f),clip(p.y,.0001f,ny-1.0001f),clip(p.z,.0001f,nz-1.0001f)};
    }
};
using Domain=Space<Fields>;
using Close=Space<Streets>;
#ifndef SKIRT_FILE
#define SKIRT_FILE ".ash/street.bin"
#endif
template<class D> struct Index:D{
    using D::nx;using D::ny;using D::nz;using D::count;using D::skip;using D::nsteps;
    uint64_t marker=0x39b1105fac010300ull;
    uint64_t offsets[nsteps+1]={};
    int width=nx,height=ny,depth=nz,pitch=skip;
    bool good()const{
        if(marker!=Index().marker||width!=nx||height!=ny||depth!=nz||pitch!=skip)return false;
        if(offsets[0]!=sizeof(*this))return false;
        for(int i=0;i<nsteps;i++)if(offsets[i]>=offsets[i+1]||offsets[i+1]-offsets[i]>count*7u+100)return false;
        return true;
    }
};
template<class D> struct Records:D{
    using D::count;using D::nsteps;
    static inline void check(bool ok){
        if(!ok){fprintf(stderr,"Incomplete ash transport. Rebuild with sh build.sh.\n");std::exit(3);}
    }
    FILE* f;
    Index<D> header;
    explicit Records(const char* file,bool save=false):f(fopen(file,save?"wb":"rb")){
        check(f!=nullptr);
        if(save)check(fwrite(&header,sizeof(header),1,f)==1);
        else{
            check(fread(&header,sizeof(header),1,f)==1&&header.good());
            check(fseek(f,0,SEEK_END)==0&&uint64_t(ftell(f))==header.offsets[nsteps]);
        }
    }
    ~Records(){if(f)fclose(f);}
    static unsigned char bin(float x){return (unsigned char)clip(x+.5f,0,255);}
    void write(const vector<vec>& field,int frame){
        vector<unsigned char> data;
        data.reserve(count*2);
        int i=0;
        auto grain=[&](int k){return field[k][3]>.000071f;};
        auto number=[&](int n){data.push_back(n&255);data.push_back(n>>8);};
        while(i<count){
            int i0=i;
            while(i<count&&i-i0<65535&&!grain(i))++i;
            number(i-i0);
            int start=i;
            while(i<count&&i-start<65535&&grain(i))++i;
            number(i-start);
            for(int a=start;a<i;a++){
                vec v=field[a];data.push_back(bin(127.f+v.x*1.6f));
                data.push_back(bin(115.f+v.y*1.4f));data.push_back(bin(145.f+v.z*1.48f));
                data.push_back(bin(203.f*sqrtf(max(0.f,v.w))));
            }
        }
        header.offsets[frame]=ftell(f);
        check(fwrite(data.data(),data.size(),1,f)==1);
        if(frame==nsteps-1){
            header.offsets[nsteps]=ftell(f);check(header.good());
            check(fseek(f,0,SEEK_SET)==0&&fwrite(&header,sizeof(header),1,f)==1);
            check(fclose(f)==0);f=nullptr;
        }
    }
    void read(vector<vec>& data,int frame)const{
        data.assign(count,vec{});
        uint64_t p=header.offsets[frame],n=header.offsets[frame+1]-p;
        vector<unsigned char> a(n);
        check(fseek(f,p,SEEK_SET)==0&&fread(a.data(),n,1,f)==1);
        uint64_t j=0;
        int k=0;
        while(j<n){
            check(j+4<=n);
            k+=int(a[j])+256*int(a[j+1]);
            int size=int(a[j+2])+256*int(a[j+3]);j+=4;
            check(k+size<=count&&j+4*size<=n);
            for(int i=0;i<size;i++,j+=4){
                data[k++]=vec{(a[j]-127.f)*(1/1.6f),(a[j+1]-115.f)*(1/1.4f),
                              (a[j+2]-145.f)*(1/1.48f),sq(a[j+3]*(1/203.f))};
            }
        }
        check(k==count);
    }
};
using Packed=Records<Domain>;
using Drifts=Records<Close>;
}
