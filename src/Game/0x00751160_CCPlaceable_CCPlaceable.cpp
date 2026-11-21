#include <CGameObject.h>
#include <ItemPossessor.h>
#undef GetObject
namespace std { struct wstring { int pad[7]; wstring(const wchar_t*); ~wstring(); }; template<class T> class vector { public: int pad[4]; void _Tidy() throw(); __forceinline ~vector() throw(){_Tidy();} }; }
namespace Messages { class MessageReceiver { public: virtual ~MessageReceiver(); int x; }; class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int pad[4]; }; class MessageObserver: public MessageReceiver, public Observer { public: virtual ~MessageObserver(); virtual void OnNotify(void*); }; class Message { public: Message(); virtual int GetType(); ~Message(); }; bool Send(Message*,void*); }
class HideFullScreenGUIMessage: public Messages::Message { public: virtual int GetType(); };
namespace ECBase { template<class T> class ECHashParams; template<class K,class V,class P> class ECHashMap; }
namespace Messages { class IObservable { public: virtual void Notify(); }; }
namespace SmartData { class NamedMemberLookup; template<class T> class IndexedPointerMemberLookup; class TlkString; class IAttribute { public: virtual void FindMember(); }; template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>: public IAttribute, public Messages::IObservable { public: virtual void FindMember(); char pad[0x34]; }; class SmartObject: public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual ~SmartObject(); }; class TokenInner { public: virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); virtual void f(); virtual unsigned int Lookup(std::wstring*); }; class TokenManager { public: int x; TokenInner inner4; static TokenManager* Get(); void* GetObject(unsigned int); void ClearObject(unsigned int); }; }
class EffectsHolder { public: virtual ~EffectsHolder(); }; class SEffectsHolder: public EffectsHolder { public: virtual ~SEffectsHolder(); };
class CCObject: public CGameObject, public SmartData::SmartObject, public SEffectsHolder { public: virtual ~CCObject(); virtual unsigned char LoadPlacementFromStruct(void*,int); virtual void GetDebugString(void*); void SetPlotGiver(bool); int GetArea(); char pad[0x440-0x74]; };
namespace Core { class PointerArray { public: int pad[2]; void Free() throw(); __forceinline ~PointerArray() throw(){Free();} }; }
namespace Pathfinding { class AreaGridEntry; }
namespace ECBase { template<class T> class ECStaticArray: public Core::PointerArray { public: void DeleteElements(); }; template<class T> class ECDynArray: public std::vector<T> { public: void DeleteAll(bool); }; }
class Resources { public: void Release(); __forceinline ~Resources(){Release();} };
class ItemRepository { public: virtual ~ItemRepository(); };
class CCModule { public: void RemoveNamedSlot(void*, int); }; class AIMaster { public: int ClearAILevel(void*); }; class ClientAIMaster { public: int UnregisterObject(void*); }; class CClientExoApp { public: char pad0[0xc4]; ClientAIMaster* clientAIMaster; char pad1[0x158-0xc8]; void* guiSystem; char pad2[0x1ac-0x15c]; AIMaster* aiMaster; CCModule* GetModule(); }; extern CClientExoApp* g_clientExoApp;
class CCPlaceable: public CCObject, public ItemPossessor { public: virtual ~CCPlaceable(); virtual void SaveToStruct(void*); virtual int ReadFields(void*,void*,void*); virtual void* FindItemByTag(void*); virtual int unk14(); virtual ItemLocation* GetItemLocation(); virtual void OnItemAdded(void*); virtual void OnItemRemoved(void*); void ReleaseAnimationState(); void RemoveFromArea();
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> isPlaceable;
SmartData::Attribute<SmartData::TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> placeableName; char pad1[0x24];
SmartData::Attribute<SmartData::TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> primaryAction; char pad2[0x24];
SmartData::Attribute<SmartData::TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> secondaryAction; char pad3[0xa8]; std::wstring keyName; char pad4[8]; std::wstring unk598; char pad5[0xc]; std::wstring unk5c0; char pad6[0x9c];
SmartData::Attribute<ItemRepository*,SmartData::IndexedPointerMemberLookup<ItemRepository*>,SmartData::InternalStorage,SmartData::ObserverNotification> inventory; char pad7[8]; ECBase::ECStaticArray<Pathfinding::AreaGridEntry*> walkPatches; ECBase::ECDynArray<void*> positionList; char pad9[0x10]; Resources resources; };
// FUNCTION: 0x00751160
CCPlaceable::~CCPlaceable() {
 SetPlotGiver(false); g_clientExoApp->aiMaster->ClearAILevel(this);
 bool same; { std::wstring s(L"Container"); SmartData::TokenManager* tm=SmartData::TokenManager::Get(); same=tm->GetObject(tm->inner4.Lookup(&s)) == static_cast<SmartData::SmartObject*>(this); }
 if(same) { { HideFullScreenGUIMessage msg; void* gui = g_clientExoApp->guiSystem; Messages::Send(&msg,gui); } { std::wstring s(L"Container"); SmartData::TokenManager* tm=SmartData::TokenManager::Get(); tm->ClearObject(tm->inner4.Lookup(&s)); } }
 walkPatches.DeleteElements(); CCModule* m=g_clientExoApp->GetModule(); if(m) m->RemoveNamedSlot((char*)this+0xb8,CGameObject_data.Get());
 if(GetArea()) RemoveFromArea(); ReleaseAnimationState(); g_clientExoApp->clientAIMaster->UnregisterObject(this);
 ItemRepository* item=(ItemRepository*)inventory.Get(); if(item) delete item; inventory.vf54(0); positionList.DeleteAll(true);
}






