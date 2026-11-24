#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)
#include "SoundManager.h"

// FUNCTION: 0x005B60F0
void* SoundManager::GetOutputHandle()
{
    if (renderer != 0) {
        return renderer->GetOutputHandle();
    }
    return 0;
}
