// The reverse angle is shot with the stage camera. Keep the original
// stage driver available for the portion of VOLTE before its internal cut.
#define main originalStageCamera
#include "../stage/main.cpp"
#undef main
#include "loge.h"
#include "lantern.h"

int main(int argc,char **argv){
    if(argc!=7)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),total=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
    bool who=!strcmp(argv[1],"who"),far=!strcmp(argv[1],"volte"),solo=!strcmp(argv[1],"solo");
    if((!who&&!far&&!solo)||w<5||h<3||total<1||first<0||count<1||first+count>total)return 2;
    // If the split is before the turn, run the stage camera directly.
    if(far&&first+count<=66)return originalStageCamera(argc,argv);
    for(int i=0;i<512*512;i++)stage::noise[i]=stage::random(i,17);
    stage::mesh.reserve(far?1630000:712000);
    for(int n=first;n<first+count;n++){
        auto start=std::chrono::steady_clock::now();
        auto elapsed=[&](){return std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();};
        stage::mesh.clear();
        loge::Act act(n,far,solo);
        loge::Gloves instrument{};
        if(!far){
            loge::photography(act,w,h,total,n);
            loge::dressing(act);
            instrument=loge::perform(act);
        }else{
            stage::cam.set(stage::VOLTE,w,h,total,n);
            stage::layer=stage::HALL;stage::setBuild();
            if(stage::cam.house){
                loge::eraseMiniature();
                loge::upholstery(act);
                loge::perform(act);
            }
            stage::layer=stage::PLAYERS;orchestra::draw(stage::cam.t);
            stage::layer=stage::STAR;maestro::draw(stage::cam.t);
        }
        double build=elapsed();
        auto pixels=far?stage::render():loge::print(act,instrument);
        if(getenv("STAGE_TIME"))fprintf(stderr,"%s %d at %d x %d   %zu triangles  build %.3f image %.3f total %.3f\n",argv[1],n,w,h,stage::mesh.size(),build,elapsed()-build,elapsed());
        if(fwrite(pixels.data(),1,pixels.size(),stdout)!=pixels.size())return 3;
    }
    return 0;
}
