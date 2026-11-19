// Candidate for 0x007E9A70 CCVisualEffect::SetOrientation. Check: python tools/daocheck.py <this file>
#include <xmmintrin.h>

class CCObject {
public:
    void SetOrientation(const void* orientation); // 0x00694CE0
};

class CCVisualEffect : public CCObject {
public:
    char pad0[0x130];
    __m128 quat; // +0x130
    char pad1[0x444 - 0x140];
    int phase; // +0x444
    void SetOrientation(const void* orientation);
};

// FUNCTION: 0x007E9A70
void CCVisualEffect::SetOrientation(const void* orientation)
{
    if (phase != 0) {
        CCObject::SetOrientation(orientation);
        return;
    }
    quat = *(const __m128*)orientation;
}
