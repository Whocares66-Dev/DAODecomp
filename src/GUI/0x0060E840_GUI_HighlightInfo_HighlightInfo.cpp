// Candidate for 0x0060E840 GUI::HighlightInfo::HighlightInfo.

#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
namespace StandaloneMessageHeaders {
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
}
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef std
#undef Observer
// HighlightInfo inherits the concrete IAttribute implementations of these slots.
#define HasMember(arg) HasMember(arg); static const int hasMemberReserved
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdReserved
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include <string>

namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}

unsigned int Crc32Wide(void* data, int length);

namespace ECBase { template<class K, class V, class P> class ECHashMap {}; template<class K> class ECHashParams {}; }
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {};
class ObserverNotification : public Messages::Observable {};
template<class T, class L, class S, class N> class Attribute : public IAttribute, public N { public: Attribute(const T&) throw(); virtual void* FindMember(unsigned int); virtual ~Attribute() throw(); virtual void AddMember(unsigned int, void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*, unsigned int);
    virtual void* CreateMemberIterator();
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    T value; };
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;
class SmartObject : public Messages::MessageObserver, public SmartAttribute { public: SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); int unk2C[11]; };
}
struct MemberNameStorage {
    unsigned int words[sizeof(std::wstring) / sizeof(unsigned int)];
};

inline void* operator new(size_t, MemberNameStorage& storage) throw() {
    return storage.words;
}

class MemberName {
    MemberNameStorage storage;
public:
    explicit __forceinline MemberName(const wchar_t* text) { new (storage) std::wstring(text); }
    __forceinline std::wstring& value() { return *reinterpret_cast<std::wstring*>(storage.words); }
    __forceinline ~MemberName() { value().~basic_string(); }
};
namespace GUI {
class HighlightInfo : public SmartData::SmartObject { public: HighlightInfo(); virtual ~HighlightInfo(); SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrBool58; SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrInt68; };
}

// FUNCTION: 0x0060E840
GUI::HighlightInfo::HighlightInfo() : attrBool58(false), attrInt68(0) {
    SmartData::SmartAttribute* base = this;
    unsigned int k1;
    unsigned int k2;
    {
        MemberName name(L"Highlight");
        std::wstring& s1 = name.value();
        void* d1;
        d1 = const_cast<wchar_t*>(s1.c_str());
        k1 = Crc32Wide(d1, s1.size());
        base->AddMember(k1, &attrBool58);
        base->SetMemberName(&s1, k1);
    }
    {
        MemberName name(L"HighlightArg");
        std::wstring& s2 = name.value();
        void* d2;
        d2 = const_cast<wchar_t*>(s2.c_str());
        k2 = Crc32Wide(d2, s2.size());
        base->AddMember(k2, &attrInt68);
        base->SetMemberName(&s2, k2);
    }
}
