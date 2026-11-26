#include "Inventory.h"
#include "ItemLocation.h"
#include "SmartData/Attribute.h"
#include "Backpack.h"
#include "ECBase/ECDynArray.h"
#include "Money.h"
#include "PlotItems.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/PointerMemberLookup.h"

// From src/Game/0x0073F680_Inventory_ContainsItem.cpp
// FUNCTION: 0x0073F680
unsigned char Inventory::ContainsItem(void* item)
{
    if (((char*)item)[0x2c4] != 0)
        return plotItems.Get()->ContainsItemOrFalse(item);
    if (*(short*)((char*)item + 0x464) == 0x11)
        return 0;
    return backpack.Get()->ContainsItemOrFalse(item);
}

// From src/Game/0x00740200_Inventory_Inventory.cpp
// FUNCTION: 0x00740200
Inventory::~Inventory()
{
    delete backpack.Get();
    delete plotItems.Get();
    delete money.Get();
}
