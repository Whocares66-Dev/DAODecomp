#include <windows.h>
#include "ECBase/ECString.h"

namespace std {


template<class T> class vector {
public:
    vector(unsigned int count);
    void resize(unsigned int count);
    int unk0;
    T* first;
    T* last;
    int unkC;
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* GetOrDefault(unsigned int index);
    int unk0;
    T* begin;
    T* end;
};
}

class ScriptBackend {
public:
    int pad0[0x48 / 4];
    std::vector<ECBase::ECString>* events;
    void ForScript_SetEventResource(unsigned int index, ECBase::ECString* value);
};

// FUNCTION: 0x0069CF90
void ScriptBackend::ForScript_SetEventResource(unsigned int index, ECBase::ECString* value)
{
    if (events == 0) {
        events = new std::vector<ECBase::ECString>(0);
    }
    std::vector<ECBase::ECString>* vec = events;
    if (vec != 0) {
        unsigned int count = vec->first == 0 ? 0 : (unsigned int)(((int)vec->last - (int)vec->first) / 0x1c);
        if (index >= count) {
            vec->resize(index + 1);
        }
        ECBase::ECString* s = reinterpret_cast<ECBase::ECDynArray<ECBase::ECString>*>(events)->GetOrDefault(index);
        *s = *value;
    }
}
