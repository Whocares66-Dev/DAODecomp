namespace SmartData {
class Attribute {
public:
    void* Get();
    int unk0;
};
}

class ItemLocation {
public:
    int GetItemCount();
};

#define DAOH_HAS_SmartData_Attribute
#include <CCPlaceable.h>

// FUNCTION: 0x006A4500
bool CCPlaceable::IsInventoryEmpty()
{
    ItemLocation* loc = (ItemLocation*)inventory.Get();
    return loc->GetItemCount() == 0;
}
