#define _interlockedbittestandset intrinsic_bittestandset
#define _interlockedbittestandreset intrinsic_bittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <windows.h>
#define std ToolStd
#include <vector>
#include <hash_map>
#undef std
#include <xmmintrin.h>
#include <new>
#include "CGameObject.h"
#include "ResRef.h"
#include "ResourceHandle.h"
#include "CPhysicsTriggerReport.h"
#undef RegisterClass
#define std ToolStd
#include "ECBase/ECString.h"
#undef std
#define ECBase ResourceECBase
#define Stub ResourceStub
#include "Resources.h"
#undef ECBase
#undef Stub
#define Stub AttributeStub
#include "SmartData/IAttribute.h"
#undef Stub
#define Stub EffectStub
// Supply the omitted default count and nontrivial copy declaration for the legacy vector ABI.
#define AREA_DEFAULT
#define intAREA_DEFAULT int = 0); vector(const vector&
#define vector(arg) vector(arg##AREA_DEFAULT)
#include "EffectsHolder.h"
#undef vector
#undef intAREA_DEFAULT
#undef AREA_DEFAULT
#undef Stub
#define std FrameStd
#define ECBase FrameECBase
#define Core FrameCore
#define Stub FrameStub
#define Resources FrameResources
#define ResourceHandle FrameResourceHandle
#define Multithreading FrameMultithreading
#define ICameraInternal FrameCameraInternal
#define Crc32Wide FrameCrc32Wide
#include "Renderer/FrameBufferEffects.h"
#undef std
#undef ECBase
#undef Core
#undef Stub
#undef Resources
#undef ResourceHandle
#undef Multithreading
#undef ICameraInternal
#undef Crc32Wide
#define std ToolStd
#include "Messages/MessageObserver.h"
#undef std
#include "ObjectTimer.h"
#define std ObserverStd
#define ECBase ObserverECBase
#define Core ObserverCore
#define Observable ObserverObservable
#define Observer StandaloneObserver
#include "Messages/Observer.h"
#undef Observer
#undef std
#undef ECBase
#undef Core
#undef Observable
#include "Physics/IPhysicsScene.h"
#include "Container12.h"
#define MessageReceiver StandaloneMessageReceiver
#include "Messages/MessageReceiver.h"
#undef MessageReceiver
#define std SceneStd
#define ECBase SceneECBase
#define Core SceneCore
#define Multithreading SceneMultithreading
#include "Graphics/ISceneInstance.h"
#undef std
#undef ECBase
#undef Core
#undef Multithreading
#define std SEffectStd
#define EffectsHolder SEffectsBase
#define CGameEffect SGameEffect
#define Stub SEffectStub
#define EffectList SEffectList
#define EffectMatcher SEffectMatcher
#define EffectMatcherVector SEffectMatcherVector
#include "SEffectsHolder.h"
#undef std
#undef EffectsHolder
#undef CGameEffect
#undef Stub
#undef EffectList
#undef EffectMatcher
#undef EffectMatcherVector
#define std ObservableStd
#define Core ObservableCore
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef std
#undef Core
#undef Observer
namespace AreaSupport {
class ObjectTimer : public ::ObjectTimer { public: ObjectTimer(); };
class Container12 : public ::Container12 { public: __forceinline Container12() : ::Container12() {} ~Container12(); };
}
namespace AreaSupport { class ISceneInstance : public Graphics::ISceneInstance { public: void SetName(const wchar_t*); }; }
__forceinline const wchar_t* AreaStringChars(const std::wstring& s) { const wchar_t* p=*(wchar_t* const*)s.buffer; if(s.capacity < 8) p=s.buffer; return p; }
namespace std {
template<class T> struct _Tree { struct Node { Node* left; Node* parent; Node* right; int key,value; char color,isnil; }; int unk0; Node* head; unsigned size; Node* _Buynode(); _Tree() { head=_Buynode(); head->isnil=1; head->parent=head; head->left=head; head->right=head; size=0; } ~_Tree(); };
template<class T> struct set { struct Node { Node* left; Node* parent; Node* right; int value; char color,isnil; }; int unk0; Node* head; unsigned size; Node* _Buynode(); set() { head=_Buynode(); head->isnil=1; head->parent=head; head->left=head; head->right=head; size=0; } ~set(); };
}
namespace ECBase { template<class T> struct ECDynArray { int unk0[4]; ECDynArray(unsigned int = 0); ECDynArray(const ECDynArray&); ~ECDynArray(); }; }
namespace SmartData {
class NoMemberLookup; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class A=NoMemberLookup,class B=InternalStorage,class C=ObserverNotification> class Attribute;
template<class T> struct Attribute<T,NoMemberLookup,InternalStorage,ObserverNotification> { virtual ~Attribute(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void vf54(T); int unk4[3]; Attribute(const T&) throw(); };
template<> struct Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> { int unk0[10]; Attribute(const std::wstring&); ~Attribute(); };
}
class CResGFF { public: CResGFF(); CResGFF(const CResGFF&); virtual ~CResGFF(); int unk4[0x2c]; };
class CResARE : public CResGFF { public: CResARE(const void*); virtual ~CResARE(); };
namespace Messages {
}
namespace ECBase { template<class K> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace AreaSupport {
class IAttribute : public SmartData::IAttribute {
public:
 virtual int HasMember(unsigned);
 virtual unsigned GetMemberId(void*);
 virtual void vf20();
 virtual void NotifyObservers();
 virtual void* GetTextInto(void*);
 virtual void* GetText(void*);
 virtual double GetNumber();
 virtual int* GetTypeTag();
 virtual bool SetFromAttribute(void*);
};
}
namespace SmartData {
template<class K,class V,class P> class Attribute<ECBase::ECHashMap<K,V,P>,NamedMemberLookup,InternalStorage,ObserverNotification> : public AreaSupport::IAttribute, public Messages::Observable {
public: virtual void* FindMember(unsigned); virtual ~Attribute(); virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned); virtual void* GetMemberName(unsigned); virtual void SetFromText(void*); virtual void* CreateMemberIterator(); int unkC[0x30/4];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public:
 SmartObject(); SmartObject(const SmartObject&); virtual ~SmartObject(); virtual Messages::ClassInfo* GetClassInfo();
};
}
class Core { public: template<class T> class ListQueue { public: ListQueue(int); ~ListQueue(); int unk0[4]; }; template<class T> void VectorReserveIfLarger(unsigned); };
template<class T> class StringMap { public: StringMap(T); ~StringMap(); int unk0[18]; };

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
 virtual unsigned Get(); virtual unsigned char GetObjectType(); virtual void RunEventScript(int); virtual void* GetObjectTimer(); virtual int CreateVisualForEffect(void*); virtual int CreateVisual(int,int,int,int,int);
 CCArea(ResRef,int,unsigned); void ResetCreatureTreePools(); virtual ~CCArea(); virtual void GetDebugString(void*); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers();
 struct StageEntry { int unk0[4]; }; struct PooledVfx { int unk0[3]; };
 Core::ListQueue<unsigned int> reverbStack;
 std::wstring unk13C;
 LocString areaName;
 std::wstring tag;
 void* unk19C;
 std::wstring unk1A0;
 AreaSupport::Container12 unk1BC;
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
namespace AreaSupport { class EclipseGame : public ::EclipseGame { public: Graphics::ISceneInstance* CreateScene(bool,bool); }; }
namespace EC { class ChunkManager { public: ChunkManager(); int unk0[0x590/4]; }; }
namespace AreaSupport { class EffectList : public ::EffectList { public: EffectList(); char storage[20]; }; }
class CGameObjectArray { public: unsigned AddObject(unsigned,CGameObject*); };
struct AreaClientLayout { int unk0[0xcc/4]; CGameObjectArray* objects; };
extern CClientExoApp* g_clientExoApp;

class OnMinimapScaleChangedMessage;
class MessageFactoryRegistry { public: static MessageFactoryRegistry* Get(); template<class T> void RegisterMessageFactory(const std::wstring&); };
template<class T> __forceinline void RegisterAreaAttribute(CCArea* area,const wchar_t* text,T* attr) {
 std::wstring name(text);
 unsigned key=Crc32Wide((void*)AreaStringChars(name),name.size);
 typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> AM;
 AM* map=area; map->AddMember(key,attr); map->SetMemberName(&name,key);
}
// FUNCTION: 0x00688CB0
CCArea::CCArea(ResRef resref,int unused,unsigned id)
: CGameObject(4,id), CResARE(&resref), SEffectsHolder(), SmartData::SmartObject(), reverbStack(0), creaturePool(0), resRefAttribute(std::wstring()), nameAttribute(std::wstring()), minimapAttribute(std::wstring()), northAttribute(0), minimapBottom(0.0f), minimapLeft(0.0f), minimapTop(0.0f), minimapRight(0.0f), minimapWidth(0.0f), minimapHeight(0.0f), field56c(0), doorRoomMap(std::vector<unsigned int>(0))
{
 unk19C=operator new(12);
 flags=0; unk668=0; unk664=0; unk22C=0; unk380=0; updateActive=1; isCurrent=0; unk384=0; unk388=0; unk3E8=0;
 CGameObjectArray* objects=((AreaClientLayout*)g_clientExoApp)->objects;
 CGameObject_data.vf54(objects->AddObject(CGameObject_data.Get(),this));
 unk3F4=0; unk230=0; loadingFromSave=0; loadScreenId=0; importanceFilter=-1;
 northAttribute.vf54(0);
 currentEvent=0; redirectedEvent=0; unk3F8=0; creatureTree=0;
 objectTimer=new AreaSupport::ObjectTimer;
 sceneActive=0; exploredAreaMap=0; areaId=0;
 scene=((AreaSupport::EclipseGame*)EclipseGame::Get())->CreateScene(false,false);
 if(scene) {
   scene->SetPhysicsSimulationEnabled(true);
   physicsTriggerReport=new CPhysicsTriggerReport;
   { Physics::IPhysicsScene* physics=(Physics::IPhysicsScene*)scene->GetPhysicsScene(0);
   typedef void (__thiscall *SetReport)(Physics::IPhysicsScene*,Physics::IPhysicsTriggerReport*);
   ((SetReport)(*(void***)physics)[26])(physics,physicsTriggerReport); }
   std::wstring text; resref.ToString(&text); ((AreaSupport::ISceneInstance*)scene)->SetName(AreaStringChars(text));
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
 effectList=new AreaSupport::EffectList;
 ResetCreatureTreePools();
 reverbTriggersNow=new std::vector<unsigned int>(0);
 reverbTriggersBefore=new std::vector<unsigned int>(0);
 unk6D4=0;
 colorCurveName.Assign(L"");
 { std::wstring messageName(L"OnMinimapScaleChangedMessage"); MessageFactoryRegistry::Get()->RegisterMessageFactory<OnMinimapScaleChangedMessage>(messageName); }
}
