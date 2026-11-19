#include <windows.h>

namespace FMOD { struct System; }
extern void* g_fmodSystem;
namespace FMOD { int __stdcall System_getOutputHandle(void* sys, void** handle); }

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
        FMOD::System_getOutputHandle(g_fmodSystem, &handle);
    }
    return handle;
}
