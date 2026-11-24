#include <CCPlaceable.h>
#include <ItemLocation.h>

// FUNCTION: 0x006A4500
bool CCPlaceable::IsInventoryEmpty()
{
    ItemLocation* loc = inventory.Get();
    return loc->ItemLocation::GetItemCount() == 0;
}
