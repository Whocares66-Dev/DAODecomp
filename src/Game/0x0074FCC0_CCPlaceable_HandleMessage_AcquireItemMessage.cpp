#include <windows.h>
#include "ItemMove.h"
namespace Inventory {
#include "ItemPossessor.h"
}
#include "AcquireItemMessage.h"
class CClientExoApp { public: CCItem* GetItemById(unsigned int); };
extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;
struct InventoryFlagRestore {
 unsigned int saved;
 InventoryFlagRestore(unsigned int bits) : saved(g_inventoryFlags) { g_inventoryFlags |= bits; }
 ~InventoryFlagRestore() { g_inventoryFlags = saved; }
};
namespace std {
template<> struct vector<void*> : ECBase::ECDynArray<void*> { bool empty(); };
}
class CCPlaceable { public: char pad0[0x440]; char possessor; bool HandleMessage_AcquireItemMessage(AcquireItemMessage*); };
// FUNCTION: 0x0074FCC0
bool CCPlaceable::HandleMessage_AcquireItemMessage(AcquireItemMessage* msg) {
 CCItem* item = g_clientExoApp->GetItemById(msg->field_0x4);
 if (item) {
  ItemLocation* holder = *reinterpret_cast<ItemLocation**>(reinterpret_cast<char*>(item) + 0x4e8);
  InventoryFlagRestore restore(0x400);
  Inventory::ItemMove mv = reinterpret_cast<Inventory::ItemPossessor*>(&possessor)->MoveItemIn(item);
  ItemMove& result = reinterpret_cast<ItemMove&>(mv);
  if (!result.success && !reinterpret_cast<std::vector<void*>&>(result.displaced).empty()) result.MoveItemsTo(holder);
  return true;
 }
 return false;
}
