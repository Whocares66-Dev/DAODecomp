#include "ECBase/ECString.h"
#include <vector>
#include "Messages/Observer.h"
// These two inherited slots have out-of-line base implementations in this
// hierarchy. Convert only their pure specifiers to static constant initializers;
// the included class still owns the declarations and its layout is unchanged.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"
// Observable.h supplies the concrete observable, with independent support types.
#include "Messages/Observable.h"

// The imported STL's string family is unused by the adopted interfaces.
// Retain the original ABI declaration for the game's out-of-line string calls.
namespace ECBase {
class ECString;
template<class T> class ECHashParams {};
template<class K,class V,class P> class ECHashMap {};
}
unsigned int __cdecl Crc32Wide(void*, int);
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T> struct AttrSize { enum { n=3 }; }; template<> struct AttrSize<ECBase::ECString> { enum { n=9 }; };
template<class T,class L,class S,class N> class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned);
    virtual int HasMember(unsigned);
    virtual void AddMember(unsigned,void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*,unsigned);
    virtual unsigned GetMemberId(void*);
    virtual void* GetMemberName(unsigned);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    Attribute(const T&) throw();
    virtual ~Attribute();
    int pad[AttrSize<T>::n];
   
};
template<class L,class S,class N> class Attribute<ECBase::ECString,L,S,N> : public IAttribute {
public:
    virtual void* FindMember(unsigned);
    virtual int HasMember(unsigned);
    virtual void AddMember(unsigned,void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*,unsigned);
    virtual unsigned GetMemberId(void*);
    virtual void* GetMemberName(unsigned);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    Attribute(const ECBase::ECString&);
    virtual ~Attribute();
    int pad[AttrSize<ECBase::ECString>::n];
   
};
template<class T,class S,class N> class Attribute<T,NamedMemberLookup,S,N> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned);
    virtual void AddMember(unsigned,void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*,unsigned);
    virtual void* GetMemberName(unsigned);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual void* CreateMemberIterator();
    int pad[12];
   
};
typedef Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> NamedAttribute;
class SmartObject : public Messages::MessageObserver, public NamedAttribute {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
   
};
}
namespace GUI { class DragData : public SmartData::SmartObject {
public:
    DragData();
    virtual ~DragData();
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a058;
SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a080;
SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a090;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a0A0;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a0C8;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a0F0;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a118;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a140;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a168;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a190;
SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a1B8;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a1C8;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a1D8;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a1E8;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a1F8;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a208;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a218;
}; }
// A member registered under its name's hash: the name is the caller's temporary (AGENTS.md).
static __forceinline void RegisterDragMember(SmartData::IAttribute* object, const ECBase::ECString& name, void* value)
{
    unsigned id = Crc32Wide((void*)name.c_str(), name.size());
    object->AddMember(id, value);
    object->SetMemberName(const_cast<ECBase::ECString*>(&name), id);
}
// FUNCTION: 0x0060DD80
GUI::DragData::DragData()
 : a058(ECBase::ECString()),
   a080(0U),
   a090(0U),
   a0A0(ECBase::ECString()),
   a0C8(ECBase::ECString()),
   a0F0(ECBase::ECString()),
   a118(ECBase::ECString()),
   a140(ECBase::ECString()),
   a168(ECBase::ECString()),
   a190(ECBase::ECString()),
   a1B8(0),
   a1C8(false),
   a1D8(false),
   a1E8(false),
   a1F8(false),
   a208(false),
   a218(false)
{
    RegisterDragMember(this, L"DragImage", &a058);
    RegisterDragMember(this, L"AbilityID", &a080);
    RegisterDragMember(this, L"ObjectID", &a090);
    RegisterDragMember(this, L"ItemTag", &a0A0);
    RegisterDragMember(this, L"RefTemplate", &a0C8);
    RegisterDragMember(this, L"DragSource", &a0F0);
    RegisterDragMember(this, L"OnPickupCallback", &a118);
    RegisterDragMember(this, L"OnValidDropCallback", &a140);
    RegisterDragMember(this, L"OnInvalidDropCallback", &a168);
    RegisterDragMember(this, L"DragAbortAttribute", &a190);
    RegisterDragMember(this, L"StackSize", &a1B8);
    RegisterDragMember(this, L"InfiniteStock", &a1C8);
    RegisterDragMember(this, L"OwnedByStore", &a1D8);
    RegisterDragMember(this, L"OwnedByBook", &a1E8);
    RegisterDragMember(this, L"OwnedByInventory", &a1F8);
    RegisterDragMember(this, L"OwnedByQuickbar", &a208);
    RegisterDragMember(this, L"Indestructible", &a218);
}
