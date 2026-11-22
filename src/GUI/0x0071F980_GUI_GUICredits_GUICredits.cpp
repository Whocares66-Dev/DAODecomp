// The standalone headers describe alternate views of MessageObserver's bases.
namespace ReceiverDeclarations {
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"
namespace ObserverDeclarations {
#include "Messages/Observer.h"
}
// Keep the recovered container and partial observer separate from the STL.
#define std ObservableContainers
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std
// These two inherited slots have out-of-line concrete implementations.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}

// Word storage keeps the original stack protection behavior for local strings.
struct LocalStringStorage { unsigned int words[sizeof(std::wstring) / sizeof(unsigned int)]; };
__forceinline void* operator new(size_t, LocalStringStorage& storage) throw() { return storage.words; }
class LocalString {
    LocalStringStorage storage;
public:
    __forceinline LocalString(const wchar_t* text) { new (storage) std::wstring(text); }
    __forceinline std::wstring& value() { return *reinterpret_cast<std::wstring*>(storage.words); }
    __forceinline operator const std::wstring&() { return value(); }
    __forceinline ~LocalString() { value().~basic_string(); }
};

unsigned __cdecl Crc32Wide(void* data, int length);

namespace ECBase {
class ECString;
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
}

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
class NamedMemberLookup;
template<class T> struct AttrSize { enum { words = 10 }; };
template<> struct AttrSize<unsigned> { enum { words = 4 }; };

template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const T& value);
    ~Attribute();
    int pad[AttrSize<T>::words];
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const std::wstring& value);
    ~Attribute();
    int pad[10];
};

template<>
class Attribute<ECBase::ECHashMap<unsigned, IAttribute*, ECBase::ECHashParams<unsigned> >,
                NamedMemberLookup, InternalStorage, ObserverNotification>
    : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual void AddMember(unsigned key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    int pad[12];
};
typedef Attribute<ECBase::ECHashMap<unsigned, IAttribute*, ECBase::ECHashParams<unsigned> >,
                  NamedMemberLookup, InternalStorage, ObserverNotification> MemberAttribute;

class SmartObject : public Messages::MessageObserver, public MemberAttribute {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned key, SmartObject* object);
    int unk0;
    MemberAttribute names;
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const std::wstring& name, const std::wstring& filename,
             int layer, unsigned behaviourMask, unsigned movieFlags);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void OnNotify(void* attribute);
    virtual ~GUIScene();
    int pad[(0xc0 - 0x58) / 4];
};
class GUICredits : public GUIScene {
public:
    GUICredits();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUICredits();
    virtual void OnShow();
    virtual void Close();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification> attrString;
    SmartData::Attribute<unsigned, SmartData::NoMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification> attrUInt;
    std::wstring credits;
};
}

// FUNCTION: 0x0071F980
GUI::GUICredits::GUICredits()
    : GUIScene(LocalString(L"Credits"), LocalString(L"Credits"), 6, 0, 0x20),
      attrString(std::wstring()), attrUInt(0), credits()
{
    SmartData::IAttribute* h = this;
    {
        LocalString localName(L"GUICredits");
        std::wstring& name = localName.value();
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        void* p = const_cast<wchar_t*>(name.c_str());
        unsigned key = Crc32Wide(p, name.size());
        tm->SetObject(key, this);
        tm->names.SetMemberName(&name, key);
    }
    {
        LocalString localName(L"CreditsText");
        std::wstring& name = localName.value();
        void* p = const_cast<wchar_t*>(name.c_str());
        unsigned key = Crc32Wide(p, name.size());
        h->AddMember(key, &attrString);
        h->SetMemberName(&name, key);
    }
    {
        LocalString localName(L"CreditsNewlines");
        std::wstring& name = localName.value();
        void* p = const_cast<wchar_t*>(name.c_str());
        unsigned key = Crc32Wide(p, name.size());
        h->AddMember(key, &attrUInt);
        h->SetMemberName(&name, key);
    }
}

