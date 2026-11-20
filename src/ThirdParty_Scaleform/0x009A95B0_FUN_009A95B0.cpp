#include <stdlib.h>
struct Entry { int type; const char* text; int unk8; };
struct Args { Entry* entries; unsigned count; };
struct Sub { char pad0[0x16]; unsigned short unk16; char pad18[0x12]; unsigned short unk2a; __forceinline void set(int v, unsigned& i) { unk2a |= 4; ++i; unk16 = v; } };
struct Item { char pad0[0x2c]; Sub sub; };
struct Items { Item** entries; unsigned count; };
// Parses a numeric argument and applies it to each item.
// FUNCTION: 0x009A95B0
void __stdcall FUN_009A95B0(Items* items, Args* args) {
    unsigned i = 0;
    int index = 0;
    if (args->entries[0].type == 2) {
        index = 1;
        if (args->count < 2) return;
    }
    Entry* entry = &args->entries[index];
    if (entry->type != 3) return;
    args = 0;
    const char* text = entry->text;
    float value = (float)strtod(text, (char**)&args);
    if (value != 0.0f) {
        if (items->count > 0) {
            int v = (int)value;
            do {
                Item* item = items->entries[i];
                item->sub.set(v, i);


            } while (i < items->count);
        }
    }
}



