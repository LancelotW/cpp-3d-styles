// Film-side elevation of the old sash. The bottom of this pane is close to a
// workbench. A putty line, bent catch and corrosion sit just in front of focus.
inline float rectSdf(float x,float y,float a,float b){
    float X=abs(x)-a,Y=abs(y)-b;
    return hypotf(max(0.f,X),max(0.f,Y))+min(0.f,max(X,Y));
}
inline float drop(float x,float y,float a,float b,float dx,float dy){
    float t=sat(((x-a)*dx+(y-b)*dy)/(dx*dx+dy*dy));
    return hypotf(x-a-t*dx,y-b-t*dy);
}
void garage(RGB&im){
    Blur soft(im,W,H,2,2);
    for(int y=0,k=0;y<H;y++)for(int x=0;x<W;x++,k++){
        float a=(x+.5f)/W+.0117f*curT,b=(y+.5f)/W-.0031f*curT;
        float u=a+.022f*b,v=b-.0131f*a;
        float d=min(min(u-.054f,.988f-u),min(v+.033f,.465f-v));
        float hairline=noise(u*143.27f+1.437f,v*4.047f),stain=noise(u*18.183f,v*16.774f);
        float dewy=.75f*hairline+.25f*stain;
        if(d>.163f&&dewy<.803f){im[k]=im[k]*.982f+V(.002,.0024,.0028);continue;}
        float l=fb(23.27f*u,21.61f*v),f=fb(u*109.12f+.71f,v*91.33f),g=noise(u*591.18f,v*553.74f);
        float bay=ss(.128f,-.012f,d+.167f*(l-.5f)+.045f*(f-.5f)+.014f*(g-.5f));
        float crystal=ss(.068f,-.012f,d+.096f*(l-.5f)+.062f*(f-.5f)+.042f*(g-.5f));
        float drips=ss(.672f,.831f,noise(u*147.41f+f*.441f,v*3.94f)*.624f+f*.231f+g*.154f)*(.27f+.73f*bay);
        V c=mix(im[k],soft.at(x,y),sat(.36f*bay+.39f*crystal+drips*.41f));
        V fog=V(.163,.223,.273)*(.493f+.179f*l+.28f*f+.181f*g);
        c=mix(c,fog,sat(.013f+.089f*bay+.289f*crystal+.084f*drips));
        float frame=ss(.0112f,-.0146f,d);
        V jamb=mix(V(.003,.005,.006),V(.023,.022,.016),.177f+.37f*l);
        jamb+=V(.039,.029,.019)*gg((d+.004f)*119.f);
        c=mix(c,jamb,frame);
        // A tilted lever and escutcheon on the nearer right jamb.
        if(u>.843f&&v>.262f&&v<.469f){
            float plate=rectSdf(u-.994f,v-.361f,.039f,.068f);
            float bolt=hypotf(u-.96f,v-.362f)-.018f;
            float lever=drop(u,v,.965f,.359f,-.059f,.043f)-.009f;
            float handle=drop(u,v,.912f,.398f,-.024f,.0061f)-.0121f;
            float s=min(min(lever,plate),min(bolt,handle));
            float lit=gg((s+.003f)*194.f)*ss(.42f,.316f,v);
            V iron=V(.006,.008,.01)+V(.037,.047,.054)*lit;
            c=mix(c,iron,ss(.0093f,-.0063f,s));
        }
        // Broken rack and a squat lid on the sill, outside the plane of focus.
        if(v>.381f&&u<.243f){
            float r=rectSdf(u-.095f,v-.465f,.048f,.025f);
            float lid=rectSdf(u-.095f,v-.441f,.052f,.004f);
            float stud=drop(u,v,.102f,.439f,-.009f,-.013f)-.007f;
            float s=min(r,min(lid,stud));
            V iron=V(.011,.008,.006)+V(.046,.034,.024)*gg((v-.437f)*196.f);
            c=mix(c,iron,ss(.012f,-.012f,s));
        }
        im[k]=c;
    }
}
