#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)

class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    void* GetOutputHandle();
};

// FUNCTION: 0x005B60F0
void* SoundManager::GetOutputHandle()
{
    if (renderer != 0) {
        return renderer->GetOutputHandle();
    }
    return 0;
}
