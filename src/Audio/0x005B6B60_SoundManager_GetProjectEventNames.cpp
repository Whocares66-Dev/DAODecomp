#include "EclipsePrivate/CContentRenderer.h"

class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    bool GetProjectEventNames(void* a, void* b);
};

// FUNCTION: 0x005B6B60
bool SoundManager::GetProjectEventNames(void* a, void* b)
{
    if (renderer != 0) {
        // GetProjectEventNames is slot 16; its header signature is unresolved.
        typedef bool (__thiscall *GetNames)(EclipsePrivate::CContentRenderer*, void*, void*);
        return reinterpret_cast<GetNames>((*reinterpret_cast<void***>(renderer))[16])(renderer, a, b);
    }
    return false;
}
