#include <windows.h>
#include "CCPlaceable.h"
#include "ItemMove.h"
#include "CCItem.h"
#include "AcquireItemMessage.h"
#include "CClientExoApp.h"

extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;
struct InventoryFlagRestore {
 unsigned int saved;
 InventoryFlagRestore(unsigned int bits) : saved(g_inventoryFlags) { g_inventoryFlags |= bits; }
 ~InventoryFlagRestore() { g_inventoryFlags = saved; }
};
// The exe calls the displaced list's empty out of line (0x0086BEE0).
namespace std {
template<> bool vector<void*>::empty() const;
}

// FUNCTION: 0x0074FCC0
bool CCPlaceable::HandleMessage_AcquireItemMessage(const AcquireItemMessage& msg) {
 CCItem* item = g_clientExoApp->GetItemById(msg.field_0x4);
 if (item) {
  ItemLocation* holder = item->location;
  InventoryFlagRestore restore(0x400);
  ItemMove result = MoveItemIn(item);
  if (!result.success && !reinterpret_cast<std::vector<void*>&>(result.displaced).empty()) result.MoveItemsTo(holder);
  return true;
 }
 return false;
}
