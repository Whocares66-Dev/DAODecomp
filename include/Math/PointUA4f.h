#pragma once
// Math::PointUA4f: an unaligned homogeneous point, 16 bytes. Its default is the
// origin (0, 0, 0, 1), and its destructor is empty. The name is INFERRED:
// nothing in the exe names the type. It pairs with Point4f the way VectorUA4f
// pairs with Vector4f (dev/2026-11-23-math-types.md).
// - GetOrigin 0x00456320: its guarded static 0x00C1EB34 is not 16-aligned, and
// it registers an atexit destructor
//   (0x00AD53F0, a bare ret). Vector4f's own statics (UnitW 0x00461FD0, UnitZW
//   0x0053DD30) are aligned and register none. IAreaLayout::IAreaLayout,
//   Renderer::FBRenderTargetResource and GraphicsStructures::AgeMapKey inline
//   it.
// - GraphicsStructures::Array<Math::PointUA4f> 0x00A5A140 / 0x00A59FB0 build
// their elements with the eh vector
//   constructor iterator: the constructor 0x00462180 (folded with Point4f's),
//   the destructor 0x005BDCF0 (a folded no-op) and a count cookie.
// - ObjectNodeEmitterBlueprint's +0x1E4 is copy-built (memcpy dword copy)
// from the (1, 1, 1, 1) static 0x00C1E884 (GetOne),
//   an unaligned guarded static built (1, 1, 1, 1) with inline stores and an
//   empty atexit destructor (also used by RenderContext::RenderContext and
//   SplatObject's constructor 0x00541BD0).
#include <stddef.h>
#include <string.h>

namespace Math
{
class VectorUA4f;

class PointUA4f
{
  public:
    PointUA4f()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        w = 1.0f;
    }
    PointUA4f(float x_, float y_, float z_, float w_)
    {
        x = x_;
        y = y_;
        z = z_;
        w = w_;
    }
    explicit PointUA4f(const float (&components)[4])
    {
        memcpy(this, components, sizeof(*this));
    }
    // Copy-built by a memcpy, like operator=: ObjectNodeEmitterBlueprint::ObjectNodeEmitterBlueprint
    // 0x00561B10 copies GetOne() into +0x1E4 with its last dword move before the scale
    // stores that follow (the implicit member-wise copy sinks it after them).
    PointUA4f(const PointUA4f &o)
    {
        memcpy(this, &o, sizeof(*this));
    }
    ~PointUA4f()
    {
    }
    static inline PointUA4f &GetOrigin()
    {
        static PointUA4f s_vector;
        return s_vector;
    } // 0x00456320
    // The unaligned (1, 1, 1, 1) guarded static 0x00C1E884 (empty atexit destructor).
    static PointUA4f &GetOne()
    {
        static PointUA4f s_vector(1.0f, 1.0f, 1.0f, 1.0f);
        return s_vector;
    }
    // Inline memcpy assignment without Vector4f's self check:
    // AgeMapKey::AgeMapKey 0x0053FF80 copies GetOrigin() into its color so (its
    // last dword move is ordered before the scale stores; member-wise assignment
    // orders them the other way).
    PointUA4f &operator=(const PointUA4f &o)
    {
        memcpy(this, &o, sizeof(*this));
        return *this;
    }
    // The same four dwords from an unaligned vector: the colour reads of ModelHierarchyReader copy
    // StructReader::ReadVector4's result inline (ReadAgeMapElement 0x0058D0A0).
    PointUA4f &operator=(const VectorUA4f &o)
    {
        memcpy(this, &o, sizeof(*this));
        return *this;
    }
    void Saturate(); // 0x0053DD70
    inline __declspec(noinline) PointUA4f Scaled(float s) const
    {
        PointUA4f out;
        out.x = s * x;
        out.y = y * s;
        out.z = z * s;
        out.w = s * w;
        return out;
    }
    PointUA4f Add(const PointUA4f &other) const;                     // 0x00810EA0
    PointUA4f DividedByScalar(float divisor) const;                  // 0x00810ED0
    static PointUA4f Scaled_cdecl(float scalar, const PointUA4f &v); // 0x00810F10

    float x, y, z, w;
};

} // namespace Math
