#include <intrin.h>
// Candidate for 0x00A2E830 ScriptArray::~ScriptArray.

namespace std {
class wstring;
}

struct ScriptArrayRef {
    void* elements;
    int* refCount;
    ~ScriptArrayRef() { if (--*refCount == 0) { operator delete(elements); delete refCount; } }
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    void DeleteAllAndClear(char free);
};
}

class ScriptArray {
public:
    int tag;
    ScriptArrayRef* ref;
    ~ScriptArray();
};

// FUNCTION: 0x00A2E830
ScriptArray::~ScriptArray()
{
    switch (tag) {
    case 0x40:
        if (ref) {
            delete ref; 
            return;
        }
        break;
    case 0x41:
        if (ref) {
            delete ref; _ReadBarrier(); _ReadWriteBarrier();
            return;
        }
        break;
    case 0x42:
        if (ref) {
            if (*ref->refCount == 1) {
                ((ECBase::ECDynArray<std::wstring*>*)ref->elements)->DeleteAllAndClear(0);
            }
            if (ref) {
                delete ref; _WriteBarrier();
                return;
            }
        }
        break;
    case 0x44:
        if (ref) {
            if (*ref->refCount == 1) {
                ((ECBase::ECDynArray<std::wstring*>*)ref->elements)->DeleteAllAndClear(0);
            }
            if (ref) {
                delete ref; _ReadBarrier(); _WriteBarrier();
                return;
            }
        }
        break;
    case 0x43:
        if (ref) {
            delete ref; _ReadWriteBarrier();
            return;
        }
        break;
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
        if (ref) {
            delete ref; _WriteBarrier(); _ReadBarrier();
        }
        break;
    }
}

