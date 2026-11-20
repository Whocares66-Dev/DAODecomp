struct Node { int pad0[3]; int count; };
struct Item { unsigned flags; int pad[2]; };
struct ItemRef { Item* item; };
struct Ref { Node* p; };
struct Table { Node* FUN_009803E0(void*, unsigned); };
struct Middle { int pad[0x8b]; Table table; __forceinline Node* Find(ItemRef* ref) { Item* item = ref->item; unsigned flags = item->flags & 0x7fffffff; return table.FUN_009803E0(item + 1, flags); } };
struct Object { int pad[4]; Middle middle; };
struct Receiver { Object* object; Ref* FUN_009A1440(Ref*, ItemRef*); };
// Finds an item and increments its reference count.
// FUNCTION: 0x009A1440
Ref* Receiver::FUN_009A1440(Ref* out, ItemRef* ref) {
    Node* n = object->middle.Find(ref);
    ++n->count;
    out->p = n;
    return out;
}


