#include "Stub.h"
#include <xmmintrin.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "Messages/MessageReceiver.h"
// Recovered dependency headers expose different partial vector declarations.
#define vector EffectVector
#define Stub EffectStub
#include "PlayerSteering.h"  // verified class header (tools/adopt.py)
#undef Stub
#undef vector
// Only MovementPath::world is used here. The real MovementPath.h pulls in the real <vector> and <string>, which this file's
// stand-in std::wstring/set/vector (left to convert, see dev/2026-11-24-class-Movement.md) cannot share.
namespace Pathfinding { class World; }
class MovementPath { public: char pad0[0xC]; Pathfinding::World* world; };
namespace SmartData { class NoMemberLookup; class InternalStorage; class ObserverNotification; template<class T, class A=NoMemberLookup, class B=InternalStorage, class C=ObserverNotification> class Attribute; }
#include "CGameObject.h"
class CCCreature;
class CCreatureAttribute;
class CCCreatureStats;
class PortraitProperties;
class Equipment;
class Inventory;
class PartyTactics;
class SubActionProgress;
class TlkString; class ClassRank; class EffectGUIInfo; class SyncAlign;
namespace ECBase { class ECString; template<class T> class ECDynArray; template<class K,class V,class P> class ECHashMap; template<class T> class ECHashParams; }
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring { public:
 int unk0; union { wchar_t* ptr; int buf[4]; } storage; unsigned size,capacity;
 wstring(const wchar_t*); ~wstring();
 const wchar_t* c_str() const { const wchar_t* p=storage.ptr; if(capacity<8) p=(wchar_t*)storage.buf; return p; }
};
template<class T> class set { public: int unk0,unk4,unk8; set(unsigned); ~set(); set& operator=(const set&); };
template<class T> class vector { public:
 int unk0; T* first; T* last; T* end;
 struct iterator { vector* container; T* where; };
 iterator* insert(iterator* result, vector* container, T* where, const T* value);
 unsigned size() { return first==0 ? 0 : (unsigned)(last-first); }
 unsigned capacity() { return first==0 ? 0 : (unsigned)(end-first); }
 __forceinline void push_back(T value) {
  unsigned n=size(); if(n<capacity()) { T* p=last; *p=value; last=p+1; }
  else { T* where=last; if(first>where) _invalid_parameter_noinfo(); iterator result; insert(&result,this,where,&value); }
 }
};
}
namespace CreatureProperties { extern unsigned s_defaultPropertyCount; }
namespace SmartData {
class IAttribute;
template<> class Attribute<int> { public:
 virtual void* FindMember(unsigned); virtual ~Attribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void vslot18(); virtual void vf1C(); virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vf2C(); virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vf3C(); virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vf4C(); virtual void vslot50(); virtual void Set(int);
 int unk4,unk8,unkC;
 int Get();
};
template<> class Attribute<bool> { public:
 virtual void* FindMember(unsigned); virtual ~Attribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void vslot18(); virtual void vf1C(); virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vf2C(); virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vf3C(); virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vf4C(); virtual void vslot50(); virtual void Set(bool);
 int unk4,unk8,unkC;
 bool Get();
};
template<> class Attribute<ECBase::ECString> { public:
 virtual void* FindMember(unsigned); virtual ~Attribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void vslot18(); virtual void vf1C(); virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vf2C(); virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vf3C(); virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vf4C(); virtual void vslot50(); virtual void Set(ECBase::ECString);
 int unk4,unk8,unkC;
 ECBase::ECString Get();
};
template<> class Attribute<TlkString> { public:
 virtual void* FindMember(unsigned); virtual ~Attribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void vslot18(); virtual void vf1C(); virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vf2C(); virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vf3C(); virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vf4C(); virtual void vslot50(); virtual void Set(TlkString);
 int unk4,unk8,unkC;
 TlkString Get();
};
template<> class Attribute<CCCreature*> { public:
 virtual void* FindMember(unsigned); virtual ~Attribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void vslot18(); virtual void vf1C(); virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vf2C(); virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vf3C(); virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vf4C(); virtual void vslot50(); virtual void Set(CCCreature*);
 int unk4,unk8,unkC;
 CCCreature* Get();
};
template<> class Attribute<ECBase::ECDynArray<ClassRank*>> { public:
 virtual void* FindMember(unsigned); virtual ~Attribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void vslot18(); virtual void vf1C(); virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vf2C(); virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vf3C(); virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vf4C(); virtual void vslot50(); virtual void Set(ECBase::ECDynArray<ClassRank*>);
 int unk4,unk8,unkC;
 ECBase::ECDynArray<ClassRank*> Get();
};
template<> class Attribute<ECBase::ECDynArray<CCreatureAttribute*>> { public:
 virtual void* FindMember(unsigned); virtual ~Attribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void vslot18(); virtual void vf1C(); virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vf2C(); virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vf3C(); virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vf4C(); virtual void vslot50(); virtual void Set(ECBase::ECDynArray<CCreatureAttribute*>);
 int unk4,unk8,unkC;
 ECBase::ECDynArray<CCreatureAttribute*> Get();
};
template<> class Attribute<PortraitProperties*> { public:
 virtual void* FindMember(unsigned); virtual ~Attribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void vslot18(); virtual void vf1C(); virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vf2C(); virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vf3C(); virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vf4C(); virtual void vslot50(); virtual void Set(PortraitProperties*);
 int unk4,unk8,unkC;
 PortraitProperties* Get();
};
template<> class Attribute<ECBase::ECDynArray<EffectGUIInfo*>> { public:
 virtual void* FindMember(unsigned); virtual ~Attribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void vslot18(); virtual void vf1C(); virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vf2C(); virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vf3C(); virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vf4C(); virtual void vslot50(); virtual void Set(ECBase::ECDynArray<EffectGUIInfo*>);
 int unk4,unk8,unkC;
 ECBase::ECDynArray<EffectGUIInfo*> Get();
};
template<> class Attribute<ECBase::ECDynArray<SmartData::Attribute<short>>> { public:
 virtual void* FindMember(unsigned); virtual ~Attribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void vslot18(); virtual void vf1C(); virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vf2C(); virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vf3C(); virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vf4C(); virtual void vslot50(); virtual void Set(ECBase::ECDynArray<SmartData::Attribute<short>>);
 int unk4,unk8,unkC;
 ECBase::ECDynArray<SmartData::Attribute<short>> Get();
};
template<> class Attribute<float> { public:
 virtual void* FindMember(unsigned); virtual ~Attribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void vslot18(); virtual void vf1C(); virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vf2C(); virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vf3C(); virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vf4C(); virtual void vslot50(); virtual void Set(float);
 int unk4,unk8,unkC;
 float Get();
};
template<> class Attribute<CCCreatureStats*> { public:
 virtual void* FindMember(unsigned); virtual ~Attribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void vslot18(); virtual void vf1C(); virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vf2C(); virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vf3C(); virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vf4C(); virtual void vslot50(); virtual void Set(CCCreatureStats*);
 int unk4,unk8,unkC;
 CCCreatureStats* Get();
};
template<> class Attribute<Equipment*> { public:
 virtual void* FindMember(unsigned); virtual ~Attribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void vslot18(); virtual void vf1C(); virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vf2C(); virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vf3C(); virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vf4C(); virtual void vslot50(); virtual void Set(Equipment*);
 int unk4,unk8,unkC;
 Equipment* Get();
};
template<> class Attribute<Inventory*> { public:
 virtual void* FindMember(unsigned); virtual ~Attribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void vslot18(); virtual void vf1C(); virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vf2C(); virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vf3C(); virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vf4C(); virtual void vslot50(); virtual void Set(Inventory*);
 int unk4,unk8,unkC;
 Inventory* Get();
};
template<> class Attribute<PartyTactics*> { public:
 virtual void* FindMember(unsigned); virtual ~Attribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void vslot18(); virtual void vf1C(); virtual void vslot20(); virtual void vslot24(); virtual void vslot28(); virtual void vf2C(); virtual void vslot30(); virtual void vslot34(); virtual void vslot38(); virtual void vf3C(); virtual void vslot40(); virtual void vslot44(); virtual void vslot48(); virtual void vf4C(); virtual void vslot50(); virtual void Set(PartyTactics*);
 int unk4,unk8,unkC;
 PartyTactics* Get();

};
}
extern "C" void __cdecl _invalid_parameter_noinfo();
unsigned __cdecl Crc32Wide(const void*,int);
class CAppearance { int pad[0x1f0/4]; public: CAppearance(); };
class SoundEventInstance { int pad[0xc8/4]; public: SoundEventInstance(); };
class CCCreatureStats { int pad[0x1c0/4]; public: CCCreatureStats(CCCreature*); };
class CCreatureAttribute { int pad[0x98/4]; public: CCreatureAttribute(); };
class CCCombatData { int pad[0x78/4]; public: CCCombatData(); };
class SoundEmitter { public: void AttachInstance(SoundEventInstance*); };
class PortraitProperties { int pad[0x80/4]; public: PortraitProperties(); };
class Equipment { public: int pad[0x10/4]; SmartData::Attribute<unsigned> activeWeaponSet; int pad20[0x38/4]; Equipment(CCCreature*); };
class Inventory { int pad[0x54/4]; public: Inventory(unsigned,int,int); };
class MovementController { public: int pad0[4]; MovementPath* path; MovementPath* primaryPath; int pad18[(0x100-0x18)/4]; __forceinline void InitWorld(Pathfinding::World* world) { MovementPath*& current=path; MovementPath* primary=primaryPath; primary->world=world; current=primaryPath; } };
class CClientExoApp { public: int pad[0x118/4]; Pathfinding::World* pathfindingWorld; };
extern CClientExoApp* g_clientExoApp;
struct __declspec(align(16)) Vec4f { union { struct { float x,y,z,w; }; __m128 data; }; Vec4f() {} __forceinline Vec4f& operator=(const Vec4f& other) { data=other.data; return *this; } };
class CCCreature : public CGameObject { public:
 virtual void vslot29();
 virtual void vslot30();
 virtual void OnPositionChanged(const Vec4f*,bool);
 virtual void OnOrientationChanged();
 virtual void vslot33();
 virtual void vslot34();
 virtual void vslot35();
 virtual void vslot36();
 virtual void vslot37();
 virtual void vslot38();
 virtual void vslot39();
 virtual void vslot40();
 virtual void vslot41();
 virtual void vslot42();
 virtual void vslot43();
 virtual void vslot44();
 virtual void vslot45();
 virtual void vslot46();
 virtual void vslot47();
 virtual void vslot48();
 virtual void vslot49();
 virtual void vslot50();
 virtual void vslot51();
 virtual void vslot52();
 virtual void vslot53();
 virtual void vslot54();
 virtual void vslot55();
 virtual void vslot56();
 virtual void vslot57();
 virtual void vslot58();
 virtual void vslot59();
 virtual void vslot60();
 virtual void vslot61();
 virtual void vslot62();
 virtual void vslot63();
 virtual void vslot64();
 virtual void vslot65();
 virtual void vslot66();
 virtual void vslot67();
 virtual void vslot68();
 virtual void vslot69();
 virtual void vslot70();
 virtual void vslot71();
 virtual void vslot72();
 virtual void vslot73();
 virtual void vslot74();
 virtual void vslot75();
 virtual void vslot76();
 virtual void vslot77();
 virtual void vslot78();
 virtual void vslot79();
 virtual void vslot80();
 virtual void vslot81();
 virtual void vslot82();
 virtual void vslot83();
 virtual void vslot84();
 virtual void vslot85();
 virtual void vslot86();
 virtual void vslot87();
 virtual void vslot88();
 virtual void vslot89();
 virtual void vslot90();
 virtual void vslot91();
 virtual void vslot92();
 virtual SubActionProgress* GetOrCreateSubActionProgress();
 virtual void vslot94();
 virtual void vslot95();
 virtual void vslot96();
 virtual void vslot97();
 virtual void vslot98();
 virtual void vslot99();
 virtual void vslot100();
 virtual void vslot101();
 virtual void vslot102();
 virtual void vslot103();
 virtual void vslot104();
 virtual void vslot105();
 virtual void vslot106();
 virtual void vslot107();
 virtual void vslot108();
 virtual void vslot109();
 virtual void vslot110();
 virtual void vslot111();
 virtual void vslot112();
 virtual void vslot113();
 virtual void vslot114();
 virtual void vslot115();
 virtual void vslot116();
 virtual void vslot117();
 virtual void vslot118();
 char receiverPad[8]; // 0x18
 char pad20[0x14];
 SmartData::Attribute<int> members; // 0x34
 char pad44[0xDC];
 Vec4f position; // 0x120
 char pad130[0x12A];
 unsigned char isPlotGiver; // 0x25A
 char pad25B[0x1E9];
 SmartData::Attribute<bool> isCreature; // 0x444
 SmartData::Attribute<ECBase::ECString> tag; // 0x454
 char pad464[0x18];
 SmartData::Attribute<TlkString> description; // 0x47C
 char pad48C[0x24];
 SmartData::Attribute<int> rank; // 0x4B0
 SmartData::Attribute<ECBase::ECString> portrait; // 0x4C0
 char pad4D0[0x18];
 SmartData::Attribute<bool> isHostile; // 0x4E8
 SmartData::Attribute<bool> isInParty; // 0x4F8
 SmartData::Attribute<bool> isDeadAttribute; // 0x508
 SmartData::Attribute<CCCreature*> combatTarget; // 0x518
 Stub attributes; // 0x528
 char pad529[0x1B];
 SmartData::Attribute<ECBase::ECDynArray<ClassRank*>> classRanks; // 0x544
 char pad554[0xC];
 SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>> heroicStats; // 0x560
 char pad570[0xC];
 SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>> heroicPartyStats; // 0x57C
 char pad58C[0xC];
 SmartData::Attribute<PortraitProperties*> portraitProperties; // 0x598
 SmartData::Attribute<int> floatyType; // 0x5A8
 SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo*>> effectList; // 0x5B8
 char pad5C8[0xC];
 SmartData::Attribute<bool> paralyzed; // 0x5D4
 SmartData::Attribute<bool> poisoned; // 0x5E4
 SmartData::Attribute<bool> canChangeEquipment; // 0x5F4
 SmartData::Attribute<bool> isSummonedCreature; // 0x604
 SmartData::Attribute<unsigned> summonedCreatureId; // 0x614
 SmartData::Attribute<bool> inCombatAttribute; // 0x624
 SmartData::Attribute<unsigned> equipmentLayout; // 0x634
 SmartData::Attribute<bool> canSwitchWeaponSets; // 0x644
 SmartData::Attribute<TlkString> currentAction; // 0x654
 char pad664[0x24];
 SmartData::Attribute<ECBase::ECString> currentActionIcon; // 0x688
 char pad698[0x18];
 SmartData::Attribute<TlkString> pendingAction; // 0x6B0
 char pad6C0[0x24];
 SmartData::Attribute<ECBase::ECString> pendingActionIcon; // 0x6E4
 char pad6F4[0x18];
 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short>>> minimizedSkillHeaders; // 0x70C
 char pad71C[0xC];
 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short>>> minimizedTalentHeaders; // 0x728
 char pad738[0x1C];
 SmartData::Attribute<float> abilityUpkeepCost; // 0x754
 PlayerSteering* playerSteering; // 0x764
 char pad768[0x30];
 int unk798; // 0x798
 char pad79C[0x14];
 CAppearance* appearance; // 0x7B0
 char pad7B4[0x4];
 CAppearance* appearanceSnapshot; // 0x7B8
 int unk7BC; // 0x7BC
 char pad7C0[0x4];
 SmartData::Attribute<CCCreatureStats*> stats; // 0x7C4
 unsigned char charType; // 0x7D4
 char pad7D5[0x3];
 int unk7D8; // 0x7D8
 int unk7DC; // 0x7DC
 char pad7E0[0x4];
 int unk7E4; // 0x7E4
 int package; // 0x7E8
 int packageAI; // 0x7EC
 int stealthMode; // 0x7F0
 float stealthRadius; // 0x7F4
 char pad7F8[0x78];
 SoundEmitter soundEmitter; // 0x870
 char pad871[0xC7];
 int mainHandSoundMaterial; // 0x938
 int offHandSoundMaterial; // 0x93C
 char pad940[0x8];
 SoundEventInstance* snd948; // 0x948
 SoundEventInstance* snd94C; // 0x94C
 char pad950[0x8];
 unsigned char unk958; // 0x958
 char pad959[0x3];
 SoundEventInstance* snd95C; // 0x95C
 SoundEventInstance* snd960; // 0x960
 char pad964[0x8C];
 Vec4f vel9F0; // 0x9F0
 float unkA00; // 0xA00
 float updateTimer; // 0xA04
 char padA08[0x28];
 MovementController movementController;
 char padB30[0x34];
 SubActionProgress* subActionProgress; // 0xB64
 char padB68[0x4];
 unsigned char surfaceSoundRow; // 0xB6C
 unsigned char unkB6D; // 0xB6D
 char padB6E[0x2];
 SmartData::Attribute<bool> userSelected; // 0xB70
 bool seenByParty; // 0xB80
 char padB81[0x3];
 SmartData::Attribute<bool> canLevelUp; // 0xB84
 char padB94[0x3C];
 int treasureCategory; // 0xBD0
 int combatantType; // 0xBD4
 int canDiePermanently; // 0xBD8
 int unkBDC; // 0xBDC
 SmartData::Attribute<Equipment*> equipment; // 0xBE0
 SmartData::Attribute<Inventory*> inventory; // 0xBF0
 SmartData::Attribute<PartyTactics*> tactics; // 0xC00
 int unkC10; // 0xC10
 int unkC14; // 0xC14
 std::set<unsigned> perceivedIds; // 0xC18
 char padC24[0x19];
 bool effectsDirty; // 0xC3D
 char padC3E[0x12];
 int unkC50; // 0xC50
 int spawnEventSent; // 0xC54
 int loading; // 0xC58
 unsigned char unkC5C; // 0xC5C
 char padC5D[0x3];
 CCCombatData* combatData; // 0xC60
 char padC64[0x50];
 SmartData::Attribute<bool> showAsAllyOnMap; // 0xCB4
 char padCC4[0x28];
 int approachTimer; // 0xCEC
 bool approachTimerActive; // 0xCF0
 void InitMembers(); void SetCombatState(int); __forceinline unsigned InventoryOwnerId() { unsigned result=CGameObject_data.Get(); _ReadWriteBarrier(); return result; }
};
// FUNCTION: 0x006B4070
void CCCreature::InitMembers() {
 ((Messages::MessageReceiver*)((char*)this+0x18))->RegisterClass();
 playerSteering=new PlayerSteering(this);
 appearance=new CAppearance;
 appearanceSnapshot=0; unk7BC=0; unk798=1; subActionProgress=0; surfaceSoundRow=0; unkB6D=0;
 userSelected.Set(false); seenByParty=false; isPlotGiver=0; canLevelUp.Set(false);
 unk7D8=200000; unk7DC=0; unk7E4=0; package=0; packageAI=0; charType=255; stealthMode=0;
 snd948=new SoundEventInstance; snd94C=new SoundEventInstance; snd960=new SoundEventInstance; snd95C=new SoundEventInstance;
 soundEmitter.AttachInstance(snd948); soundEmitter.AttachInstance(snd94C); soundEmitter.AttachInstance(snd95C); soundEmitter.AttachInstance(snd960);
 Vec4f zero;
 zero.x=0.0; mainHandSoundMaterial=-1; zero.y=0.0; offHandSoundMaterial=-1; zero.z=0.0; unk958=0;
 vel9F0=zero; unkA00=1.0f; updateTimer=0.0f;
 stats.Set(new CCCreatureStats(this));
 unsigned i=0;
 if(CreatureProperties::s_defaultPropertyCount>0) {
  std::vector<CCreatureAttribute*>* a=((std::vector<CCreatureAttribute*>*)(attributes.GetAddress_0xC()));
  do { a->push_back(new CCreatureAttribute); ++i; } while(i<CreatureProperties::s_defaultPropertyCount);
 }
 equipment.Set(new Equipment(this));
 inventory.Set(new Inventory(InventoryOwnerId(),9,12));
 combatData=new CCCombatData;
 treasureCategory=0; combatantType=0; unkC10=0; unkC14=0; canDiePermanently=0;
 if(g_clientExoApp) { Pathfinding::World* world=g_clientExoApp->pathfindingWorld; _ReadWriteBarrier(); movementController.InitWorld(world); }
 stealthRadius=3.0f; unkBDC=-1; charType=0; stealthMode=0; unkC50=0; spawnEventSent=0; unkC5C=255; loading=0;
 { std::set<int> empty(-1); perceivedIds=*(std::set<unsigned>*)&empty; }
 SetCombatState(0);
 if(g_clientExoApp) { OnPositionChanged(&position,false); OnOrientationChanged(); }
 approachTimerActive=false; approachTimer=0;
 portraitProperties.Set(new PortraitProperties);
 effectsDirty=true; abilityUpkeepCost.Set(0.0f);
 SmartData::Attribute<int>* memberLookup;
 { std::wstring name(L"IsCreature"); memberLookup=&members; unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&isCreature); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"Description"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&description); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"Rank"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&rank); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"Portrait"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&portrait); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"PortraitProperties"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&portraitProperties); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"IsHostile"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&isHostile); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"IsInParty"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&isInParty); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"IsDead"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&isDeadAttribute); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"Attributes"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&attributes); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"ClassRanks"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&classRanks); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"HeroicStats"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&heroicStats); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"HeroicPartyStats"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&heroicPartyStats); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"FloatyType"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&floatyType); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"CombatTarget"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&combatTarget); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"EffectList"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&effectList); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"Paralyzed"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&paralyzed); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"Poisoned"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&poisoned); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"CanChangeEquipment"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&canChangeEquipment); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"IsSummonedCreature"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&isSummonedCreature); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"SummonedCreatureID"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&summonedCreatureId); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"Stats"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&stats); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"Equipment"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&equipment); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"ActiveWeaponSet"); void* value=&equipment.Get()->activeWeaponSet; unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,value); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"ActionProgress"); SubActionProgress* value=GetOrCreateSubActionProgress(); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,(char*)value+4); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"Tactics"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&tactics); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"UserSelected"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&userSelected); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"CanLevelUp"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&canLevelUp); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"PortraitLevelUp"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&canLevelUp); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"InCombat"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&inCombatAttribute); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"EquipmentLayout"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&equipmentLayout); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"CanSwitchWeaponSets"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&canSwitchWeaponSets); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"CurrentAction"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&currentAction); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"CurrentActionIcon"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&currentActionIcon); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"PendingAction"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&pendingAction); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"PendingActionIcon"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&pendingActionIcon); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"ShowAsAllyOnMap"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&showAsAllyOnMap); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"MinimizedSkillHeaders"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&minimizedSkillHeaders); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"MinimizedTalentHeaders"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&minimizedTalentHeaders); memberLookup->SetMemberName(&name,key); }
 { std::wstring name(L"AbilityUpkeepCost"); unsigned key=Crc32Wide(name.c_str(),name.size); memberLookup->AddMember(key,&abilityUpkeepCost); memberLookup->SetMemberName(&name,key); }
 vf68();
}


