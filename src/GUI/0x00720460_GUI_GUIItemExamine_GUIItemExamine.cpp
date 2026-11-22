// Isolate the standalone headers from MessageObserver's embedded dependencies.
#define Observer StandaloneObserver
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Observer
#define Messages StandaloneReceiverMessages
#include "Messages/MessageReceiver.h"
#undef Messages
#include "Messages/MessageObserver.h"
// These slots have concrete out-of-line implementations in IAttribute.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
namespace std {
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    basic_string(const wchar_t* s);
    ~basic_string();
    int allocator;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    };
    unsigned size;
    unsigned res;
};
}

namespace ECBase {
class ECString;
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
}

class ShowItemExamineMessage;

namespace Messages {
class AttributeTail {
public:
    virtual void Slot0();
};
}

namespace SmartData {
struct NamedMemberLookup;
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;

class TokenSub {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* name, unsigned int key);
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int key, void* obj);
    int pad0;
    TokenSub sub;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const std::wstring& v);
    ~Attribute();
    int pad[0x28 / 4];
};

template <class L, class S, class N>
class Attribute<bool, L, S, N> {
public:
    Attribute(const bool& v) throw();
    ~Attribute();
    int pad[0x10 / 4];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
 virtual void* FindMember(unsigned int token);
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
 virtual void* CreateMemberIterator();
};

}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template <class T> void RegisterText(const std::wstring& name);
};

unsigned int Crc32Wide(void* data, int length);

namespace GUI {

class GUIScene : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public Messages::AttributeTail {
public:
    GUIScene(const GUIScene& other);
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int b, unsigned int flags);
    virtual void OnNotify(void* attribute);
    int pad0[(0xc0 - 0x24) / 4];
};

class GUIItemExamine : public GUIScene {
public:
    GUIItemExamine();
    GUIItemExamine(const GUIItemExamine& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIItemExamine();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> raw0xC0;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> raw0xE8;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> raw0xF8;
};

}

__forceinline unsigned int NameHash(const std::wstring& s)
{
    void* p = (void*)s.ptr; if (s.res < 8) p = (void*)s.buf;
    return Crc32Wide(p, s.size);
}

// FUNCTION: 0x00720460
GUI::GUIItemExamine::GUIItemExamine()
    : GUIScene(L"ItemExamine", L"ItemExamine", 4, 0, 0x20), raw0xC0(L""), raw0xE8(false), raw0xF8(false)
{
    {
        std::wstring name(L"GUIItemExamine");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int h = NameHash(name);
        tm->SetObject(h, this);
        tm->sub.Slot5(&name, h);
    }
    {
        std::wstring t(L"ItemToken");
        unsigned int h = NameHash(t);
        SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* ab = this;
        ab->AddMember(h, (void*)&raw0xC0);
        ab->SetMemberName(&t, h);
    }
    {
        std::wstring t(L"RightSide");
        unsigned int h = NameHash(t);
        SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* ab = this;
        ab->AddMember(h, (void*)&raw0xE8);
        ab->SetMemberName(&t, h);
    }
    {
        std::wstring t(L"CheckRequirements");
        unsigned int h = NameHash(t);
        SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* ab = this;
        ab->AddMember(h, (void*)&raw0xF8);
        ab->SetMemberName(&t, h);
    }
    {
        std::wstring t(L"ShowItemExamineMessage");
        MessageFactoryRegistry::Get()->RegisterText<ShowItemExamineMessage>(t);
    }
}
