#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// Candidate for 0x007C2B20 CCSoundObjectPannable::CCSoundObjectPannable.
#include <xmmintrin.h>
#include "CCSoundObjectPannable.h"
// Isolate incompatible support declarations carried by the verified headers.
// Other matched SmartObject constructors inherit these two concrete methods.
// Turn the incorrect pure specifiers into static constants without changing layout.


__declspec(align(16)) struct Vec4f {
    Vec4f() : x(0.0f), y(0.0f), z(0.0f) {}
    float x, y, z, w;
};


// FUNCTION: 0x007C2B20
CCSoundObjectPannable::CCSoundObjectPannable(void* owner, int objectId)
    : CCSoundObject(objectId)
{
    owner4B8 = owner;
    unk4B4 = 1.0f;
    unk4B0 = 1.0f;
    Vec4f tmp;
    _mm_store_ps((float*)&vec4C0, _mm_load_ps((float*)&tmp));
    unk4D0 = 0.0f;
}

