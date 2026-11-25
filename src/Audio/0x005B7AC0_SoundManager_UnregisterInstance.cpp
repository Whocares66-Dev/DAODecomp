#include "SoundEmitter.h"
#include "SoundManager.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

extern "C" void __cdecl _invalid_parameter_noinfo();

// the element by reference or the array's default, a compiler barrier before the default (inline in the exe)
template<class T> static __forceinline T& ElementOrDefault(ECBase::ECDynArray<T>& a, unsigned index)
{
    if (index < a.InlineSize()) return a.RawFirst()[index];
    _ReadWriteBarrier();
    return ECBase::ECDynArray<T>::s_default;
}

// the element, checked, or 0
template<class T> static __forceinline T CheckedElementOrZero(ECBase::ECDynArray<T>& a, unsigned index)
{
    if (index < a.InlineSize()) {
        if (!(index < a.InlineSize())) _invalid_parameter_noinfo();
        return a[index];
    }
    return 0;
}

// FUNCTION: 0x005B7AC0
void SoundManager::UnregisterInstance(SoundEventInstance* instance)
{
    liveInstances.RemoveValue(instance);

    unsigned emitterIndex = 0;
    unsigned emitterCount;
    if (!emitters.RawFirst()) {
        static_cast<volatile unsigned&>(emitterCount) = 0;
    } else {
        static_cast<volatile unsigned&>(emitterCount) = emitters.RawLast() - emitters.RawFirst();
    }

    if (emitterCount > 0) {
        do {
            SoundEmitter* emitter = ElementOrDefault(emitters, emitterIndex);
            _ReadWriteBarrier();
            ECBase::ECDynArray<SoundEventInstance*>* instances = &emitter->instances;
            _ReadWriteBarrier();
            unsigned instanceCount = instances->InlineSize();
            unsigned instanceIndex = 0;
            if (instanceCount > 0) {
                do {
                    SoundEventInstance* item = CheckedElementOrZero(*instances, instanceIndex);
                    if (item == instance) {
                        SoundEventInstance* value = item;
                        instances->RemoveValue(value);
                    }
                    ++instanceIndex;
                } while (instanceIndex < instanceCount);
            }
            ++emitterIndex;
        } while (emitterIndex < emitterCount);
    }
}
