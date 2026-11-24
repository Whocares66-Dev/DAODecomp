#include "Math/Vector4f.h"
#include <xmmintrin.h>

namespace ECBase {
template <class T>
struct ECDynArray {
    void Clear(int keep);
};
}

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template <class T>
struct vector {
    int pad[4];
    vector(unsigned int count = 0);
    ~vector();
    void _Tidy() throw();
};
template <>
struct vector<void*> {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}


class Core {
public:
    template <class T>
    void VectorRemoveValue(const T& value);
};

class SoundManager {
public:
    static void* Get();
    char pad[0xe4];
    Core core;
};

class SoundEmitter {
public:
    ~SoundEmitter();
    std::wstring reverbPreset;
    unsigned char registered;
    unsigned char dirty;
    std::vector<void*> instances;
    Math::Vector4f position;
    Math::Vector4f direction;
    Math::Vector4f velocity;
};

// FUNCTION: 0x005B9490
SoundEmitter::~SoundEmitter()
{
    ((ECBase::ECDynArray<unsigned int>*)&instances)->Clear(1);
    if (registered != 0) {
        SoundEmitter* self = this;
        SoundManager* mgr = (SoundManager*)SoundManager::Get();
        mgr->core.VectorRemoveValue(self);
    }
}
