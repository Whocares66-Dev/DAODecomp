#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)
#include "SoundManager.h"

// FUNCTION: 0x005B60D0
bool SoundManager::GetSpeakerModeName(ECBase::ECString* name)
{
    if (renderer != 0) {
        return renderer->GetSpeakerModeName(name);
    }
    return false;
}
