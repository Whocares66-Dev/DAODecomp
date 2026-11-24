#include "ECBase/ECString.h"
class FilteredGroupedItemView;
unsigned int Crc32Wide(const void*, int);
namespace Messages { class Message { public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*);
    };
    }
class PartyBackpackChangedMessage : public Messages::Message { public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void*) {} virtual void* GetName();
    };
class PartyPlotItemsChangedMessage : public Messages::Message { public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void*) {} virtual void* GetName();
    };
class ContainerChangedMessage : public Messages::Message { public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void*) {} virtual void* GetName();
    };
class SelectedGUICharacterChangedMessage : public Messages::Message { public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void*) {} virtual void* GetName();
    };
class SetItemListFilterMessage;
    class ClearNewlyAcquiredFlagMessage;
    class SetBackpackSortMessage;
class MessageFactoryRegistry { public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const ECBase::ECString&);
    };

// The verified Observer and Observable headers redeclare incompatible
// versions of each other. Use their proven layouts together here.
namespace Messages {
class Observer {
public:
    virtual void OnNotify(void*) = 0;
    virtual void OnNotifierDestroyed(void*);
    virtual ~Observer();
    int observed[4];
};
class Observable {
public:
    virtual ~Observable();
    virtual void AddObserver(void*);
    virtual void RemoveObserver(void*);
    virtual void NotifyObservers(void*);
    int observers;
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
    int pad4;
};


}

namespace ECBase { template<class K, class V, class P> class ECHashMap;
    template<class T> class ECHashParams;
    }
// The verified IAttribute header includes the STL hash_map headers;
// keep its interface here with the standalone string declaration.
namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned int token) = 0;
    virtual ~IAttribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value) = 0;
    virtual void RemoveMember(unsigned int key) = 0;
    virtual unsigned char SetMemberName(void* name, unsigned int key) = 0;
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key) = 0;
    virtual void vf20() = 0;
    virtual void NotifyObservers() = 0;
    virtual void SetFromText(void* text) = 0;
    virtual void* GetTextInto(void* outText) = 0;
    virtual void* GetText(void* out) = 0;
    virtual double GetNumber() = 0;
    virtual int* GetTypeTag() = 0;
    virtual bool SetFromAttribute(void* other) = 0;
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();


};
}



namespace SmartData {
class IAttribute;
struct NamedMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const unsigned int&) throw();
    Attribute(const bool&) throw();
    ~Attribute();
    int pad[4];
};
class ObserverNotification : public Messages::Observable {
public:
    virtual ~ObserverNotification();
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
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
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageReceiver, public Messages::Observer, public ObjectAttribute {
public:
};
class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int, SmartObject*);
    int unk0;
    ObjectAttribute TokenManager_data;
};

struct IndexedPointerMemberLookup;
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;



class TokenStringObserver : public Messages::Observer {
public:
    TokenStringObserver(const TokenStringObserver& other);
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    ~TokenStringObserver();
    int pad[12];
};

class TokenStringNotifier : public TokenStringObserver {
public:
    TokenStringNotifier(const ECBase::ECString&, Messages::Message*, SmartObject*);
    ~TokenStringNotifier();
    int unk44;
    int unk48;
};
}

namespace GUI {
class GUIPaperdoll;
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const ECBase::ECString&, const ECBase::ECString&, int, unsigned int, unsigned int);
    ~GUIScene();
    virtual void OnNotify(void* message);
    int pad[38];
};

class GUIInventory : public GUIScene {
public:
    GUIInventory();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    GUIPaperdoll* paperdoll;
    SmartData::TokenStringNotifier n0C4;
    SmartData::TokenStringNotifier n110;
    SmartData::TokenStringNotifier n15C;
    SmartData::TokenStringNotifier n1A8;
    int field1F4;
    unsigned char unk1F8;
    SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr1FC;
    SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr20C;
    SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr21C;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr22C;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr23C;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr24C;
};
}


// Names reach these as the caller's temporaries (AGENTS.md's helper-with-literal rule).
static __forceinline void RegisterTokenObject(const ECBase::ECString& name, SmartData::SmartObject* object)
{
    SmartData::TokenManager* manager = SmartData::TokenManager::Get();
    unsigned int hash = Crc32Wide((void*)name.c_str(), name.size());
    manager->SetObject(hash, object);
    manager->TokenManager_data.SetMemberName((void*)&name, hash);
}
static __forceinline void RegisterNamedMember(SmartData::IAttribute* p, const ECBase::ECString& name, void* attr)
{
    unsigned int hash = Crc32Wide((void*)name.c_str(), name.size());
    p->AddMember(hash, attr);
    p->SetMemberName((void*)&name, hash);
}
template<class T> static __forceinline void RegisterMessageText(const ECBase::ECString& name)
{
    MessageFactoryRegistry::Get()->RegisterText<T>(name);
}

// FUNCTION: 0x007329E0
GUI::GUIInventory::GUIInventory()
 : GUIScene(L"Inventory", L"inventory", 3, 8, 0),
   paperdoll(0), n0C4(L"Party.Backpack", new PartyBackpackChangedMessage, this),
   n110(L"Party.PlotItems", new PartyPlotItemsChangedMessage, this),
   n15C(L"Container.Inventory", new ContainerChangedMessage, this),
   n1A8(L"GUI.SelectedChar", new SelectedGUICharacterChangedMessage, this),
   field1F4(0), attr1FC(0u), attr20C(0u), attr21C(0u), attr22C(false), attr23C(false), attr24C(false)
{
    RegisterTokenObject(L"GUIInventory", this);
    RegisterNamedMember((SmartData::IAttribute*)this, L"PartyBackpackView", &attr1FC);
    RegisterNamedMember((SmartData::IAttribute*)this, L"PartyPlotItemsView", &attr20C);
    RegisterNamedMember((SmartData::IAttribute*)this, L"ContainerView", &attr21C);
    RegisterNamedMember((SmartData::IAttribute*)this, L"ShowContainer", &attr22C);
    RegisterNamedMember((SmartData::IAttribute*)this, L"ContainerHasPlotItems", &attr23C);
    RegisterNamedMember((SmartData::IAttribute*)this, L"CanAddItemsToContainer", &attr24C);
    RegisterMessageText<PartyBackpackChangedMessage>(L"PartyBackpackChangedMessage");
    RegisterMessageText<PartyPlotItemsChangedMessage>(L"PartyPlotItemsChangedMessage");
    RegisterMessageText<ContainerChangedMessage>(L"ContainerChangedMessage");
    RegisterMessageText<SelectedGUICharacterChangedMessage>(L"SelectedGUICharacterChangedMessage");
    RegisterMessageText<SetItemListFilterMessage>(L"SetItemListFilterMessage");
    RegisterMessageText<ClearNewlyAcquiredFlagMessage>(L"ClearNewlyAcquiredFlagMessage");
    RegisterMessageText<SetBackpackSortMessage>(L"SetBackpackSortMessage");
  unk1F8 = 0;
}

