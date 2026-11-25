// Constructs the journal scene and registers its named attributes.

#include "Messages/MessageObserver.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include <windows.h>
#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
// These two interface slots have concrete inherited implementations.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int memberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
namespace ECBase {
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
}

namespace SmartData {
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
    Attribute(const ECBase::ECString&);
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

namespace SmartData {
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void* FindMember(unsigned int);
    virtual void AddMember(unsigned int, void*); virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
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
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject(const SmartObject& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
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
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    ECBase::ECString name;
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
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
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


namespace SmartData { class TokenManager { public: int unk0; Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> names; static TokenManager* Get(); void SetObject(unsigned int, SmartObject*); }; }

// Word-aligned storage preserves the original VC8 stack frame for named strings.
// JournalText owns the ECString constructed there for its full lifetime.
class JournalText {
    typedef ECBase::ECString String;
    unsigned storage[sizeof(String) / sizeof(unsigned)];
    typedef char CheckSize[sizeof(String) % sizeof(unsigned) == 0 ? 1 : -1];
    typedef char CheckAlignment[__alignof(unsigned) >= __alignof(String) ? 1 : -1];

    JournalText(const JournalText&);
    JournalText& operator=(const JournalText&);

public:
    __forceinline String& value() { return *reinterpret_cast<String*>(storage); }
    __forceinline explicit JournalText(const wchar_t* text) { value().ECBase::ECString::ECString(text); }
    __forceinline ~JournalText() { value().~String(); }
    __forceinline operator const String&() { return value(); }
};

__forceinline void RegisterAttribute(SmartData::IAttribute* attributes, void* member, const wchar_t* label)
{
    JournalText text(label);
    ECBase::ECString& name = text.value();
    unsigned int hash = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
    attributes->AddMember(hash, member);
    attributes->SetMemberName(&name, hash);
}

// FUNCTION: 0x007083F0
GUI::GUIJournal::GUIJournal()
 : GUIScene(JournalText(L"Journal"), JournalText(L"journal"), 3, 10, 0),
   a0c0(ECBase::ECString()), a0e8(ECBase::ECString()), a110(false),
   a120(ECBase::ECString()), a148(ECBase::ECString()), a170(ECBase::ECString()),
   a198(ECBase::ECString()), a1c0(ECBase::ECString()), a1e8(ECBase::ECString()),
   a210(ECBase::ECString()), a238(0), a248(false), a258(ECBase::ECString())
{
    SmartData::IAttribute* attributes = this;
    {
        JournalText text(L"GUIJournal");
        SmartData::TokenManager* manager = SmartData::TokenManager::Get();
        ECBase::ECString& name = text.value();
        unsigned int hash = Crc32Wide(const_cast<wchar_t*>(name.c_str()), name.size());
        manager->SetObject(hash, this);
        manager->names.SetMemberName(&name, hash);
    }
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
