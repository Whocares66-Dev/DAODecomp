#pragma once
#pragma push_macro("ResRef")
#undef ResRef
#include "ResRef.h"
// CSAreaList callers may still use this spelling after ResRef.h was included.
typedef ResRef AreaListResRef;
#include <xmmintrin.h>
#ifndef DAO_LIST_SWAP_TYPES
namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wstring& other);
    wstring& operator=(const wstring& other);
    ~wstring();
};
}
class CResRef {
public:
    void CopyLowered(void* out, void* src);
};

#endif
namespace Math {
#ifdef DAO_LIST_SWAP_TYPES
struct Vector4f { float x, y, z, w; __forceinline Vector4f& operator=(const Vector4f& other) { *(__m128*)this = *(const __m128*)&other; return *this; } };
#else
struct Vector4f { union { struct { float x, y, z, w; }; __m128 value; }; __forceinline Vector4f& operator=(const Vector4f& other) { value = other.value; return *this; } };
#endif
}
class ArrivalPoint
#ifndef DAO_LIST_SWAP_TYPES
 : public CResRef
#endif
{
public:
    ResRef areaResRef;
#pragma pop_macro("ResRef")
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


