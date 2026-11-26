// Candidate for 0x0074E8D0 CCPlaceable::HandleMessage_InventoryClosedMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <CCPlaceable.h>

// FUNCTION: 0x0074E8D0
bool CCPlaceable::HandleMessage_InventoryClosedMessage(const ::InventoryClosedMessage&) {
    HandleEmptiedContainer();
    return true;
}
