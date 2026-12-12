#pragma once
// Motion projected separately for the island, the airframe, and foreground vehicles.
// At the exposure boundaries each point follows its own rigid body and the moving camera.
struct Exposure{
    const Action&mid;
    const Camera&cam;
    Action a,b;
    Camera before,after;
    float baseZ;
    Exposure(const Action&act,const Camera&cam,int n):mid(act),cam(cam),
        a(act.take,act.frame-.197f,n),b(act.take,act.frame+.197f,n),
        before(a.camera(cam.w,cam.h)),after(b.camera(cam.w,cam.h)){
        baseZ=dot(cam.f,act.ship.o-cam.p);
    }
    V velocity(V p,int k){
        V q,r;
        if(k==1){V l=mid.ship.to(p);q=a.ship.at(l);r=b.ship.at(l);}
        else if(k==2&&mid.take==ANSWER){V l=mid.van.to(p);q=a.van.at(l);r=b.van.at(l);}
        else{q=r=p;}
        V v=after.project(r)-before.project(q);v.z=0;return v;
    }
    void background(Frame&out){
        Pic src=out.color;
        int w=cam.w,h=cam.h;
        float bokeh=(float(w)/1920)*(mid.take==ANSWER?1.46f:mid.take==LAND?1.1f:mid.take==CIRCLE?.89f:.73f);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            float z=out.z(x,y);if(z<1.e-3f)z=12500.f;
            V p=cam.p+cam.ray(x+.5f,y+.5f)*z;
            V v=velocity(p,0);
            float m=max(abs(v.x),abs(v.y));if(m>75){v*=75.f/m;m=75;}
            float soft=bokeh*min(1.74f,abs(1-baseZ/z));
            if(m<.63f&&soft<.27f)continue;
            int count=std::clamp(int(m*.94f+soft*3.1f)+2,4,19);
            V c=0;float tot=0;
            for(int k=0;k<count;k++){
                float a=(k+.5f)/count-.5f;
                float w0=1-.66f*sq(a);
                float dx=soft*((k*43%13)/6.f-1),dy=soft*((k*29%11)/5.f-1);
                c+=src.sample(x+v.x*a+dx,y+v.y*a+dy)*w0;tot+=w0;
            }
            out.color(x,y)=c/tot;
        }
    }
    void over(Frame&out,Frame&obj,int layer){
        int w=cam.w,h=cam.h;
        int lo=w,hi=0,top=h,bottom=0;
        for(int y=0;y<h;y++)for(int x=0;x<w;x++)if(obj.coverage(x,y)>.0005f||luma(obj.color(x,y))>.001f){
            lo=min(lo,x);hi=max(hi,x);top=min(top,y);bottom=max(bottom,y);
        }
        int margin=layer==1?21:95;
        lo=max(0,lo-margin);hi=min(w-1,hi+margin);top=max(0,top-margin);bottom=min(h-1,bottom+margin);
        float nominal=layer==1?baseZ:(mid.take==ANSWER?dot(cam.f,mid.van.o-cam.p):abs((14.f-cam.p.x)/cam.f.x));
        for(int y=top;y<=bottom;y++)for(int x=lo;x<=hi;x++){
            float z=obj.z(x,y);if(z<.1f)z=nominal;
            if(z<.14f)continue;
            V p=cam.p+cam.ray(x+.5f,y+.5f)*z;
            V v=velocity(p,layer);
            float m=max(abs(v.x),abs(v.y));
            float limit=layer==1?37.f:w*.104f;
            if(m>limit){v*=limit/m;m=limit;}
            V c=0;float alpha=0;
            if(m<.564f){
                c=obj.color(x,y);alpha=obj.coverage(x,y);
            }else{
                int count=std::clamp(1+int(m*.869f),3,layer==1?12:25);
                float total=0,soft=(layer==2&&mid.take==LAND)?w/1272.f:0.f;
                for(int k=0;k<count;k++){
                    float t=(k+.5f)/count-.5f;
                    float w0=1-.93f*sq(t);
                    float i=x+v.x*t+soft*((k*43%13)/6.f-1),j=y+v.y*t+soft*((k*29%11)/5.f-1);
                    c+=obj.color.sample(i,j)*w0;
                    alpha+=obj.coverage.sample(i,j)*w0;total+=w0;
                }
                c=c/total;alpha/=total;
            }
            if((alpha<=.0001f&&peak(c)<.0001f)||(out.z(x,y)>.01f&&out.z(x,y)<z-.144f&&layer==2))continue;
            out.color(x,y)=out.color(x,y)*(1-alpha)+c;
            if(alpha>.416f)out.z(x,y)=z;
            if(layer==1)out.coverage(x,y)=alpha;
        }
    }
};
