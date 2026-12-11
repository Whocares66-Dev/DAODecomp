#pragma once
#include <xmmintrin.h>
#include <wchar.h>
#pragma intrinsic(wcscmp)
namespace Math
{
class Vector4f;
class PointUA4f;
}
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
        int irow[4];
    };
    struct RowProxy
    {
        const __m128 *lanes;
        __forceinline RowProxy(const __m128 &v) : lanes(&v)
        {
        }
    };
    __forceinline void SetRow(const RowProxy &p)
    {
        _mm_store_ps(&x, *p.lanes);
    }
    __declspec(property(put = SetRow)) RowProxy row;
    union {
        float *target;
        int *intTarget;
    };
    int pad14;
    int unk18, unk1C;
    wchar_t *name;
    int pad24;
    unsigned int valueType;
    int pad2C;
    __declspec(noinline) void Set(float *source);
    __declspec(noinline) void Init(float *source);
    void InitScalar(float *source);
    void Init(const float *source);
    void InitScalar2(float *source, wchar_t *name);
    void Init2(float *source, wchar_t *name);
    void Init(void *source);
    void Init(int *source);
    bool operator<(const ExportValue &other) const;
    ExportValue() : valueType(4)
    {
    }
    ~ExportValue()
    {
    }
    ExportValue(void *source);
    void Init2(void *source, wchar_t *name);
    ExportValue(int *source);
    void Init(int *source, wchar_t *name);
    void *GetValuePointer();
    // the name, read through the accessor for the value type (all four fold to 0x009601A0)
    template <unsigned int Type> const wchar_t *GetName() const;
    // The animation controller routines (Object::UpdateAnimationControllers 0x00549E30 calls the four Update*Controller
    // with ecx = the export value): they read the neutral value at +0 and write the result through target (+0x10).
    // The helpers whose bodies don't read ecx are members too: their callers load it (mov ecx,esi / mov ecx,edi).
    float AccumulateOverrideVector3(void *out, Animation::ClipContribution *entries, unsigned int count,
                                    Animation::TrackCursor *tracks, unsigned int base); // 0x00543FC0
    void ApplyAdditiveVector3(void *out, Animation::ClipContribution *entries, unsigned int count,
                              Animation::TrackCursor *tracks, unsigned int base); // 0x00544090
    void BlendTreeVector3(void *out, Animation::BlendNode *nodes, unsigned int count, Animation::TrackCursor *tracks,
                          unsigned int base); // 0x00544140
    float AccumulateOverrideFloat(float *out, Animation::ClipContribution *entries, unsigned int count,
                                  Animation::TrackCursor *tracks, unsigned int trackBase); // 0x005442B0
    void ApplyAdditiveFloat(void *out, Animation::ClipContribution *entries, unsigned int count,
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
    void AddScaledVector3(void *dest, void *vec, float scale);                                      // 0x008110F0
    bool AnyTrackHasKey(Animation::TrackCursor *tracks, unsigned int count, int stride, int start); // 0x00544270
    float BlendRotations(void *outValue, Animation::ClipContribution *entries, unsigned int count,
                         Animation::TrackCursor *tracks, unsigned int trackBase); // 0x00544510
    void ApplyAdditiveRotation(void *output, Animation::ClipContribution *entries, unsigned int count,
                               Animation::TrackCursor *tracks, unsigned int base); // 0x00544620
    void BlendTreeRotation(void *output, Animation::BlendNode *nodes, unsigned int count,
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
                                 const Math::Vector4f *animationScale, unsigned int trackBase);  // 0x00545170
    void AccumulateWeightedFloat(float *accum, float *value, float *totalWeight, float weight);  // 0x00810E30
    void AddScaledFloat(float *dest, float *src, float scale);                                   // 0x00810E70
    float *GetNeutralFloat();                                                                    // 0x00810E90
    void AccumulateWeightedVector4(Math::PointUA4f *accum, const Math::PointUA4f *sample, float *totalWeight,
                                   float weight);                                                // 0x00810F40
    void AddScaledVector4(Math::PointUA4f *dest, const Math::PointUA4f *vec, float scale);       // 0x00810FE0
    void AccumulateWeightedVector3(void *accum, void *sample, float *totalWeight, float weight); // 0x00811030
    void *AccumulateWeightedRotation(void *accum, void *quat, float *totalWeight, float weight); // 0x00811130
    void ComposeAdditiveRotation(void *dest, void *quat, float weight);                          // 0x008111E0
    float *GetNeutralVector3();                                                                  // 0x00811270
    const Math::PointUA4f &GetNeutralVector4();                                                  // 0x008112A0
    float *GetNeutralRotation();                                                                 // 0x008112E0
};
} // namespace GraphicsStructures
