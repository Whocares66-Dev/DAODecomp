// Constructs the journal scene and registers its named attributes.

#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int unk0;
    union { wchar_t* ptr; wchar_t buf[8]; };
    unsigned int size;
    int capacity;
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}

namespace ECBase {
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
struct ECString : std::wstring { ECString() : std::wstring() {} ECString(const wchar_t* s) : std::wstring(s) {} };
}

namespace SmartData {
class IAttribute { public: virtual void* FindMember(); virtual ~IAttribute(); virtual void HasMember(); virtual void AddMember(unsigned int, void*); virtual void RemoveMember(); virtual unsigned char SetMemberName(void*, unsigned int); virtual unsigned int GetMemberId(void*); };
struct NamedMemberLookup {};
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification { virtual ~ObserverNotification(); int unk4[13]; };

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x28 / 4];
    Attribute(const Attribute& other);
    Attribute(void*);
    ~Attribute();
};

template<>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
    Attribute(const Attribute& other) throw();
    Attribute(const bool&) throw();
    ~Attribute();
};

template<>
class Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
    Attribute(const Attribute& other) throw();
    Attribute(const int&) throw();
    ~Attribute();
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad[1];
};



class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
};

}

namespace SmartData {
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void* FindMember();
    virtual void AddMember(unsigned int, void*); virtual void RemoveMember();
    virtual unsigned char SetMemberName(void*, unsigned int);
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}


namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const GUIScene& other);
    GUIScene(const ECBase::ECString&, const ECBase::ECString&, int, unsigned int, unsigned int);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    std::wstring name;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> filename;
    int layer;
    unsigned int behaviourMask;
    unsigned int movieFlags;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cached;
    void* system;
    bool shown;
    bool hiddenKept;
    char field_0xBE;
    char field_0xBF;
};

class GUIJournal : public GUIScene {
public:
    GUIJournal(const GUIJournal& other);
    GUIJournal();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIJournal();
    virtual void OnShow();
    virtual void Close();

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a0c0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a0e8;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a110;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a120;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a148;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a170;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a198;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1c0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a1e8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a210;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a238;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a248;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a258;
};
}


namespace SmartData { class TokenManager { public: int unk0; IAttribute names; static TokenManager* Get(); void SetObject(unsigned int, SmartObject*); }; }
unsigned int __cdecl Crc32Wide(void*, int);
__forceinline void RegisterAttribute(SmartData::IAttribute* attributes, void* member, const wchar_t* label)
{
    ECBase::ECString s(label);
    void* data = (unsigned int)s.capacity >= 8u ? s.ptr : s.buf;
    unsigned int h = Crc32Wide(data, s.size);
    attributes->AddMember(h, member);
    attributes->SetMemberName(&s, h);
}
// FUNCTION: 0x007083F0
GUI::GUIJournal::GUIJournal()
 : GUIScene(ECBase::ECString(L"Journal"), ECBase::ECString(L"journal"), 3, 10, 0),
   a0c0(&std::wstring()), a0e8(&std::wstring()), a110(false),
   a120(&std::wstring()), a148(&std::wstring()), a170(&std::wstring()),
   a198(&std::wstring()), a1c0(&std::wstring()), a1e8(&std::wstring()),
   a210(&std::wstring()), a238(0), a248(false), a258(&std::wstring())
{
    SmartData::IAttribute* attributes = this;
    { ECBase::ECString s(L"GUIJournal"); SmartData::TokenManager* t = SmartData::TokenManager::Get(); void* data = (unsigned int)s.capacity >= 8u ? s.ptr : s.buf; unsigned int h = Crc32Wide(data, s.size); t->SetObject(h, this); t->names.SetMemberName(&s, h); }
    RegisterAttribute(attributes, &a0c0, L"NotificationQuest");
    RegisterAttribute(attributes, &a0e8, L"NotificationQuestGroup");
    RegisterAttribute(attributes, &a110, L"NotificationQuestIsCompleted");
    RegisterAttribute(attributes, &a120, L"NotificationCodex");
    RegisterAttribute(attributes, &a148, L"NotificationCodexGroup");
    RegisterAttribute(attributes, &a170, L"LastSelectedQuest");
    RegisterAttribute(attributes, &a198, L"LastSelectedQuestGroup");
    RegisterAttribute(attributes, &a1c0, L"LastSelectedCompletedQuest");
    RegisterAttribute(attributes, &a1e8, L"LastSelectedCompletedQuestGroup");
    RegisterAttribute(attributes, &a210, L"LastSelectedCodex");
    RegisterAttribute(attributes, &a238, L"LastSelectedCodexGroup");
    RegisterAttribute(attributes, &a248, L"NotificationOpenPRCTab");
    RegisterAttribute(attributes, &a258, L"NotificationContentID");
}
