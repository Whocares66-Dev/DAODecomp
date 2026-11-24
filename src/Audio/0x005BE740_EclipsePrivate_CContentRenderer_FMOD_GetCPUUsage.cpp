#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>

extern FMOD::System* g_fmodSystem;

namespace EclipsePrivate {
struct CContentRenderer_FMOD {
    bool GetCPUUsage(float* dsp, float* stream, float* update, float* total);
};
}

// FUNCTION: 0x005BE740
bool EclipsePrivate::CContentRenderer_FMOD::GetCPUUsage(float* dsp, float* stream, float* update, float* total)
{
    if (g_fmodSystem != 0) {
        if (g_fmodSystem->getCPUUsage(dsp, stream, update, total) == FMOD_OK) {
            return true;
        }
    }
    return false;
}
