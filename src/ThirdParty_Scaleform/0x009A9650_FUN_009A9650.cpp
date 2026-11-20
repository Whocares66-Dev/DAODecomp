#include <stdlib.h>
#include <wchar.h>
struct Entry { int type; wchar_t* text; int kind; };
struct Args { Entry* entries; unsigned count; };
struct Item { char pad[0x20]; unsigned color; char pad24[6]; unsigned short flags; };
struct Items { Item** entries; unsigned count; };
// Parses a hexadecimal color and applies it to each item.
// FUNCTION: 0x009A9650
void __stdcall FUN_009A9650(Items* items, Args* args) {
    unsigned i = 0;
    if (args->entries[0].type == 2) {
        i = 1;
        if (args->count < 2) return;
    }
    Entry* entry = &args->entries[i];
    if (entry->type != 4 || entry->kind != 7) return;
    wchar_t* volatile end = 0;
    wchar_t* text = entry->text + 1;
    unsigned color = wcstol(text, (wchar_t**)&end, 16);
    for (unsigned j = 0; j < items->count; ++j) {
        Item* item = items->entries[j];
        item->flags |= 1;
        item->color = (item->color & 0xff000000) | (color & 0xffffff);
    }
}


