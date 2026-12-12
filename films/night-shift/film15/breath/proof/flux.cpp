#include "../surface.h"
// Sample incoming light only along a narrow strip across the cornea. This
// also checks how fast the light changes between consecutive exposures.
int main(){
    using namespace vigil;
    std::printf("frame,iris_mean,iris_peak,rim_mean,rim_peak,outer_peak,iris_delta\n");
    float prior=0,maxpeak=0;
    int peakFrame=0;
    for(int k=0;k<240;k++){
        float t=k/24.f;State p(t);Exposure e(t,1824,1200);Caustics sea(e);
        float iris=0,imax=0,ring=0,rmax=0,outer=0;
        int count=0,n=0;
        for(int i=-80;i<=80;i+=2){
            Along a(i);Motion m(a,p,-1);
            for(float z:{-3.21f,-4.97f,-7.54f,-12.52f,-16.95f,-21.34f}){
                Fold f(a,z,-1);
                float q=sea.light(f.point(a,m,p));rmax=max(rmax,q);
                if(abs(i)<34){ring+=q;n++;}
            }
            for(int j=-60;j<=60;j+=2){
                if(abs(i)<23&&abs(j)<15){
                    float q=sea.light(V(i,j,glass(i,j,p)));
                    iris+=q;imax=max(imax,q);count++;
                }
                outer=max(outer,sea.light(V(i,j,30)));
            }
        }
        float avg=iris/count,mean=ring/n;
        std::printf("%d,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f\n",k,avg,imax,mean,rmax,outer,k?avg-prior:0);
        if(imax>maxpeak){maxpeak=imax;peakFrame=k;}
        prior=avg;
    }
    std::fprintf(stderr,"peak at %d = %.4f\n",peakFrame,maxpeak);
}
