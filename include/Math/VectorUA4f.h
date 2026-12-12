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
    static int __cdecl Equals4(const float *a, const float *b);
    static bool __cdecl NotEquals4(const float *a, const float *b);
    static float __cdecl Dot4(float *a, float *b);
    static int __cdecl EqualsHomogeneous(void *a, void *b);
    static bool __cdecl NotEqualsHomogeneous(void *a, void *b);
    VectorUA4f(float x, float y, float z, float w);
    void Set(float x, float y, float z, float w);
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
    float x;
    float y; // +0x4
    float z; // +0x8
    float w; // +0xC
};
} // namespace Math
