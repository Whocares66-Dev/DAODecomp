#pragma once
// Transitional: the pre-class-header private view of CCCreature (+0x70 animation, +0x744 SyncAlign) that the files still on private
// CCCreature copies include. SyncAlign and SyncRecord are the real ones in SyncAlign.h; delete this once those files use CCCreature.h.
#include <math.h>
#include <xmmintrin.h>
#include <Graphics/IAnimatableNode.h>
#include <CRules.h>
#include "RootMotion.h"
#include "SyncAlign.h"
#include "Quaternion.h"
class AnimCtl { public:
 virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
 virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
 virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
 virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
 virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
 virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
 virtual void vf18(); virtual void vf19(); virtual void vf1A(); virtual void vf1B();
 virtual void vf1C(); virtual void vf1D(); virtual void vf1E(); virtual Graphics::IAnimatableNode* vf1F(int);
};
struct AnimLink { int unk0; AnimCtl* ctl; };
class AnimNode { public: RootMotion* GetRootMotion() { return &rootMotion; } char pad0[0x18]; AnimLink* link; char pad1[0x80-0x1c]; RootMotion rootMotion; };
class CCAnimBase { public:
 virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
 virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
 virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
 virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
 virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
 virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
 virtual AnimNode* GetAnimation();
};
namespace SmartData { class Attribute { public: int Get(); int unk0; }; }
struct SyncPartnerInfo { CCCreature* owner; };
class CObj7B0 { public: char pad0[0x58]; short kind; };
class CCCreature { public:
 __forceinline void Rebase(Math::Vector4f* a, Math::Vector4f* b) { animIface.GetAnimation()->GetRootMotion()->Rebase(a,b); }
 union { char pad0[0x70]; struct { int unk0; SmartData::Attribute attr; }; };
 CCAnimBase animIface; char pad74[0x120-0x74]; Math::Vector4f unk120; Math::Vector4f unk130;
 char pad140[0x744-0x140]; char pad744[4]; int unk748; char pad74c[4];
 union { int* ptr750; SyncRecord* syncRecord; SyncPartnerInfo* info750; };
 char pad754[0x7b0-0x754]; CObj7B0* unk7B0;
};
