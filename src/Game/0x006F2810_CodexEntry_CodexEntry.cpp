#include "Messages/Observable.h"
#include <vector>
#define __forceinline __declspec(noinline)
#pragma optimize("", off)
#define throw(x)
#include "ECBase/ECString.h"
#undef throw
#pragma optimize("", on)
#undef __forceinline
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::~basic_string();
#undef GetClassInfo
#undef RegisterClass
#include "SmartData/IAttribute.h"
#include "Messages/MessageObserver.h"

struct TlkString;
namespace ECBase {
template<class T> struct ECHashParams;
template<class K,class V,class P> struct ECHashMap;
template<class T> class ECDynArray { public: ECDynArray(unsigned int); __forceinline ~ECDynArray() {} std::vector<T> v; };
}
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
 virtual void* FindMember(unsigned int); virtual ~Attribute(); virtual int IAttribute::HasMember(unsigned int); virtual unsigned int IAttribute::GetMemberId(void*); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual void* GetMemberName(unsigned int); virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*); virtual void* CreateMemberIterator(); char pad[0x30];
};
class SmartObject : public Messages::MessageObserver, public Attribute<Hash,NamedMemberLookup,InternalStorage,ObserverNotification> { public: SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual int RegisterClass(); virtual ~SmartObject(); virtual void* GetOwner(); };
}
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> ResRefAttr;
typedef SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> NameAttr;
typedef SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> IndexAttr;
typedef SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> BoolAttr;
typedef SmartData::Attribute<ECBase::ECDynArray<NameAttr>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> DescAttr;
class CodexEntry : public SmartData::SmartObject { public: CodexEntry(ECBase::ECString*,TlkString*); virtual ~CodexEntry(); ResRefAttr resRef; char pad0[0x27]; NameAttr name; char pad1[0x33]; IndexAttr index; char pad2[0xf]; BoolAttr locked; char pad3[0xf]; BoolAttr updated; char pad4[0xf]; DescAttr descriptions; };
struct LocalWide { int storage[7]; LocalWide(const wchar_t* p) { ((std::wstring*)storage)->std::basic_string<wchar_t>::basic_string(p); } ~LocalWide() { ((std::wstring*)storage)->std::basic_string<wchar_t>::~basic_string(); } std::wstring& get() { return *(std::wstring*)storage; } };
#define ADD(n, field) { LocalWide local(L##n); std::wstring& s = local.get(); unsigned int id = Crc32Wide((void*)s.c_str(), s.size()); ((SmartData::IAttribute*)this)->AddMember(id, &field); ((SmartData::IAttribute*)this)->SetMemberName(&s, id); }
// FUNCTION: 0x006F2810
CodexEntry::CodexEntry(ECBase::ECString* rr, TlkString* nm) : resRef(rr), name(nm), index(0), locked(true), updated(false), descriptions(ECBase::ECDynArray<NameAttr>(0)) {
 ADD("ResRef",resRef) ADD("Name",name) ADD("Locked",locked) ADD("Updated",updated) ADD("Index",index) ADD("Descriptions",descriptions)
}
