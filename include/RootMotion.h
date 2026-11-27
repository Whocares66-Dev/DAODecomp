#pragma once
// RootMotion: an AnimBase's root-motion state, 0x70 bytes, embedded at AnimBase +0x80 (structs.csv). Its vectors and
// quaternions are the engine's Math::Vector4f (16-aligned, movaps); Quaternion, Vector3 come from their own headers.
#include "Quaternion.h"
#include "Resources.h"
#include "Gff4/ImageView.h"
#include <xmmintrin.h>
#include <math.h>

class AnimClip : public Gff4::ImageView { public:
 AnimClip(Resources a, unsigned int b);  // 0x00A39430
 ~AnimClip();  // out-of-line compiler-generated dtor at 00A38B50 (Resources::Release`adjustor{8}' in addr-lib)
 Resources resource;  // +0x8: ~AnimClip calls Resources::Release at +8 (0x00A38B50)
 unsigned id;  // +0xC: the clip's animation id (MovementAnimController::ClearTransition compares it with the transition clip)
 Vector3 startTranslation;  // +0x10
 int unk1C;  // +0x1C
 Vector3 endTranslation;  // +0x20: the translation at the clip's end (AnimClip::AnimClip 0x00A39430)
 int unk2C;  // +0x2C (sizeof == 0x30: AnimBase::CacheClipGad 0x00A600A3 pushes 0x30)
 bool GetGobRotation(int,Quaternion*);
 bool GetGobTranslation(int,Vector3*);
 bool HasGobYaw(); bool HasGobAnim(); int GetLengthMs(); void GetGobRotation(int,Math::Vector4f*);
 bool GetRootTranslation(int,const Math::Vector4f*,const Quaternion*,float,Math::Vector4f*);
 bool GetRootRotation(int,const Math::Vector4f*,float,Math::Vector4f*);
 bool GetGobTranslation(int,void*);
};
class RootMotion { public:
 RootMotion(); ~RootMotion(); void Start(void*,void*,void*,float); void Init(const Math::Vector4f*,const Vector3*); void Reset(); void SetYawScale(float); void AddRotation(const Math::Vector4f*); bool Update(Math::Vector4f*,Math::Vector4f*,int); void Rebase(Math::Vector4f*,Math::Vector4f*);
 Math::Vector4f position;            // +0x00 x, y, z zeroed by the constructor
 Math::Vector4f baseOrientation;     // +0x10 the identity quaternion after the constructor
 Math::Vector4f currentOrientation;  // +0x20
 float playRate; float translationScale, yawScale; int clipTimeMs; AnimClip* clip; char pad[12]; Math::Vector4f targetPosition; float targetYaw; int endTimeMs; unsigned char hasTargetPosition,hasTargetYaw,runWithoutClip; char pad2; float pauseFactor;
};
