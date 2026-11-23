#define wstring ObserverSDKWString
#include <vector>
#undef wstring
#include "Messages/Observer.h"
#include "SmartData/TokenStringNotifier.h"  // verified class header (tools/adopt.py)
// IAttribute/MessageObserver header adoption conflicts are documented in
// header-issue.txt; retain the packet declarations that reproduce this table.
namespace ECBase {
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
struct ECString;
}

struct FilteredGroupedItemView;

namespace SmartData {
struct NamedMemberLookup {};
class IAttribute {
public:
    virtual void* FindMember(unsigned);
    virtual ~IAttribute();
    virtual int HasMember(unsigned);
    virtual void AddMember(unsigned, void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*, unsigned);
};
struct NoMemberLookup {};
struct IndexedPointerMemberLookup {};
struct InternalStorage {};
class ObserverNotification { public: virtual ~ObserverNotification() throw(); };

template<class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    unsigned unk08, value;
    __declspec(noinline) Attribute(const unsigned int& v) { value = v; unk08 = 0; }
    virtual void* FindMember(unsigned);
    __forceinline virtual ~Attribute() {}
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x28 / 4];
    ~Attribute();
};

template<>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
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
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned);
    virtual ~Attribute();
    virtual void AddMember(unsigned, void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*, unsigned);
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttributeHashBase;

class AttributeHashInner : public ObserverNotification {
public:
    virtual ~AttributeHashInner();
    int pad[(0x38 - 4) / 4];
};

class SmartObject : public Messages::MessageObserver, public AttributeHashBase, public AttributeHashInner {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace std {
struct wstring {
    int unk0;
    union { wchar_t buf[8]; wchar_t* ptr; };
    int size;
    unsigned capacity;
    wstring(const wchar_t* s);
    ~wstring();
};
}
namespace ECBase {
struct ECString : std::wstring {
    __forceinline ECString(const wchar_t* s) : std::wstring(s) {}
    __forceinline ~ECString() {}
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(void*, void*, int, unsigned, unsigned);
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
    char pad[2];
};

class GUIStore : public GUIScene {
public:
    GUIStore();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIStore();
    virtual void OnShow();
    virtual void Close();
    SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
    SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr2;
    SmartData::TokenStringNotifier notif0;
    SmartData::TokenStringNotifier notif1;
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void GetType();
    virtual void Clone();
    virtual void InitType();
    virtual void vf3();
    virtual ~Message();
};
}
class PartyBackpackChangedMessage : public Messages::Message {
public:
    virtual void GetType();
    virtual void Clone();
    virtual void InitType();
    PartyBackpackChangedMessage() {}
};
class StoreChangedMessage : public Messages::Message {
public:
    virtual void GetType();
    virtual void Clone();
    virtual void InitType();
    StoreChangedMessage() {}
};
namespace SmartData {
class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned, SmartObject*);
    int pad;
    AttributeHashBase inner;
};
}
unsigned Crc32Wide(void*, int);

__forceinline void RegisterStoreMember(SmartData::AttributeHashBase* object, ECBase::ECString const& name, void* member)
{
    unsigned hash = Crc32Wide((void*)(name.capacity >= 8 ? name.ptr : name.buf), name.size);
    object->AddMember(hash, member);
    object->SetMemberName((void*)&name, hash);
}

// FUNCTION: 0x00729D60
GUI::GUIStore::GUIStore()
    : GUIScene(&ECBase::ECString(L"Store"), &ECBase::ECString(L"Store"), 3, 10, 0),
      attr(0), attr2(0),
      notif0(&ECBase::ECString(L"Party.Backpack"), new PartyBackpackChangedMessage, this),
      notif1(&ECBase::ECString(L"Store.Inventory"), new StoreChangedMessage, this)
{
    {
        ECBase::ECString name(L"GUIStore");
        SmartData::TokenManager* manager = SmartData::TokenManager::Get();
        unsigned hash = Crc32Wide(name.capacity >= 8 ? name.ptr : name.buf, name.size);
        manager->SetObject(hash, this);
        manager->inner.SetMemberName(&name, hash);
    }
    RegisterStoreMember(this, ECBase::ECString(L"PartyBackpackView"), &attr);
    RegisterStoreMember(this, ECBase::ECString(L"StoreView"), &attr2);
}
