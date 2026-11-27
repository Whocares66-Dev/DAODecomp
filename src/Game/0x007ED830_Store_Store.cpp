#include "Store.h"
#undef RegisterClass
#include "ItemRepository.h"
#include "Messages/MessageFactoryRegistry.h"

template<> ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int);
template<> void std::vector<unsigned int>::_Tidy() throw();
template<> ECBase::ECDynArray<unsigned int>::~ECDynArray() {}
template<> void MessageFactoryRegistry::RegisterText<BuyItemMessage>(const ECBase::ECString& name);
template<> void MessageFactoryRegistry::RegisterText<SellItemMessage>(const ECBase::ECString& name);
template<> void MessageFactoryRegistry::RegisterText<CloseStoreMessage>(const ECBase::ECString& name);

extern unsigned char DAT_00b59403;

// FUNCTION: 0x007ED830
Store::Store()
    : CCObject(DAT_00b59403, -1),
      inventory(static_cast<ItemRepository*>(0)),
      markUp(100),
      markDown(100),
      money(-1),
      maxBuyPrice(-1),
      willNotBuy(),
      willOnlyBuy()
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
