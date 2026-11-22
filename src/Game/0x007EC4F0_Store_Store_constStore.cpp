// Candidate for 0x007EC4F0 Store::Store(const Store&). Check: python tools/daocheck.py <this file>

#include "ItemPossessor.h"
class ItemRepository;

namespace SmartData {
class IndexedPointerMemberLookup;
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, class Lookup, class Storage, class Notify> class Attribute {
public:
    Attribute(const Attribute& other) throw();
    ~Attribute();
    int pad[4];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(const ECDynArray& source);
    ~ECDynArray();
    int pad[4];
};
}

class CCObject {
public:
    CCObject(const CCObject& source);
    virtual ~CCObject();
    char pad[0x43c];
};

__forceinline ItemPossessor::ItemPossessor() {}

class Store : public CCObject, public ItemPossessor {
public:
    Store(const Store& source);
    static char vftable_at_18;
    static char vftable_at_20;
    static char vftable_at_34;
    static char vftable_at_38;
    static char vftable_at_70;
    static char vftable_at_440;
    SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> inventory;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> markUp;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> markDown;
    int money;
    int maxBuyPrice;
    ECBase::ECDynArray<unsigned int> willNotBuy;
    ECBase::ECDynArray<unsigned int> willOnlyBuy;
};

__forceinline const Store& StoreSetVtables(Store* self, const Store& src)
{
    *(void**)((char*)self + 0x18) = &Store::vftable_at_18;
    *(void**)((char*)self + 0x20) = &Store::vftable_at_20;
    *(void**)((char*)self + 0x34) = &Store::vftable_at_34;
    *(void**)((char*)self + 0x38) = &Store::vftable_at_38;
    *(void**)((char*)self + 0x70) = &Store::vftable_at_70;
    *(void**)((char*)self + 0x440) = &Store::vftable_at_440;
    return src;
}

// FUNCTION: 0x007EC4F0
Store::Store(const Store& source)
    : CCObject(source),
      inventory(StoreSetVtables(this, source).inventory),
      markUp(source.markUp),
      markDown(source.markDown),
      money(source.money),
      maxBuyPrice(source.maxBuyPrice),
      willNotBuy(source.willNotBuy),
      willOnlyBuy(source.willOnlyBuy)
{
}

