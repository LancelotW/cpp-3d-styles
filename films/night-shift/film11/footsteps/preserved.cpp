// Compile the approved score in its original context. Only local include
// names and output sinks differ; no original sound file is opened at runtime.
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

namespace preserved {
::std::vector<char> captured;
::std::string diagnostics,stem;
const char*getenv(const char*name){
    if(!::std::strcmp(name,"SCORE_STEM"))return stem.empty()?nullptr:stem.c_str();
    return ::std::getenv(name);
}
// The original renderer qualifies these three C output functions with std::.
// This local namespace inherits the standard names and redirects only sinks.
namespace std {
using namespace ::std;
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
#define main originalEntry
#include "preserved_render.hpp"
#undef main
}
std::vector<char> preservedFull(double seconds,const std::string&stem){
    char duration[64];std::snprintf(duration,sizeof(duration),"%.17g",seconds);
    char program[]="original-print";char*args[]={program,duration,nullptr};
    preserved::captured.clear();preserved::diagnostics.clear();preserved::stem=stem;
    if(preserved::originalEntry(2,args))throw std::runtime_error("Preserved print failed: "+preserved::diagnostics);
    return std::move(preserved::captured);
}
