#pragma once
// RootMotion: an AnimBase's root-motion state, 0x70 bytes, embedded at AnimBase +0x80. Its vectors and quaternions are
// the engine's Math::Vector4f (16-aligned, movaps); Quaternion, Vector3 come from their own headers.
#include "Quaternion.h"
#include "Pathfinding/Vector4f.h"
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
    void Start(AnimClip *clip, const Math::Vector4f &pos, Quaternion *orientation, float rate); // 0x00A65BD0
    void Init(const Math::Vector4f *src, const Math::Vector4f *orientation);                    // 0x00A65C80
    void Reset();
    void SetYawScale(float);
    void AddRotation(const Quaternion *); // 0x00A65E60
    bool Update(Math::Vector4f *, Math::Vector4f *, int);
    void Rebase(Math::Vector4f *, Math::Vector4f *);
    Pathfinding::Vector4f
        position;               // +0x00 x, y, z zeroed by the constructor; Start and Init store it with a bare movaps
    Quaternion baseOrientation; // +0x10 the identity quaternion after the constructor
    Quaternion currentOrientation;                                 // +0x20
    float playRate;                                                // +0x30
    float translationScale, yawScale;                              // +0x34
    int clipTimeMs;                                                // +0x3C
    AnimClip *clip;                                                // +0x40
    Math::Vector4f targetPosition;                                 // +0x50
    float targetYaw;                                               // +0x60
    int endTimeMs;                                                 // +0x64
    unsigned char hasTargetPosition, hasTargetYaw, runWithoutClip; // +0x68
    float pauseFactor;                                             // +0x6C
};
