// Inside plaything. The thin pull-string has to go somewhere as the
// muzzle descends. Integrate its slack against the board in small timesteps
// just during the shocks. A short cache makes random access independent of
// shot order and avoids a simulation on each exposure.
struct Tether {
    using Line=vector<V>;
    static constexpr float floor=.0535f;
    static constexpr int freq=224;
    static constexpr float speed=1.f/freq;
    struct Cache {float start,stop; int offset;};
    std::array<Cache,3> ranges={{{67.334f,68.592f,0},{69.132f,70.742f,0},{80.382f,82.931f,0}}};
    vector<Line> proof;
    static V knot(float t){
        Beat a{};a.t=t;
        V p=fixture(a)({-3.141f,4.736f,.039f});
        return p+V(0,-.074f,.021f);
    }
    Tether(){
        Line x;
        auto path=[&](V a,V b,V c,V d,int n){
            for(int i=0;i<n;i++)x.push_back(bezier(a,b,c,d,i/float(n)));
        };
        V a=knot(67.f);
        V b{-29.571f,.056f,5.191f},d{-24.664f,.054f,12.474f};
        V e{-27.191f,.053f,14.126f},f{-24.941f,.061f,15.223f};
        path(a,a+V(-.873f,-2.913f,.725f),b+V(-.711f,.124f,-1.927f),b,31);
        path(b,b+V(.618f,.025f,1.493f),d+V(-1.743f,.011f,-3.537f),d,32);
        path(d,d+V(.863f,.005f,2.003f),e+V(.457f,.014f,2.813f),e,24);
        path(e,e+V(-.486f,.018f,-2.801f),f+V(-.581f,.199f,-1.531f),f,21);
        x.push_back(f);
        int n=int(x.size());
        vector<float> length0(n);
        for(int i=1;i<n;i++)length0[i]=length(x[i]-x[i-1]);
        auto advance=[&](V&u,V&v,float dist,bool tie) {
            V d=v-u;
            float k=1-dist/sqrtf(dot(d,d)+1e-12f);
            if(tie)v-=d*k;
            else{v-=d*(.5f*k);u+=d*(.5f*k);}
        };
        Line old=x;
        proof.reserve(1400);
        for(auto&segment:ranges){
            segment.offset=int(proof.size());
            int last=int(ceilf((segment.stop-segment.start)*freq));
            proof.push_back(x);
            for(int step=1;step<=last;step++){
                float t=segment.start+step*speed;
                x[0]=knot(t);
                for(int j=1;j<n;j++){
                    V pos=x[j];
                    float air=smooth(floor,floor+.132f,pos.y);
                    float damp=.729f+.247f*air;
                    V v=(pos-old[j])*damp;
                    float push=pulse(t,69.422f,.112f)+1.361f*pulse(t,81.961f,.246f);
                    V accel{14.6f*push,-971.41f,18.27f*push};
                    x[j]=pos+v+accel*sq(speed);
                    old[j]=pos;
                }
                for(int k=0;k<23;k++){
                    for(int i=1;i<n;i++){
                        int j=k%2?n-i:i;
                        advance(x[j-1],x[j],length0[j],j==1);
                    }
                    for(int i=1;i<n;i++)x[i].y=max(floor,x[i].y);
                }
                proof.push_back(x);
            }
            old=x;
        }
    }
    Line atTime(float t)const{
        auto&part=ranges[t<69?0:t<80?1:2];
        float u=std::clamp((t-part.start)*freq,0.f,(part.stop-part.start)*freq);
        int i=min(int(proof.size())-2,part.offset+int(u));
        Line out=proof[i];float k=fract(u);
        for(size_t j=0;j<out.size();j++)out[j]=mix(out[j],proof[i+1][j],k);
        out[0]=knot(t);
        return out;
    }
};
inline void string(const Pen&set,const Beat&a,M red){
    static const Tether spool;
    auto pts=spool.atTime(a.t);
    Pen folk=set.local(a.desk);
    folk.wire(pts,Tether::floor,red,7);
    V tail=pts.back(),end=tail+(tail-pts[pts.size()-2]);
    folk.bulb(tail+Y*.032f,{.132f,.09f,.106f},red.dim(.761f),10,7);
    for(int j=0;j<5;j++){
        V w=V(.047f*j-.106f,.027f,.124f*j-.235f);
        folk.rope(tail,end+w*.316f,end+w*.416f,end+w,.0147f,red.dim(.68f+.121f*j),7,4);
    }
}
