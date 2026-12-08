#pragma once

#include <string.h>
#include <stdlib.h>
#include <xmmintrin.h>

namespace Math
{
class Vector4f;
}
namespace Animation
{
struct BlendNode;
struct ClipContribution;
struct TrackCursor;
// A node's key array (ModelAnimationNode +0x10, returned by GetKeys 0x00818630); the address library names
// FindKeyPair 0x00818490 Animation::KeyTrack::FindKeyPair.
class KeyTrack
{
  public:
    int count;           // +0
    float duration;      // +4, in seconds
    unsigned char *data; // +8
    unsigned int stride; // +0xc
    __forceinline unsigned short *Key(unsigned int i)
    {
        return (unsigned short *)(data + i * stride);
    }
    void FindKeyPair(void *key0, void *key1, float *blend, unsigned short time, unsigned short *cache);
    // The track samplers (Object's controller routines call them on TrackCursor::keys).
    float SampleFloatTrack(unsigned int time, unsigned short *cache, void *entry);                    // 0x00811330
    float *SampleRotation(float *out, unsigned short time, unsigned short *cache, const void *entry); // 0x008118D0
    void *SampleVector3Track(void *out, unsigned int time, unsigned short *cache, void *entry);       // 0x00811A60
    void *SampleVector4Track(void *out, unsigned int time, unsigned short *cache, void *entry);       // 0x00811B20
};

class Animation
{
  public:
    // 0x00694FE0: __thiscall with this unused (CCObject::Play 0x0069B427 sets
    // ecx, ret 8): the blend time for a length
    int BlendLength(int lengthMs, float blend);
    // The controller routines use the neutral value at +0 and the output pointer
    // at +0x10.
    float AccumulateOverrideVector3(void *out, ClipContribution *entries, unsigned int count, TrackCursor *tracks,
                                    unsigned int base); // 0x00543FC0
    void ApplyAdditiveVector3(void *out, ClipContribution *entries, unsigned int count, TrackCursor *tracks,
                              unsigned int base); // 0x00544090
    void BlendTreeVector3(void *out, BlendNode *nodes, unsigned int count, TrackCursor *tracks,
                          unsigned int base); // 0x00544140
    float AccumulateOverrideFloat(float *out, ClipContribution *entries, unsigned int count, TrackCursor *tracks,
                                  unsigned int trackBase); // 0x005442B0
    void ApplyAdditiveFloat(void *out, ClipContribution *entries, unsigned int count, TrackCursor *tracks,
                            unsigned int base); // 0x00544370
    void BlendTreeFloat(float *out, BlendNode *nodes, unsigned int count, TrackCursor *tracks,
                        unsigned int trackBase); // 0x00544410
    // animationScale is passed through unread (ExportValue::UpdateController's callers pass its address).
    void UpdateVectorController(BlendNode *nodes, unsigned int nodeCount, ClipContribution *overrides,
                                unsigned int overrideCount, ClipContribution *additives, unsigned int additiveCount,
                                TrackCursor *tracks, unsigned int trackCount, int trackStride,
                                const Math::Vector4f *animationScale, unsigned int trackBase); // 0x00544E20
    void UpdateFloatController(BlendNode *nodes, unsigned int nodeCount, ClipContribution *overrides,
                               unsigned int overrideCount, ClipContribution *additives, unsigned int additiveCount,
                               TrackCursor *tracks, unsigned int trackCount, int trackStride,
                               const Math::Vector4f *animationScale, unsigned int trackBase); // 0x00544F30
    // 0x008110F0: ecx unread, but ApplyAdditiveVector3 keeps this for the call
    void AddScaledVector3(void *dest, void *vec, float scale);
    bool AnyTrackHasKey(TrackCursor *tracks, unsigned int count, int stride,
                        int start); // 0x00544270
    float BlendRotations(void *outValue, ClipContribution *entries, unsigned int count, TrackCursor *tracks,
                         unsigned int trackBase); // 0x00544510
    void ApplyAdditiveRotation(void *output, ClipContribution *entries, unsigned int count, TrackCursor *tracks,
                               unsigned int base); // 0x00544620
    void BlendTreeRotation(void *output, BlendNode *nodes, unsigned int count, TrackCursor *tracks,
                           unsigned int base); // 0x00544700
    float AccumulateOverrideVector4(void *outQuat, ClipContribution *layers, unsigned int count, TrackCursor *tracks,
                                    unsigned int base); // 0x005448C0
    void ApplyAdditiveVector4(void *out, ClipContribution *entries, unsigned int count, TrackCursor *tracks,
                              unsigned int base); // 0x005449D0
    void BlendTreeVector4(void *out, BlendNode *nodes, unsigned int count, TrackCursor *tracks,
                          unsigned int base); // 0x00544AB0
    void UpdateRotationController(BlendNode *nodes, unsigned int nodeCount, ClipContribution *overrides,
                                  unsigned int overrideCount, ClipContribution *additives, unsigned int additiveCount,
                                  TrackCursor *tracks, unsigned int trackCount, int trackStride,
                                  const Math::Vector4f *animationScale, unsigned int trackBase); // 0x00545020
    void UpdateVector4Controller(BlendNode *nodes, unsigned int nodeCount, ClipContribution *overrides,
                                 unsigned int overrideCount, ClipContribution *additives, unsigned int additiveCount,
                                 TrackCursor *tracks, unsigned int trackCount, int trackStride,
                                 const Math::Vector4f *animationScale, unsigned int trackBase); // 0x00545170
    void AccumulateWeightedFloat(float *accum, float *value, float *totalWeight,
                                 float weight);                // 0x00810E30
    void AddScaledFloat(float *dest, float *src, float scale); // 0x00810E70
    float *GetNeutralFloat();                                  // 0x00810E90
    void AccumulateWeightedVector4(void *accum, void *sample, float *totalWeight,
                                   float weight);              // 0x00810F40
    void AddScaledVector4(void *dest, void *vec, float scale); // 0x00810FE0
    void AccumulateWeightedVector3(void *accum, void *sample, float *totalWeight,
                                   float weight); // 0x00811030
    void *AccumulateWeightedRotation(void *accum, void *quat, float *totalWeight,
                                     float weight); // 0x00811130
    void ComposeAdditiveRotation(void *dest, void *quat,
                                 float weight); // 0x008111E0
    float *GetNeutralVector3();                 // 0x00811270
    float *GetNeutralVector4();                 // 0x008112A0
    float *GetNeutralRotation();                // 0x008112E0
  private:
    float neutral[4];
    void *output;
};
} // namespace Animation
