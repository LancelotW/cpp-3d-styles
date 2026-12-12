#pragma once
namespace gift {
// Drag a sensor along the flutes when the otherwise flexible filament meets
// the lid. Distances here are expressed in real centimetres. The outside
// toe of the lip and the cap disc are slightly rounded for this test.
struct ContactGuide{
    const Animal& a;
    V o,f,tab;
    bool enabled;
    ContactGuide(const Animal& a):a(a),o(a.blue.p),f(a.blue.f()),tab(a.blue.r()*.122f+a.blue.u()*.993f),
        enabled(!a.cap&&a.s>66.8f&&a.s<80.f&&len2(a.c.p-o)<14.f){}
    V skim(V tip)const{
        if(!enabled)return tip;
        // A flexible tip settles on the plane of the sand even when its
        // free curve would pass beneath it. Slide the strand around the
        // heel of the knurl while holding that height above the grains.
        V world=a.world(tip);
        V d=world-o;float z=dot(d,f);
        if(z>-.641f||z<-1.072f)return tip;
        V reach=d-f*z;
        float len2r=len2(reach);
        if(len2r>1.576f||len2r<.514f)return tip;
        float r=sqrtf(len2r);
        V flat=reach-Y*reach.y;
        float side=len(flat);
        if(side<.419f)return tip;
        float force=ss(-1.046f,-.942f,z)*ss(-.667f,-.758f,z);
        float drift=1.246f-r;
        if(drift<.036f)drift=sq(max(0.f,drift+.036f))/.144f;
        return a.to(world+flat*(r*drift*force/(side*side)));
    }
    V divert(V base,V free,float sign,float gap)const{
        if(!enabled)return free;
        V p=a.world(free),q=p-o;float z=dot(q,f);
        if(z>gap+.095f||z<-.97f-gap-.095f)return free;
        V rad=q-f*z;float r=len(rad);
        float radius=1.228f;
        if(r>radius+gap+.269f)return free;
        V n=un(rad);
        // The split tab projects beyond the knurl on the seaward side.
        // Wrap gently around its two curled ends, never through the strip.
        float flap=ss(.873f,.991f,dot(n,tab))*ss(-.324f,-.122f,z);
        radius+=.153f*flap;
        float outside=r-radius,above=z-.01f,behind=-z-.976f;
        V p0=a.world(base);V old=p0-o;
        V d=p-p0;
        float dz=dot(old,f);
        float dx=len(old-f*dz)-radius;
        float prev=dx;
        if(dz-.01f>prev){prev=dz-.01f;n=f;}
        if(-dz-.976f>prev){prev=-dz-.976f;n=-f;}
        float dist=dot(q,n)-(dot(n,f)>.81f?.01f:dot(n,f)<-.81f?.976f:radius);
        float pad=ss(gap+.14f,gap-.005f,dist);
        float k=dot(d,n);
        if(!pad||k>=0)return free;
        float forward=max(-max(0.f,prev-gap),k*(1-.891f*pad));
        V tang=d-n*k;
        if(len2(tang)<.000002f)tang=perp(a.R*sign+a.U*.38f,n);
        V next=p0+n*forward+un(tang)*sqrtf(max(.0000001f,len2(d)-forward*forward));
        if(prev<gap)next+=n*(gap-prev);
        return a.to(next);
    }
};
// The two whips make contact at unequal distances along their shafts. The
// free distal pieces continue beyond the meeting point. Estimate the bow
// of each quadratic by integrating its arc, so it never knots or doubles.
struct Bow{
    V root{},seat{},bend{},through{},extra{};
    float tip=0;
    int part=0,total=0;
    Bow(const Animal&a,V root,V where,float length,int count,float weight):root(root),seat(where),total(count){
        if(weight<.001f||length<.001f)return;
        float reply=ss(touch+.136f,brush-.153f,a.s);
        float at=mix(a.small?.979f:.801f,a.small?.887f:.897f,reply);
        part=std::clamp(int(floorf((a.small?.92f:.84f)*count+.5f)),2,count-1);
        V chord=seat-root;float d=max(.001f,len(chord));
        float aim=min(.995f*length,max(at*length,d));
        if(d>aim*1.021f){seat=root+chord*(aim*1.021f/d);chord=seat-root;d=aim*1.021f;}
        tip=max(.0001f,length-aim);
        float p=0,r=length*.5f;
        for(int k=0;k<13;k++){
            float mid=(p+r)*.5f,f=4*mid;
            float l=.5f*(sqrtf(d*d+f*f)+d*d*asinhf(f/d)/f);
            if(l<aim)p=mid;else r=mid;
        }
        V axis=a.small?away*.792f-Y*(.364f-.437f*reply):-away*.811f+Y*(.546f-.471f*reply);
        axis+=across*(.167f*wiggle(a.s,5.08f));
        bend=perp(a.localDir(axis),un(chord))*(p+r)*.5f;
        through=un(chord-bend*4);
        extra=un(through+a.localDir((a.small?Y:-Y)*.432f+away*.283f));
    }
    V position(int i)const{
        if(i>part){
            float t=(i-part)/float(total-part);
            return seat+un(mix(through,extra,t*.58f))*(t*tip);
        }
        float q=float(i)/part;
        return mix(root,seat,q)+bend*(4.f*q*(1.f-q));
    }
};
}
