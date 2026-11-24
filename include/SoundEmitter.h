#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector4f.h"

class SoundEventInstance;

// A positioned source the sound manager tracks (SoundManager::emitters). Layout from the constructor 0x005B8AA0 (the
// string's default constructor 0x004C0D90, then ECDynArray<?>::ECDynArray(unsigned) 0x005D27A0 at +0x20) and
// SetReverbPresetName 0x005B76B0 (ECString::operator= 0x004C2AB0 on +0).
class SoundEmitter {
public:
    SoundEmitter();                                    // 0x005B8AA0
    ~SoundEmitter();                                   // 0x005B9490
    void AttachInstance(SoundEventInstance* instance);  // 0x005B9520

    ECBase::ECString reverbPreset;                     // +0x00
    unsigned char registered;                          // +0x1C
    unsigned char dirty;                               // +0x1D
    ECBase::ECDynArray<SoundEventInstance*> instances;  // +0x20
    Math::Vector4f position;                           // +0x30
    Math::Vector4f direction;                          // +0x40
    Math::Vector4f velocity;                           // +0x50
};
