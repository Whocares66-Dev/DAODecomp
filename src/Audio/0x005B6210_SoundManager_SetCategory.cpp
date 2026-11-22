#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)
class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    bool SetCategory(void* name, float* gain, float* volume, float* pitch);
};

// FUNCTION: 0x005B6210
bool SoundManager::SetCategory(void* name, float* gain, float* volume, float* pitch)
{
    if (renderer) {
        // SetCategory's header signature is still unknown; preserve its slot 12 ABI.
        typedef bool (__thiscall *SetCategoryFn)(EclipsePrivate::CContentRenderer*, void*, float*, float*, float*);
        return reinterpret_cast<SetCategoryFn>((*reinterpret_cast<void***>(renderer))[12])(renderer, name, gain, volume, pitch);
    }
    return false;
}
