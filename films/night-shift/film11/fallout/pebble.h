// Methods of Trails. At the largest scale individual angular fragments
// cross the in-focus plane. Expose an actual irregular polyhedron at a
// sequence of orientations during its flight. The opaque and scattering
// parts of the scene remain behind it.
struct Dose {V light{};float weight=0;};
vector<Dose> chipPixels;
float shape(const Packet&g,V p,V center,float r,float opacity,float blur,float travel,float extent,V light){
    float solid=smooth(1.95f,4.71f,r)*smooth(.821f,.231f,blur/r);
    if(solid<.034f||opacity<.015f)return 0;
    float range=(1.86f*r+1.61f+.527f*travel);
    if(range>view.w*.097f||range>135.f)return 0;
    int x0=max(0,int(center.x-range)),x1=min(view.w-1,int(center.x+range));
    int y0=max(0,int(center.y-range)),y1=min(view.h-1,int(center.y+range));
    int w=x1-x0+1,h=y1-y0+1;
    if(w<2||h<2)return 0;
    chipPixels.assign(w*h,Dose{});
    Rand roll{g.key};
    V piece[8];
    float line=roll(.293f,.838f),breadth=roll(.571f,1.274f);
    float radius=r/(eye.f*center.z);
    for(int i=0;i<6;i++){
        float theta=tau*i/6+roll(-.193f,.148f);
        piece[i]=V(cosf(theta)*roll(.773f,1.087f),roll(-.132f,.177f)*line,sinf(theta)*breadth*roll(.791f,1.104f))*radius;
    }
    piece[6]=V(roll(-.41f,.36f),line,roll(-.214f,.281f))*radius;
    piece[7]=V(roll(-.37f,.37f),-line*roll(.61f,1.124f),roll(-.11f,.43f))*radius;
    V speed=V(roll(-38,41),roll(-57,53),roll(-43,51))*(g.contacts?.72f:1.f);
    V pitch=V(roll(-pi,pi),roll(-pi,pi),roll(-pi,pi))+speed*(g.life*Current::dt);
    float tone=roll(),carve=roll(),grain=roll(.49f,1.245f);
    V tint=tone<.093f?V(.437,.142,.071):tone<.347f?V(.431,.364,.283):
        tone<.717f?V(.021,.019,.017):V(.146,.123,.096);
    tint*=grain;
    int slices=std::clamp(3+int(travel*.735f),4,12);
    auto raster=[&](V a,V b,V c,V colour,float weight){
        int xl=max(x0,int(ceilf(min({a.x,b.x,c.x}))));
        int xh=min(x1,int(max({a.x,b.x,c.x})));
        int yl=max(y0,int(ceilf(min({a.y,b.y,c.y}))));
        int yh=min(y1,int(max({a.y,b.y,c.y})));
        V d=b-a,e=c-a;
        float det=d.x*e.y-d.y*e.x;
        if(abs(det)<.000051f||xh<xl||yh<yl)return;
        float div=1.f/det;
        float edge=.011f*min(1.f,6.f*abs(div));
        for(int y=yl;y<=yh;y++){
            float v=y-a.y;
            int n=(y-y0)*w-x0;
            for(int x=xl;x<=xh;x++){
                float u=x-a.x;
                float j=(u*e.y-v*e.x)*div,k=(d.x*v-d.y*u)*div;
                if(j< -edge||k< -edge||j+k>1+edge)continue;
                float z=a.z+d.z*j+e.z*k;
                if(view.z[x+y*view.w]>z)continue;
                float plane=.81f+.16f*j+.131f*k;
                Dose& sample=chipPixels[n+x];
                sample.weight+=weight;
                sample.light+=colour*(weight*plane);
            }
        }
    };
    V day=norm(V(.806f,.441f,-.5f));
    V warm=norm(cloud.source-p);
    for(int i=0;i<slices;i++){
        float u=(i+.5f)/slices,time=duration*extent*(u-.5f);
        V q=p+g.v*time;
        V spin=pitch+speed*time;
        T basis=rz(spin.z)*rx(spin.x)*ry(spin.y);
        V facet[8],film[8];
        for(int j=0;j<8;j++){
            facet[j]=basis.vec(piece[j]);
            V pt=q+facet[j];
            film[j]=eye.project(mix(opening.view(pt),closing.view(pt),u));
        }
        float weight=(1.214f-2.57f*sq(u-.5f))/slices;
        for(int f=0;f<12;f++){
            int a=f%6,b=(a+1)%6,c=f<6?6:7;
            V n=norm(cross(facet[b]-facet[a],facet[c]-facet[a]));
            if(dot(n,facet[c])<0)n=-n;
            if(dot(n,eye.eye-q)<0)continue;
            V colour=tint*light;
            float warmMix=sat((light.x-light.z)/max(.01f,light.x));
            float diff=lerp(sat(dot(n,day)),sat(dot(n,warm)),warmMix);
            float sharp=.732f+.674f*sample(g.key+f+328u);
            colour*=sharp*(.218f+1.678f*diff);
            if(f==int(carve*12)&&tone<.41f)colour+=V(.214,.171,.108)*light*diff;
            raster(film[a],film[b],film[c],colour,weight);
        }
    }
    int kernel=std::clamp(int(.91f*blur+.52f),1,4);
    float filter=std::min(.189f,.069f+.073f*blur);
    for(int y=0,n=0;y<h;y++)for(int x=0;x<w;x++,n++){
        auto spot=chipPixels[n];
        if(x>=kernel&&x+kernel<w&&y>=kernel&&y+kernel<h){
            spot.light*=1-4*filter;spot.weight*=1-4*filter;
            for(int dx:{-kernel,kernel,-kernel*w,kernel*w}){
                spot.light+=chipPixels[n+dx].light*filter;
                spot.weight+=chipPixels[n+dx].weight*filter;
            }
        }
        if(spot.weight<=.0001f)continue;
        auto& pixel=view.l[(y+y0)*view.w+x+x0];
        pixel=mix(pixel,spot.light/spot.weight,sat(spot.weight*opacity*solid));
    }
    return solid;
}
