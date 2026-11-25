#include "SoundEventInstance.h"
#include "SoundEmitter.h"
#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
#pragma intrinsic(_ReadWriteBarrier)
#include "ECBase/ECString.h"
// FUNCTION: 0x005B76B0
void SoundEmitter::SetReverbPresetName(const ECBase::ECString& name)
{
    unsigned count = instances.size();
    for(unsigned i=0; i<count; ++i) (*instances.GetOrDefault(i))->SetReverbPresetName(name);
    reverbPreset = name;
}



