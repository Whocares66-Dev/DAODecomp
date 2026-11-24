#include <string>
#include <vector>
#include "CCObject.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
// The Windows SDK and VC8 declare the bit-test intrinsics with different signatures.
#include <intrin.h>
#include <windows.h>
#undef RegisterClass
#include "ItemPossessor.h"
// The shared header uses an older name for the virtual at offset 0x3c.
template<> std::vector<unsigned>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned>::_Tidy();
extern unsigned char DAT_00b59403;
unsigned int __cdecl Crc32Wide(const void* data, int length);
class ItemRepository {
public:
    ItemRepository(unsigned int owner);
    int pad0[0x50 / 4];
};
class BuyItemMessage;
class SellItemMessage;
class CloseStoreMessage;
class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const ECBase::ECString&);
};

class Store : public CCObject, public ItemPossessor {
public:
    virtual int LoadFromStruct(void* saveStruct);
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
    virtual int RegisterClass();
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
    AddNamedMember(L"Inventory", &inventory);
    AddNamedMember(L"MarkUp", &markUp);
    AddNamedMember(L"MarkDown", &markDown);

    if (StaticClassInfo()->id == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
    }

    MessageFactoryRegistry::Get()->RegisterText<BuyItemMessage>(L"BuyItemMessage");
    MessageFactoryRegistry::Get()->RegisterText<SellItemMessage>(L"SellItemMessage");
    MessageFactoryRegistry::Get()->RegisterText<CloseStoreMessage>(L"CloseStoreMessage");
}
