#pragma once

#include "Gff4/ImageView.h"
#include "Quaternion.h"
#include "Resources.h"

// 0x30 bytes in AnimBase::CacheClipGad (0x00A600A3).
class AnimClip : public Gff4::ImageView
{
  public:
    // GOB tracks store time and value in consecutive 32-bit words, five per rotation and four per translation.
    struct RotationKey
    {
        float time;       // +0x0
        Quaternion value; // +0x4: quaternion x, y, z, w
    };
    struct VectorKey
    {
        float time;    // +0x0
        Vector3 value; // +0x4: translation x, y, z
    };

    AnimClip(Resources resource, unsigned int id); // 0x00A39430
    // The executable folds destruction into the Resources::Release adjustor at
    // +0x8.
    ~AnimClip();

    static const RotationKey *NextRotationKey(const RotationKey *key); // 0x00A38B60
    static const VectorKey *NextVectorKey(const VectorKey *key);       // 0x00A38B70
    static Quaternion CopyRotationKeyValue(const RotationKey *key);    // 0x00A38BB0
    static Math::Vector4f CopyVectorKeyValue(const VectorKey *key);    // 0x00A38BD0
    static Quaternion InterpolateRotationKeys(float t0, float t1, float time, Quaternion &q0,
                                              Quaternion &q1); // 0x00A38BF0
    static Math::Vector4f InterpolateVectorKeys(float t0, float t1, float time, const Math::Vector4f &v0,
                                                const Math::Vector4f &v1);                         // 0x00A38C60
    static Quaternion SampleRotationKeys(const RotationKey *keys, unsigned int count, float time); // 0x00A38D20
    static Math::Vector4f SampleVectorKeys(const VectorKey *keys, unsigned int count, float time); // 0x00A38DE0

    int GetLengthMs();                                       // 0x00A38ED0
    bool HasGobAnim();                                       // 0x00A38F20
    bool GetGobRotation(int timeMs, Quaternion *out);        // 0x00A38F70
    bool GetGobTranslation(int timeMs, Math::Vector4f *out); // 0x00A390F0
    bool GetRootTranslation(int timeMs, const Math::Vector4f *base, const Quaternion *rotation, float scale,
                            Math::Vector4f *out); // 0x00A39260
    bool GetRootRotation(int timeMs, const Quaternion *base, float scale,
                         Math::Vector4f *out); // 0x00A39300
    bool HasGobYaw();                          // 0x00A394F0

    Resources resource; // +0x8
    unsigned int id;    // +0xC
    // GetGobTranslation copies an aligned 16-byte sample even though only xyz are used.
    Math::Vector4f startTranslation; // +0x10
    Math::Vector4f endTranslation;   // +0x20
};
