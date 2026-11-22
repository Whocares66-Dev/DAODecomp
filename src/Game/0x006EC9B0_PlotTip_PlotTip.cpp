// Candidate for 0x006EC9B0 PlotTip::PlotTip.
#pragma push_macro("__forceinline")
#define __forceinline __declspec(noinline)
#include "ECBase/ECString.h"
#pragma pop_macro("__forceinline")
#include "SmartData/IAttribute.h"
#undef GetClassInfo
#undef RegisterClass

namespace ECBase {
template <class K, class V, class P> class ECHashMap { public: int pad[4]; };
template <class K> struct ECHashParams { };
class IAttribute;
}

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct ObjectIDMemberLookup {};
struct InternalStorage {};
class ObserverNotification { public: virtual ~ObserverNotification(); int observers; };

template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(void* value);
    ~Attribute();
    int pad[4];
};

template <>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(void* value) throw();
    ~Attribute();
    int pad[4];
};

template <>
class Attribute<ECBase::ECHashMap<unsigned int, ECBase::IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual int IAttribute::HasMember(unsigned int id);
    virtual unsigned int IAttribute::GetMemberId(void* name);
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

namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad[1];
};
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* Clone();
    virtual void OnNotify(void*);
    virtual ~MessageObserver();
};
}

typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, ECBase::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> HashAttr;

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, ECBase::IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual void GetClassInfo();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

unsigned int Crc32Wide(void* data, int length);

class PlotTip : public SmartData::SmartObject {
public:
    PlotTip(void* tooltip, unsigned int objectId, bool active);
    virtual ~PlotTip();
    SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> object;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> tooltip;
    int gap78[6];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> activeQuest;
};

__forceinline void* PlotTipStringData(const std::wstring& s) {
    if (s._Myres >= 8) return (void*)s.heap;
    return (void*)s.buffer;
}
struct PlotMemberName : public std::wstring {
    __forceinline PlotMemberName(const wchar_t* text) : std::wstring(text) {}
    ~PlotMemberName();
};
#pragma inline_depth(0)
// FUNCTION: 0x006EC9B0
// (HashAttr is SmartData::HashAttr)
PlotTip::PlotTip(void* tip, unsigned int objectId, bool active)
    : object(&objectId), tooltip(tip), activeQuest(&active)
{
    unsigned int h;
    SmartData::HashAttr* m;
    {
        std::wstring s(L"Object");
        h = Crc32Wide(PlotTipStringData(s), s._Mysize);
        m = this;
        m->AddMember(h, &object);
        m->SetMemberName(&s, h);
    }
    {
        std::wstring s(L"Tooltip");
        h = Crc32Wide(PlotTipStringData(s), s._Mysize);
        m = this;
        m->AddMember(h, &tooltip);
        m->SetMemberName(&s, h);
    }
    {
        PlotMemberName s(L"ActiveQuest");
        h = Crc32Wide(PlotTipStringData(s), s._Mysize);
        m = this;
        m->AddMember(h, &activeQuest);
        m->SetMemberName(&s, h);
    }
}
