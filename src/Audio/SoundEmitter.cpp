#include "SoundEmitter.h"
#include "SoundEventInstance.h"
#include "ECBase/ECDynArray.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "ECBase/ECString.h"
#include "SoundManager.h"

extern "C" void __cdecl _invalid_parameter_noinfo();


// From src/Audio/0x005B76B0_SoundEmitter_SetReverbPresetName.cpp
// FUNCTION: 0x005B76B0
void SoundEmitter::SetReverbPresetName(const ECBase::ECString& name)
{
    unsigned count = instances.size();
    for(unsigned i=0; i<count; ++i) (*instances.GetOrDefault(i))->SetReverbPresetName(name);
    reverbPreset = name;
}

// From src/Audio/0x005B9490_SoundEmitter_SoundEmitter.cpp
// FUNCTION: 0x005B9490
SoundEmitter::~SoundEmitter()
{
    instances.Clear(true);
    if (registered != 0) {
        SoundEmitter* self = this;
        SoundManager* mgr = SoundManager::Get();
        mgr->emitters.RemoveValue(self);
    }
}

// From src/Audio/0x005B9520_SoundEmitter_AttachInstance.cpp
// FUNCTION: 0x005B9520
void SoundEmitter::AttachInstance(SoundEventInstance* instance)
{
    if (instance != 0) {
        SoundEventInstance* inst = instance;
        if (instances.IndexOf(instance) == -1) {
            instances.push_back(instance);
        }
        inst->Set3DPosition(&position);
        inst->Set3DOrientation(&direction);
        inst->Set3DVelocity(&velocity);
        SoundManager* mgr = SoundManager::Get();
        if (mgr != 0 && registered == 0) {
            // the exe reuses the argument's slot for this emitter's address
            SoundEmitter*& self = reinterpret_cast<SoundEmitter*&>(instance);
            self = this;
            ECBase::ECDynArray<SoundEmitter*>* emitters = &SoundManager::Get()->emitters;
            if (emitters->IndexOf(self) == -1) {
                emitters->push_back(self);
            }
            registered = 1;
        }
    }
}
