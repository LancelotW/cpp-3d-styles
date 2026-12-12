#pragma once
// Look up from the tiles at the undersides of the bare feet and the
// landing knee. The first few millimetres occlude most of the sky. A
// foot passing overhead makes a much broader, fainter mark. Work in
// deck coordinates so neither the rail nor a pan can erase the contact.
struct Footlight {
    Buffer film;
    static constexpr int w=864,h=576;
    static constexpr float scale=288;
    V floor;
    bool live=false;
    vector<float> temp,near,wide;
    V project(V p)const{
        p-=floor;
        return {w*.5f+p.x*scale,h*.5f+p.z*scale,.127f-p.y};
    }
    void spread(vector<float>& map,int r){
        // Two box passes give a compact, tent-shaped falloff.
        float k=1.f/(2*r+1);
        for(int pass=0;pass<2;pass++){
            for(int y=0;y<h;y++){
                int j=w*y;float sum=0;
                for(int x=0;x<r;++x)sum+=map[j+x];
                for(int x=0;x<w;x++){
                    if(x+r<w)sum+=map[j+x+r];
                    if(x>r)sum-=map[j+x-r-1];
                    temp[j+x]=sum*k;
                }
            }
            for(int x=0;x<w;x++){
                float sum=0;
                for(int y=0;y<r;++y)sum+=temp[w*y+x];
                for(int y=0;y<h;y++){
                    if(y+r<h)sum+=temp[w*(y+r)+x];
                    if(y>r)sum-=temp[w*(y-r-1)+x];
                    map[w*y+x]=sum*k;
                }
            }
        }
    }
    void expose(Shot shot){
        bool board=shot==COMPANY||shot==COSTUME||shot==COUNT;
        live=board||shot==SENTINELS||shot==MATCH||shot==FAMILY;
        if(!live)return;
        floor=board?V{-9.829f,10,0}:V{10,.16f,8.037f};
        film.reset(w,h,false);
        for(auto&f:mesh){
            if(f.layer!=STAR&&f.layer!=PLAYERS)continue;
            if(min({f.a.y,f.b.y,f.c.y})>floor.y+.127f)continue;
            film.scan(project(f.a),project(f.b),project(f.c),-1);
        }
        temp.resize(w*h);near.resize(w*h);wide.resize(w*h);
        for(int i=0;i<w*h;++i){
            float lift=max(.0f,.127f-film.z[i]);
            near[i]=step(.035f,.001f,lift);wide[i]=step(.127f,.0f,lift);
        }
        spread(near,4);spread(wide,13);
    }
    float shade(V p)const{
        V a=project(p);float x=a.x-.5f,y=a.y-.5f;
        if(x<1||x>=w-1||y<1||y>=h-1)return 1.f;
        int i=int(y)*w+int(x);x-=int(x);y-=int(y);
        auto tap=[&](const vector<float>& f){
            return blend(blend(f[i],f[i+1],x),blend(f[i+w],f[i+w+1],x),y);
        };
        return 1.f-.56f*sat(tap(near))-.28f*sat(tap(wide));
    }
} footlight;
