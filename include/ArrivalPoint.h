#pragma once

#pragma push_macro("std")
#undef std
#pragma push_macro("wstring")
#undef wstring
#pragma push_macro("ResRef")
#undef ResRef
#include "ResRef.h"
// CSAreaList callers may still use this spelling after ResRef.h was included.
typedef ResRef AreaListResRef;
#include <xmmintrin.h>
// Keep existing VC8 string declarations when a caller has already included them.
// Otherwise declare the executable's out-of-line operations on the native type.
#ifndef _STRING_
#include "VC8StringOperations.h"
#endif
namespace Math {
struct Vector4f {
    union { struct { float x, y, z, w; }; __m128 value; };
    __forceinline Vector4f& operator=(const Vector4f& other) {
        value = other.value;
        return *this;
    }
};
}
// Loading records embed the 0xa0-byte arrival point at +0x30.
#pragma pack(push,4)
class ArrivalPoint
{
public:
    ResRef areaResRef;
    std::wstring areaTag;
    std::wstring waypointTag;
    int flags7C;
    Math::Vector4f position;
    Math::Vector4f facing;
    ~ArrivalPoint();
    ArrivalPoint();
    void* operator=(void* src);
    ArrivalPoint(const ArrivalPoint& src);
};
#pragma pack(pop)
#pragma pop_macro("ResRef")
#pragma pop_macro("wstring")
#pragma pop_macro("std")
