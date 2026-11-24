#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
class SoundEmitter { public: void StopAllInstances(); };
class SoundManager {
public:
    char pad0[0xe4];
    ECBase::ECDynArray<SoundEmitter*> emitters;
    void StopAllEmitters();
};
// FUNCTION: 0x005BA090
void SoundManager::StopAllEmitters() {
    unsigned count = emitters.size();
    for (unsigned i = 0; i < count; ++i) {
        SoundEmitter* e = *emitters.GetOrDefault(i);
        if (e) e->StopAllInstances();
    }
}
