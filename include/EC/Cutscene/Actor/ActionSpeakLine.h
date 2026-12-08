#pragma once
// EC::Cutscene::Actor::ActionSpeakLine: plays a spoken line (sound event) with
// its text; 0x98 bytes.
#include "EC/Cutscene/Actor/Action.h"
#include "SoundEventInstance.h"
#include "LocString.h"
#include "ECBase/ECString.h"
#include <stddef.h>

namespace EC
{
namespace Cutscene
{
class Actor::ActionSpeakLine : public Actor::Action
{
  public:
    ActionSpeakLine(Gff4::StructReader *reader, Actor *actor); // 0x007DC0D0
    virtual ~ActionSpeakLine();                                // body 0x007D9760, scalar deleting destructor
                                                               // 0x007DC430
    virtual void Update(float dt, float tLocal);               // 0x007CF840
    virtual void Stop();                                       // 0x007CE660
    virtual void SetPaused(bool paused);                       // 0x007CE6B0
    virtual bool vf18();                                       // 0x004137C0

    ECBase::ECString facialAnimSetName;   // +0x28
    ECBase::ECString facialAnimGroupName; // +0x44
    unsigned char playbackAttempted;      // +0x60
    bool isSpeaking;                      // +0x61
    unsigned char voiceWasPlaying;        // +0x62
    SoundEventInstance *voiceEvent;       // +0x64
    int facialLevel;                            // +0x68
    bool isTextOnly;                      // +0x6C
    LocString text;                       // +0x70
};
} // namespace Cutscene
} // namespace EC
typedef char EC__Cutscene__ActionSpeakLine_size[sizeof(EC::Cutscene::Actor::ActionSpeakLine) == 0x98 ? 1 : -1];
