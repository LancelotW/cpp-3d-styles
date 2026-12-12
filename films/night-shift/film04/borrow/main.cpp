#include "picture.h"

int main(int argc,char**argv){
    if(argc!=7){fprintf(stderr,"Usage: ./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
    string name=argv[1];int w=atoi(argv[2]),h=atoi(argv[3]),n=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
    if(w<8||h<4||n<1||first<0||count<0||first+count>n)return 2;
    int i=3;while(i<8&&coast::takes[i].name!=name)i++;
    if(i==8)return 2;
    for(int k=0;k<count;k++)tenants::picture({i,float(first+k)},w,h);
    return 0;
}
