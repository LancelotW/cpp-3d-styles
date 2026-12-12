// Retain the complete accepted dub as an independent local C++ generator.
// Only include names and output sinks change; no audio file is read.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <cerrno>
#include <cstring>
#include <exception>
#include <stdexcept>
#include <cstdarg>
#include <utility>

std::vector<char> preservedFull(double seconds,const std::string&stem);

namespace accepted {
::std::vector<char> captured;
::std::string diagnostics,stem;
const char*getenv(const char*name){
    if(!::std::strcmp(name,"SCORE_STEM"))return stem.empty()?nullptr:stem.c_str();
    return ::std::getenv(name);
}
namespace std {
using namespace ::std;
const char*getenv(const char*name){return ::accepted::getenv(name);}
size_t fwrite(const void*data,size_t width,size_t count,FILE*){
    const char*first=static_cast<const char*>(data);
    captured.insert(captured.end(),first,first+width*count);return count;
}
int fflush(FILE*){return 0;}
int fprintf(FILE*,const char*format,...){
    char text[2048];va_list args;va_start(args,format);
    int n=::std::vsnprintf(text,sizeof(text),format,args);va_end(args);
    if(n>0)diagnostics.append(text,::std::min(size_t(n),sizeof(text)-1));return n;
}
}
std::vector<char> preservedFull(double seconds,const std::string&selected){
    return ::preservedFull(seconds,selected);
}
#define main acceptedEntry
#include "accepted_render.hpp"
#undef main
}

std::vector<char> acceptedFull(double seconds,const std::string&stem){
    char duration[64];std::snprintf(duration,sizeof(duration),"%.17g",seconds);
    char program[]="accepted-dub";char*args[]={program,duration,nullptr};
    accepted::captured.clear();accepted::diagnostics.clear();accepted::stem=stem;
    if(accepted::acceptedEntry(2,args))throw std::runtime_error("Accepted dub failed: "+accepted::diagnostics);
    return std::move(accepted::captured);
}
