#include <CGameObject.h>
#include <ItemPossessor.h>
#undef RegisterClass
#include "Messages/Observable.h"
#include "Messages/Observer.h"
#include "Messages/IObservable.h"
#define CreateVisualForEffect StartEffectVfx
#include "SEffectsHolder.h"
#undef CreateVisualForEffect
#include "HideFullScreenGUIMessage.h"
#include "Messages/MessageObserver.h"
#include "EffectsHolder.h"
#include "EffectVectorStorage.h"
#define DAO_GUI_WSTRING_OPERATIONS
#include "SmartData/IAttribute.h"
#undef DAO_GUI_WSTRING_OPERATIONS
#include "Messages/MessageReceiver.h"
#define DAO_ADOPT_AREA_LOAD_TYPES
#include "Resources.h"
#undef DAO_ADOPT_AREA_LOAD_TYPES
__forceinline Resources::~Resources() { Release(); }
namespace std {
template<> __declspec(noinline) basic_string<wchar_t>::basic_string(const wchar_t*);
template<> __declspec(noinline) basic_string<wchar_t>::~basic_string();
}
#undef GetObject
class PlaceableStringTemporary {
 int storage[7];
public:
 __forceinline PlaceableStringTemporary(const wchar_t* text) { reinterpret_cast<std::wstring*>(storage)->std::basic_string<wchar_t>::basic_string(text); }
 __forceinline ~PlaceableStringTemporary() { reinterpret_cast<std::wstring*>(storage)->~basic_string(); }
 __forceinline std::wstring* operator&() { return reinterpret_cast<std::wstring*>(storage); }
};
namespace Messages { bool Send(Message*,void*); }
namespace ECBase { template<class T> class ECHashParams; template<class K,class V,class P> class ECHashMap; }
namespace SmartData { class NamedMemberLookup; template<class T> class IndexedPointerMemberLookup; class TlkString; template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>: public IAttribute, public Messages::Observable { public: virtual void* FindMember(unsigned int); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual void* GetMemberName(unsigned int); virtual void vf20(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual void* CreateMemberIterator(); char pad[0x30]; }; class SmartObject: public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual ~SmartObject(); }; class TokenInner { public: virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); virtual void f(); virtual unsigned int Lookup(std::wstring*); }; class TokenManager { public: int x; TokenInner inner4; static TokenManager* Get(); void* GetObject(unsigned int); void ClearObject(unsigned int); }; }
class CCObject: public CGameObject, public SmartData::SmartObject, public SEffectsHolder { public: virtual void QueueEffectAnimation(CGameEffect*); virtual unsigned int Get(); virtual unsigned char GetObjectType(); virtual void RunEventScript(int); virtual void* GetObjectTimer(); virtual void PlayAnimation(unsigned int); virtual int StartEffectVfx(void*); virtual int CreateVisual(int,int,int,int,int); virtual void ApplyCameraShake(void*); virtual int GetModelLodLevel(); virtual int IsActive(); virtual ~CCObject(); virtual unsigned char LoadPlacementFromStruct(void*,int); virtual void GetDebugString(void*); void SetPlotGiver(bool); int GetArea(); char pad[0x440-0x78]; };
namespace Core { class PointerArray { public: int pad[2]; void Free() throw(); __forceinline ~PointerArray() throw(){Free();} }; }
namespace Pathfinding { class AreaGridEntry; }
namespace ECBase { template<class T> class ECDynArray: public std::vector<T> { public: void DeleteAll(bool); }; template<class T> class ECStaticArray: public Core::PointerArray { public: void DeleteElements(); }; }
class ItemRepository { public: virtual ~ItemRepository(); };
class CCModule { public: void RemoveNamedSlot(void*, int); }; class AIMaster { public: int ClearAILevel(void*); }; class ClientAIMaster { public: int UnregisterObject(void*); };
class CClientExoApp { public: char pad0[0xc4]; ClientAIMaster* clientAIMaster; char pad1[0x158-0xc8]; void* guiSystem; char pad2[0x1ac-0x15c]; AIMaster* aiMaster; CCModule* GetModule(); }; extern CClientExoApp* g_clientExoApp;
class CCPlaceable: public CCObject, public ItemPossessor { public: virtual int RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~CCPlaceable(); virtual void SaveToStruct(void*); virtual int ReadFields(void*,void*,void*); virtual void* FindItemByTag(void*); virtual int unk14(); virtual ItemLocation* GetItemLocation(); virtual void OnItemAdded(void*); virtual void OnItemRemoved(void*); void ReleaseAnimationState(); void RemoveFromArea();
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> isPlaceable;
SmartData::Attribute<SmartData::TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> placeableName; char pad1[0x24];
SmartData::Attribute<SmartData::TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> primaryAction; char pad2[0x24];
SmartData::Attribute<SmartData::TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> secondaryAction; char pad3[0xa8]; std::wstring keyName; char pad4[8]; std::wstring unk598; char pad5[0xc]; std::wstring unk5c0; char pad6[0x9c];
SmartData::Attribute<ItemRepository*,SmartData::IndexedPointerMemberLookup<ItemRepository*>,SmartData::InternalStorage,SmartData::ObserverNotification> inventory; char pad7[8]; ECBase::ECStaticArray<Pathfinding::AreaGridEntry*> walkPatches; ECBase::ECDynArray<void*> positionList; char pad9[0x10]; Resources resources; };
// FUNCTION: 0x00751160
CCPlaceable::~CCPlaceable() {
 SetPlotGiver(false); g_clientExoApp->aiMaster->ClearAILevel(this);
 bool same; { PlaceableStringTemporary s(L"Container"); SmartData::TokenManager* tm=SmartData::TokenManager::Get(); same=tm->GetObject(tm->inner4.Lookup(&s)) == static_cast<SmartData::SmartObject*>(this); }
 if(same) { { HideFullScreenGUIMessage msg; void* gui = g_clientExoApp->guiSystem; Messages::Send(&msg,gui); } { PlaceableStringTemporary s(L"Container"); SmartData::TokenManager* tm=SmartData::TokenManager::Get(); tm->ClearObject(tm->inner4.Lookup(&s)); } }
 walkPatches.DeleteElements(); CCModule* m=g_clientExoApp->GetModule(); if(m) m->RemoveNamedSlot((char*)this+0xb8,CGameObject_data.Get());
 if(GetArea()) RemoveFromArea(); ReleaseAnimationState(); g_clientExoApp->clientAIMaster->UnregisterObject(this);
 ItemRepository* item=(ItemRepository*)inventory.Get(); if(item) delete item; inventory.vf54(0); positionList.DeleteAll(true);
}
