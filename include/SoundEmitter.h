#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include <xmmintrin.h>

class SoundEventInstance;
class Quaternion;

// A positioned source the sound manager tracks (SoundManager::emitters). Layout
// from the constructor 0x005B8AA0 (the string's default constructor 0x004C0D90,
// then ECDynArray<?>::ECDynArray(unsigned) 0x005D27A0 at +0x20) and
// SetReverbPresetName 0x005B76B0 (ECString::operator= 0x004C2AB0 on +0).
class SoundEmitter
{
  public:
    SoundEmitter();                                         // 0x005B8AA0
    ~SoundEmitter();                                        // 0x005B9490
    void AttachInstance(SoundEventInstance *instance);      // 0x005B9520
    void StopAllInstances();                                // 0x005B95C0
    void SetReverbPresetName(const ECBase::ECString &name); // 0x005B76B0
    void FlushTransformToInstances();                       // 0x005B7710
    void SetPosition(const Math::Vector4f *position);       // 0x0069F5E0
    void SetFromRotation(const Quaternion *quat);           // 0x007CD400
    // inline in the engine (CCCreature::UpdateSoundEmitters 0x006AA4D0): stores
    // the position when it changed and marks the emitter dirty (AnimBase::SetPosition 0x00A5CDF0: the store goes
    // through the member's address, so the later `dirty` store's `this` load stays below it)
    __forceinline void SetPosition(Math::Vector4f &p)
    {
        if (Vector3::NotEquals((Vector3 *)&position, (Vector3 *)&p))
        {
            _mm_store_ps(&position.x, p.v);
            dirty = 1;
        }
    }

    ECBase::ECString reverbPreset;                      // +0x00
    unsigned char registered;                           // +0x1C
    unsigned char dirty;                                // +0x1D
    ECBase::ECDynArray<SoundEventInstance *> instances; // +0x20
    Math::Vector4f position;                            // +0x30
    Math::Vector4f direction;                           // +0x40
    Math::Vector4f velocity;                            // +0x50
};
