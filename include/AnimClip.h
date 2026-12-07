#pragma once

#include "Gff4/ImageView.h"
#include "Quaternion.h"
#include "Resources.h"

class AnimClip : public Gff4::ImageView
{
  public:
    // Keyframes of a gob track: a time and the value that follows it
    struct RotationKey
    {
        float time;     // +0x0
        float value[4]; // +0x4: quaternion x, y, z, w
    };
    struct VectorKey
    {
        float time;     // +0x0
        float value[3]; // +0x4: translation x, y, z
    };

    AnimClip(Resources resource, unsigned int id); // 0x00A39430
    // The executable folds destruction into the Resources::Release adjustor at
    // +0x8.
    ~AnimClip();

    static const RotationKey *NextRotationKey(const RotationKey *key); // 0x00A38B60
    static const VectorKey *NextVectorKey(const VectorKey *key); // 0x00A38B70
    static float *CopyRotationKeyValue(float *__restrict out,
                                       const RotationKey *key); // 0x00A38BB0
    static Vector3 *CopyVectorKeyValue(Vector3 *__restrict out,
                                       const VectorKey *key); // 0x00A38BD0
    static float *InterpolateRotationKeys(float *out, float t0, float t1, float time, float *q0,
                                          float *q1); // 0x00A38BF0
    static Math::Vector4f InterpolateVectorKeys(float t0, float t1, float time, const Math::Vector4f &v0,
                                                const Math::Vector4f &v1); // 0x00A38C60
    static float *SampleRotationKeys(float *out, const RotationKey *keys, unsigned int count,
                                     float time);                                                      // 0x00A38D20
    static float *SampleVectorKeys(float *__restrict out, const VectorKey *keys, unsigned int count, float time); // 0x00A38DE0

    int GetLengthMs();                                // 0x00A38ED0
    bool HasGobAnim();                                // 0x00A38F20
    bool GetGobRotation(int timeMs, Quaternion *out); // 0x00A38F70
    bool GetGobTranslation(int timeMs, Vector3 *out); // 0x00A390F0
    bool GetRootTranslation(int timeMs, const Math::Vector4f *base, const Quaternion *rotation, float scale,
                            Math::Vector4f *out); // 0x00A39260
    bool GetRootRotation(int timeMs, const Math::Vector4f *base, float scale,
                         Math::Vector4f *out); // 0x00A39300
    bool HasGobYaw();                          // 0x00A394F0

    void GetGobRotation(int timeMs, Math::Vector4f *out);
    bool GetGobTranslation(int timeMs, void *out);

    Resources resource;       // +0x8
    unsigned int id;          // +0xC
    Vector3 startTranslation; // +0x10
    int unk1C;
    Vector3 endTranslation; // +0x20
    int unk2C;              // sizeof == 0x30 (AnimBase::CacheClipGad 0x00A600A3)
};
