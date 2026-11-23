#pragma once
#pragma push_macro("ResRef")
#undef ResRef
#include "ResRef.h"
// CSAreaList callers may still use this spelling after ResRef.h was included.
typedef ResRef AreaListResRef;
#include <xmmintrin.h>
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

namespace Math {
struct Vector4f { union { struct { float x, y, z, w; }; __m128 value; }; __forceinline Vector4f& operator=(const Vector4f& other) { value = other.value; return *this; } };
}
class ArrivalPoint : public CResRef {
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


