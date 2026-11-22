#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)

class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    void SetReverbPresets(void* names);
};

// FUNCTION: 0x005B6B80
void SoundManager::SetReverbPresets(void* names)
{
    if (renderer) {
        renderer->SetReverbPresets(names);
    }
}
