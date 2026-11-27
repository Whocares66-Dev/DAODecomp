#pragma once
// EC::Cutscene::Actor::ActionSpeakLine: plays a spoken line (sound event) with its text; 0x98 bytes.
#include "EC/Cutscene/Actor/Action.h"
#include "SoundEventInstance.h"
#include "LocString.h"
#include <string>
#include <stddef.h>

namespace EC { namespace Cutscene {
class Actor::ActionSpeakLine : public Actor::Action {
public:
    ActionSpeakLine(Gff4::StructReader* reader, Actor* actor);  // 0x007DC0D0
    virtual ~ActionSpeakLine();  // 0x007DC430
    virtual void Update(float dt, float tLocal);  // 0x007CF840
    virtual void Stop();  // 0x007CE660
    virtual void SetPaused(bool paused);  // 0x007CE6B0

    std::wstring unk28;  // +0x28
    std::wstring unk44;  // +0x44
    unsigned char unk60;  // +0x60
    unsigned char unk61;  // +0x61
    unsigned char unk62;  // +0x62
    SoundEventInstance* unk64;  // +0x64
    int unk68;  // +0x68
    char unk6c;  // +0x6C
    LocString text;  // +0x70
};
} }
typedef char EC__Cutscene__ActionSpeakLine_size[sizeof(EC::Cutscene::Actor::ActionSpeakLine) == 0x98 ? 1 : -1];
