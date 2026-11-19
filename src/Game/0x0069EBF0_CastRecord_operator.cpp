// Candidate for 0x0069EBF0 CastRecord::operator=.
#include <xmmintrin.h>

namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
};
}

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
};
}

class CastRecord {
public:
    void* operator=(void* other);

    int ability;              // +0x00
    unsigned int targetId;    // +0x04
    int result;               // +0x08
    int impactCounter;        // +0x0C
    Math::Vector4f location;  // +0x10
    std::wstring eventName;   // +0x20
    int unk24[6];             // +0x24 (rest of the 0x1C-byte wstring)
    unsigned int itemId;      // +0x3C
    int targetHook;           // +0x40
};

// FUNCTION: 0x0069EBF0
void* CastRecord::operator=(void* other)
{
    CastRecord* o = (CastRecord*)other;
    ability = o->ability;
    targetId = o->targetId;
    result = o->result;
    impactCounter = o->impactCounter;
    _mm_store_ps(&location.x, _mm_load_ps(&o->location.x));
    eventName = o->eventName;
    itemId = o->itemId;
    targetHook = o->targetHook;
    return this;
}
