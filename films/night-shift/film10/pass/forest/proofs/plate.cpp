#define PASS_LIBRARY
#include "../../render.cpp"
int main(int argc,char** argv){
    int width=argc>1?atoi(argv[1]):768;
    float values[]={.108f,.69f,.64f,.408f,.57f,.14f,.113f,.73f,.57f,.72f,.84f,.68f,.36f,.53f,.84f,.23f,.74f,.94f};
    for(int i=0;i<18;i++){
        auto q=director::cuts[i];int n=int((q.end-q.at)*24);
        int frame=int(.5f+(n-1)*values[i]);
        photography::frame(i,width,width*5/12,n,frame);
    }
}
