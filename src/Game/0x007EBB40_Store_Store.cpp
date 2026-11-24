#include <string>
#include <vector>
#include "CCObject.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "EffectVectorStorage.h"
template<> std::vector<unsigned int>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
// Candidate for 0x007EBB40 Store::~Store.
// The VC8 SDK and compiler disagree on these unused intrinsic prototypes.
#include <intrin.h>
#include <vector>
#include "ItemPossessor.h"
// These verified headers carry independent legacy vector declarations.
class ItemRepository {
public:
    virtual ~ItemRepository();
};
class CCModule;
class CCModule {
public:
    void RemoveNamedSlot(void* slot, int value);
};

class Store : public CCObject, public ItemPossessor {
public:
    virtual int LoadFromStruct(void* saveStruct);
    virtual ~Store();
    virtual void SaveToStruct(void*);
    virtual int ReadFields(CResGFF*, unsigned int*, unsigned int);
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
        int v = CGameObject_data.Get();
        module->RemoveNamedSlot(&tagText, v);
    }
    ItemRepository* repo = inventory.Get();
    if (repo != 0) {
        delete repo;
    }
    inventory.Set(0);
}
