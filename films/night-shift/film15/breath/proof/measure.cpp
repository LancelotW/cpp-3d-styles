#include "../passengers.h"
#include <cassert>
// This check samples only the moving surfaces and their landmarks.
// It does not expose the film or write pixels.
int main(){
    using namespace vigil;
    float largest=0,small=1e6f,stop=-1,highest=0;
    int bad=0,last=0;
    V prev;
    std::printf("frame,time,aperture_mm,centre_x,centre_y,gaze_x,gaze_y,effort,shift_px,focus_mm\n");
    for(int frame=0;frame<240;frame++){
        float t=frame/24.f;
        State state(t);
        Exposure shot(t,1824,1200);
        auto& c=shot.cam;
        Along a(0);
        Motion top(a,state,1),low(a,state,-1);
        float aperture=top.edge+low.edge;
        V point=V(state.lookX,state.lookY,glass(state.lookX,state.lookY,state));
        V center=c.project(V(0,0,glass(0,0,state)));
        V q=c.project(point);
        float motion=frame?len(V(q.x-prev.x,q.y-prev.y,0)):0;prev=q;
        largest=max(largest,motion);
        small=min(small,aperture);
        highest=max(highest,aperture);
        if(aperture>.021f)last=frame;
        if(t>7.962f&&aperture>.001f)bad++;
        if(!std::isfinite(center.x)||!std::isfinite(center.y)||q.z<=10)bad++;
        float worst=0;
        for(int i=-1280;i<=1280;i++){
            float u=i*.0625f;
            Along aa(u);
            Motion up(aa,state,1),down(aa,state,-1);
            Fold here(aa,0.f,1),there(aa,0.f,-1);
            V tu=here.point(aa,up,state),tl=there.point(aa,down,state);
            float dist=tu.y-tl.y;
            if(dist<-.0001f)bad++;
            // No part of the aperture can move beyond the corneal backing.
            if(abs(tu.x)>=52.f||abs(tl.x)>=52.f)worst=max(worst,len(tu-tl));
            if(abs(tu.x)>=52.f&&len(tu-tl)>.0001f)bad++;
            if(abs(tl.x)>=52.f&&len(tu-tl)>.0001f)bad++;
            if(aperture<.0001f&&len(tu-tl)>.00014f)bad++;
        }
        stop=max(stop,worst);
        std::printf("%d,%.5f,%.4f,%.6f,%.6f,%.3f,%.3f,%.4f,%.4f,%.4f\n",
             frame,t,aperture,center.x/1824,center.y/1200,q.x,q.y,state.effort,motion,c.focus);
    }
    std::fprintf(stderr,"240 poses | aperture %.4f to %.4f mm | last aperture > 0.021mm at %d | maximum shift of gaze %.3f px/frame | outer seam mismatch %.6f mm | outside bounds %d\n",small,highest,last,largest,stop,bad);
    return bad?1:0;
}
