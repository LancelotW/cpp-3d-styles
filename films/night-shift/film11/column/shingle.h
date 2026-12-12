#pragma once
// A carried boat and feet passing between the arcades and the sand have
// depressed a fan of wet shingle. All positions stay on the shore.
namespace vico {
inline float cut(float x){
    float a=sat(1.f-x*x);return a*a;
}
inline float trail(float x,float z){
    float a=0;
    if(z<1.19f||z>10.37f||x< -57.4f||x>19.f)return 0;
    if(x< -31.4f){
        float p=x+39.f-.197f*z-.48f*sinf(z*.441f);
        float lower=.853f+1.941f*ss(1.1f,8.f,z);
        float mark=ss(1.37f,3.19f,z)*ss(9.04f,6.331f,z);
        p=abs(p)-lower*.52f;
        a-=cut(p*9.317f)*mark;
        a+=cut((abs(p)-.183f)*10.36f)*.51f*mark;
    }
    float d=z-4.388f-.717f*sinf(.146f*x+.1f)-.774f*cosf(.291f*x);
    if(abs(d)<.361f){
        int step=int(floorf(x/.621f+.5f));
        float off=(h(step,37)-.5f)*.17f;
        float side=step%2?-.113f:.106f;
        float run=x-step*.621f+off;
        float cross=d+side+(h(step,169)-.5f)*.049f;
        float heel=sq((run+.076f)*16.547f)+sq(cross*22.93f);
        float ball=sq((run-.077f)*13.19f)+sq((cross-.091f*run)*17.49f);
        float s=min(heel,ball);
        a+=(-ss(2.317f,.327f,s)+.46f*cut((s-2.186f)*.666f))*(.531f+.552f*h(step,73));
    }
    float shift=x+13.66f+.421f*z-.373f*sinf(z*.916f);
    if(abs(shift)<2.9f){
        float t=abs(shift)-1.213f;
        a+=(-cut(t*8.326f)+.43f*cut((abs(t)-.137f)*9.619f))*ss(1.f,3.71f,z)*ss(10.13f,8.81f,z);
    }
    return a;
}
inline void pebbles(Texel&t){
    float x=t.p.x,z=t.p.z;
    if(z>11.5f||z<-.6f||abs(x)>121.f)return;
    float wet=ss(.678f,.178f,t.p.y);
    float salt=fb(x*1.421f,z*2.013f,335);
    float line=.879f*sinf(.101f*x)+.73f*sinf(.038f*x+2.82f);
    float crest=noise(3.23f*x,1.33f*z,481);
    float arc=ss(.469f,.025f,abs(z-line-.437f*salt-.21f*crest-2.317f));
    float pack=ss(.379f,.83f,fb(x*.347f,z*.397f,843));
    float imprint=trail(x,z);
    float grit=noise(51.3f*x,42.3f*z,116);
    float grains=.439f*salt+.318f*crest+.241f*grit;
    float exposed=ss(.658f,.871f,grains)*(1.f-.47f*wet);
    float dry=.794f+.361f*salt+.24f*(grit-.5f)+.197f*pack;
    t.c*=dry*(1+.491f*imprint);
    t.c=mix(t.c,rgb(95,68,48),.487f*arc*pack);
    t.c+=V(.109f,.103f,.089f)*exposed;
    t.n+=V(crest-.5f,imprint*.119f,grit-.5f)*.239f;
    t.rough=.737f-.48f*wet-.121f*salt;
}
}
