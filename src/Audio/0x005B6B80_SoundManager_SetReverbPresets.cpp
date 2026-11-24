#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)
#include "SoundManager.h"

// FUNCTION: 0x005B6B80
void SoundManager::SetReverbPresets(void* names)
{
    if (renderer) {
        renderer->SetReverbPresets(names);
    }
}
