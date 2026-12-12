// The complete 96-second score remains an independent local C++ generator.
// Its eight source/build files are copied unchanged under retained/.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <cerrno>
#include <limits>
#include <stdexcept>
#include <cstdarg>
#include <utility>

namespace retained {
std::vector<char> captured;
std::string diagnostics,selectedStem;
const char*getenv(const char*name){
    if(!::std::strcmp(name,"SCORE_STEM"))return selectedStem.empty()?nullptr:selectedStem.c_str();
    return ::std::getenv(name);
}
size_t captureWrite(const void*data,size_t width,size_t count,FILE*){
    const char*first=static_cast<const char*>(data);
    captured.insert(captured.end(),first,first+width*count);return count;
}
int captureFlush(FILE*){return 0;}
int captureDiagnostic(FILE*,const char*format,...){
    char text[2048];va_list args;va_start(args,format);
    int n=::std::vsnprintf(text,sizeof(text),format,args);va_end(args);
    if(n>0)diagnostics.append(text,::std::min(size_t(n),sizeof(text)-1));return n;
}
#define main originalEntry
#define fwrite captureWrite
#define fflush captureFlush
#define fprintf captureDiagnostic
#include "retained/render.cpp"
#undef fprintf
#undef fflush
#undef fwrite
#undef main
}

std::vector<char> originalFull(const std::string&stem){
    char program[]="original-bellinis",duration[]="96";char*args[]={program,duration,nullptr};
    retained::captured.clear();retained::diagnostics.clear();retained::selectedStem=stem;
    if(retained::originalEntry(2,args))throw std::runtime_error("Original score failed: "+retained::diagnostics);
    return std::move(retained::captured);
}
