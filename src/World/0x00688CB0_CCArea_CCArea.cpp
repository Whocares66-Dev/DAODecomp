#include "CGameObject.h"
#include "ResRef.h"
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
// Container12.h omits the destructor needed for constructor unwind states.
class Container12 { public: Container12(); ~Container12(); void* data; };
#include "CPhysicsTriggerReport.h"
#undef RegisterClass
namespace std {
struct wstring { int unk0; wchar_t buf[8]; unsigned length, capacity; wstring(); wstring(const wchar_t*); wstring(const wstring&); ~wstring(); __forceinline const wchar_t* c_str() const { const wchar_t* p=*(wchar_t* const*)buf; if(capacity < 8) p=buf; return p; } };
template<class T> struct vector { int unk0[4]; vector(unsigned int = 0); vector(const vector&); template<class U> void VectorReserveIfLarger(unsigned); void _Tidy() throw(); ~vector() throw() { ((vector<void*>*)this)->_Tidy(); } };
template<class T> struct _Tree { struct Node { Node* left; Node* parent; Node* right; int key,value; char color,isnil; }; int unk0; Node* head; unsigned size; Node* _Buynode(); _Tree() { head=_Buynode(); head->isnil=1; head->parent=head; head->left=head; head->right=head; size=0; } ~_Tree(); };
template<class T> struct set { struct Node { Node* left; Node* parent; Node* right; int value; char color,isnil; }; int unk0; Node* head; unsigned size; Node* _Buynode(); set() { head=_Buynode(); head->isnil=1; head->parent=head; head->left=head; head->right=head; size=0; } ~set(); };
}
namespace ECBase { struct ECString : std::wstring { void Assign(const wchar_t*); }; template<class T> struct ECDynArray { int unk0[4]; ECDynArray(unsigned int = 0); ECDynArray(const ECDynArray&); ~ECDynArray(); }; }
namespace SmartData {
class NoMemberLookup; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class A=NoMemberLookup,class B=InternalStorage,class C=ObserverNotification> class Attribute;
template<class T> struct Attribute<T,NoMemberLookup,InternalStorage,ObserverNotification> { virtual ~Attribute(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void vf54(T); int unk4[3]; Attribute(const T&) throw(); };
template<> struct Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> { int unk0[10]; Attribute(const std::wstring&); ~Attribute(); };
}
class CResGFF { public: CResGFF(); CResGFF(const CResGFF&); virtual ~CResGFF(); int unk4[0x2c]; };
class CResARE : public CResGFF { public: CResARE(const void*); virtual ~CResARE(); };
class EffectsHolder { public: virtual ~EffectsHolder(); };
class SEffectsHolder : public EffectsHolder { public: SEffectsHolder(); virtual ~SEffectsHolder(); unsigned char notify, immediate; };
namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone()=0; virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*)=0; virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int unk4[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual ~MessageObserver(); virtual void OnNotify(void*); };
class Observable { public: virtual ~Observable(); virtual void AddObserver(); int unk4; };
}
namespace ECBase { template<class K> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); virtual int HasMember(unsigned); };
template<class K,class V,class P> class Attribute<ECBase::ECHashMap<K,V,P>,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public: virtual void FindMember(); virtual ~Attribute(); virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual void SetMemberName(const std::wstring&,unsigned); int unkC[0x30/4];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public:
 SmartObject(); SmartObject(const SmartObject&); virtual ~SmartObject(); virtual void* GetClassInfo();
};
}
class Core { public: template<class T> class ListQueue { public: ListQueue(int); ~ListQueue(); int unk0[4]; }; template<class T> void VectorReserveIfLarger(unsigned); };
template<class T> class StringMap { public: StringMap(T); ~StringMap(); int unk0[18]; };

class Resources { public: Resources(); Resources(const Resources&); ~Resources(); int unk0; };
namespace Multithreading { template<class T> class SynchSafePointer { public: SynchSafePointer(T* = 0); ~SynchSafePointer(); int unk0[2]; }; }

struct unk_20byte { int unk0[5]; }; struct unk_8byte { int unk0[2]; };

class LocString { public: LocString(); unsigned char unk0; int unk4; std::wstring text; unsigned char unk24, unk25, unk26; };
#pragma pack(push,4)
template<class K,class V> class Map : public std::_Tree<K> { public: int unkC, unk10; Map() : unk10(0) {} };
template<> class Map<unsigned __int64,std::vector<unsigned int> > { public: int unk0[9]; Map(std::vector<unsigned int>); ~Map(); };
#pragma pack(pop)
class ScriptVariableTable { public: ScriptVariableTable(); std::vector<unk_20byte> values[13]; int unkD0; };
class ExploredAreaMap; class ObjectTimer; class CScriptEvent; class KDCreatureNode; class CPhysicsTriggerReport; class EffectList; class EventListenerEntry;
namespace Graphics { class ISceneInstance; } namespace EC { class ChunkManager; } namespace Renderer { class FrameBufferEffects; }
class CCArea : public CGameObject, public CResARE, public SEffectsHolder, public SmartData::SmartObject { public:
 CCArea(ResRef,int,unsigned); void ResetCreatureTreePools(); virtual ~CCArea(); virtual void GetDebugString(void*); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers();
 struct StageEntry { int unk0[4]; }; struct PooledVfx { int unk0[3]; };
 Core::ListQueue<unsigned int> reverbStack;
 std::wstring unk13C;
 LocString areaName;
 std::wstring tag;
 void* unk19C;
 std::wstring unk1A0;
 Container12 unk1BC;
 std::vector<unsigned int> triggerAndAreaOfEffectIds;
 StringMap<void*> creaturePool;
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
 struct { std::set<void*> tree; } disabledEvents;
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
 std::vector<std::wstring> reverbPresets;
 std::wstring reverbPreset;
 std::wstring musicPreset;
 unsigned char sceneActive;
 std::vector<unsigned int> roomsViewed;
 std::vector<unsigned int> visitedRoomIds;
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
 Multithreading::SynchSafePointer<void> field56c;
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
 Map<unsigned __int64,std::vector<unsigned int> > doorRoomMap;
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
 ECBase::ECString colorCurveName;
 unsigned char unk6D4;
 std::vector<PooledVfx> pooledVfx;
};
void* __cdecl operator new(unsigned);
void __cdecl operator delete(void*);
class ObjectTimer { public: ObjectTimer(); int unk0[3]; };
namespace Physics { class IPhysicsScene { public:
 virtual ~IPhysicsScene();
 virtual void CreatePhysicsObject(); virtual void CreateTrigger(); virtual void CreateController();
 virtual void RaycastClosestSegment(); virtual void RaycastClosestSegmentMasked(); virtual void RaycastAllSegment();
 virtual void RaycastClosestRay(); virtual void RaycastAllRay(); virtual void RaycastAnySegment(); virtual void RaycastAnyRay(); virtual void RaycastActor();
 virtual void OverlapSphere(); virtual void OverlapCapsule(); virtual void OverlapBox(); virtual void SweepCapsule(); virtual void SweepBox();
 virtual void CreateMaterial(); virtual void ReleaseMaterial(); virtual void ReleaseMaterialAndPrototype(); virtual void ReleaseAllMaterials();
 virtual void EnableSimulation(); virtual void DisableSimulation(); virtual bool IsSimulationEnabled(); virtual void Pause(); virtual void Resume();
 virtual void SetTriggerReport(IPhysicsTriggerReport*);
}; }
namespace Graphics { class ISceneInstance { public: void SetPhysicsSimulationEnabled(bool); Physics::IPhysicsScene* GetPhysicsScene(int); void SetName(const wchar_t*); }; }
class EclipseGame { public: static EclipseGame* Get(); Graphics::ISceneInstance* CreateScene(bool,bool); };
namespace Renderer { class FrameBufferEffects { public: FrameBufferEffects(unsigned); int unk0[5]; }; }
namespace EC { class ChunkManager { public: ChunkManager(); int unk0[0x590/4]; }; }
class EffectList { public: EffectList(); int unk0[5]; };
class CGameObjectArray { public: unsigned AddObject(unsigned,CGameObject*); };
class CClientExoApp { public: int unk0[0xcc/4]; CGameObjectArray* stubObject; };
extern CClientExoApp* g_clientExoApp;
unsigned __cdecl Crc32Wide(const void*,int);
class OnMinimapScaleChangedMessage;
class MessageFactoryRegistry { public: static MessageFactoryRegistry* Get(); template<class T> void RegisterMessageFactory(const std::wstring&); };
template<class T> __forceinline void RegisterAreaAttribute(CCArea* area,const wchar_t* text,T* attr) {
 std::wstring name(text);
 unsigned key=Crc32Wide(name.c_str(),name.length);
 typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> AM;
 AM* map=area; map->AddMember(key,attr); map->SetMemberName(name,key);
}
// FUNCTION: 0x00688CB0
CCArea::CCArea(ResRef resref,int unused,unsigned id)
: CGameObject(4,id), CResARE(&resref), SEffectsHolder(), SmartData::SmartObject(), reverbStack(0), creaturePool(0), resRefAttribute(std::wstring()), nameAttribute(std::wstring()), minimapAttribute(std::wstring()), northAttribute(0), minimapBottom(0.0f), minimapLeft(0.0f), minimapTop(0.0f), minimapRight(0.0f), minimapWidth(0.0f), minimapHeight(0.0f), field56c(0), doorRoomMap(std::vector<unsigned int>(0))
{
 unk19C=operator new(12);
 flags=0; unk668=0; unk664=0; unk22C=0; unk380=0; updateActive=1; isCurrent=0; unk384=0; unk388=0; unk3E8=0;
 CGameObjectArray* objects=g_clientExoApp->stubObject;
 CGameObject_data.vf54(objects->AddObject(CGameObject_data.Get(),this));
 unk3F4=0; unk230=0; loadingFromSave=0; loadScreenId=0; importanceFilter=-1;
 northAttribute.vf54(0);
 currentEvent=0; redirectedEvent=0; unk3F8=0; creatureTree=0;
 objectTimer=new ObjectTimer;
 sceneActive=0; exploredAreaMap=0; areaId=0;
 scene=EclipseGame::Get()->CreateScene(false,false);
 if(scene) {
   scene->SetPhysicsSimulationEnabled(true);
   physicsTriggerReport=new CPhysicsTriggerReport;
   scene->GetPhysicsScene(0)->SetTriggerReport(physicsTriggerReport);
   std::wstring text; resref.ToString(&text); scene->SetName(text.c_str());
 }
 roomsSeenDirty=1;
 ((Core*)&lastPartyRooms)->VectorReserveIfLarger<unsigned>(4);
 ((Core*)&partyRooms)->VectorReserveIfLarger<unsigned>(4);
 frameEffects=new Renderer::FrameBufferEffects(3);
 RegisterAreaAttribute(this,L"ResRef",&resRefAttribute);
 RegisterAreaAttribute(this,L"Name",&nameAttribute);
 RegisterAreaAttribute(this,L"Minimap",&minimapAttribute);
 RegisterAreaAttribute(this,L"North",&northAttribute);
 RegisterAreaAttribute(this,L"MinimapBottom",&minimapBottom);
 RegisterAreaAttribute(this,L"MinimapLeft",&minimapLeft);
 RegisterAreaAttribute(this,L"MinimapTop",&minimapTop);
 RegisterAreaAttribute(this,L"MinimapRight",&minimapRight);
 RegisterAreaAttribute(this,L"MinimapWidth",&minimapWidth);
 RegisterAreaAttribute(this,L"MinimapHeight",&minimapHeight);
 chunkManager=new EC::ChunkManager;
 flags=0; unk668=0; unk664=0; noRest=0;
 effectList=new EffectList;
 ResetCreatureTreePools();
 reverbTriggersNow=new std::vector<unsigned int>(0);
 reverbTriggersBefore=new std::vector<unsigned int>(0);
 unk6D4=0;
 colorCurveName.Assign(L"");
 { std::wstring messageName(L"OnMinimapScaleChangedMessage"); MessageFactoryRegistry::Get()->RegisterMessageFactory<OnMinimapScaleChangedMessage>(messageName); }
}
