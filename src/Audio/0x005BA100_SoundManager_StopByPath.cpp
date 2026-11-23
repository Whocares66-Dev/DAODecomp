#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
#pragma strict_gs_check(on)
extern "C" void __cdecl _invalid_parameter_noinfo();

class SoundEventInstance;

namespace std {
template<>
class vector<SoundEventInstance*, allocator<SoundEventInstance*> > {
public:
    typedef SoundEventInstance* T;
    int pad0;
    T* first;
    T* last;
    static T s_default;

    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }

    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }

    __forceinline T* GetOrDefault(unsigned int index) {
        if (first != 0) {
            if (index < size()) {
                return &ElementAt(index);
            }
        }
        return &s_default;
    }
};
}

class SoundEventInstance {
public:
    bool GetEventPath(std::wstring* outName);
    bool Stop(unsigned char immediate);
};

class SoundManager {
public:
    char pad0[0xA8];
    std::vector<SoundEventInstance*> liveInstances;

    void StopByPath(void* path);
};

#pragma inline_depth(0)
// FUNCTION: 0x005BA100
void SoundManager::StopByPath(void* path)
{
    unsigned int count = liveInstances.size();
    for (unsigned int i = 0; i < count; ++i) {
        std::wstring name;
        (*liveInstances.GetOrDefault(i))->GetEventPath(&name);
        if (((ECBase::ECString*)&name)->operator==(*(const ECBase::ECString*)path)) {
            (*liveInstances.GetOrDefault(i))->Stop(0);
        }
    }
}
