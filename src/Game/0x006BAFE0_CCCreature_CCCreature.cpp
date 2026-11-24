#include "Stub.h"
// Full destructor reconstruction: bases, owned resources, and reverse member cleanup.
#include "Messages/IObservable.h"  // verified class header (tools/adopt.py)
namespace SmartData { class NoMemberLookup; class InternalStorage; class ObserverNotification; template<class T,class A=NoMemberLookup,class B=InternalStorage,class C=ObserverNotification> class Attribute; }
#include "CGameObject.h"
#include "ItemPossessor.h"
#undef RegisterClass
#include <stddef.h>
void operator delete(void*) throw();
class CCCreature;
class CCArea;
class CCPlaceable;
class TlkString;
class CCreatureAttribute;
class ClassRank;
class EffectGUIInfo;
namespace ECBase {
class ECString;
template<class T> class ECDynArray { public: int unk0; T* first; T* last; T* end; void DestroyAll(bool); };
template<class T> class ECHashParams;
template<class K,class V,class P> class ECHashMap;
}
namespace std {
class wstring { public: int pad[5]; unsigned size; unsigned capacity; wstring(const wchar_t*); ~wstring(); };
template<class T> class vector { public: int pad[4]; void _Tidy() throw(); ~vector() { ((vector<void*>*)this)->_Tidy(); } };
template<> class vector<wstring> { public: int pad[4]; ~vector(); };
template<class T> class set { public: int pad[4]; ~set(); };
}
namespace Messages {
class MessageReceiver { public: virtual int* GetClassInfo(); virtual void* Clone(); virtual int RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int pad[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual ~MessageObserver(); virtual void OnNotify(void*); };

class Observable : public IObservable { public: virtual ~Observable(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*); int* observers; };
}
namespace SmartData {
class PointerMemberLookup;
template<class T> class IndexedPointerMemberLookup;
template<class T> class IndexedMemberLookup;
class NamedMemberLookup;

class IAttribute {
public:
 virtual void* FindMember(unsigned);
 virtual ~IAttribute();
 virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*);
 virtual void RemoveMember(unsigned);
 virtual unsigned char SetMemberName(void*,unsigned);
 virtual unsigned GetMemberId(void*);
};
}
namespace SmartData { template<> class Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> { public:
virtual ~Attribute();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual void vf20();
virtual void vf24();
virtual void vf28();
virtual void vf2C();
virtual void vf30();
virtual void vf34();
virtual void vf38();
virtual void vf3C();
virtual void vf40();
virtual void vf44();
virtual void vf48();
virtual void vf4C();
virtual void vf50();
virtual void vf54(unsigned int);
int pad[9]; void* GetAddress_0xC(); }; }
namespace SmartData { template<> class Attribute<TlkString,NoMemberLookup,InternalStorage,ObserverNotification> { public:
virtual ~Attribute();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual void vf20();
virtual void vf24();
virtual void vf28();
virtual void vf2C();
virtual void vf30();
virtual void vf34();
virtual void vf38();
virtual void vf3C();
virtual void vf40();
virtual void vf44();
virtual void vf48();
virtual void vf4C();
virtual void vf50();
virtual void vf54(unsigned int);
int pad[12]; void* GetAddress_0xC(); }; }
namespace SmartData { template<> class Attribute<ECBase::ECDynArray<CCreatureAttribute*>,IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute*>>,InternalStorage,ObserverNotification> { public:
virtual ~Attribute();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual void vf20();
virtual void vf24();
virtual void vf28();
virtual void vf2C();
virtual void vf30();
virtual void vf34();
virtual void vf38();
virtual void vf3C();
virtual void vf40();
virtual void vf44();
virtual void vf48();
virtual void vf4C();
virtual void vf50();
virtual void vf54(unsigned int);
int pad[6]; void* GetAddress_0xC(); }; }
namespace SmartData { template<> class Attribute<ECBase::ECDynArray<ClassRank*>,IndexedPointerMemberLookup<ECBase::ECDynArray<ClassRank*>>,InternalStorage,ObserverNotification> { public:
virtual ~Attribute();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual void vf20();
virtual void vf24();
virtual void vf28();
virtual void vf2C();
virtual void vf30();
virtual void vf34();
virtual void vf38();
virtual void vf3C();
virtual void vf40();
virtual void vf44();
virtual void vf48();
virtual void vf4C();
virtual void vf50();
virtual void vf54(unsigned int);
int pad[6]; void* GetAddress_0xC(); }; }
namespace SmartData { template<> class Attribute<ECBase::ECDynArray<EffectGUIInfo*>,IndexedPointerMemberLookup<ECBase::ECDynArray<EffectGUIInfo*>>,InternalStorage,ObserverNotification> { public:
virtual ~Attribute();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual void vf20();
virtual void vf24();
virtual void vf28();
virtual void vf2C();
virtual void vf30();
virtual void vf34();
virtual void vf38();
virtual void vf3C();
virtual void vf40();
virtual void vf44();
virtual void vf48();
virtual void vf4C();
virtual void vf50();
virtual void vf54(unsigned int);
int pad[6]; void* GetAddress_0xC(); }; }
namespace SmartData { template<> class Attribute<ECBase::ECDynArray<SmartData::Attribute<short> >,IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<short> >>,InternalStorage,ObserverNotification> { public:
virtual ~Attribute();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual void vf20();
virtual void vf24();
virtual void vf28();
virtual void vf2C();
virtual void vf30();
virtual void vf34();
virtual void vf38();
virtual void vf3C();
virtual void vf40();
virtual void vf44();
virtual void vf48();
virtual void vf4C();
virtual void vf50();
virtual void vf54(unsigned int);
int pad[6]; void* GetAddress_0xC(); }; }

namespace SmartData {
typedef ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> > MemberMap;
template<> class Attribute<MemberMap,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual ~Attribute(); virtual void* FindMember(unsigned); virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned); int pad[12]; };
class SmartObject : public Messages::MessageObserver, public Attribute<MemberMap,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual ~SmartObject(); };
}
class EffectsHolder { public: virtual ~EffectsHolder(); int unk4; };
class SEffectsHolder : public EffectsHolder { public: virtual ~SEffectsHolder(); };
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
 virtual ~CCObject();
 virtual unsigned char LoadPlacementFromStruct(void*,int);
 virtual void GetDebugString(void*);
 int pad78[(0xb8-0x78)/4];
 std::wstring tagText;
 int padD4[(0x440-0xd4)/4];
 CCArea* GetArea();
 void SetPlotGiver(bool);
};
class CCPlaceable { public: virtual ~CCPlaceable();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual void vf20();
virtual void vf24();
virtual void vf28();
virtual void vf2C();
virtual void vf30();
virtual void vf34();
virtual void vf38();
virtual void vf3C();
virtual void vf40();
virtual void vf44();
virtual void vf48();
virtual void vf4C();
virtual void vf50();
virtual void vf54();
virtual void vf58();
virtual void vf5C();
virtual void vf60();
virtual void vf64();
virtual void vf68();
virtual void vf6C();
virtual void vf70();
virtual void vf74();
virtual void vf78();
virtual void vf7C();
virtual void vf80();
virtual void vf84();
virtual void vf88();
virtual void vf8C();
virtual void vf90();
virtual void vf94();
virtual void vf98();
virtual void vf9C();
virtual void vfA0();
virtual void vfA4();
virtual void vfA8();
virtual void vfAC();
virtual void vfB0();
virtual void vfB4();
virtual void vfB8();
virtual void vfBC();
virtual void vfC0();
virtual void vfC4();
virtual void vfC8();
virtual void vfCC();
virtual void vfD0();
virtual void vfD4();
virtual void vfD8();
virtual void vfDC();
virtual void vfE0();
virtual void vfE4();
virtual void vfE8();
virtual void vfEC();
virtual void vfF0();
virtual void vfF4();
virtual void vfF8();
virtual void RemoveFromArea(); int pad4[(0x600-4)/4]; int unk600; };
class PortraitProperties : public Messages::MessageReceiver {};
class CCCreatureStats : public Messages::MessageReceiver {};
class PartyTactics : public Messages::MessageReceiver {};
class Equipment { public: virtual ~Equipment(); };
class Inventory { public: virtual ~Inventory(); };
class CAppearance { public: virtual ~CAppearance(); };
class CCCombatData { public: ~CCCombatData(); };
class PortraitRenderer { public: ~PortraitRenderer(); };
class PlayerSteering { public: ~PlayerSteering(); };
class PartLookAtController { public: int pad0[4]; virtual ~PartLookAtController() {} int pad14[12]; };
// Controller's vptr is at offset 0x10 in each 0x44-byte subobject.
class LookAt { public: int pad0[4]; PartLookAtController bodyController,headController,eyesController; };
class SubActionProgress { public: int unk0; SmartData::Attribute<float> progress; };
class SoundEmitter { public: int pad[0x60/4]; void StopAllInstances(); ~SoundEmitter(); };
class SoundEventInstance { public: ~SoundEventInstance(); };
class MovementController { public: int pad[0x100/4]; ~MovementController(); };
class MeleeRings { public: int pad[4]; ~MeleeRings(); };
class AttackRecordList { public: int pad[3]; ~AttackRecordList(); };
class SyncAlign { public: int pad[4]; ~SyncAlign(); };
class CCCreatureMember80C { public: int pad[0x44/4]; ~CCCreatureMember80C(); };
class CCCreatureMember9A4 { public: int pad[0x48/4]; ~CCCreatureMember9A4(); };
class CreaturePool { public: std::wstring name; };
class CreaturePoolRef { public: CreaturePool* ptr; ~CreaturePoolRef() { delete ptr; } };
class CCParty { public: bool Remove(unsigned,bool); bool RemoveFromPartyPool(unsigned,bool); };
class CCPlayer { public: int pad[0x58/4]; CCParty* party; };
class AIMaster { public: void ClearAILevel(CCCreature*); };
class ClientAIMaster { public: void UnregisterObject(CCCreature*); };
class CCModule { public: void RemoveNamedSlot(std::wstring*,unsigned); };
class CClientExoApp { public: int pad0[0xc4/4]; ClientAIMaster* clientAIMaster; int padC8[2]; CCPlayer* player; int padD4[(0x1ac-0xd4)/4]; AIMaster* aiMaster; CCPlaceable* GetPlaceableById(unsigned); CCModule* GetModule(); };
extern CClientExoApp* g_clientExoApp;
class CAmbientDialogManager { public: static CAmbientDialogManager* Get(); void Clear(unsigned,bool,int); };
class VfxManager { public: static VfxManager* Get(); void RemoveEffectsOfObject(unsigned,bool); };
class SoundManager { public: static SoundManager* Get(); void UnloadProject(std::wstring*,unsigned char); };
namespace GUI { class GUIFloatyLayer { public: void RemoveFloaty(unsigned*); }; }
class FloatyLayer { public: static GUI::GUIFloatyLayer* Get(); };
class FormPackage { public: static void ReleaseForCreatureTemplate(CCCreature*); };
namespace Core { class Vector { public: int pad[4]; template<class T> void VectorRemoveValue(const T*); }; }
class CCCreature : public CCObject, public ItemPossessor {
public:
 virtual ~CCCreature();
 virtual int* GetClassInfo();
 virtual int RegisterClass();
 virtual void SaveToStruct(void*);
 virtual int ReadFields(void*,void*,void*);
 virtual void* FindItemByTag(void*);
 virtual ItemMove TakeItemsByTag(void*,int);
 virtual int CountItemsByTag(void*);
 virtual int unk14();
 virtual ItemLocation* GetItemLocation();
 virtual void OnItemAdded(void*);
 virtual void OnItemRemoved(void*);
 void SetSelectionVfx(int,bool);
 void RemoveFromArea();
 void DestroyPhysicsController();
 void ReleaseAnimationState();
 static Core::Vector s_pendingCorpseIds;
 SmartData::Attribute<bool,SmartData::NoMemberLookup> isCreature; // +0x444
 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup> tag; // +0x454
 SmartData::Attribute<TlkString,SmartData::NoMemberLookup> description; // +0x47C
 SmartData::Attribute<int,SmartData::NoMemberLookup> rank; // +0x4B0
 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup> portrait; // +0x4C0
 SmartData::Attribute<bool,SmartData::NoMemberLookup> isHostile; // +0x4E8
 SmartData::Attribute<bool,SmartData::NoMemberLookup> isInParty; // +0x4F8
 SmartData::Attribute<bool,SmartData::NoMemberLookup> isDeadAttribute; // +0x508
 SmartData::Attribute<CCCreature*,SmartData::PointerMemberLookup> combatTarget; // +0x518
 SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>,SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute*>>> attributes; // +0x528
 SmartData::Attribute<ECBase::ECDynArray<ClassRank*>,SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ClassRank*>>> classRanks; // +0x544
 SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>,SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute*>>> heroicStats; // +0x560
 SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>,SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute*>>> heroicPartyStats; // +0x57C
 SmartData::Attribute<PortraitProperties*,SmartData::PointerMemberLookup> portraitProperties; // +0x598
 SmartData::Attribute<int,SmartData::NoMemberLookup> floatyType; // +0x5A8
 SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo*>,SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<EffectGUIInfo*>>> effectList; // +0x5B8
 SmartData::Attribute<bool,SmartData::NoMemberLookup> paralyzed; // +0x5D4
 SmartData::Attribute<bool,SmartData::NoMemberLookup> poisoned; // +0x5E4
 SmartData::Attribute<bool,SmartData::NoMemberLookup> canChangeEquipment; // +0x5F4
 SmartData::Attribute<bool,SmartData::NoMemberLookup> isSummonedCreature; // +0x604
 SmartData::Attribute<unsigned int,SmartData::NoMemberLookup> summonedCreatureId; // +0x614
 SmartData::Attribute<bool,SmartData::NoMemberLookup> inCombatAttribute; // +0x624
 SmartData::Attribute<unsigned int,SmartData::NoMemberLookup> equipmentLayout; // +0x634
 SmartData::Attribute<bool,SmartData::NoMemberLookup> canSwitchWeaponSets; // +0x644
 SmartData::Attribute<TlkString,SmartData::NoMemberLookup> currentAction; // +0x654
 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup> currentActionIcon; // +0x688
 SmartData::Attribute<TlkString,SmartData::NoMemberLookup> pendingAction; // +0x6B0
 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup> pendingActionIcon; // +0x6E4
 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short> >,SmartData::IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<short> >>> minimizedSkillHeaders; // +0x70C
 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short> >,SmartData::IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<short> >>> minimizedTalentHeaders; // +0x728
 SyncAlign syncAlign; // +0x744
 SmartData::Attribute<float,SmartData::NoMemberLookup> abilityUpkeepCost; // +0x754
 PlayerSteering* playerSteering; // +0x764
 LookAt* lookAt; // +0x768
 int pad76C[8];
 PortraitRenderer* portraitRenderer; // +0x78C
 unsigned bodyBagId; // +0x790
 int pad794[7];
 CAppearance* appearance; // +0x7B0
 int pad7B4[1];
 CAppearance* appearanceSnapshot; // +0x7B8
 int pad7BC[2];
 SmartData::Attribute<CCCreatureStats*,SmartData::PointerMemberLookup> stats; // +0x7C4
 int pad7D4[10];
 std::vector<void*> unk7FC; // +0x7FC
 CCCreatureMember80C lockedQueue; // +0x80C
 std::vector<void*> unk850; // +0x850
 int pad860[4];
 SoundEmitter soundEmitter; // +0x870
 SoundEmitter soundEmitter2; // +0x8D0
 int pad930[6];
 SoundEventInstance* unk948; // +0x948
 SoundEventInstance* unk94C; // +0x94C
 int pad950[3];
 SoundEventInstance* unk95C; // +0x95C
 SoundEventInstance* unk960; // +0x960
 int pad964[2];
 std::wstring soundSetName; // +0x96C
 std::wstring soundSetName_988; // +0x988
 CCCreatureMember9A4 soundSetData; // +0x9A4
 int pad9EC[17];
 MovementController movementController; // +0xA30
 int padB30[5];
 MeleeRings meleeRings; // +0xB44
 AttackRecordList attackRecords; // +0xB54
 CreaturePoolRef creaturePoolRef; // +0xB60
 SubActionProgress* subActionProgress; // +0xB64
 int padB68[2];
 SmartData::Attribute<bool,SmartData::NoMemberLookup> userSelected; // +0xB70
 int padB80[1];
 SmartData::Attribute<bool,SmartData::NoMemberLookup> canLevelUp; // +0xB84
 int padB94[1];
 std::vector<void*> ownedAreasOfEffect; // +0xB98
 std::vector<void*> triggerSet; // +0xBA8
 int padBB8[2];
 std::vector<void*> unkBC0; // +0xBC0
 int padBD0[4];
 SmartData::Attribute<Equipment*,SmartData::IndexedPointerMemberLookup<Equipment*>> equipment; // +0xBE0
 SmartData::Attribute<Inventory*,SmartData::IndexedPointerMemberLookup<Inventory*>> inventory; // +0xBF0
 SmartData::Attribute<PartyTactics*,SmartData::PointerMemberLookup> tactics; // +0xC00
 int padC10[2];
 std::set<int> perceivedIds; // +0xC18
 std::vector<void*> pendingHostilityChanged; // +0xC28
 int padC38[2];
 std::vector<void*> unkC40; // +0xC40
 int padC50[4];
 CCCombatData* combatData; // +0xC60
 int padC64[1];
 unsigned* interactionFloaty; // +0xC68
 int padC6C[13];
 std::vector<std::wstring> temporaryAnimationTrees; // +0xCA0
 int padCB0[1];
 SmartData::Attribute<bool,SmartData::NoMemberLookup> showAsAllyOnMap; // +0xCB4
};

template<class T, class A> __forceinline void DeleteAttribute(SmartData::Attribute<T*,A>& a) {
 if (a.Get()) { delete (T*)a.Get(); a.vf54(0); }
}
__forceinline void RemoveNamedMember(SmartData::IAttribute* self, void* name) { self->RemoveMember(self->GetMemberId(name)); }
// FUNCTION: 0x006BAFE0
CCCreature::~CCCreature() {
 ((ECBase::ECDynArray<void*>*)(((Stub*)&attributes)->GetAddress_0xC()))->DestroyAll(false);
 ((ECBase::ECDynArray<void*>*)(((Stub*)&classRanks)->GetAddress_0xC()))->DestroyAll(false);
 ((ECBase::ECDynArray<void*>*)(((Stub*)&heroicStats)->GetAddress_0xC()))->DestroyAll(false);
 ((ECBase::ECDynArray<void*>*)(((Stub*)&heroicPartyStats)->GetAddress_0xC()))->DestroyAll(false);
 ((ECBase::ECDynArray<void*>*)(((Stub*)&effectList)->GetAddress_0xC()))->DestroyAll(false);
 DeleteAttribute(portraitProperties);
 SetSelectionVfx(0,false);
 unsigned id = CGameObject_data.Get();
 CAmbientDialogManager::Get()->Clear(id,false,1);
 CCPlayer* player = g_clientExoApp->player;
 if (player && player->party) {
  CCParty* party = player->party;
  party->Remove(CGameObject_data.Get(),true);
  party->RemoveFromPartyPool(CGameObject_data.Get(),true);
 }
 if (CCObject::GetArea()) RemoveFromArea();
 void* corpseId = (void*)CGameObject_data.Get();
 s_pendingCorpseIds.VectorRemoveValue<void*>(&corpseId);
 if (bodyBagId != ~0u) {
  CCPlaceable* bag = g_clientExoApp->GetPlaceableById(bodyBagId);
  if (bag && bag->unk600) { bag->RemoveFromArea(); delete bag; }
 }
 if (appearance) { delete appearance; appearance=0; }
 if (appearanceSnapshot) { delete appearanceSnapshot; appearanceSnapshot=0; }
 DeleteAttribute(stats);
 AIMaster* ai = g_clientExoApp->aiMaster;
 if (ai) ai->ClearAILevel(this);
 CCModule* module=g_clientExoApp->GetModule();
 if (module) module->RemoveNamedSlot(&tagText,CGameObject_data.Get());
 DeleteAttribute(equipment);
 DeleteAttribute(inventory);
 if (combatData) { delete combatData; combatData=0; }
 DeleteAttribute(tactics);
 if (portraitRenderer) { delete portraitRenderer; portraitRenderer=0; }
 CCObject::SetPlotGiver(false);
 DestroyPhysicsController();
 if (playerSteering) { delete playerSteering; playerSteering=0; }
 if (lookAt) { delete lookAt; lookAt=0; }
 ReleaseAnimationState();
 unsigned objectId=CGameObject_data.Get();
 VfxManager::Get()->RemoveEffectsOfObject(objectId,false);
 delete subActionProgress;
 if (g_clientExoApp) { ClientAIMaster* ai = g_clientExoApp->clientAIMaster; if (ai) ai->UnregisterObject(this); }
 soundEmitter.StopAllInstances();
 soundEmitter2.StopAllInstances();
 if (soundSetName.size) SoundManager::Get()->UnloadProject(&soundSetName,false);
 if (unk948) { delete unk948; unk948=0; }
 if (unk94C) { delete unk94C; unk94C=0; }
 if (unk95C) { delete unk95C; unk95C=0; }
 if (unk960) { delete unk960; unk960=0; }
 { std::wstring name(L"ActionProgress"); RemoveNamedMember(this,&name); }
 if (interactionFloaty) { FloatyLayer::Get()->RemoveFloaty(interactionFloaty); interactionFloaty=0; }
 FormPackage::ReleaseForCreatureTemplate(this);
}
