namespace std {
struct wstring { int unk0[7]; wstring(const wstring&); ~wstring(); };
template<class T> struct vector { int unk0[4]; vector(const vector&); void _Tidy() throw(); ~vector() throw() { ((vector<void*>*)this)->_Tidy(); } };
template<class T> struct _Tree { int unk0[3]; _Tree(const _Tree&); ~_Tree(); };
template<class T> struct set { int unk0[3]; set(const set&); ~set(); };
}
namespace ECBase { struct ECString { int unk0[7]; }; template<class T> struct ECDynArray { int unk0[4]; ECDynArray(const ECDynArray&); ~ECDynArray(); }; }
namespace SmartData {
class NoMemberLookup; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class A=NoMemberLookup,class B=InternalStorage,class C=ObserverNotification> struct Attribute { int unk0[4]; Attribute(const Attribute&) throw(); ~Attribute() throw(); };
template<class A,class B,class C> struct Attribute<ECBase::ECString,A,B,C> { int unk0[10]; Attribute(const Attribute&); ~Attribute(); };
}
class CGameObject { public:
 virtual ~CGameObject();
 SmartData::Attribute<unsigned int> attr4;
 unsigned char objectType;
};
class CResGFF { public: CResGFF(const CResGFF&); virtual ~CResGFF(); int unk4[0x2c]; };
class CResARE : public CResGFF { public: virtual ~CResARE(); };
class EffectsHolder { public: virtual ~EffectsHolder(); };
class SEffectsHolder : public EffectsHolder { public: virtual ~SEffectsHolder(); unsigned char notify, immediate; };
namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone()=0; virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*)=0; virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int unk4[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual ~MessageObserver(); virtual void OnNotify(void*); };
class Observable { public: virtual ~Observable(); virtual void AddObserver(); int unk4; };
}
namespace ECBase { template<class K> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
template<class K,class V,class P> class Attribute<ECBase::ECHashMap<K,V,P>,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public: virtual void FindMember(); virtual ~Attribute(); int unkC[0x30/4];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public:
 SmartObject(const SmartObject&); virtual ~SmartObject(); virtual void* GetClassInfo();
};
}
class Elem16 { public: Elem16(const Elem16&); ~Elem16(); int unk0[4]; };
class NamedHashMap { public: NamedHashMap(const NamedHashMap&); ~NamedHashMap(); int unk0[18]; };
class RoomDoorMap { public: RoomDoorMap(const RoomDoorMap&); ~RoomDoorMap(); int unk0[9]; };
class Resources { public: Resources(const Resources&); ~Resources(); int unk0; };
namespace Multithreading { class SynchSafePointer { public: SynchSafePointer(const SynchSafePointer&); ~SynchSafePointer(); int unk0[2]; }; }
class ResourceHandle : public Multithreading::SynchSafePointer {};
struct unk_20byte { int unk0[5]; }; struct unk_8byte { int unk0[2]; };
class PooledList { public: void* list; ~PooledList(); };
class LocString { public: unsigned char unk0; int unk4; std::wstring text; unsigned char unk24, unk25, unk26; };
template<class K,class V> class Map : public std::_Tree<K> { public: int unkC, unk10; };
class ScriptVariableTable { public: std::vector<unk_20byte> values[13]; int unkD0; };
class ExploredAreaMap; class ObjectTimer; class CScriptEvent; class KDCreatureNode; class CPhysicsTriggerReport; class EffectList; class EventListenerEntry;
namespace Graphics { class ISceneInstance; } namespace EC { class ChunkManager; } namespace Renderer { class FrameBufferEffects; }
class CCArea : public CGameObject, public CResARE, public SEffectsHolder, public SmartData::SmartObject { public:
 virtual ~CCArea(); virtual void* GetClassInfo(); virtual void* Clone();
 struct StageEntry { int unk0[4]; }; struct PooledVfx { int unk0[4]; };
 Elem16 reverbStack;
 std::wstring unk13C;
 LocString areaName;
 std::wstring tag;
 int unk19C;
 std::wstring unk1A0;
 PooledList unk1BC;
 std::vector<unsigned int> triggerAndAreaOfEffectIds;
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
 std::vector<unsigned int> trapIds;
 std::vector<unsigned int> reverbTriggerIds;
 std::vector<unsigned int> volumeTriggerIds;
 std::vector<unsigned int> soundsRegionsAtListener;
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
 std::vector<unsigned int> soundObjectIds;
 ECBase::ECDynArray<ECBase::ECString> reverbPresets;
 std::wstring reverbPreset;
 std::wstring musicPreset;
 unsigned char sceneActive;
 std::vector<unsigned int> roomsViewed;
 std::vector<unsigned int> visitedRoomIds;
 SmartData::Attribute<ECBase::ECString> resRefAttribute;
 SmartData::Attribute<ECBase::ECString> nameAttribute;
 SmartData::Attribute<ECBase::ECString> minimapAttribute;
 ExploredAreaMap* exploredAreaMap;
 SmartData::Attribute<int> northAttribute;
 SmartData::Attribute<float> minimapBottom;
 SmartData::Attribute<float> minimapLeft;
 SmartData::Attribute<float> minimapTop;
 SmartData::Attribute<float> minimapRight;
 SmartData::Attribute<float> minimapWidth;
 SmartData::Attribute<float> minimapHeight;
 ResourceHandle field56c;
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
 std::vector<unsigned int> staticObjectIds;
 std::vector<unsigned int> mobileObjectIds;
 std::vector<unsigned int> objectIds;
 std::vector<StageEntry> stages;
 int objectCursor;
 int areaId;
 std::wstring colorCurveName;
 unsigned char unk6D4;
 std::vector<PooledVfx> pooledVfx;
};
// FUNCTION: 0x0068C1E0 CCArea::CCArea
CCArea* CopyArea(const CCArea& source) { return new CCArea(source); }
