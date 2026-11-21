#pragma once

namespace Math {
class Matrix4x4f;
class Matrix4x4fArray {
public:
    Matrix4x4fArray(unsigned int count);
    void Clear();
    void Resize(unsigned int count);
    Matrix4x4f* data;
    unsigned int count;  // +0x4 own, 4 files
};
}

