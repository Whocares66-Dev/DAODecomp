struct Inner { int pad[0xa8c / 4]; int* items; unsigned count; };
struct Owner { char pad0[0x9c]; Inner* inner; char padA0[0x1bc - 0xa0]; int enabled; int FUN_00966C20(); };
// FUNCTION: 0x00966C20
int Owner::FUN_00966C20() {
    unsigned count = inner->count;
    if (enabled) {
        unsigned i = 0;
        if (count > 0) {
            int* p = inner->items;
            do { if (*p == (int)this) return i; ++i; ++p; } while (i < count);
        }
    }
    return -1;
}
