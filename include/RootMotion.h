#pragma once
// RootMotion: an AnimBase's root-motion state, 0x70 bytes, embedded at AnimBase
// +0x80 (structs.csv). Its vectors and quaternions are the engine's
// Math::Vector4f (16-aligned, movaps); Quaternion, Vector3 come from their own
// headers.
#include "Quaternion.h"
#include "Resources.h"
#include "Gff4/ImageView.h"
#include <xmmintrin.h>
#include <math.h>

#include "AnimClip.h"

class RootMotion
{
  public:
    RootMotion();
    ~RootMotion();
    void Start(AnimClip *, Math::Vector4f *, void *, float);
    void Init(const Math::Vector4f *src, const Math::Vector4f *orientation); // 0x00A65C80
    void Reset();
    void SetYawScale(float);
    void AddRotation(const Quaternion *); // 0x00A65E60
                                              // Quaternion::FromYawPitchRoll result)
    bool Update(Math::Vector4f *, Math::Vector4f *, int);
    void Rebase(Math::Vector4f *, Math::Vector4f *);
    Math::Vector4f position;           // +0x00 x, y, z zeroed by the constructor
    Quaternion baseOrientation;          // +0x10 the identity quaternion after the constructor
    Quaternion currentOrientation;       // +0x20
    float playRate;
    float translationScale, yawScale;
    int clipTimeMs;
    AnimClip *clip;
    char pad[12];
    Math::Vector4f targetPosition;
    float targetYaw;
    int endTimeMs;
    unsigned char hasTargetPosition, hasTargetYaw, runWithoutClip;
    char pad2;
    float pauseFactor;
};
