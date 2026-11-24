// Candidate for 0x005B64A0 SoundManager::SetListenerOrientation. Check: python tools/daocheck.py <this file>

#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)
#include "SoundManager.h"

// FUNCTION: 0x005B64A0
void SoundManager::SetListenerOrientation(const float* forward, const float* up)
{
    if (renderer) {
        renderer->SetListenerOrientation(forward, up);
    }
}
