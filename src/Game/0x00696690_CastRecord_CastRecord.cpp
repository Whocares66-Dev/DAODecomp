// Candidate for 0x00696690 CastRecord::CastRecord.
#include <xmmintrin.h>
#include <intrin.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

extern std::wstring g_emptyString;

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
    Vector4f() : x(0), y(0), z(0) {}
};
}

class CastRecord {
public:
    CastRecord();
    void Reset();

    int ability;              // +0x00
    unsigned int targetId;    // +0x04
    int result;               // +0x08
    int impactCounter;        // +0x0C
    Math::Vector4f location;  // +0x10
    std::wstring eventName;   // +0x20
    unsigned int itemId;      // +0x3C
    int targetHook;           // +0x40
};

// FUNCTION: 0x00696690
CastRecord::CastRecord()
{
    *(volatile int*)&ability = 0;
    *(volatile unsigned int*)&targetId = 0xffffffff;
    *(volatile int*)&result = (int)0x80000000;
    *(volatile int*)&impactCounter = 1;
    *(volatile float*)&location.x = 0.0f;
    *(volatile float*)&location.y = 0.0f;
    *(volatile float*)&location.z = 0.0f;
    eventName = g_emptyString;
    itemId = 0xffffffff;
    targetHook = 0;
}
