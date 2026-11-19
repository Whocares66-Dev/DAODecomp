#include <windows.h>

namespace FMOD { struct System; }
extern void* g_fmodSystem;
namespace FMOD { int __stdcall System_getCPUUsage(void* sys, float* dsp, float* stream, float* update, float* total); }

namespace EclipsePrivate {
struct CContentRenderer_FMOD {
    bool GetCPUUsage(float* dsp, float* stream, float* update, float* total);
};
}

// FUNCTION: 0x005BE740
bool EclipsePrivate::CContentRenderer_FMOD::GetCPUUsage(float* dsp, float* stream, float* update, float* total)
{
    if (g_fmodSystem != 0) {
        if (FMOD::System_getCPUUsage(g_fmodSystem, dsp, stream, update, total) == 0) {
            return true;
        }
    }
    return false;
}
