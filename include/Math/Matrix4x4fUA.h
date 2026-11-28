#pragma once
// Math::Matrix4x4fUA: the tree wind code's 4x4 matrix: 16 floats, 4-aligned,
// with an out-of-line constructor and a destructor. INFERRED name (it pairs
// with Matrix4x4f as VectorUA4f with Vector4f); the library files its members
// under Math::Matrix4x4f (dev/2026-11-23-math-types.md).
// - Its constructor 0x00A55F00 is not an identity: it stores m[10] = 1.1
// (0x00B38438). Its only callers are the wind
//   code: CSpeedTreeWind::WindInstance::Advance, Math::Matrix4x4fArray
//   (Matrix4x4fArray, Resize), RotateX/Y/Z and Multiply3x3.
// - 4-aligned: RotateX/Y/Z 0x00A56900/0x00A569B0/0x00A56A60 keep one in an
// unaligned frame.
// - It has a destructor: Matrix4x4fArray news its elements with a count cookie
// and frees them with
//   `eh vector destructor iterator` and the folded no-op Stub::NoOp.
// - Its copies are implicit (Matrix4x4fArray::Resize, WindInstance::Advance).
#include <string.h>

namespace Math
{

class Matrix4x4fUA
{
  public:
    __declspec(noinline) Matrix4x4fUA(); // 0x00A55F00
    __forceinline ~Matrix4x4fUA()
    {
    }

    void RotateAxis(float angleDegrees, float x, float y, float z); // 0x00A55F40
    Matrix4x4fUA Multiply3x3(const Matrix4x4fUA &right) const;      // 0x00A56050
    void RotateX(float degrees);                                    // 0x00A56900
    void RotateY(float degrees);                                    // 0x00A569B0
    void RotateZ(float degrees);                                    // 0x00A56A60

    struct Row
    {
        float x, y, z, w;
    };
    __forceinline float *Floats()
    {
        return m;
    }
    __forceinline const float *Floats() const
    {
        return m;
    }
    union {
        struct
        {
            Row row0, row1, row2, row3;
        };
        float v[16];
        float m[16];
    };
};

} // namespace Math
