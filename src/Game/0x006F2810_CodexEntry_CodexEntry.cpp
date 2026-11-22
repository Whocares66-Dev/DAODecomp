#include "Messages/MessageObserver.h"

#include <hash_map>
class Stub {
public:
    void* GetAddress_0xC();
    class TailCallVirtual {
    public:
        void TailCallVirtual_0xC(void* owner);
    };
};
namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned int token) = 0;
    virtual ~IAttribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value) = 0;
    virtual void RemoveMember(unsigned int key) = 0;
    virtual unsigned char SetMemberName(void* name, unsigned int key) = 0;
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key) = 0;
    virtual void vf20() = 0;
    virtual void NotifyObservers() = 0;
    virtual void SetFromText(void* text) = 0;
    virtual void* GetTextInto(void* outText) = 0;
    virtual void* GetText(void* out) = 0;
    virtual double GetNumber() = 0;
    virtual int* GetTypeTag() = 0;
    virtual bool SetFromAttribute(void* other) = 0;
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();


};
}



#include "Messages/IObservable.h"
namespace std { template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > { public: basic_string(const wchar_t*); ~basic_string(); int allocator; union { wchar_t* ptr; int buf[4]; } storage; unsigned int size, capacity; }; }
namespace Messages { class Observable : public IObservable { public: virtual ~Observable(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*); }; }
struct TlkString;
namespace ECBase {
class ECString { public: ECString(const wchar_t*); ~ECString(); int allocator; union { wchar_t* ptr; int buf[4]; } storage; unsigned int size, capacity; };
template<class T> struct ECHashParams;
template<class K,class V,class P> struct ECHashMap;
template<class T> class ECDynArray { public: ECDynArray(unsigned int); ~ECDynArray() {} std::vector<T> v; };
}
unsigned int Crc32Wide(void*, int);
namespace SmartData {
struct NoMemberLookup; struct NamedMemberLookup; struct IndexedMemberLookup; struct InternalStorage; struct ObserverNotification;
template<class T,class L,class S,class O> class Attribute { public: Attribute(const T&); ~Attribute(); };
template<class T,class L,class S,class O> class Attribute<T*,L,S,O>;
template<> class Attribute<int,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const int&) throw(); ~Attribute(); };
template<> class Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const bool&) throw(); ~Attribute(); };
template<> class Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(void*); ~Attribute(); };
template<> class Attribute<TlkString,NoMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const TlkString*); ~Attribute(); };
class SmartObject;
typedef ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> > Hash;
template<> class Attribute<Hash,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public:
 virtual void* FindMember(unsigned int); virtual ~Attribute(); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual void* GetMemberName(unsigned int); virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*); virtual void* CreateMemberIterator(); char pad[0x34];
};
class SmartObject : public Messages::MessageObserver, public Attribute<Hash,NamedMemberLookup,InternalStorage,ObserverNotification> { public: SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); virtual void* GetOwner(); };
}
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> ResRefAttr;
typedef SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> NameAttr;
typedef SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> IndexAttr;
typedef SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> BoolAttr;
typedef SmartData::Attribute<ECBase::ECDynArray<NameAttr>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> DescAttr;
class CodexEntry : public SmartData::SmartObject { public: CodexEntry(ECBase::ECString*,TlkString*); virtual ~CodexEntry(); ResRefAttr resRef; char pad0[0x27]; NameAttr name; char pad1[0x33]; IndexAttr index; char pad2[0xf]; BoolAttr locked; char pad3[0xf]; BoolAttr updated; char pad4[0xf]; DescAttr descriptions; };
#define ADD(n, field) { std::wstring s(L##n); unsigned int id = Crc32Wide(s.capacity >= 8 ? (void*)s.storage.ptr : (void*)s.storage.buf, s.size); ((SmartData::IAttribute*)this)->AddMember(id, &field); ((SmartData::IAttribute*)this)->SetMemberName(&s, id); }
// FUNCTION: 0x006F2810
CodexEntry::CodexEntry(ECBase::ECString* rr, TlkString* nm) : resRef(rr), name(nm), index(0), locked(true), updated(false), descriptions(ECBase::ECDynArray<NameAttr>(0)) {
 ADD("ResRef",resRef) ADD("Name",name) ADD("Locked",locked) ADD("Updated",updated) ADD("Index",index) ADD("Descriptions",descriptions)
}








