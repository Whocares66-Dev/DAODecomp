struct CursorRef { unsigned current; unsigned capacity; void FUN_00925520(); };
struct Item { unsigned char type; int unk04; int pad08; int refCount; };
struct ItemHandle { Item* ptr; };
struct FUN_00936F80_this {
    int pad0[2]; unsigned current; int pad0c; unsigned capacity;
    void FUN_00936F80(ItemHandle* item);
};
// FUNCTION: 0x00936F80
void FUN_00936F80_this::FUN_00936F80(ItemHandle* item)
{
    current += 0x10;
    if (current >= capacity)
        ((CursorRef*)&current)->FUN_00925520();
    Item* p = *(Item**)&current;
    if (p) {
        p->type = 5;
        Item* ref = item->ptr;
        p->unk04 = (int)ref;
        ++ref->refCount;
    }
}
