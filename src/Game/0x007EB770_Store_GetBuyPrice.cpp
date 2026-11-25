#include "SmartData/Attribute.h"
class StoreItem {
public:
    char pad0[0x5a8];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cost;
    char pad1[8];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> sellFlag;
};

class Store {
public:
    char pad0[0x454];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> markUp;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> markDown;
    int GetBuyPrice(StoreItem* item, int count);
};

// FUNCTION: 0x007EB770
int Store::GetBuyPrice(StoreItem* item, int count)
{
    int cost = item->cost.Get();
    int sell;
    if (item->sellFlag.Get() == 2)
        sell = (int)(markDown.Get() / 100.0 * cost);
    else
        sell = (int)(markUp.Get() / 100.0 * cost);
    return (count > 0 ? count : 1) * sell;
}

