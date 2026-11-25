#include "SoundManager.h"
#include "CCArea.h"


// FUNCTION: 0x0067A080
void CCArea::ApplyReverbPreset(float fadeTime)
{
    SoundManager::Get()->SetReverbPreset(reverbPreset, 0.0f, fadeTime);
}
