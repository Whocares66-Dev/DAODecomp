// Candidate for 0x007EBB40 Store::~Store.

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct IndexedPointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N> class Attribute {
public:
    virtual ~Attribute();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(int v);
    T Get();
    int pad[3];
};
}

class ItemRepository {
public:
    virtual ~ItemRepository();
};

class CClientExoApp;
class CCModule;
extern CClientExoApp* g_clientExoApp;

class CClientExoApp {
public:
    CCModule* GetModule();
};

class CCModule {
public:
    void RemoveNamedSlot(void* slot, int value);
};

class CGameObject {
public:
    virtual ~CGameObject();
    int pad[5];
};

namespace Messages {

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
}

namespace ECBase { template<class K, class V, class P> class ECHashMap {}; template<class T> class ECHashParams {}; }
namespace SmartData {
class IAttribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
class Sub38 {
public:
    virtual ~Sub38();
    int pad[(0x38 - 4) / 4];
};
}

class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
    int pad[(0x3d0 - 4) / 4];
};

namespace Messages {
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
    virtual ~MessageObserver();
};
}

class CCObject : public CGameObject, public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public SmartData::Sub38, public SEffectsHolder {
public:
    virtual ~CCObject();
    int GetArea();
    void RemoveFromArea();
};

class ItemPossessor {
public:
    virtual ~ItemPossessor();
};

class Store : public CCObject, public ItemPossessor {
public:
    virtual ~Store();
    SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> inventory;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> markUp;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> markDown;
    int money;
    int maxBuyPrice;
    std::vector<unsigned int> willNotBuy;
    std::vector<unsigned int> willOnlyBuy;
};

// FUNCTION: 0x007EBB40
Store::~Store()
{
    if (GetArea() != 0) {
        RemoveFromArea();
    }
    CCModule* module = g_clientExoApp->GetModule();
    if (module != 0) {
        SmartData::Attribute<void*, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* a4 =
            (SmartData::Attribute<void*, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this + 4);
        void* v = a4->Get();
        module->RemoveNamedSlot((char*)this + 0xb8, (int)v);
    }
    ItemRepository* repo = inventory.Get();
    if (repo != 0) {
        delete repo;
    }
    inventory.vf54(0);
}
