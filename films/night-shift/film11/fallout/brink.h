// Methods of Stratum. Continue the measured discharge beyond the end of
// the support. The leading fringe breaks up under shear. Material which
// left the board earlier is in free flight as a lower, faster stratum.
void apron(const Pen&p)const{
    if(t<.67f)return;
    struct Span {V point{},tint{},normal{};float depth=0;};
    constexpr int rows=Current::lines-1;
    constexpr int pitch=2*Bed::W;
    vector<Span> fringe(pitch*rows);
    int bright=0;
    for(int age=0;age<rows;age++){
        const int mark=film.tick-age;
        auto&line=film.lip[mark%Current::lines];
        float dt=age*Current::dt,fall=490.35f*dt*dt;
        for(int i=12;i<pitch-15;i++){
            int j=i/2;
            // Longitudinal smoothing is proportional to the number of
            // contact neighbours touching the escaping column.
            float f=(i&1)*.5f;
            auto&left=line[j];auto&right=line[j+1];
            float depth=lerp(left.h,right.h,f);
            float x=Bed::ox+.5f*Bed::step*i;
            int m=(nz-3)*nx+i;
            V seam=skin[m].point;
            float lift=lerp(left.start,right.start,f);
            float vx=lerp(left.x,right.x,f);
            float vz=lerp(left.z,right.z,f);
            float edge=lerp(left.burst,right.burst,f);
            float noise1=h2(i,mark,771),noise2=noise(.573f*i,.439f*mark);
            float strain=smooth(.006f,.079f,dt);
            float empty=dt*(.857f+18.8f*noise1)*(.861f-.614f*noise2);
            float erupt=smooth(.21f,.66f,depth)*5.4f;
            float vy=erupt+2.32f*edge+1.27f*sinf(.32f*i+mark*.3f);
            float nudge=(.64f+.712f*strain)*(noise2-.5f);
            float fluting=(.247f+.594f*strain)*(noise1-.5f);
            V point{x+(vx*.779f+nudge*12.8f+fluting*8.23f)*dt,lift+dt*vy-fall+fluting+nudge,
                    Bed::oz+(Bed::D-2)*Bed::step+(vz*.873f+5.723f+fluting*19.4f)*dt};
            point.y=lerp(max(skin[m].base,seam.y),point.y,smooth(.0f,.0108f,dt));
            float keep=depth-.034f-empty*strain;
            if(keep>.174f)++bright;
            V tone=mix(V(.038,.034,.029),V(.163,.133,.108),sat(.61f*noise1+.69f*noise2-.156f));
            fringe[i+age*pitch]={point,tone,Y,keep};
        }
    }
    if(bright<8)return;
    for(int a=0;a<rows-1;a++){
        for(int i=13;i<pitch-16;i++){
            int k=i+a*pitch;
            V dx=fringe[k+1].point-fringe[k-1].point;
            V dz=fringe[k+pitch].point-fringe[a?k-pitch:k].point;
            V n=cross(dz,dx);
            if(dot(n,n)>.000001f)fringe[k].normal=norm(n);
        }
    }
    for(int j=1;j<rows-1;j++)for(int i=14;i<pitch-16;i++){
        int k=i+j*pitch;
        auto&a=fringe[k-pitch-1];auto&b=fringe[k-pitch];auto&c=fringe[k];auto&d=fringe[k-1];
        if((a.depth+b.depth+c.depth+d.depth)<.141f)continue;
        if(min({a.depth,b.depth,c.depth,d.depth})<-.299f)continue;
        if(max({a.point.y,b.point.y,c.point.y,d.point.y})< -7.f)continue;
        V col=(a.tint+b.tint+c.tint+d.tint)*.243f;
        M stone(col,.006f,.953f,ASH);
        p.smooth(a.point,d.point,c.point,b.point,a.normal,d.normal,c.normal,b.normal,stone);
    }
}
