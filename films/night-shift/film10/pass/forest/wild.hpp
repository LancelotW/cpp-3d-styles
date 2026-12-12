#pragma once
namespace forest::wild {
// Individual croziers, paired tapering pinnae and a small paler growing tip.
// Each arc has its own axis and is heavy with rain.
inline void fern(Scene&s,V base,float size,int seed){
    if(!s.visible(base+UP*(size*.27f),1.15f*size))return;
    Random q(seed);
    float turn=q(0,TAU);
    V green=mix(rgb(0x29482d),rgb(0x698348),q())*q(.54f,1.24f);
    int fans=5+q.index(4);
    for(int j=0;j<fans;j++){
        V r=radial(turn+j*2.39996f);
        float l=size*q(.58f,1.14f),h=l*q(.41f,.99f);
        V right=norm(cross(r,UP)+UP*q(-.41f,.41f));
        float slope=q(.16f,.94f);
        auto tip=[&](float t){
            return base+r*(t*t*l*.78f)+UP*(h*(1.91f*t*(1-t)+slope*t));
        };
        Mat body=cryptomeria(green*q(.66f,1.39f)),leaf=body;
        V p=base;
        int steps=8+q.index(5);
        for(int k=1;k<=steps;k++){
            float t=float(k)/steps;
            V stem=tip(t);
            V mid=right*std::max(.0018f,l*(.007f-.0046f*t));
            s.quad(p-mid,p+mid,stem+mid,stem-mid,body);
            if(k>1&&k<steps)for(int side:{-1,1}){
                float width=l*(.037f+.108f*sinf(t*PI))*q(.71f,1.14f);
                V edge=mix(p,stem,.44f)+right*(width*side)+r*(.36f*width)+UP*q(-.031f,.019f);
                V apex=mix(edge,stem,.18f)+UP*.011f;
                leaf.base=body.base*(.52f+.77f*t)*q(.74f,1.25f);
                leaf.rough=.36f;
                s.tri(p,edge,apex,leaf);
                s.tri(p,apex,mix(p,stem,.77f),leaf);
            }
            p=stem;
        }
    }
}
inline void rush(Scene&s,V base,float size,int seed){
    if(!s.visible(base+UP*(size*.5f),size*.84f))return;
    Random q(seed);
    V tint=mix(rgb(0x315235),rgb(0x88834b),q())*q(.47f,1.07f);
    float phase=q(0,TAU);
    for(int k=0;k<13;k++){
        V d=radial(phase+k*2.39996f),across=cross(d,UP);
        float wide=q(.006f,.022f)*(.35f+size);
        float len=size*q(.37f,1.14f),bend=len*q(.17f,.83f);
        V p=base+d*q(.003f,.057f);
        V h=UP*len;
        V a=p+h*.58f+d*(bend*.116f),b=p+h*(1-bend*.27f)+d*bend;
        Mat leaf=cryptomeria(tint*q(.56f,1.46f));
        if(k%9==0)leaf.base=mix(leaf.base,rgb(0xac7c3d),.51f);
        s.quad(p-across*wide*.53f,p+across*wide*.53f,a+across*wide,a-across*wide,leaf);
        s.tri(a-across*wide,a+across*wide,b,leaf);
    }
}
inline void culvert(Scene&s){
    // The aperture itself is cut into the six-to-eight metre wall panel.
    // The travellers on the far side are free to pass through the bore.
    constexpr float centre=7.12f,ground=.127f,half=.58f;
    V o(-5.384f,ground,centre);
    if(!s.visible(o,2.74f))return;
    V X(1,0,0),U=UP,Z(0,0,1);
    auto at=[&](float side,float high,float depth=0){return o+Z*side+U*high-X*depth;};
    const Mat rim=mineral(rgb(0x737369),DECK,.56f);
    const Mat lip=mineral(rgb(0x878273),DECK,.47f);
    const Mat dark=Mat(rgb(0x191c19),.81f,.02f,.034f);
    const Mat iron=painted(rgb(0x48453c),FERRO,.51f,.26f,.21f);
    for(int j=0;j<6;j++){
        float a=j*.289f,b=(j+1)*.289f;
        float shade=.64f*expf(-j*1.14f);
        Mat lining=Mat(rgb(0x62655f)*shade,.79f,0,.034f);
        Mat wet=Mat(rgb(0x45433b)*(.13f+shade),.48f,.01f,.17f);
        s.quad(at(-half,0,a),at(half,0,a),at(half,0,b),at(-half,0,b),wet);
        s.quad(at(-half,.67f,a),at(half,.67f,a),at(half,.67f,b),at(-half,.67f,b),dark);
        for(float side:{-half,half})
            s.quad(at(side,0,a),at(side,0,b),at(side,.67f,b),at(side,.67f,a),lining);
    }
    s.quad(at(-half,0,1.73f),at(half,0,1.73f),at(half,.67f,1.73f),at(-half,.67f,1.73f),dark);
    // Projecting reinforced concrete lintel with a drip edge. Two corner
    // eyelets and old anchors survive where a removable grate once sat.
    s.box(at(0,.754f,.114f),X*.183f,U*.084f,Z*.812f,rim);
    s.box(at(0,.858f,.11f),X*.227f,U*.022f,Z*.843f,lip);
    s.box(at(0,.678f,-.075f),X*.017f,U*.018f,Z*.761f,iron);
    for(int d:{-1,1}){
        s.box(at(d*.671f,.334f,.083f),X*.149f,U*.337f,Z*.091f,rim);
        s.box(at(d*.711f,.043f,.042f),X*.176f,U*.046f,Z*.137f,rim);
        for(float h:{.168f,.561f}){
            V p=at(.682f*d,h,-.073f);
            s.box(p,X*.011f,U*.048f,Z*.037f,iron);
            s.line(p,p+X*.032f,.016f,iron,7);
        }
        for(int j=0;j<5;j++){
            float x=j*.087f+.13f;
            V p=at(d*(.84f+.091f*j),-.043f,-x);
            rush(s,p,.21f+.21f*hash(j,d,174),j+5661*d);
        }
        fern(s,at(.837f*d,-.041f,-.21f),.38f,d*771);
    }
    for(int j=0;j<16;j++){
        Random q(j+1861);
        float z=6.4f+.083f*j+q(-.058f,.058f);
        V p(q(-5.57f,-5.42f),1.f,z);
        float size=q(.051f,.193f)*(.58f+.52f*sinf((j+.53f)*.62f));
        if(j%5==0)rush(s,p,q(.08f,.174f),j+5112);
        if(size>.046f)thicket(s,p,size,q(.054f,.164f),j+1883,5+j%2);
    }
}
} // namespace forest::wild
