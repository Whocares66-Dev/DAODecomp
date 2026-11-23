#pragma once

#include "EC/Cutscene/Actor/Action.h"

class SoundEventInstance {
public:
 char pad[0xc8];
 SoundEventInstance(); ~SoundEventInstance();
 bool Resolve(const std::wstring&, bool, bool, int);
 void PinProject(bool); void Stop(unsigned char); void Pause(); void Resume();
 bool IsPlaying(int); unsigned char SetPlaybackPositionMs(unsigned long long);
 bool GetParameterInfoByIndex(int, void*); unsigned char SetParameterByIndex(int, const void*); bool Start(int, bool);
};
namespace Core { struct InstanceList { void VectorRemoveValue(void* const& value); }; }
class SoundEmitter {
public:
 char pad0[0x20]; Core::InstanceList instances;
 void AttachInstance(SoundEventInstance*);
};
typedef SoundEmitter Emitter;

namespace EC { namespace Cutscene {
class Actor::ActionSound : public Actor::Action {
public:
 ActionSound(Gff4::StructReader*, Actor*); virtual ~ActionSound(); virtual void Update(float, float); virtual void Stop(); virtual void SetPaused(bool); virtual void vf18();
 SoundEventInstance* unk28; std::wstring unk2C; unsigned char unk48;
};
} }
