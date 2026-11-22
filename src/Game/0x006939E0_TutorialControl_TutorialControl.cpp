// Candidate for 0x006939E0 TutorialControl::TutorialControl (default constructor).

// This vtable inherits the out-of-line IAttribute implementations of both slots.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"

// The standalone headers also declare private views of the observer bases.
namespace StandaloneReceiver {
#include "Messages/MessageReceiver.h"
}
namespace StandaloneObserver {
#include "Messages/Observer.h"
}
#define vector ObservableVector
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef vector

template<> __declspec(noinline) std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> __declspec(noinline) std::wstring::~basic_string();
template<> __declspec(noinline) std::vector<void*>::vector(unsigned int);
template<> __declspec(noinline) void std::vector<void*>::_Tidy() throw();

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

class Tutorial;

namespace ECBase {
template <class T>
class ECDynArray;
template<class K> struct ECHashParams {};
template<class K, class V, class P> class ECHashMap;
}

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute;
template<class T, class S, class N>
class Attribute<T, NamedMemberLookup, S, N> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    char memberStorage[0x30];
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttrIface;

class SmartObject : public Messages::MessageObserver, public AttrIface {
public:
    SmartObject();
    virtual ~SmartObject();
};

struct NoMemberLookup {};
struct IndexedPointerMemberLookup {};

template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute() {}
    Attribute(const T& value) throw();
    ~Attribute();
    char pad[0x10];
};

template <>
class Attribute<ECBase::ECDynArray<Tutorial*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const std::vector<void*>& value = std::vector<void*>(0));
    ~Attribute();
    char pad[0x1c];
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int key, SmartObject* obj);
    char pad0[4];
    AttrIface tn;
};
}

typedef SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> DynAttr;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> BoolAttr;
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttr;

class TutorialControl : public SmartData::SmartObject {
public:
    TutorialControl();
    DynAttr attr58;
    BoolAttr attr74;
    unsigned char b84;
    int i88;
    IntAttr attr8c;
    int i9c;
    int ia0;
};

// FUNCTION: 0x006939E0
TutorialControl::TutorialControl()
    : attr58(), attr74(false), b84(0), i88(0), attr8c(0), i9c(0), ia0(0)
{
    SmartData::AttrIface* named = (SmartData::AttrIface*)((char*)this + 0x1c);
    {
        MemberName memberName(L"TutorialList");
        std::wstring& s = memberName.value();
        unsigned int key = Crc32Wide((void*)s.c_str(), s.size());
        named->AddMember(key, &attr58);
        named->SetMemberName(&s, key);
    }
    {
        MemberName memberName(L"Enabled");
        std::wstring& s = memberName.value();
        unsigned int key = Crc32Wide((void*)s.c_str(), s.size());
        named->AddMember(key, &attr74);
        named->SetMemberName(&s, key);
    }
    {
        MemberName memberName(L"TrainingStep");
        std::wstring& s = memberName.value();
        unsigned int key = Crc32Wide((void*)s.c_str(), s.size());
        named->AddMember(key, &attr8c);
        named->SetMemberName(&s, key);
    }
    {
        MemberName memberName(L"Tutorials");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        std::wstring& s = memberName.value();
        unsigned int key = Crc32Wide((void*)s.c_str(), s.size());
        tm->SetObject(key, this);
        tm->tn.SetMemberName(&s, key);
    }
}



