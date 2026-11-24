#pragma once
// Math::Vector4f, as the exe has it (evidence: dev/2026-11-23-math-types.md).
// - 16 bytes, 16-aligned through its __m128: every instruction-backed Vector4f member in structs.csv sits on a 16-byte
//   offset (152 of 152), its users load it with movaps and align their frames (and esp,-16), and its implicit copy is
//   a movaps.
// - The default constructor is out of line and makes (0,0,0,1) (0x00462180; arrays reach it through the vector
//   constructor iterator, e.g. CCPlaceable::GetModelTopHeight 0x0074CC80).
// - The (x, y, z) constructor sets only x, y and z (Math::AABB::AABB 0x00451C10 zeroes only those of its members).
// - operator= is out of line: a memcpy behind a self check (0x00461FA0).
#include <xmmintrin.h>
#include <string.h>

namespace Math {

class Vector4f {
public:
    union {
        __m128 v;
        struct { float x, y, z, w; };
    };

    Vector4f();                                                            // 0x00462180
    explicit Vector4f(bool unitW);                                         // 0x004CC060
    __forceinline Vector4f(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
    __forceinline Vector4f(float x_, float y_, float z_, float w_) { x = x_; y = y_; z = z_; w = w_; }
    Vector4f& operator=(const Vector4f& other);                            // 0x00461FA0

    static float __cdecl Distance(const Vector4f& a, const Vector4f& b);  // 0x004519D0
    static float __cdecl Dot4(const Vector4f& a, const Vector4f& b);      // 0x004D4950
    static float __cdecl DistanceSquared(const Vector4f* a, const Vector4f* b);    // 0x0045B080
    static float __cdecl DistanceSquaredXY(const float* a, const float* b);        // 0x004EADF0
    static float __cdecl Distance2D(const Vector4f* a, const Vector4f* b);         // 0x0067A000
    static const Vector4f* __cdecl GetOrigin();                            // 0x00456320
    static const Vector4f* __cdecl Zero();                                 // 0x004CBFE0 (0x004D4E50 has the same name)
    static const Vector4f* __cdecl UnitW();                                // 0x004CC020 (0x00461FD0 has the same name)
    static const Vector4f* __cdecl UnitZW();                               // 0x0053DD30
    static float* __cdecl ScaledXYZ(float* out, const float* v, float s);  // 0x00462010
    static float* __cdecl NormalizedXYZ(float* out, const float* v);       // 0x00462060
    static Vector4f* __cdecl Cross(Vector4f* out, const Vector4f* a, const Vector4f* b);          // 0x004CB510
    static Vector4f* __cdecl AddHomogeneous(Vector4f* out, const Vector4f* a, const Vector4f* b); // 0x004D46C0
    static Vector4f* __cdecl SubHomogeneous(Vector4f* out, const Vector4f* a, const Vector4f* b); // 0x004D4750
    static Vector4f* __cdecl DivideXYZ(Vector4f* out, const Vector4f* v, float s);                // 0x004D4820
    static Vector4f* __cdecl Scaled_cdecl(Vector4f* out, float scalar, const Vector4f* v);        // 0x00810F10
    static Vector4f* __cdecl Copy(Vector4f* dst, const Vector4f* src);                            // 0x008377B0

    Vector4f* NormalizedW(const float* source);                            // 0x00452EF0
    Vector4f* NormalizeW();                                                // 0x004D4650
    void DivideInPlace(float s);                                           // 0x004D4210
    Vector4f* DivideByW();                                                 // 0x004D4E10
    Vector4f* SetFromVector3W(const float* xyz, float w);                  // 0x004D4E90
    void Saturate();                                                       // 0x0053DD70
    void Scaled(Vector4f* out, float s) const;                             // 0x0053DEC0
    Vector4f* AddHomogeneous(const Vector4f* other);                       // 0x00568D30
    Vector4f* DividedByScalar(Vector4f* out, float divisor) const;         // 0x00810ED0
    Vector4f* Add(Vector4f* result, const Vector4f* other) const;          // 0x00A38A20
};

}  // namespace Math
