#define BAY_AUDIT
#define BAY_NO_ENTRY
#include "main.cpp"
int main(){
    struct Check {int i,k;};
    const Check path[]={{0,0},{0,35},{0,64},{0,191},{1,0},{1,17},{1,89},{1,167},
        {2,0},{2,64},{2,117},{2,179},{2,239},{3,0},{3,63},{3,110},{3,191},
        {4,0},{4,37},{4,125},{4,164},{4,176},{4,185},{4,201},{4,215}};
    size_t n=0;
    for(auto [shot,frame]:path){
        fprintf(stderr,"%s %d  ",cuts[shot].name,frame);
        expose(shot,frame,481,260);
        fprintf(stderr,"ok\n");n++;
    }
    fprintf(stderr,"%zu integrated frames passed checks for valid geometry, HDR pixels and depth.\n",n);
}
