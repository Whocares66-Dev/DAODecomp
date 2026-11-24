#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>

extern FMOD::System* g_fmodSystem;

namespace EclipsePrivate {
struct CContentRenderer_FMOD {
    void* GetOutputHandle();
};
}

// FUNCTION: 0x005BE630
void* EclipsePrivate::CContentRenderer_FMOD::GetOutputHandle()
{
    void* handle = 0;
    if (g_fmodSystem != 0) {
        g_fmodSystem->getOutputHandle(&handle);
    }
    return handle;
}
