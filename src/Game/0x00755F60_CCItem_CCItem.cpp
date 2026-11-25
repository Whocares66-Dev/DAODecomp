#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
// Candidate for 0x00755F60 CCItem::~CCItem. Check: python tools/daocheck.py <this file>

#include "CGameObject.h"
#define CITEM_EXTERNAL_TYPES
// Private copies of the string and location types this unit was written against (it still carries private CCObject/CCItem).
namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
wstring(const wstring& other);
};
}
class ItemLocation {
public:
    int index;
    int group;
    int slot;
    int set;
    int field4;
    int field5;
    static ItemLocation s_invalidLocation;
};
typedef ItemLocation CItemLocationKey;
typedef std::wstring CItemString;
#include "CItem.h"
#include "Messages/IObservable.h"  // verified class header (tools/adopt.py)
// The consolidated effect/message headers conflict in their vector declarations.
namespace std { template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk0; T* first; T* last; T* end;
}; }
class EffectsHolder {
public:
    virtual ~EffectsHolder();
    unsigned char notify, immediate;
};
class SEffectsHolder : public EffectsHolder {
public:
    virtual ~SEffectsHolder();
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int i) {
        T* p = first;
        if (p != 0 && i < size()) {
            _ReadWriteBarrier();
            return p[i];
        }
        _ReadWriteBarrier();
        return s_default;
    }
};
class ECString {};
}

class TlkString {};
class ObjectIDArrayMemberLookup { public: void* Get(); };

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct IndexedMemberLookup {};
}

class GameObject;
class CCItem;
class CCObject;

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};

class Observable : public IObservable {
public:
    virtual ~Observable();
    virtual void AddObserver(void*);
    virtual void RemoveObserver(void*);
    virtual void NotifyObservers(void*);
};
}
namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
namespace SmartData {
struct NamedMemberLookup {};
class IAttribute {
public:
    virtual void* FindMember(unsigned int token) = 0;
    virtual ~IAttribute();
};
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    int unk8[13];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public:
    virtual ~SmartObject();
};
}

class CCModule {
public:
    void RemoveNamedSlot(void* slot, int id);
};

class AIMaster {
public:
    int ClearAILevel(CCObject* object);
};

class CClientExoApp {
public:
    CCModule* GetModule();
    CCItem* GetItemById(unsigned int id);
    char pad0[0x1AC];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual ~CCObject();
    virtual void GetDebugString(void*);
    void RemoveFromArea();
    void ReleaseAnimation();
    int unk78[0x3c8/4];
};

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttr;

class CCItem : public CCObject, public CItem {
public:
    virtual ~CCItem();
    GameObject* GetArea();
    virtual void SetBaseItem(unsigned short);
    virtual void SaveToStruct(void*);
    virtual unsigned char LoadPlacementFromStruct(void*, int);
    virtual int ReadFields(CResGFF*, unsigned int*, unsigned int);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();

    char pad0[0x14];
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> runeSlots;
    char pad1[0xC];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> runeSlotMask;
    char pad3[4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> baseItemId;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> materialType;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> materialProgression;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> description;
    char pad7[0x24];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> sizeX;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> sizeY;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> icon;
    char pad10[0x18];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> equippableSlots;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cost;
    char pad13[8];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> storeFlag;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> defaultAmmo;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> damaged;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> stackSize;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> stackingGroupId;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unique;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> newlyAcquired;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> irremovable;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> indestructible;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> infiniteStock;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> abilityId;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> recipeId;
    SmartData::Attribute<ECBase::ECDynArray<IntAttr>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> properties;
    char pad26[0xC];
    SmartData::Attribute<ECBase::ECDynArray<IntAttr>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> propertyPowers;
    char pad27[0xC];
    std::vector<void*> propertyEffectIds;
    std::vector<void*> propertyVfxIds;
    char pad30[0x14];
    std::vector<void*> reservations;
    char pad31[4];
};

// FUNCTION: 0x00755F60
CCItem::~CCItem()
{
    CCModule* module = g_clientExoApp->GetModule();
    if (module != 0) {
        int id = CGameObject_data.Get();
        module->RemoveNamedSlot((char*)this + 0xB8, id);
    }
    ECBase::ECDynArray<unsigned int>* arr = (ECBase::ECDynArray<unsigned int>*)((ObjectIDArrayMemberLookup*)&runeSlots)->Get();
    unsigned int n = arr->size();
    for (unsigned int i = 0; i < n; ++i) {
        unsigned int id = (*arr)[i];
        if (id != 0xffffffff) {
            CCItem* item = g_clientExoApp->GetItemById(id);
            if (item != 0) {
                delete item;
            }
        }
    }
    if (GetArea() != 0) {
        RemoveFromArea();
    }
    g_clientExoApp->aiMaster->ClearAILevel(this);
    ReleaseAnimation();
}

