#include "ECBase/ECDynArray.h"
#include "SoundEventInstance.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

class SoundEmitter { public:
    void StopAllInstances();
    int pad0[7]; unsigned char registered, dirty; short unk1E;
    ECBase::ECDynArray<SoundEventInstance*> instances;
};
// FUNCTION: 0x005B95C0
void SoundEmitter::StopAllInstances() {
    unsigned count = instances.size();
    for (unsigned i = 0; i < count; ++i) {
        SoundEventInstance* inst = (*instances.GetOrDefault(i));
        if (inst) inst->Stop(0);
    }
    dirty = 0;
}
