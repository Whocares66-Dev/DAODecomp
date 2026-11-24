#pragma once
#include "Math/Matrix4x4fUA.h"

namespace ECBase {
template<class T> struct ECDynArray { T* data; unsigned count; static T s_default; T& At(unsigned i) { return i>=count?s_default:data[i]; } void Resize(unsigned); };
}

namespace Math {
class Matrix4x4fArray {
public:
    Matrix4x4fArray(unsigned int count);
    void Free() throw();
    ~Matrix4x4fArray();
    void Clear();
    void Resize(unsigned int count);
    Matrix4x4fUA& At(unsigned i) { return i >= count ? ECBase::ECDynArray<Matrix4x4fUA>::s_default : *reinterpret_cast<Matrix4x4fUA*>(reinterpret_cast<char*>(data) + i * 0x40); }
    Matrix4x4fUA* data;
    unsigned int count;  // +0x4 own, 4 files
};
}

