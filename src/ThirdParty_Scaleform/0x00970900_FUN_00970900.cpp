struct Item { char pad[0x44]; unsigned char flags; char rest[3]; };
struct Data { char pad[0x14]; Item* items; unsigned count; };
struct Target { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c(); virtual void f60(); virtual void f64(); };
struct GFxUnknown { char pad[0x98]; Data* data; char pad9c[4]; Target** targets; char pada4[0x10]; int mode; void FUN_00970900(int); };
// Updates targets whose flags differ between the current and requested modes.
// FUNCTION: 0x00970900
void GFxUnknown::FUN_00970900(int mode2) {
    for (unsigned i = 0; i < data->count; ++i) {
        Item* item = &data->items[i];
        unsigned char flags;
        switch (mode) { case 0: goto mode0; case 1: goto mode1; case 2: goto mode2label; default: goto next; }
    mode2label:
        flags = item->flags;
        if (!(flags & 4)) goto next;
        if (mode2 == 0) { if (flags & 8) goto next; goto update; }
        if (mode2 == 1) { if (flags & 2) goto next; goto update; }
        if (mode2 != 2) goto update;
        goto next;
    mode1:
        flags = item->flags;
        if (!(flags & 2)) goto next;
        if (mode2 == 0) { if (flags & 8) goto next; goto update; }
        if (mode2 == 1) goto next;
        if (mode2 != 2) goto update;
        if (!(flags & 4)) goto update;
        goto next;
    mode0:
        flags = item->flags;
        if (!(flags & 8)) goto next;
        if (mode2 == 0) goto next;
        if (mode2 == 1) { if (flags & 2) goto next; goto update; }
        if (mode2 != 2) goto update;
        if (flags & 4) goto next;
    update:
        targets[i]->f64();
    next:;
    }
}
