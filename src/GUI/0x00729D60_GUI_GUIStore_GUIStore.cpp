#define DAO_ADOPT_STORE_TYPES
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "PartyBackpackChangedMessage.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef GetClassInfo
#undef RegisterClass
#include "StoreChangedMessage.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"
#include "SmartData/TokenStringNotifier.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};

}

struct FilteredGroupedItemView;

namespace SmartData {
struct NamedMemberLookup {};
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


namespace SmartData {
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned);
    virtual ~Attribute();
    virtual void AddMember(unsigned, void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*, unsigned);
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
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttributeHashBase;

class AttributeHashInner : public ObserverNotification {
public:
    virtual ~AttributeHashInner();
    int pad[(0x38 - 4) / 4];
};

class SmartObject : public Messages::MessageObserver, public AttributeHashBase, public AttributeHashInner {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}


namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(void*, void*, int, unsigned, unsigned);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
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
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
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

namespace SmartData {
class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned, SmartObject*);
    int pad;
    AttributeHashBase inner;
};
}

__forceinline void RegisterStoreMember(SmartData::AttributeHashBase* object, ECBase::ECString const& name, void* member)
{
    unsigned hash = Crc32Wide((void*)name.c_str(), name.size());
    object->AddMember(hash, member);
    object->SetMemberName((void*)&name, hash);
}

// VC8 classifies ECString's inline wchar_t buffer as a /GS local buffer.
// Opaque, aligned storage keeps the original frame and temporary addresses;
// only the real ECString constructor, destructor and public API touch it.
class StoreString {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    typedef char StorageSizeCheck[sizeof(ECBase::ECString) % sizeof(int) == 0 ? 1 : -1];
    typedef char StorageAlignmentCheck[__alignof(ECBase::ECString) <= __alignof(int) ? 1 : -1];
    StoreString(const StoreString&);
    StoreString& operator=(const StoreString&);
public:
    __forceinline StoreString(const wchar_t* text) {
        // VC8's explicit construction avoids placement new's extra EH states.
        get()->ECBase::ECString::ECString(text);
    }
    __forceinline ~StoreString() { get()->ECBase::ECString::~ECString(); }
    __forceinline ECBase::ECString* get() {
        return reinterpret_cast<ECBase::ECString*>(storage);
    }
    __forceinline operator const ECBase::ECString&() { return *get(); }
    __forceinline ECBase::ECString* operator&() { return get(); }
    __forceinline const wchar_t* c_str() { return get()->c_str(); }
    __forceinline unsigned size() { return get()->size(); }
};

// FUNCTION: 0x00729D60
GUI::GUIStore::GUIStore()
    : GUIScene(&StoreString(L"Store"), &StoreString(L"Store"), 3, 10, 0),
      attr(0), attr2(0),
      notif0(&StoreString(L"Party.Backpack"), new PartyBackpackChangedMessage, this),
      notif1(&StoreString(L"Store.Inventory"), new StoreChangedMessage, this)
{
    {
        StoreString name(L"GUIStore");
        SmartData::TokenManager* manager = SmartData::TokenManager::Get();
        unsigned hash = Crc32Wide((void*)name.c_str(), name.size());
        manager->SetObject(hash, this);
        manager->inner.SetMemberName(&name, hash);
    }
    RegisterStoreMember(this, StoreString(L"PartyBackpackView"), &attr);
    RegisterStoreMember(this, StoreString(L"StoreView"), &attr2);
}
