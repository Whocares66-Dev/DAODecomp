#include "CGameObject.h"
#pragma once
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
// The supplied SEffectsHolder, Resources, FrameBufferEffects and Messages
// headers contain incompatible duplicate stand-ins. Declarations below retain
// their virtual order and the member sizes required by this destructor.
class CGameEffect;
class EffectList { public: ~EffectList(); };
class EffectMatcherVector;
namespace std { template<class T> class vector { public:
 vector(unsigned int); void _Tidy() throw(); ~vector() { ((vector<void*>*)this)->_Tidy(); }
 int unk00; T* first; T* last; T* end;
 __forceinline unsigned size() const { return first ? last-first : 0; }
 __forceinline T& at(unsigned i);
 void _Tidy(int);
}; }
class EffectsHolder { public:
 virtual ~EffectsHolder() {} virtual EffectList* vf04(); virtual int vf08(); virtual unsigned int GetDefaultEffectFlags();
 void RemoveMatchingEffects(EffectMatcherVector*, bool);
 unsigned char notify; unsigned char immediate;
};
class SEffectsHolder : public EffectsHolder {
public:
    virtual void UpdateEffects();  // new slot 4, matched, 0x007A1800
    virtual void ApplyAllEffects(unsigned char param_1);  // new slot 5, matched, 0x007A17D0
    virtual void RemoveAllEffects();  // new slot 6, matched, 0x007A1710
    virtual void QueueEffectAnimation(CGameEffect* param_2);  /* new slot 7, not yet matched, named after CCObject::QueueEffectAnimation */
    virtual unsigned int Get() = 0;
    virtual unsigned char GetObjectType() = 0;
    virtual void RunEventScript(int event_id) = 0;
    virtual void* GetObjectTimer() = 0;
    virtual void PlayAnimation(unsigned int animId);  /* new slot 12, not yet matched, named after CCObject::PlayAnimation */
    virtual void MarkEffectsDirty();  /* new slot 13, not yet matched, named after CCCreature::MarkEffectsDirty */
    virtual /*?*/ void SetControllerInteractionCount(/* signature not read: see the disassembly */);  /* new slot 14, not yet matched, named after CCCreature::SetControllerInteractionCount */
    virtual int CreateVisualForEffect(void* effect);  /* new slot 15, not yet matched, named after CCArea::CreateVisualForEffect */
    virtual int CreateVisual(int a0, int a1, int a2, int a3, int a4);  // new slot 16, matched, 0x00689AA0
    virtual void RemoveVfx(int handle, int immediate);  /* new slot 17, not yet matched, named after CCObject::RemoveVfx */
    virtual void ApplyCameraShake(void* effect);  /* new slot 18, not yet matched, named after CCObject::ApplyCameraShake */
    virtual void SetAnimationPaused(unsigned char paused);  /* new slot 19, not yet matched, named after CCObject::SetAnimationPaused */
    virtual void ApplyDeathEffect();  // new slot 20, matched, 0x007A1A40
    virtual void RemoveDeathEffects();  // new slot 21, matched, 0x007A0D30
    virtual void SetMovementSpeedMultiplier(float value);  /* new slot 22, not yet matched, named after CCCreature::SetMovementSpeedMultiplier */
    virtual void SetFadeScale(float value);  /* new slot 23, not yet matched, named after CCObject::SetFadeScale */
    virtual int GetAnimation();  /* new slot 24, not yet matched, named after CCObject::GetAnimation */
    virtual int GetModelLodLevel();  /* new slot 25, not yet matched, named after CCObject::GetModelLodLevel */
    virtual unsigned char IsNotDeathblowing();  /* new slot 26, not yet matched, named after CCObject::IsNotDeathblowing */
    virtual int IsActive();  /* new slot 27, not yet matched, named after CCObject::IsActive */
    virtual void SEffectsHolder_OnSyncEffectApplied(CGameEffect* effect);  /* new slot 28, not yet matched, named after CCCreature::SEffectsHolder_OnSyncEffectApplied */
    virtual void SEffectsHolder_OnSyncEffectRemoved(void* effect);  /* new slot 29, not yet matched, named after CCCreature::SEffectsHolder_OnSyncEffectRemoved */
    virtual void SEffectsHolder_OnDeath();  /* new slot 30, not yet matched, named after CCCreature::SEffectsHolder_OnDeath */
    virtual void SEffectsHolder_OnRevive();  /* new slot 31, not yet matched, named after CCCreature::SEffectsHolder_OnRevive */
    virtual void SEffectsHolder_SetAbilityUpkeepCost(float value);  /* new slot 32, not yet matched, named after CCCreature::SEffectsHolder_SetAbilityUpkeepCost */
    virtual void ReadFromSave(void* a, void* b, void* c);  // new slot 33, matched, 0x0079F220
    virtual ~SEffectsHolder() {}


    void WriteToSave(void* saveStruct);
    SEffectsHolder();
    bool HasTopDeathEffect(bool requireFlag3);
    bool HasEffectOfType(int type);
    void StartHeldVisualEffect(int effectId);
    void StopAllEffectVisuals();
    void StopEffectVisualsMatching(EffectMatcherVector* filter);
    void RemoveAllEffectsAndDropQuiet();
    void RemoveEffectById(int effectId);
    int AddEffect(void* effect);
};


#include "Messages/MessageReceiver.h"
namespace std {
class wstring { public: int pad[7]; wstring(const wchar_t*); ~wstring(); };
template<> class vector<wstring> { public: int unk0; wstring *first,*last,*end; ~vector(); };
template<class T> class list { public: int pad[4]; ~list() throw(); };
template<class T> class allocator { public: __forceinline void deallocate(T* p,unsigned n) { ::operator delete(p); } };
template<class K,class V> class map {
public:
 struct Node { Node *left,*parent,*right; };
 struct iterator { map* owner; Node* node; iterator(map* m,Node* n):owner(m),node(n){} };
 allocator<Node> nodeAllocator; Node* head; unsigned count;
 iterator erase(iterator,iterator);
 void clear();
 __forceinline ~map() { _Tidy(); }
 __forceinline void _Tidy() { erase(iterator(this,head->left),iterator(this,head)); nodeAllocator.deallocate(head,1); head=0; count=0; }
};
}
namespace ECBase {
class ECString : public std::wstring { public: void Assign(const wchar_t*); };
template<class T> class ECDynArray : public std::vector<T> {};
template<class K> struct ECHashParams {};
template<class K,class V,class P> class ECHashMap { public: int pad[13]; };
}
namespace Messages {
class Observer { public: virtual void OnNotify(void*)=0; virtual void OnNotifierDestroyed(void*); virtual ~Observer(); std::vector<void*> observed; };
class MessageObserver : public MessageReceiver,public Observer { public: virtual void OnNotify(void*); virtual ~MessageObserver(); };
class Observable { public: virtual ~Observable(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*); void* observers; };
}
namespace SmartData {
class IAttribute {
public:
 virtual void* FindMember(unsigned)=0; virtual ~IAttribute(); virtual int HasMember(unsigned);
 virtual void AddMember(unsigned,void*)=0; virtual void RemoveMember(unsigned)=0; virtual unsigned char SetMemberName(void*,unsigned)=0;
 virtual unsigned GetMemberId(void*); virtual void* GetMemberName(unsigned)=0; virtual void vf20()=0;
 virtual void NotifyObservers()=0; virtual void SetFromText(void*)=0; virtual void* GetTextInto(void*)=0; virtual void* GetText(void*)=0;
 virtual double GetNumber()=0; virtual int* GetTypeTag()=0; virtual bool SetFromAttribute(void*)=0; virtual int GetMemberCount();
 virtual void* CreateMemberIterator(); virtual void vf48(); virtual void* GetOwner(); virtual void RefreshData();
};
class NamedMemberLookup;
template<> class Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> { public: virtual ~Attribute(); int pad[9]; };
typedef ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> > AttributeMap;
template<> class Attribute<AttributeMap,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute,public Messages::Observable {
public:
 virtual ~Attribute(); virtual void* FindMember(unsigned);
 virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned);
 virtual void* GetMemberName(unsigned); virtual void vf20();
 virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*);
 virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*);
 virtual void* CreateMemberIterator();
 int pad[12];
};
class SmartObject : public Messages::MessageObserver,public Attribute<AttributeMap,NamedMemberLookup,InternalStorage,ObserverNotification> {
public: virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone(); virtual int RegisterClass(); virtual ~SmartObject(); virtual void* GetOwner();
};
class TokenData { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual unsigned GetToken(const std::wstring&); };
class TokenManager { public: int unk0; TokenData data; static TokenManager* Get(); void* GetObject(unsigned); void ClearObject(unsigned);

};
}
class CResGFF { public: virtual ~CResGFF(); int pad[0x2c]; };
class CResARE : public CResGFF {};
class CCCreature { public: int pad[0xa14/4]; int pooledVfxId; };
class CCObject { public: virtual ~CCObject(); virtual void SetId(unsigned); virtual void vf08(); virtual void vf0C(); virtual CCCreature* AsCreature(); };
class CGameObjectArray { public: bool RemoveObject(unsigned); };
class CClientExoApp { public: int pad[0xcc/4]; CGameObjectArray* objectArray; CCObject* GetObjectById(unsigned); };
extern CClientExoApp* g_clientExoApp;
class VfxManager { public: static VfxManager* Get(); void Remove(unsigned,bool); void RemoveEffectsOfObject(unsigned,bool); void ReleaseListedEffects(); };
namespace Graphics { class ISceneInstance; }
class EclipseGame { public: static EclipseGame* Get(); void DestroyScene(Graphics::ISceneInstance*); };
class CScriptEvent { public: virtual ~CScriptEvent(); };
class ObjectTimer { public: ~ObjectTimer(); };
class CPhysicsTriggerReport { public: virtual ~CPhysicsTriggerReport(); };
namespace EC { class ChunkManager { public: virtual ~ChunkManager(); }; }
namespace Renderer { class FrameBufferEffects { public: ~FrameBufferEffects(); static void ClearAreaColorCurve(); }; }
class ExploredAreaMap { public: ~ExploredAreaMap(); };
class PooledList { public: PooledList* list; ~PooledList(); };
namespace stdext { template<class K,class V> class hash_map { public: int pad[0x48/4]; ~hash_map(); }; }
class NamedHashMap : public stdext::hash_map<std::wstring,void*> { public: void ClearAndDeleteValues(); };
class ScriptVariableTable { public: int pad[0xd4/4]; ~ScriptVariableTable(); };
namespace Multithreading { template<class T> class SynchSafePointer { public: T* p; void Release(); ~SynchSafePointer() { Release(); } }; }
class ResourceHandle { public: Multithreading::SynchSafePointer<int> ptr; int unk4; };
class Resources { public: void* resource; void Release(); ~Resources() { Release(); } };
template<class K,class V> class Map { public: std::map<K,V> map; int padC[2]; V defaultValue; };
class KDCreatureNode;
class EventListenerEntry;
class CCArea : public CGameObject,public CResARE,public SEffectsHolder,public SmartData::SmartObject {
public:
 struct PooledVfx { unsigned handle,object,unk8; };
 struct StageEntry;
 struct CreatureTreeEntry;
 static PooledVfx s_emptyPooledVfx;
 virtual ~CCArea(); virtual int vf08(); virtual void* AsEffectsHolder(); virtual void GetDebugString(void*);
 virtual unsigned Get(); virtual unsigned char GetObjectType(); virtual void RunEventScript(int); virtual void* GetObjectTimer();
 virtual int CreateVisualForEffect(void*); virtual int CreateVisual(int,int,int,int,int); virtual void RemoveVfx(int,int);
 virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone(); virtual int RegisterClass(); virtual void RegisterMessageHandlers(); virtual void* CloneArea();
 void DestroyContents(); void SetCurrentFrameEffects(bool); void ApplyReverbPreset(float);
 std::list<unsigned> reverbStack;
 std::wstring unk13C; int unk158[2]; std::wstring unk160; int unk17C; std::wstring tag; int unk19C;
 std::wstring unk1A0; PooledList unk1BC;
 ECBase::ECDynArray<unsigned> triggerAndAreaOfEffectIds;
 NamedHashMap creaturePool;
 std::map<int,std::map<int,void*>*> teamMaps; int unk224[7];
 ECBase::ECDynArray<void*> waitingPlaceables,waitingCreatures;
 ScriptVariableTable variableTable; int unk334;
 ECBase::ECDynArray<unsigned> trapIds,reverbTriggerIds,volumeTriggerIds,soundsRegionsAtListener;
 std::vector<unsigned> *reverbTriggersNow,*reverbTriggersBefore; int unk380[3];
 std::wstring eventScriptName;
 std::map<int,int> disabledEvents;
 std::vector<EventListenerEntry*> eventListeners;
 CScriptEvent *currentEvent,*redirectedEvent; int unk3CC[13]; ObjectTimer* objectTimer;
 ECBase::ECDynArray<unsigned> soundObjectIds;
 std::vector<std::wstring> reverbPresets;
 ECBase::ECString reverbPreset; std::wstring musicPreset; int unk45C;
 ECBase::ECDynArray<int> roomsViewed,visitedRoomIds;
 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> resRefAttribute,nameAttribute,minimapAttribute;
 ExploredAreaMap* exploredAreaMap;
 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> northAttribute;
 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> minimapBottom,minimapLeft,minimapTop,minimapRight,minimapWidth,minimapHeight;
 ResourceHandle field56c; float minimapScale,mapPixelsX,mapPixelsY; Resources resources; void* creatureTree;
 std::vector<KDCreatureNode*> treeLeavesByY,treeLeavesByX; std::vector<CreatureTreeEntry> queryResult;
 std::vector<void*> nodePools[2]; int unk5D8[7]; Renderer::FrameBufferEffects* frameEffects;
 ECBase::ECDynArray<void*> ownedObjects; int unk608;
 ECBase::ECDynArray<int> lastPartyRooms,partyRooms;
 Graphics::ISceneInstance* scene; CPhysicsTriggerReport* physicsTriggerReport;
 Map<unsigned __int64,std::vector<unsigned> > doorRoomMap;
 EC::ChunkManager* chunkManager; EffectList* effectList; int unk660[4];
 ECBase::ECDynArray<unsigned> staticObjectIds,mobileObjectIds,objectIds;
 std::vector<StageEntry> stages; int areaId[2]; std::wstring colorCurveName; int unk6D4;
 std::vector<PooledVfx> pooledVfx;
};
namespace std {
template<> vector<CCArea::StageEntry>::~vector();
template<> __forceinline CCArea::PooledVfx& vector<CCArea::PooledVfx>::at(unsigned i) {
 if(i<size()) { _ReadWriteBarrier(); return first[i]; } return CCArea::s_emptyPooledVfx;
}
}
// FUNCTION: 0x0068A7E0
CCArea::~CCArea() {
 for(unsigned i=0;i<pooledVfx.size();++i) {
  unsigned objectId=pooledVfx.at(i).object;
  CCObject* obj=g_clientExoApp->GetObjectById(objectId);
  if(obj && obj->AsCreature()) obj->AsCreature()->pooledVfxId=-1;
  VfxManager::Get()->Remove(pooledVfx.at(i).handle,false);
 }
 pooledVfx._Tidy(0);
 bool isCurrentArea;
 {
  std::wstring name(L"Area");
  SmartData::TokenManager* manager=SmartData::TokenManager::Get();
  isCurrentArea=manager->GetObject(manager->data.GetToken(name))==(SmartData::SmartObject*)this;
 }
 if(isCurrentArea) {
  std::wstring name(L"Area");
  SmartData::TokenManager* manager=SmartData::TokenManager::Get();
  manager->ClearObject(manager->data.GetToken(name));
 }
 DestroyContents();
 CGameObjectArray* objects=g_clientExoApp->objectArray;
 objects->RemoveObject(CGameObject_data.Get());
 unsigned id=CGameObject_data.Get();
 VfxManager::Get()->RemoveEffectsOfObject(id,false);
 if(currentEvent) { delete currentEvent; currentEvent=0; }
 if(redirectedEvent) { delete redirectedEvent; redirectedEvent=0; }
 if(objectTimer) { delete objectTimer; objectTimer=0; }
 { Graphics::ISceneInstance* areaScene=scene; EclipseGame::Get()->DestroyScene(areaScene); }
 if(physicsTriggerReport) delete physicsTriggerReport;
 if(frameEffects) { SetCurrentFrameEffects(false); delete frameEffects; frameEffects=0; Renderer::FrameBufferEffects::ClearAreaColorCurve(); }
 if(chunkManager) { delete chunkManager; chunkManager=0; }
 RemoveAllEffectsAndDropQuiet();
 if(effectList) { delete effectList; effectList=0; }
 if(exploredAreaMap) { delete exploredAreaMap; exploredAreaMap=0; }
 creaturePool.ClearAndDeleteValues(); teamMaps.clear(); VfxManager::Get()->ReleaseListedEffects();
 reverbPreset.Assign(L""); ApplyReverbPreset(0.0f);
 if(reverbTriggersNow) { delete reverbTriggersNow; reverbTriggersNow=0; }
 if(reverbTriggersBefore) { delete reverbTriggersBefore; reverbTriggersBefore=0; }
}



