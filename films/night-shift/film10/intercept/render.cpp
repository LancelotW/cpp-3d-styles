#include "negative.hpp"
int main(int argc,char** argv){
 if(argc>3&&std::string(argv[1])=="--tests"){
  int w=std::atoi(argv[2]),h=w*5/12;
  if(w<20||h<8)return 2;
  for(int j=3;j<argc;j+=2){
   std::string command=argv[j];auto split=command.find('@');choice::trial.parse(split==std::string::npos?nullptr:command.c_str()+split+1);
   int index=choice::indexOf(command.substr(0,split));if(index<0||j+1==argc)return 2;
   int sample=std::atoi(argv[j+1]),total=choice::count(index);
   if(sample<0||sample>=total)return 2;
   choice::record(index,w,h,sample,total);
   std::fflush(stdout);
  }
  return std::ferror(stdout)?1:0;
 }
 if(argc!=7){fprintf(stderr,"usage: ./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
 int i=choice::indexOf(argv[1]),w=std::atoi(argv[2]),h=std::atoi(argv[3]),n=std::atoi(argv[4]),at=std::atoi(argv[5]),count=std::atoi(argv[6]);
 if(i<0||w<8||h<8||n<1||at<0||count<1||at>n-count)return 2;
 for(int j=at;j<at+count;j++)choice::record(i,w,h,j,n);
 return std::ferror(stdout)?1:0;
}
