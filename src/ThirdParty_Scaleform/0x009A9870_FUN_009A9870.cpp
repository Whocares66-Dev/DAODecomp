#include <stdlib.h>
struct Entry { int type; const wchar_t* text; int unk8; };
struct Args { Entry* entries; unsigned count; };
struct Item { char pad0[0x24]; unsigned short unk24; char pad26[4]; unsigned short unk2A; };
struct Items { Item** entries; unsigned count; };
float FUN_00920110(float);
// Applies a parsed numeric argument to each item.
// FUNCTION: 0x009A9870
void __stdcall FUN_009A9870(Items* items, Args* args) {
    unsigned i = 0;
    unsigned index = 0;
    Entry* entries = args->entries;
    if (entries[0].type == 2) {
        index = 1;
        if (args->count < 2) return;
    }
    if (entries[index].type == 3) {
        Entry* entry = &entries[index];
        args = 0;
        const wchar_t* text = entry->text;
        float value = (float)wcstod(text, (wchar_t**)&args);
        if (value != 0.0f && items->count > 0) {
            int result = (int)FUN_00920110(value);
            do {
                Item* item = items->entries[i];
                item->unk2A |= 2;
                ++i;
                item->unk24 = (unsigned short)result;
            } while (i < items->count);
        }
    }
}


