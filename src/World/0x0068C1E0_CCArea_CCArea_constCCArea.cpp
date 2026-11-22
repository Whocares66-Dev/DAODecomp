// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
#define _interlockedbittestandset windows_interlockedbittestandset
#define _interlockedbittestandreset windows_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include <map>
#include <set>
#include "ECBase/ECString.h"
// The copy constructor is called out of line by CCArea.
#define Get() Get(); Attribute(const Attribute&) throw()
#define DefineObjectIdField(arg) DefineObjectIdField(arg); \
    __forceinline CGameObject(const CGameObject& source) \
        : CGameObject_data(source.CGameObject_data), objectType(source.objectType) {}
#include "CGameObject.h"
#undef DefineObjectIdField
#undef Get
#include "Elem16.h"
#include "PooledList.h"
#include "ResourceHandle.h"

#define vector ObserverVector
#define Observable ObserverObservable
#define Clear(arg) Clear(arg); ECDynArray(const ECDynArray&)
#include "Messages/Observer.h"
#undef Clear
#undef Observable
#undef vector

#define vector ObservableVector
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef vector

#undef RegisterClass
#include "Messages/MessageReceiver.h"
#define MessageReceiver MessageObserverReceiver
#define Observer MessageObserverObserver
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver

// Both functions have concrete implementations in the executable.
#define HasMember(arg) HasMember(arg); static const int hasMemberPureSpecifier
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#define Stub EffectsStub
#define vector EffectsVector
#include "EffectsHolder.h"
#undef vector
#undef Stub

#define Stub ServerEffectsStub
#define vector ServerEffectsVector
#define CGameEffect ServerGameEffect
#define EffectList ServerEffectList
#define EffectMatcher ServerEffectMatcher
#define EffectMatcherVector ServerEffectMatcherVector
#define EffectsHolder ServerEffectsHolder
#define AddEffect(arg) AddEffect(arg); \
    __forceinline SEffectsHolder(const SEffectsHolder& source) { \
        notify = source.notify; immediate = source.immediate; }
#define vf08 GetEffectList
#include "SEffectsHolder.h"
#undef vf08
#undef AddEffect
#undef EffectsHolder
#undef EffectMatcherVector
#undef EffectMatcher
#undef EffectList
#undef CGameEffect
#undef vector
#undef Stub

#define wstring ResourceWString
#define ECString ResourceECString
#define Stub ResourcesStub
#include "Resources.h"
#undef Stub
#undef ECString
#undef wstring

namespace SmartData {
class NamedMemberLookup;
template<class A,class B,class C> struct Attribute<ECBase::ECString,A,B,C> { int unk0[10]; Attribute(const Attribute&); ~Attribute(); };
}
class CResGFF { public: CResGFF(const CResGFF&);
 virtual ~CResGFF(); int unk4[0x2c]; };
class CResARE : public CResGFF { public: virtual ~CResARE(); };
namespace ECBase { template<class K> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace SmartData {
template<class K,class V,class P> class Attribute<ECBase::ECHashMap<K,V,P>,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public:
 virtual void* FindMember(unsigned int token);
 virtual void* GetTextInto(void* outText);
 virtual void* GetText(void* out);
 virtual double GetNumber();
 virtual int* GetTypeTag();
 virtual bool SetFromAttribute(void* other);
 virtual ~Attribute();
 virtual void AddMember(unsigned int key, void* value);
 virtual void RemoveMember(unsigned int key);
 virtual unsigned char SetMemberName(void* name, unsigned int key);
 virtual void* GetMemberName(unsigned int key);
 virtual void vf20();
 virtual void NotifyObservers();
 virtual void SetFromText(void* text);
 virtual void* CreateMemberIterator(); int unkC[0x30/4];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public:
 SmartObject(const SmartObject&);
 virtual ~SmartObject();
 virtual Messages::ClassInfo* GetClassInfo();
};
}
namespace Multithreading {
template<class T> class SynchSafePointer : public ResourceHandle {
public:
    SynchSafePointer(const SynchSafePointer&);
    ~SynchSafePointer();
};
}
namespace Core {
template<class T> class ListQueue {
public:
    ListQueue(const ListQueue&);
    ~ListQueue();
    std::list<T> entries;
    int count;
};
}
namespace std {
template<> class set<unsigned int> : public _Tree<_Tset_traits<unsigned int, less<unsigned int>, allocator<unsigned int>, false> > {
public:
    set(const set&);
};
}
class NamedHashMap { public: NamedHashMap(const NamedHashMap&); ~NamedHashMap(); int unk0[18]; };
class RoomDoorMap { public: RoomDoorMap(const RoomDoorMap&); ~RoomDoorMap(); int unk0[9]; };
struct unk_20byte { int unk0[5]; }; struct unk_8byte { int unk0[2]; };
class LocString { public: unsigned char unk0; int unk4; std::wstring text; unsigned char unk24, unk25, unk26; };
template<class K,class V> class Map : public std::map<K,V> { public: int unkC, unk10; };
class ScriptVariableTable { public: std::vector<unk_20byte> values[13]; int unkD0; };
class ExploredAreaMap; class ObjectTimer; class CScriptEvent; class KDCreatureNode; class CPhysicsTriggerReport; class EffectList; class EventListenerEntry;
namespace Graphics { class ISceneInstance; } namespace EC { class ChunkManager; } namespace Renderer { class FrameBufferEffects; }
class CCArea : public CGameObject, public CResARE, public SEffectsHolder, public SmartData::SmartObject { public:
 virtual int vf08();
 virtual void* AsEffectsHolder();
 virtual void GetDebugString(void* text);
 virtual ServerEffectList* GetEffectList();
 virtual int CreateVisualForEffect(void* effect);
 virtual int CreateVisual(int, int, int, int, int);
 virtual void RemoveVfx(int handle, int immediate);
 virtual void* RegisterClass();
 virtual void RegisterMessageHandlers();
 virtual void* CloneArea();
 virtual unsigned int Get();
 virtual unsigned char GetObjectType();
 virtual void RunEventScript(int event_id);
 virtual void* GetObjectTimer();
 virtual ~CCArea();
 virtual Messages::ClassInfo* GetClassInfo();
 virtual void* Clone();
 struct StageEntry { int unk0[4]; }; struct PooledVfx { int unk0[4]; };
 Core::ListQueue<unsigned int> reverbStack;
 std::wstring unk13C;
 LocString areaName;
 std::wstring tag;
 int unk19C;
 std::wstring unk1A0;
 struct AreaList { PooledList* list; ~AreaList(); } unk1BC;
 ECBase::ECDynArray<unsigned int> triggerAndAreaOfEffectIds;
 NamedHashMap creaturePool;
 Map<int,void*> teamMaps;
 unsigned char unk22C;
 int unk230;
 int loadingFromSave;
 unsigned short loadScreenId;
 int importanceFilter;
 std::vector<unsigned int*> waitingPlaceables;
 std::vector<unsigned int*> waitingCreatures;
 ScriptVariableTable variableTable;
 unsigned char isCurrent;
 ECBase::ECDynArray<unsigned int> trapIds;
 ECBase::ECDynArray<unsigned int> reverbTriggerIds;
 ECBase::ECDynArray<unsigned int> volumeTriggerIds;
 ECBase::ECDynArray<unsigned int> soundsRegionsAtListener;
 std::vector<unsigned int>* reverbTriggersNow;
 std::vector<unsigned int>* reverbTriggersBefore;
 int unk380;
 int unk384;
 int unk388;
 std::wstring eventScriptName;
 struct { std::set<unsigned int> tree; } disabledEvents;
 std::vector<EventListenerEntry*> eventListeners;
 CScriptEvent* currentEvent;
 CScriptEvent* redirectedEvent;
 int unk3CC;
 int unk3D0;
 int unk3D4;
 int unk3D8;
 float unk3DC;
 float unk3E0;
 float unk3E4;
 int unk3E8;
 int unk3EC;
 int unk3F0;
 int unk3F4;
 int unk3F8;
 unsigned char updateActive;
 ObjectTimer* objectTimer;
 ECBase::ECDynArray<unsigned int> soundObjectIds;
 ECBase::ECDynArray<ECBase::ECString> reverbPresets;
 std::wstring reverbPreset;
 std::wstring musicPreset;
 unsigned char sceneActive;
 ECBase::ECDynArray<unsigned int> roomsViewed;
 ECBase::ECDynArray<unsigned int> visitedRoomIds;
 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> resRefAttribute;
 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> nameAttribute;
 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> minimapAttribute;
 ExploredAreaMap* exploredAreaMap;
 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> northAttribute;
 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> minimapBottom;
 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> minimapLeft;
 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> minimapTop;
 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> minimapRight;
 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> minimapWidth;
 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> minimapHeight;
 struct { Multithreading::SynchSafePointer<Resource> pointer; } field56c;
 float minimapScale;
 float mapPixelsX;
 float mapPixelsY;
 Resources resources;
 void* creatureTree;
 std::vector<KDCreatureNode*> treeLeavesByY;
 std::vector<KDCreatureNode*> treeLeavesByX;
 std::vector<unk_8byte> queryResult;
 std::vector<KDCreatureNode*> nodePools[2];
 int unk5D8;
 int unk5DC;
 int unk5E0;
 int unk5E4;
 int unk5E8;
 int unk5EC;
 int unk5F0;
 Renderer::FrameBufferEffects* frameEffects;
 std::vector<void*> ownedObjects;
 unsigned char roomsSeenDirty;
 std::vector<int> lastPartyRooms;
 std::vector<int> partyRooms;
 Graphics::ISceneInstance* scene;
 CPhysicsTriggerReport* physicsTriggerReport;
 RoomDoorMap doorRoomMap;
 EC::ChunkManager* chunkManager;
 EffectList* effectList;
 unsigned int flags;
 unsigned int unk664;
 unsigned int unk668;
 unsigned int noRest;
 ECBase::ECDynArray<unsigned int> staticObjectIds;
 ECBase::ECDynArray<unsigned int> mobileObjectIds;
 ECBase::ECDynArray<unsigned int> objectIds;
 std::vector<StageEntry> stages;
 int objectCursor;
 int areaId;
 std::wstring colorCurveName;
 unsigned char unk6D4;
 std::vector<PooledVfx> pooledVfx;
};
// FUNCTION: 0x0068C1E0 CCArea::CCArea
CCArea* CopyArea(const CCArea& source) { return new CCArea(source); }

