#include "SoundEventInstance.h"
#include "SoundManager.h"
#include "SoundEmitter.h"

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
