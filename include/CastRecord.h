#pragma once
#include <xmmintrin.h>
#include "dao_vc8_intrin.h"
namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    wstring& operator=(const wchar_t* s);
};
}
namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
    Vector4f() : x(0), y(0), z(0) {}
};
}
class CastRecord {
public:
    void Reset();
    CastRecord();
    void* operator=(void* other);
    int ability;
    unsigned int targetId;
    int result;
    int impactCounter;
    Math::Vector4f location;
    std::wstring eventName;
    unsigned int itemId;
    int targetHook;
};
