#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

extern "C" void __cdecl _invalid_parameter_noinfo();

struct SoundEventInstance;

class Core {
public:
    template<class T> void VectorRemoveValue(T value);
};

namespace std {
template<class T> struct vector {
    void* header;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned size() const {
        if (!first) return 0;
        return last - first;
    }

    __forceinline T& operator[](unsigned index) {
        if (index < size()) return first[index];
        _ReadWriteBarrier();
        return s_default;
    }

    __forceinline T& slot(unsigned index) {
        if (index < size()) {
            if (!(index < size())) _invalid_parameter_noinfo();
            return first[index];
        }
        return s_default;
    }

    __forceinline T get(unsigned index) {
        if (index < size()) {
            if (!(index < size())) _invalid_parameter_noinfo();
            return slot(index);
        }
        return 0;
    }
};
}

struct SoundEmitter {
    char pad0[0x20];
    std::vector<SoundEventInstance*> instances;
};

class SoundManager {
public:
    char pad0[0xA8];
    std::vector<SoundEventInstance*> liveInstances;
    char padB8[0xE4 - 0xB8];
    std::vector<SoundEmitter*> emitters;

    void UnregisterInstance(SoundEventInstance* instance);
};

// FUNCTION: 0x005B7AC0
void SoundManager::UnregisterInstance(SoundEventInstance* instance)
{
    reinterpret_cast<Core*>(&liveInstances)->VectorRemoveValue<void*>(&instance);

    unsigned emitterIndex = 0;
    unsigned emitterCount;
    if (!emitters.first) {
        static_cast<volatile unsigned&>(emitterCount) = 0;
    } else {
        static_cast<volatile unsigned&>(emitterCount) = emitters.last - emitters.first;
    }

    if (emitterCount > 0) {
        do {
            SoundEmitter* emitter = emitters[emitterIndex];
            _ReadWriteBarrier();
            std::vector<SoundEventInstance*>* instances = &emitter->instances;
            _ReadWriteBarrier();
            unsigned instanceCount = instances->size();
            unsigned instanceIndex = 0;
            if (instanceCount > 0) {
                do {
                    SoundEventInstance* item = instances->get(instanceIndex);
                    if (item == instance) {
                        void* value = item;
                        reinterpret_cast<Core*>(instances)->VectorRemoveValue<void*>(&value);
                    }
                    ++instanceIndex;
                } while (instanceIndex < instanceCount);
            }
            ++emitterIndex;
        } while (emitterIndex < emitterCount);
    }
}

