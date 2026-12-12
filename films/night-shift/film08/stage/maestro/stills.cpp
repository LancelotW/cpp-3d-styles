// Rehearsal contact sheets. All panels are fresh C++ renders.
#define main stageRunner
#include "../main.cpp"
#undef main
int main(int argc,char**argv){
    using namespace stage;
    if(argc<4)return 2;
    int w=atoi(argv[1]),rows=(argc-4)/atoi(argv[2])+1,cols=atoi(argv[2]),h=w*3/5;
    int n[]={144,96,96,144,96,96,144,72};
    const char* IDs[]={"overture","ear","volte","decision","upbeat","brio","curtain","defeat"};
    std::vector<unsigned char> output(w*h*rows*cols*3,0);
    mesh.reserve(900000);
    for(int i=0;i<512*512;i++)noise[i]=random(i,17);
    for(int i=0;i<argc-3;i++){
        int shot=0,frame=0;char name[96]{};
        if(sscanf(argv[i+3],"%95[a-z]-%d",name,&frame)!=2)return 3;
        while(shot<8&&strcmp(name,IDs[shot]))shot++;
        if(shot==8||frame<0||frame>=n[shot])return 4;
        cam.set(Shot(shot),w,h,n[shot],frame);
        int ox=(i%cols)*w,oy=(i/cols)*h;
        mesh.clear();
        layer=HALL;setBuild();
        layer=PLAYERS;orchestra::draw(cam.t);
        layer=STAR;maestro::draw(cam.t);
        auto panel=render();
        for(int y=0;y<h;y++){
            std::memcpy(output.data()+3*((y+oy)*w*cols+ox),panel.data()+y*w*3,3*w);
        }
    }
    return fwrite(output.data(),1,output.size(),stdout)==output.size()?0:5;
}
