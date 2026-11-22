// The shared MessageObserver/IAttribute headers pull in xstring, whose
// std::wstring typedef conflicts with the packet's one-argument string ABI.
// Use local stand-ins, with HasMember/GetMemberId inherited from IAttribute
// as established by the matched SmartObject constructor.
#include "Messages/IObservable.h"
namespace std {
class wstring { public: wstring(); wstring(const wchar_t*); ~wstring(); int alloc; union { int buf[4]; wchar_t* ptr; }; unsigned int size, capacity; };
template<class T> class vector { public: vector(unsigned int); ~vector(); int data[4]; };
}
namespace ECBase { class ECString {}; template<class T> class ECDynArray : public std::vector<T> { public: ECDynArray(unsigned n): std::vector<T>(n) {} }; template<class K> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); };
}
namespace Messages { class Observable : public IObservable { public: virtual ~Observable(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*); int* observers; }; }
namespace GUI { class Ingredient; }
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class IndexedPointerMemberLookup {}; class InternalStorage {}; class ObserverNotification {}; class IAttribute {
public:
    virtual void* FindMember(unsigned int) = 0;
    virtual ~IAttribute();
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void*) = 0;
    virtual void RemoveMember(unsigned int) = 0;
    virtual unsigned char SetMemberName(void*, unsigned int) = 0;
    virtual unsigned int GetMemberId(void*);
    virtual void* GetMemberName(unsigned int) = 0;
    virtual void vf20() = 0;
    virtual void NotifyObservers() = 0;
    virtual void SetFromText(void*) = 0;
    virtual void* GetTextInto(void*) = 0;
    virtual void* GetText(void*) = 0;
    virtual double GetNumber() = 0;
    virtual int* GetTypeTag() = 0;
    virtual bool SetFromAttribute(void*) = 0;
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
};
template<class T,class L,class S,class N> class Attribute { public: Attribute(const T&) throw(); ~Attribute(); char data[16]; void* GetAddress_0xC(); };
template<> class Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(void*); ~Attribute(); char data[40]; void* GetAddress_0xC(); };
template<> class Attribute<ECBase::ECDynArray<GUI::Ingredient*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(void*); ~Attribute(); char data[28]; };
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: int unkC[12]; virtual void* FindMember(unsigned); virtual ~Attribute();
virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned);
virtual unsigned char SetMemberName(void*,unsigned);
virtual void* GetMemberName(unsigned); virtual void vf20();
virtual void NotifyObservers(); virtual void SetFromText(void*);
virtual void* GetTextInto(void*); virtual void* GetText(void*);
virtual double GetNumber(); virtual int* GetTypeTag();
virtual bool SetFromAttribute(void*); virtual void* CreateMemberIterator(); };

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: SmartObject(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
unsigned int Crc32Wide(void*,int);
#pragma pack(push, 1)
class CResRef { public: CResRef(void*); int data[16]; unsigned char length; };
#pragma pack(pop)
// Compiler-layout helper for the packed 65-byte resource reference local.
struct RecipeResRefStorage { unsigned char pad0, pad1, pad2; CResRef value; __forceinline RecipeResRefStorage(void* s) : value(s) {} };
class ItemTemplate { public: static void ReadDisplay(CResRef*,void*,void*,void*,void*); };
namespace GUI {
using namespace SmartData;
class Recipe : public SmartObject { public:
Attribute<int,NoMemberLookup,InternalStorage,ObserverNotification> a58;
Attribute<unsigned,NoMemberLookup,InternalStorage,ObserverNotification> a68,a78;
Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> a88;
Attribute<ECBase::ECDynArray<Ingredient*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> list;
Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> aCC,aF4,a11C,a144;
Attribute<int,NoMemberLookup,InternalStorage,ObserverNotification> a16C;
Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification> a17C;
Recipe(int,unsigned,unsigned,void*,void*); virtual ~Recipe(); };
}
// FUNCTION: 0x00726BE0
GUI::Recipe::Recipe(int id,unsigned type,unsigned skill,void* name,void* product) : a58(id),a68(type),a78(skill),a88(name),list(&std::vector<Ingredient*>(0)),aCC(product),aF4(&std::wstring()),a11C(&std::wstring()),a144(&std::wstring()),a16C(0),a17C(false) {
 {
     std::wstring key(L"ID");
     unsigned hash = Crc32Wide(key.capacity >= 8 ? key.ptr : (wchar_t*)key.buf,key.size);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->AddMember(hash,&a58);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->SetMemberName(&key,hash);
 }
 {
     std::wstring key(L"Type");
     unsigned hash = Crc32Wide(key.capacity >= 8 ? key.ptr : (wchar_t*)key.buf,key.size);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->AddMember(hash,&a68);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->SetMemberName(&key,hash);
 }
 {
     std::wstring key(L"Skill");
     unsigned hash = Crc32Wide(key.capacity >= 8 ? key.ptr : (wchar_t*)key.buf,key.size);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->AddMember(hash,&a78);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->SetMemberName(&key,hash);
 }
 {
     std::wstring key(L"Name");
     unsigned hash = Crc32Wide(key.capacity >= 8 ? key.ptr : (wchar_t*)key.buf,key.size);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->AddMember(hash,&a88);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->SetMemberName(&key,hash);
 }
 {
     std::wstring key(L"Ingredients");
     unsigned hash = Crc32Wide(key.capacity >= 8 ? key.ptr : (wchar_t*)key.buf,key.size);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->AddMember(hash,&list);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->SetMemberName(&key,hash);
 }
 {
     std::wstring key(L"ProductResRef");
     unsigned hash = Crc32Wide(key.capacity >= 8 ? key.ptr : (wchar_t*)key.buf,key.size);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->AddMember(hash,&aCC);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->SetMemberName(&key,hash);
 }
 {
     std::wstring key(L"ProductName");
     unsigned hash = Crc32Wide(key.capacity >= 8 ? key.ptr : (wchar_t*)key.buf,key.size);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->AddMember(hash,&aF4);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->SetMemberName(&key,hash);
 }
 {
     std::wstring key(L"ProductIcon");
     unsigned hash = Crc32Wide(key.capacity >= 8 ? key.ptr : (wchar_t*)key.buf,key.size);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->AddMember(hash,&a11C);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->SetMemberName(&key,hash);
 }
 {
     std::wstring key(L"ProductDescription");
     unsigned hash = Crc32Wide(key.capacity >= 8 ? key.ptr : (wchar_t*)key.buf,key.size);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->AddMember(hash,&a144);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->SetMemberName(&key,hash);
 }
 {
     std::wstring key(L"ProductAbilityID");
     unsigned hash = Crc32Wide(key.capacity >= 8 ? key.ptr : (wchar_t*)key.buf,key.size);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->AddMember(hash,&a16C);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->SetMemberName(&key,hash);
 }
 {
     std::wstring key(L"HaveAllIngredients");
     unsigned hash = Crc32Wide(key.capacity >= 8 ? key.ptr : (wchar_t*)key.buf,key.size);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->AddMember(hash,&a17C);
     ((Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>*)this)->SetMemberName(&key,hash);
 }
 RecipeResRefStorage ref(product);
 ItemTemplate::ReadDisplay(&ref.value,aF4.GetAddress_0xC(),a11C.GetAddress_0xC(),a144.GetAddress_0xC(),a16C.GetAddress_0xC());
}




