#pragma once
// Included after the neutral atlas definition, within namespace cetus.
// Areas of early loss, persistent mantle and old impressions live in atlas
// coordinates. No animation noise is evaluated in screen or world space.

inline float supportHeight(const Breadth&b){
    return .49f*b.top*(1.f-ss(.28f,4.5f,b.x));
}
inline float backDrop(float x,float loss){
    return (.19f+.263f*ss(-2.19f,-2.81f,x))*ss(.55f,1.f,loss);
}
inline float costalPhase(float x,float a){
    // The ribs sweep back along the flank. Solve the quadratic spacing
    // of the 14 vertebral attachments, following the change of station
    // down a rib. The stretched hide bridges neighbouring ribs at first.
    float g=ss(.076f,2.579f,a);
    float offset=(.107f+.334f*sat((x+2.386f)*.361f))*g;
    float t=x+2.307f-offset;
    float j=(sqrtf(max(.005f,.126f*.126f+.02098f*t))-.126f)/.01049f;
    return TAU*j;
}
inline float wane(const Breadth&b,float a,int side,float loss,float&y,float&z){
    if(loss<.067f)return 1.f;
    float x=b.x;
    float ca=cosf(a),sa=sinf(a);
    float near=.5f-.5f*side*sa;
    float chest=ss(-2.96f,-2.064f,x)*ss(1.132f,.109f,x);
    float first=chest*ss(-1.596f,-1.073f,x)*ss(.138f,-.451f,x);
    float sidewall=ss(.374f,.998f,a)*ss(2.143f,1.542f,a);
    float patch=first*sidewall*near;
    float focus=pit((x+.876f)/.371f)*pit((a-1.297f)/.526f)*near;
    float face=ss(-2.01f,-3.197f,x);
    float stock=ss(.214f,1.726f,x);
    float tx=x+.214f*side*sa,ty=ca+.311f*side*sa;
    float broad=fb(1.84f*tx+.801f*ty,1.924f*ty-.11f*tx,3717);
    float fine=noise(10.244f*tx+1.35f*broad,11.631f*ty,6365);
    float tooth=noise(27.37f*tx+.61f*fine,24.811f*ty,1235);
    float crust=(broad-.5f)+.567f*(fine-.5f)+.292f*(tooth-.5f);
    float phase=costalPhase(x,a)+.54f*(broad-.5f)+.137f*sinf(7.f*a+1.2f*x);
    float rib=pit((fr(phase/TAU+.5f)-.5f)*5.18f);
    float band=chest*ss(.176f,.824f,a)*ss(2.61f,1.999f,a);
    float drag=ss(.103f,.38f,loss)*ss(.998f,.781f,loss);
    float delay=(.209f*face+.101f*stock)*ss(.04f,.341f,loss);
    float retention=chest*(.079f+.054f*pit((x+1.812f)/.597f)+
            .047f*pit((x-.267f)/.439f)+.044f*sinf(4.061f*x-.471f*a));
    retention*=ss(.525f,.929f,a)*ss(2.671f,1.848f,a);
    retention*=ss(.113f,.233f,loss)*ss(.719f,.476f,loss);
    delay+=retention*(1.f-.919f*focus);
    float stage=loss-delay+(.088f*crust-.018f*band*rib+.016f*patch)*drag;
    float thin=.016f*ss(.066f,.149f,loss)+.416f*ss(.094f,.595f,stage)+
               .429f*ss(.407f,.851f,stage)+.125f*ss(.701f,.991f,stage);
    thin+=.052f*(.31f*patch+.69f*focus)*ss(.127f,.288f,loss)*ss(.702f,.413f,loss);
    float sink=.32f*ss(.147f,.61f,stage)+.49f*ss(.411f,.811f,stage)+.153f*ss(.669f,.957f,stage);
    float centred=supportHeight(b);
    float strut=.034f*band*(rib-.311f)*ss(.121f,.322f,loss)*ss(.839f,.674f,loss);
    float sag=(.034f*(broad-.5f)+.023f*(fine-.5f)+.009f*(tooth-.5f))*drag;
    y=centred+(y-centred)*max(.021f,1-sink)-backDrop(x,loss)+(sag+strut)*ca;
    z=z*max(.018f,1-thin)+(sag+strut)*sa;
    // The film thins first over the port-side costal wall. More tissue
    // persists at the throat and along the contact with the bottom.
    float limit=.641f-.077f*chest-.063f*band-.142f*patch+
                .124f*face+.057f*stock+.082f*ss(1.911f,2.798f,a);
    limit+=.069f*band*rib+.053f*ss(1.21f,.127f,a)+.54f*retention;
    limit+=.029f*sinf(2.46f*x+1.36f*ca)*sinf(3.711f*ca+.046f*x);
    limit-=.293f*crust+.092f*(fine-.5f);
    limit=clip(limit,.269f,.967f);
    float margin=limit-loss;
    float bevel=expf(-sq(margin/.034f))*ss(.247f,.406f,loss);
    float curl=.014f*bevel*(.4f+fine);
    y+=curl*ca;
    z+=curl*sa;
    return margin;
}

inline float foilLimit(float t,float u,float face,int k,bool tail){
    float x=t*(tail?2.46f:4.31f);
    float v=u+.187f*face;
    float seed=k<0?61.f:317.f;
    float erosion=fb(3.021f*x,3.315f*v,int(seed));
    float scratch=noise(11.18f*x+erosion*2.13f,13.4f*v,int(seed)+72);
    float dust=noise(26.6f*x,30.9f*v,int(seed)+714);
    float field=.273f*(erosion-.5f)+.127f*(scratch-.5f)+.069f*(dust-.5f);
    float gate=(tail?.707f:.694f)-.097f*t+.092f*sinf(PI*u)
               +.093f*ss(.451f,.082f,t)+.073f*ss(.014f,.327f,-face);
    if(!tail){
        float root=ss(.37f,.016f,t);
        gate-=.166f*root+.038f*ss(.34f,.11f,t)*ss(-.376f,.195f,face);
        gate-=.053f*root*ss(.297f,.033f,u);
    }
    return clip(gate-field,.451f,.941f);
}
