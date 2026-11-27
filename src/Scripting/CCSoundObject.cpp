#include "CCSoundObject.h"
#include "CCArea.h"
#include "SoundEventInstance.h"

// FUNCTION: 0x007C20F0
void CCSoundObject::Play()
{
    if (eventInstance != 0) {
        playingAsked = 1;
        CCArea* area = GetArea();
        if (area != 0) {
            area->GetReverbPresetAtPoint(reinterpret_cast<float*>(&position), &reverbPreset);
            eventInstance->SetReverbPresetName(reverbPreset);
        }
        eventInstance->Start(0, false);
    }
}
