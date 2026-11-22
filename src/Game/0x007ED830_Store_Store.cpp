// The Windows SDK and VC8 declare the bit-test intrinsics with different signatures.
#include <intrin.h>
#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "CGameObject.h"
#include "ItemPossessor.h"
// The shared header uses an older name for the virtual at offset 0x3c.
#define CreateVisualForEffect StartEffectVfx
#include "SEffectsHolder.h"
#undef CreateVisualForEffect
#include "Messages/IObservable.h"
#undef RegisterClass

extern unsigned char DAT_00b59403;

namespace std {
class wstring {
public:
    wstring(const wchar_t*);
    ~wstring();
    int unk0;
    union { wchar_t* ptr; unsigned int shortStorage[4]; } storage;
    unsigned int size, capacity;
    __forceinline const wchar_t* c_str() const {
        if (capacity >= 8)
            return storage.ptr;
        return reinterpret_cast<const wchar_t*>(storage.shortStorage);
    }
};
}

namespace Messages {
class Observer;
class Observable : public IObservable {
public:
    virtual ~Observable();
    virtual void AddObserver(void*);
    virtual void RemoveObserver(void*);
    virtual void NotifyObservers(void*);
    std::vector<Observer*>* observers;
};
}

namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
unsigned int __cdecl Crc32Wide(const void* data, int length);
namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned int);
    virtual ~IAttribute();
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, IAttribute*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(const std::wstring*, unsigned int);
    virtual unsigned int GetMemberId(void*);
};

class NamedMemberLookup;
class IndexedPointerMemberLookup;
template<> class Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    Attribute(const int&) throw();
    ~Attribute();
    int pad[3];
};
}
class ItemRepository {
public:
    ItemRepository(unsigned int owner);
    int pad0[0x50 / 4];
};
namespace SmartData {
template<> class Attribute<ItemRepository*, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    Attribute(ItemRepository* const&) throw();
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();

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
    virtual void Set(ItemRepository*);
    int pad[3];
};

template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, IAttribute*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(const std::wstring*, unsigned int);
    virtual void* GetMemberName(unsigned int);
    __forceinline void RegisterMember(IAttribute* member, const wchar_t* text) {
        std::wstring name(text);
        unsigned int key = Crc32Wide(name.c_str(), name.size);
        AddMember(key, member);
        SetMemberName(&name, key);
    }
    int pad[12];
};
}

namespace Messages {
struct ClassInfo {
    int id;
    ClassInfo* parent;
};

class MessageReceiver {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void*);
    virtual void OnNotifierDestroyed(void*);
    virtual ~Observer();
    std::vector<unsigned int> observed;
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
    virtual void OnNotify(void*);
};
}

namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> MemberMap;
class SmartObject : public Messages::MessageObserver, public MemberMap {
public:
    virtual ~SmartObject();
    virtual void* RegisterClass();
};
}
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    CCObject(int, int);
    virtual ~CCObject();
    virtual unsigned char LoadPlacementFromStruct(void*, int);
    virtual void GetDebugString(void*);
    virtual void QueueEffectAnimation(CGameEffect*);
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int);
    virtual void* GetObjectTimer();
    virtual void PlayAnimation(unsigned int);
    virtual int StartEffectVfx(void*);
    virtual int CreateVisual(int, int, int, int, int);
    virtual void RemoveVfx(int, int);
    virtual void ApplyCameraShake(void*);
    virtual void SetAnimationPaused(unsigned char);
    virtual void SetFadeScale(float);
    virtual int GetAnimation();
    virtual int GetModelLodLevel();
    virtual unsigned char IsNotDeathblowing();
    virtual int IsActive();
    int pad[(0x440 - 0x78) / 4];
};

class BuyItemMessage;
class SellItemMessage;
class CloseStoreMessage;
class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring&);
};

class Store : public CCObject, public ItemPossessor {
public:
    Store();
    virtual ~Store();
    virtual void* FindItemByTag(void*);
    virtual int unk14();
    virtual ItemLocation* GetItemLocation();
    virtual void SaveToStruct(void*);
    virtual int ReadFields(void*, void*, void*);
    virtual void* GetItemContainer();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    static Messages::ClassInfo* StaticClassInfo();
    virtual void RegisterMessageHandlers();
    SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> inventory;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> markUp, markDown;
    int money, maxBuyPrice;
    std::vector<unsigned int> willNotBuy, willOnlyBuy;
};

// FUNCTION: 0x007ED830
Store::Store()
    : CCObject(DAT_00b59403, -1),
      inventory(static_cast<ItemRepository*>(0)),
      markUp(100),
      markDown(100),
      money(-1),
      maxBuyPrice(-1),
      willNotBuy(0),
      willOnlyBuy(0)
{
    inventory.Set(new ItemRepository(CGameObject_data.Get()));
    RegisterMember(&inventory, L"Inventory");
    RegisterMember(&markUp, L"MarkUp");
    RegisterMember(&markDown, L"MarkDown");

    if (StaticClassInfo()->id == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
    }

    MessageFactoryRegistry::Get()->RegisterText<BuyItemMessage>(L"BuyItemMessage");
    MessageFactoryRegistry::Get()->RegisterText<SellItemMessage>(L"SellItemMessage");
    MessageFactoryRegistry::Get()->RegisterText<CloseStoreMessage>(L"CloseStoreMessage");
}
