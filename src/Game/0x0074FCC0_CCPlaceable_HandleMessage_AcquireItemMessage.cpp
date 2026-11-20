namespace std { template<class T> class vector { public: bool empty(); int pad[4]; }; }
class CCItem { public: char pad0[0x4e8]; void* location; };
class CClientExoApp { public: CCItem* GetItemById(unsigned int); };
extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;
struct InventoryFlagRestore {
 unsigned int saved;
 InventoryFlagRestore(unsigned int bits) : saved(g_inventoryFlags) { g_inventoryFlags |= bits; }
 ~InventoryFlagRestore() { g_inventoryFlags = saved; }
};
class ItemMove { public: ~ItemMove(); void MoveItemsTo(void*); unsigned char success; char pad0[0x1f]; std::vector<void*> displaced; char pad1[0x30]; };
class ItemPossessor { public: ItemMove MoveItemIn(CCItem*); };
struct AcquireItemMessage { int pad0; unsigned int itemId; };
class CCPlaceable { public: char pad0[0x440]; ItemPossessor possessor; bool HandleMessage_AcquireItemMessage(AcquireItemMessage*); };
// FUNCTION: 0x0074FCC0
bool CCPlaceable::HandleMessage_AcquireItemMessage(AcquireItemMessage* msg) {
 CCItem* item = g_clientExoApp->GetItemById(msg->itemId);
 if (item) {
  void* holder = item->location;
  InventoryFlagRestore restore(0x400);
  ItemMove mv = possessor.MoveItemIn(item);
  if (!mv.success && !mv.displaced.empty()) mv.MoveItemsTo(holder);
  return true;
 }
 return false;
}
