struct ScaleformItem { int flags; int unk4; unsigned value; };
struct ScaleformObject {
    int pad[0x2c / 4];
    struct Array { ScaleformItem** items; unsigned count; } array;
    bool ProcessFlags();
    unsigned FUN_00996E00(int index);
};
// Processes flags and returns an indexed item value, handling the reserved value.
// FUNCTION: 0x00996E00
unsigned ScaleformObject::FUN_00996E00(int index) {
    ProcessFlags();
    Array* p = (Array*)((char*)this + 0x2c);
    if (!p || (unsigned)index >= p->count || index < 0)
        return 0xffffffff;
    ScaleformItem* item = p->items[index];
    int flags = *(volatile int*)&item->flags;
    unsigned value = item->value;
    unsigned char bit = (unsigned)flags >> 31;
    if (bit & 1) { value &= 0xffffff; if (value == 0xffffff) value = 0xffffffff; }
    return value;
}



