struct Item { void* vtable; int value; };
struct Obj {
    int pad[11];
    int index;
    int FUN_009E6E40(int);
    void FUN_009EA010(Item*, int, int);
    void FUN_009EA0A0(Item*, int);
};
// Checks a byte in the item's vtable data; if set, updates the item and calls its follow-up routine.
// FUNCTION: 0x009EA0A0
void Obj::FUN_009EA0A0(Item* item, int arg) {
    item->value = 0;
    char* bytes = (char*)*(int*)((char*)item->vtable + 0x28);
    if (bytes[index] != 0) {
        item->value = FUN_009E6E40((int)bytes);
        FUN_009EA010(item, arg, 1);
    }
}
