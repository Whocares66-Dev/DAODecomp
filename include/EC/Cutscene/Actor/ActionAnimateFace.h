#pragma once
#include "Gff4/TemplateView.h"
namespace std { class wstring { public: wstring(); ~wstring(); wstring& operator=(const wstring&); int pad[7]; }; }
class LocString { public: LocString(); unsigned char b0; int i4; std::wstring s8; unsigned char b24, b25, b26; };
namespace Gff4 { class StructReader { public: TemplateView GetTemplateView(); LocString GetLocalisedString(unsigned int, const LocString&); unsigned char ReadByte(void*, unsigned char*); }; }
namespace EC { namespace Cutscene {
class FacialAnimationPlayer { public:
 virtual ~FacialAnimationPlayer(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5();
 virtual bool Slot6(void*, void*, int, int, int); virtual void Slot7(int, bool); virtual void Slot8(); virtual bool Slot9(); virtual void Slot10(); virtual void Slot11(void*, void*, double, int);
};
class CutscenePlayer { public: char pad0[0x94]; int state; char pad1[0x118-0x98]; unsigned char field_0x118; unsigned char playedThrough; char pad2[0x1b4-0x11a]; unsigned char skipped; };
class Actor { public:
 FacialAnimationPlayer* GetFacialAnimationPlayer();
 char pad0[0x150]; CutscenePlayer* player;
 class Action { public:
 Action(Gff4::StructReader*, Actor*); virtual ~Action(); virtual void Update(float, float); virtual void Reset(); virtual void Stop(); virtual void SetPaused(bool); virtual void CollectDependencies(void*); virtual void vf18(); virtual bool WantsSubsteps(); virtual void OnBind();
 float start; float stop; unsigned char type, category; Actor* actor; bool firstFrame; char pad0[0x28-0x15];
 };
 class ActionAnimateFace : public Action { public:
 ActionAnimateFace(Gff4::StructReader*, Actor*); virtual ~ActionAnimateFace(); virtual void Update(float, float); virtual void Reset(); virtual void Stop(); virtual void SetPaused(bool); virtual void vf18();
 std::wstring wsA; std::wstring wsB; unsigned char field_0x60; char pad_0061[3]; int field_0x64; LocString loc68;
 };
}; }}

