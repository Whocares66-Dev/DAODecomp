#include "EffectVectorStorage.h"
template<> std::vector<unsigned int>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
// Candidate for 0x007EBB40 Store::~Store.

// The VC8 SDK and compiler disagree on these unused intrinsic prototypes.
#define _interlockedbittestandset compiler_interlockedbittestandset
#define _interlockedbittestandreset compiler_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <vector>
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageReceiver.h"
#include "ItemPossessor.h"
#undef RegisterClass
#include "CGameObject.h"

// These verified headers carry independent legacy vector declarations.
#include "Messages/Observer.h"
#define std EffectsStd
// The object-level name for this verified virtual slot is StartEffectVfx.
#define CreateVisualForEffect StartEffectVfx
#include "SEffectsHolder.h"
#undef CreateVisualForEffect
#undef std
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"

namespace SmartData {
class NamedMemberLookup;
class IndexedPointerMemberLookup;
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

class CCObject : public CGameObject, public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public SmartData::Sub38, public SEffectsHolder {
public:
    virtual ~CCObject();
    int GetArea();
    void RemoveFromArea();
    virtual unsigned char LoadPlacementFromStruct(void*, int);
    virtual void GetDebugString(void*);
    virtual void QueueEffectAnimation(CGameEffect*);
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int);
    virtual void* GetObjectTimer();
    virtual void PlayAnimation(unsigned int);
    virtual int StartEffectVfx(void*);
    virtual int CreateVisual(int, int, int, int, int);
    virtual void ApplyCameraShake(void*);
    virtual int GetModelLodLevel();
    virtual int IsActive();
    char effectsStorage[0x3d0 - sizeof(SEffectsHolder)];
};

class Store : public CCObject, public ItemPossessor {
public:
    virtual ~Store();
    virtual void SaveToStruct(void*);
    virtual int ReadFields(void*, void*, void*);
    virtual int RegisterClass();
    virtual void* FindItemByTag(void*);
    virtual int unk14();
    virtual ItemLocation* GetItemLocation();
    SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> inventory;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> markUp;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> markDown;
    int money;
    int maxBuyPrice;
    EffectVectorStorage<unsigned int> willNotBuy;
    EffectVectorStorage<unsigned int> willOnlyBuy;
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
        int v = a4->Get();
        module->RemoveNamedSlot((char*)this + 0xb8, v);
    }
    ItemRepository* repo = (ItemRepository*)inventory.Get();
    if (repo != 0) {
        delete repo;
    }
    inventory.vf54(0);
}
