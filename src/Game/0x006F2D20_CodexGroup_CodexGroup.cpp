// Observer.h supplies ECDynArray using a private model of vector. Keep
// that model separate from the library vector used by MessageObserver.h.
#define std ObserverStorage
#define Observer ArrayObserver
#include "Messages/Observer.h"
#undef Observer
#undef std
#include "Messages/MessageReceiver.h"
// MessageObserver's verified receiver interface has ClassInfo returns.
#define MessageReceiver ObserverReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver
#include "SmartData/IAttribute.h"
#include <string>

// These library routines are out of line in the game.
namespace std {
template<> vector<void*>::vector(size_type);
template<> void vector<void*>::_Tidy() throw();
template<> __forceinline vector<void*>::~vector() throw() { _Tidy(); }
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
template<> __forceinline const wchar_t* basic_string<wchar_t>::data() const {
 const wchar_t* p = _Bx._Ptr;
 if (_Myres < 8) p = _Bx._Buf;
 return p;
}
}

// Keep local string storage in words to match the original stack layout.
class LocalWideString {
 int storage[7];
public:
 __forceinline LocalWideString(const wchar_t* text) { ((std::wstring*)storage)->std::basic_string<wchar_t>::basic_string(text); }
 __forceinline ~LocalWideString() { ((std::wstring*)storage)->std::basic_string<wchar_t>::~basic_string(); }
 __forceinline const wchar_t* data() const { return ((const std::wstring*)storage)->data(); }
 __forceinline unsigned int size() const { return ((const std::wstring*)storage)->size(); }
 __forceinline std::wstring* operator&() { return (std::wstring*)storage; }
};

typedef char CheckObserverSize[sizeof(Messages::MessageObserver) == 0x1c ? 1 : -1];
typedef char CheckStringSize[sizeof(std::wstring) == 0x1c ? 1 : -1];
typedef char CheckArraySize[sizeof(ECBase::ECDynArray<void*>) == 16 ? 1 : -1];
unsigned int Crc32Wide(const void*, int);
namespace ECBase { template<class K> struct ECHashParams {}; template<class K,class V,class P> struct ECHashMap {}; }
namespace SmartData {
struct NoMemberLookup {}; struct IndexedPointerMemberLookup {}; struct InternalStorage {}; struct ObserverNotification { virtual ~ObserverNotification(); }; struct NamedMemberLookup {}; struct TlkString {};

template<class T,class L,class S,class N,int Size> class Attribute : public IAttribute, public ObserverNotification {
public:
 Attribute(const void*); ~Attribute();
 virtual void* FindMember(unsigned int);
 virtual int IAttribute::HasMember(unsigned int);
 virtual void AddMember(unsigned int, void*);
 virtual void RemoveMember(unsigned int);
 virtual unsigned char SetMemberName(void*, unsigned int);
 virtual unsigned int IAttribute::GetMemberId(void*);
 virtual void* GetMemberName(unsigned int);
 virtual void vf20();
 virtual void NotifyObservers();
 virtual void SetFromText(void*);
 virtual void* GetTextInto(void*);
 virtual void* GetText(void*);
 virtual double GetNumber();
 virtual int* GetTypeTag();
 virtual bool SetFromAttribute(void*);
 virtual void* CreateMemberIterator();
 int pad[(Size-8)/4];
};
template<> class Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification,0x10> { public: Attribute(const void*) throw(); ~Attribute(); int pad[4]; };
template<> class Attribute<int,NoMemberLookup,InternalStorage,ObserverNotification,0x10> { public: Attribute(const void*) throw(); ~Attribute(); int pad[4]; };

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification,0x3c> { public: SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
class CodexEntry;
typedef SmartData::Attribute<SmartData::TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification,0x34> NameAttr;
typedef SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification,0x10> BoolAttr;
typedef SmartData::Attribute<ECBase::ECDynArray<CodexEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification,0x1c> ListAttr;
typedef SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification,0x10> IntAttr;
class CodexGroup : public SmartData::SmartObject { public: CodexGroup(void*,int); virtual ~CodexGroup(); NameAttr name; BoolAttr updated; ListAttr codexList; IntAttr codexGroup; };
// FUNCTION: 0x006F2D20
CodexGroup::CodexGroup(void* n,int id) : name(n), updated((*(bool*)&n = false, &n)), codexList(&std::vector<void*>(0)), codexGroup(&id) {
 { LocalWideString s(L"Name"); n=(void*)Crc32Wide(s.data(),s.size());  ((SmartData::IAttribute*)((char*)this+0x1c))->AddMember((unsigned int)n,&name); ((SmartData::IAttribute*)((char*)this+0x1c))->SetMemberName(&s,(unsigned int)n); }
 { LocalWideString s(L"Updated"); unsigned int h=Crc32Wide(s.data(),s.size()); ((SmartData::IAttribute*)((char*)this+0x1c))->AddMember(h,&updated); ((SmartData::IAttribute*)((char*)this+0x1c))->SetMemberName(&s,h); }
 { LocalWideString s(L"CodexList"); unsigned int h=Crc32Wide(s.data(),s.size()); ((SmartData::IAttribute*)((char*)this+0x1c))->AddMember(h,&codexList); ((SmartData::IAttribute*)((char*)this+0x1c))->SetMemberName(&s,h); }
 { LocalWideString s(L"CodexGroup"); unsigned int h=Crc32Wide(s.data(),s.size()); ((SmartData::IAttribute*)((char*)this+0x1c))->AddMember(h,&codexGroup); ((SmartData::IAttribute*)((char*)this+0x1c))->SetMemberName(&s,h); }
}
