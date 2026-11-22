#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)

class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    bool GetSpeakerModeName(ECBase::ECString* name);
};

// FUNCTION: 0x005B60D0
bool SoundManager::GetSpeakerModeName(ECBase::ECString* name)
{
    if (renderer != 0) {
        return renderer->GetSpeakerModeName(name);
    }
    return false;
}
