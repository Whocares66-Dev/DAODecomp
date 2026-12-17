#pragma once

class Quaternion;

namespace Math
{
class Vector4f;

class VectorUA4f
{
  public:
    VectorUA4f(const VectorUA4f &o);
    VectorUA4f(const Vector4f &o);            // 0x004621A0
    explicit VectorUA4f(const Quaternion *o); // folded with the Vector4f conversion at 0x004621A0
    VectorUA4f &operator=(const VectorUA4f &o);
    VectorUA4f &operator=(const Vector4f &o);
    VectorUA4f &operator=(const float *components);
    static int __cdecl Equals4(const float *a, const float *b);
    static bool __cdecl NotEquals4(const float *a, const float *b);
    static float __cdecl Dot4(const float *a, const float *b);
    static int __cdecl EqualsHomogeneous(const float *a, const float *b);
    static bool __cdecl NotEqualsHomogeneous(const float *a, const float *b);
    VectorUA4f(float x, float y, float z, float w);
    void Set(float x, float y, float z, float w);
    explicit VectorUA4f(const float *components); // 0x00933D70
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
    VectorUA4f *DivideByW();                                // 0x004D4E10
    static const VectorUA4f &__cdecl Zero();                // 0x004D4E50
    float x;
    float y; // +0x4
    float z; // +0x8
    float w; // +0xC
};
} // namespace Math
