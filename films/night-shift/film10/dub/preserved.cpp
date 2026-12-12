// The approved first fifty seconds are printed by the original translation
// unit, with only local include names and its output sink redirected. Keep
// its compiler context separate: otherwise harmless FMA changes in a revised
// performance can perturb its oscillator phase and spoil exact preservation.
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
#include <stdexcept>
#include <iterator>
#include <cstdarg>

namespace preserved {
std::vector<char> captured;
std::string diagnostics;
size_t captureWrite(const void*data,size_t width,size_t count,FILE*){
    const char*first=static_cast<const char*>(data);
    captured.insert(captured.end(),first,first+width*count);return count;
}
int captureFlush(FILE*){return 0;}
int captureDiagnostic(FILE*,const char*format,...){
    char text[2048];va_list args;va_start(args,format);
    int n=std::vsnprintf(text,sizeof(text),format,args);va_end(args);
    if(n>0)diagnostics.append(text,std::min(size_t(n),sizeof(text)-1));return n;
}
#define main originalEntry
#define fwrite captureWrite
#define fflush captureFlush
#define fprintf captureDiagnostic
#include "preserved_render.hpp"
#undef fprintf
#undef fflush
#undef fwrite
#undef main
}

std::vector<char> preservedOpening(double newDuration){
    char duration[64],length[64];
    std::snprintf(duration,sizeof(duration),"%.17g",newDuration/102.*98.);
    std::snprintf(length,sizeof(length),"%.17g",newDuration/102.*50.1);
    char program[]="original-print",start[]="0";
    char*args[]={program,duration,start,length,nullptr};
    preserved::captured.clear();
    preserved::diagnostics.clear();
    if(preserved::originalEntry(4,args))throw std::runtime_error("Could not render the preserved opening: "+preserved::diagnostics);
    return std::move(preserved::captured);
}
