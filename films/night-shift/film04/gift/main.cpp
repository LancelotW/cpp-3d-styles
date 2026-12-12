#include "stage.h"
#include <charconv>

int main(int argc,char** argv) {
    if(argc!=7){
        fprintf(stderr,"Usage: ./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");
        return 2;
    }
    int j=0;
    while(j<7&&gift::cuts[j].name!=std::string_view(argv[1]))++j;
    if(j==7)return 2;
    int fields[5]{};
    for(int i=0;i<5;i++){
        std::string_view s(argv[i+2]);
        auto end=s.data()+s.size();
        auto field=std::from_chars(s.data(),end,fields[i]);
        if(field.ec!=std::errc()||field.ptr!=end)return 2;
    }
    auto [w,h,n,first,count]=fields;
    if(w<8||h<4||n!=gift::cuts[j].count||first<0||count<0||count>n||first>n-count)return 2;
    for(int i=first;i<first+count;i++)
        gift::record(gift::Shot(j,float(i)),w,h);
    return 0;
}
