#include "SoundEventInstance.h"
#include "EclipsePrivate/CContent.h"

// FUNCTION: 0x005B69A0
void SoundEventInstance::SetReverbPresetName(const ECBase::ECString& name)
{
    reverbPreset = name;
    if (content != 0)
        content->SetReverbPresetName(name);
}
