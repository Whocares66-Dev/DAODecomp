#pragma once
#include <math.h>
#include <xmmintrin.h>
#include <Graphics/IAnimatableNode.h>
#include <CRules.h>
struct Vector3 { float x,y,z; static float ToAngle(const Vector3&); };
namespace Math {
struct Vector4f : Vector3 {
 float w;
 static void* __cdecl SubHomogeneous(void*,void*,void*);
 static void* __cdecl AddHomogeneous(void*,void*,void*);
 static float* __cdecl NormalizedXYZ(float*,float*);
 __declspec(noalias) static Vector4f* __cdecl SubHomogeneous(Vector4f*,const Vector4f*,const Vector4f*);
};
}
class Quaternion {
public:
 float x,y,z,w;
 Quaternion(float x,float y,float z,float w):x(x),y(y),z(z),w(w) {}
 __forceinline Quaternion& operator=(const Quaternion& o) { x=o.x; y=o.y; z=o.z; w=o.w; return *this; }
 static void* __cdecl Slerp(void*,void*,void*,float);
 static Quaternion* FromYawPitchRoll(Quaternion* __restrict,float,float,float);
 static float Yaw(Quaternion*);
};
class RootMotion { public: void Rebase(Math::Vector4f*,Math::Vector4f*); char pad0[0x68]; unsigned char unk68,unk69,unk6a; };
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
class CCCreature;
struct SyncPartnerInfo { CCCreature* owner; };
struct SyncRecord {
 SyncRecord() { partner=0; rate=0.0f; partnerNode=0; ownRootNode=0; atGoal=0; dwarfOffset=1.0f; useNodes=0; }
 union { CCCreature* partner; CCCreature* owner; };
 Graphics::IAnimatableNode* partnerNode; Graphics::IAnimatableNode* ownRootNode;
 union { float rate; float unk0C; };
 unsigned char atGoal,useNodes; short unk12; float dwarfOffset;
};
class CObj7B0 { public: char pad0[0x58]; short kind; };
class CCCreature { public:
 __forceinline void Rebase(Math::Vector4f* a, Math::Vector4f* b) { animIface.GetAnimation()->GetRootMotion()->Rebase(a,b); }
 union { char pad0[0x70]; struct { int unk0; SmartData::Attribute attr; }; };
 CCAnimBase animIface; char pad74[0x120-0x74]; Math::Vector4f unk120; Math::Vector4f unk130;
 char pad140[0x744-0x140]; char pad744[4]; int unk748; char pad74c[4];
 union { int* ptr750; SyncRecord* syncRecord; SyncPartnerInfo* info750; };
 char pad754[0x7b0-0x754]; CObj7B0* unk7B0;
};
class SyncAlign { public:
 bool IsRatePositive(); bool IsRateNegative(); SyncAlign(CCCreature* owner); SyncRecord* GetRecord();
 void SetDwarfOffset(float value); static float s_dwarfOffset;
 void SetDwarfOffsetFromTable(unsigned int tableId,int rowId,unsigned int creatureId);
 void SetRate(float rate); void UpdateRecord();
 unsigned char StepToGoal(float,Math::Vector4f*,Quaternion*,Math::Vector4f*,Quaternion*,float,Math::Vector4f*,Quaternion*);
 void ReverseIfPositive(); void RefreshWithPartner(); int AreBothRatesStopped(); void AttachRecord(unsigned char flag);
 void AdjustRootMotion(float,Math::Vector4f*,Quaternion*,Math::Vector4f*,Quaternion*);
 void StopPartnerRate(); ~SyncAlign();
 int partnerId; int followerId; CCCreature* owner; SyncRecord* record;
};
