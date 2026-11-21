int FUN_00985740(const char*, const char*, int);
struct Entry { int type; const char* text; unsigned length; };
struct Entries { Entry* data; unsigned count; };
struct Item { char pad[0x50]; int mode; char pad54[2]; unsigned short flags; };
struct Items { Item** data; unsigned count; };
struct Inner { char pad[0x24]; int mode; char pad28[2]; unsigned short flags; };
// Applies the parsed display mode to each item.
// FUNCTION: 0x009A9D20
void __stdcall FUN_009A9D20(Items* items, Entries* entries) {
    unsigned index = 0;
    if (entries->data[0].type == 2) {
        index = 1;
        if (entries->count < 2) return;
    }
    Entry* e = &entries->data[index];
    if (e->type == 0 || (e->type == 1 && e->length > 2)) {
        const char* text = e->text;
        unsigned length = e->length;
        if (e->type == 1) { ++text; length -= 2; }
        int mode = 0;
        if (FUN_00985740(text, "inline", length < 6 ? length : 6) == 0) mode = 0;
        else if (FUN_00985740(text, "block", length < 5 ? length : 5) == 0) mode = 1;
        else if (FUN_00985740(text, "none", length < 4 ? length : 4) == 0) mode = 2;
        for (unsigned i = 0; i < items->count; ++i) {
            Inner* inner = (Inner*)((char*)items->data[i] + 0x2c); inner->flags |= 0x100; inner->mode = mode;
        }
    }
}
