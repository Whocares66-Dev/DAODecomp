#pragma once

namespace Math
{
class Vector4f;

class VectorUA4f
{
  public:
    VectorUA4f(const VectorUA4f &o);
    VectorUA4f(const Vector4f &o); // 0x004621A0
    VectorUA4f &operator=(const VectorUA4f &o);
    static int __cdecl Equals4(float *a, float *b);
    static bool __cdecl NotEquals4(float *a, float *b);
    static float __cdecl Dot4(float *a, float *b);
    static int __cdecl EqualsHomogeneous(float *a, float *b);
    static bool __cdecl NotEqualsHomogeneous(float *a, float *b);
    VectorUA4f(float x, float y, float z, float w);
    void Set(float x, float y, float z, float w);
    void *Add(void *out, float *other);
    VectorUA4f(const void *src);
    VectorUA4f()
    {
    }
    // Leaves the components unwritten (LoadHeadPresetFile 0x00809F50 fills a
    // MaterialVector's vector with the copy constructor afterwards).
    enum Initialization
    {
        Uninitialized
    };
    explicit VectorUA4f(Initialization)
    {
    }
    VectorUA4f *SetFromVector3W(const float *xyz, float w); // 0x004D4E90
    VectorUA4f *DivideByW();                                // 0x004D4E10 (the library names it so;
                                                            // Math/Vector4f.h still declares it on Vector4f)
    explicit VectorUA4f(bool unitW);                        // 0x004CC060: copies UnitW() or Zero(), with
                                                            // fld/fstp, on unaligned objects
    static const VectorUA4f *__cdecl Zero();                // 0x004CBFE0 (static 0x00C2BEC8, not 16-aligned)
    static const VectorUA4f *__cdecl UnitW();               // 0x004CC020 (static 0x00C2BEEC, not 16-aligned)
    float x;
    float y; // +0x4
    float z; // +0x8
    float w; // +0xC
};
} // namespace Math
