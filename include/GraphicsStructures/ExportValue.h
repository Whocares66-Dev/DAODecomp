#pragma once
#include <stddef.h>
#include <xmmintrin.h>
#include <wchar.h>
#pragma intrinsic(wcscmp)
struct Vector3f;
class Quaternion;
namespace Math
{
class Vector4f;
class PointUA4f;
} // namespace Math
namespace Animation
{
struct BlendNode;
struct ClipContribution;
struct TrackCursor;
} // namespace Animation
namespace GraphicsStructures
{
class ExportValue
{
  public:
    union {
        float value;
        struct
        {
            float x, y, z, w;
        };
    };
    union {
        float *target;
        Vector3f *vectorTarget;
        Quaternion *rotationTarget;
        Math::PointUA4f *pointTarget;
    };
    int pad14;
    int unk18, unk1C;
    const wchar_t *name;
    int pad24;
    unsigned int valueType;
    int pad2C;
    void Init(float *source);                                // 0x005657D0
    void Init(Vector3f *source);                             // 0x00565A30
    void Init(Quaternion *source);                           // 0x00565A50
    void Init(Math::PointUA4f *source);                      // 0x00565A70
    void Init(float *source, const wchar_t *name);           // 0x00565A00
    void Init(Vector3f *source, const wchar_t *name);        // 0x00565E50
    void Init(Quaternion *source, const wchar_t *name);      // 0x00565E90
    void Init(Math::PointUA4f *source, const wchar_t *name); // 0x00565ED0
    bool operator<(const ExportValue &other) const;
    ExportValue() : valueType(4)
    {
    }
    ~ExportValue()
    {
    }
    void *GetValuePointer();
    // the name, read through the accessor for the value type (all four fold to 0x009601A0)
    template <unsigned int Type> const wchar_t *GetName() const;
    template <unsigned int Type> void GetMemoryFootprint(int *system, int *other) const;
    // The animation controller routines (Object::UpdateAnimationControllers 0x00549E30 calls the four Update*Controller
    // with ecx = the export value): they read the neutral value at +0 and write the result through target (+0x10).
    // The helpers whose bodies don't read ecx are members too: their callers load it (mov ecx,esi / mov ecx,edi).
    float AccumulateOverrideVector3(Vector3f *out, Animation::ClipContribution *entries, unsigned int count,
                                    Animation::TrackCursor *tracks, unsigned int base); // 0x00543FC0
    void ApplyAdditiveVector3(Vector3f *out, Animation::ClipContribution *entries, unsigned int count,
                              Animation::TrackCursor *tracks, unsigned int base); // 0x00544090
    void BlendTreeVector3(Vector3f *out, Animation::BlendNode *nodes, unsigned int count,
                          Animation::TrackCursor *tracks,
                          unsigned int base); // 0x00544140
    float AccumulateOverrideFloat(float *out, Animation::ClipContribution *entries, unsigned int count,
                                  Animation::TrackCursor *tracks, unsigned int trackBase); // 0x005442B0
    void ApplyAdditiveFloat(float *out, Animation::ClipContribution *entries, unsigned int count,
                            Animation::TrackCursor *tracks, unsigned int base); // 0x00544370
    void BlendTreeFloat(float *out, Animation::BlendNode *nodes, unsigned int count, Animation::TrackCursor *tracks,
                        unsigned int trackBase); // 0x00544410
    // animationScale is passed through unread (UpdateAnimationControllers passes its address).
    void UpdateVectorController(Animation::BlendNode *nodes, unsigned int nodeCount,
                                Animation::ClipContribution *overrides, unsigned int overrideCount,
                                Animation::ClipContribution *additives, unsigned int additiveCount,
                                Animation::TrackCursor *tracks, unsigned int trackCount, int trackStride,
                                const Math::Vector4f *animationScale, unsigned int trackBase); // 0x00544E20
    void UpdateFloatController(Animation::BlendNode *nodes, unsigned int nodeCount,
                               Animation::ClipContribution *overrides, unsigned int overrideCount,
                               Animation::ClipContribution *additives, unsigned int additiveCount,
                               Animation::TrackCursor *tracks, unsigned int trackCount, int trackStride,
                               const Math::Vector4f *animationScale, unsigned int trackBase);       // 0x00544F30
    void AddScaledVector3(Vector3f *dest, const Vector3f *vec, float scale);                        // 0x008110F0
    bool AnyTrackHasKey(Animation::TrackCursor *tracks, unsigned int count, int stride, int start); // 0x00544270
    float BlendRotations(Quaternion *out, Animation::ClipContribution *entries, unsigned int count,
                         Animation::TrackCursor *tracks, unsigned int trackBase); // 0x00544510
    void ApplyAdditiveRotation(Quaternion *output, Animation::ClipContribution *entries, unsigned int count,
                               Animation::TrackCursor *tracks, unsigned int base); // 0x00544620
    void BlendTreeRotation(Quaternion *output, Animation::BlendNode *nodes, unsigned int count,
                           Animation::TrackCursor *tracks, unsigned int base); // 0x00544700
    float AccumulateOverrideVector4(Math::PointUA4f *out, Animation::ClipContribution *layers, unsigned int count,
                                    Animation::TrackCursor *tracks, unsigned int base); // 0x005448C0
    void ApplyAdditiveVector4(Math::PointUA4f *out, Animation::ClipContribution *entries, unsigned int count,
                              Animation::TrackCursor *tracks, unsigned int base); // 0x005449D0
    void BlendTreeVector4(Math::PointUA4f *out, Animation::BlendNode *nodes, unsigned int count,
                          Animation::TrackCursor *tracks,
                          unsigned int base); // 0x00544AB0
    void UpdateRotationController(Animation::BlendNode *nodes, unsigned int nodeCount,
                                  Animation::ClipContribution *overrides, unsigned int overrideCount,
                                  Animation::ClipContribution *additives, unsigned int additiveCount,
                                  Animation::TrackCursor *tracks, unsigned int trackCount, int trackStride,
                                  const Math::Vector4f *animationScale, unsigned int trackBase); // 0x00545020
    void UpdateVector4Controller(Animation::BlendNode *nodes, unsigned int nodeCount,
                                 Animation::ClipContribution *overrides, unsigned int overrideCount,
                                 Animation::ClipContribution *additives, unsigned int additiveCount,
                                 Animation::TrackCursor *tracks, unsigned int trackCount, int trackStride,
                                 const Math::Vector4f *animationScale, unsigned int trackBase); // 0x00545170
    void AccumulateWeightedFloat(float *accum, float *value, float *totalWeight, float weight); // 0x00810E30
    void AddScaledFloat(float *dest, float *src, float scale);                                  // 0x00810E70
    float *GetNeutralFloat();                                                                   // 0x00810E90
    void AccumulateWeightedVector4(Math::PointUA4f *accum, const Math::PointUA4f *sample, float *totalWeight,
                                   float weight);                                          // 0x00810F40
    void AddScaledVector4(Math::PointUA4f *dest, const Math::PointUA4f *vec, float scale); // 0x00810FE0
    void AccumulateWeightedVector3(Vector3f *accum, const Vector3f *sample, float *totalWeight,
                                   float weight); // 0x00811030
    void AccumulateWeightedRotation(Quaternion *accum, const Quaternion *quat, float *totalWeight,
                                    float weight);                                        // 0x00811130
    void ComposeAdditiveRotation(Quaternion *dest, const Quaternion *quat, float weight); // 0x008111E0
    const Vector3f &GetNeutralVector3();                                                  // 0x00811270
    const Math::PointUA4f &GetNeutralVector4();                                           // 0x008112A0
    const Quaternion &GetNeutralRotation();                                               // 0x008112E0
};
} // namespace GraphicsStructures

// folded in the exe with Stub::GetDword_0x20 (0x009601A0)
template <unsigned int Type> const wchar_t *GraphicsStructures::ExportValue::GetName() const
{
    return name;
}

// The four value types report the storage preceding the type tag.
// Folded with Graphics::MaterialArtVector4f::GetMemoryFootprint at 0x0050F210.
template <unsigned int Type> void GraphicsStructures::ExportValue::GetMemoryFootprint(int *system, int *other) const
{
    *system = 0;
    *other = 0;
    *system += offsetof(ExportValue, valueType);
}
