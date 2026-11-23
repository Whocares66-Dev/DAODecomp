#pragma once

// Declare the nested action in the canonical Actor without changing its layout.
#define ActionSpeakLine ActionSpeakLine; class ActionAnimateFace
#define vector ActionCurveVector
#include "EC/Cutscene/Actor/Action.h"
#undef vector
#undef ActionSpeakLine

namespace std { class wstring { public: wstring(); ~wstring(); wstring& operator=(const wstring&); int pad[7]; }; }
class LocString { public: LocString(); unsigned char b0; int i4; std::wstring s8; unsigned char b24, b25, b26; };
namespace FacialAnimation {
class FacialAnimationPlayer { public:
 virtual ~FacialAnimationPlayer(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5();
 virtual bool Slot6(void*, void*, int, int, int); virtual void Slot7(int, bool); virtual void Slot8(); virtual bool Slot9(); virtual void Slot10(); virtual void Slot11(void*, void*, double, int);
};
}
namespace EC { namespace Cutscene {
typedef FacialAnimation::FacialAnimationPlayer FacialAnimationPlayer;
typedef ::CutscenePlayer CutscenePlayer;
class Actor::ActionAnimateFace : public Actor::Action { public:
 ActionAnimateFace(Gff4::StructReader*, Actor*); virtual ~ActionAnimateFace(); virtual void Update(float, float); virtual void Reset(); virtual void Stop(); virtual void SetPaused(bool); virtual void vf18();
 std::wstring wsA; std::wstring wsB; unsigned char field_0x60; char pad_0061[3]; int field_0x64; LocString loc68;
};
} }

// Preserve the existing caller spelling for the byte preceding playedThrough.
#define field_0x118 padC0[0x118 - 0xC0]

