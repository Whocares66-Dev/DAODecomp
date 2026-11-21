struct Obj { void FUN_009A0E20(unsigned char); };
struct List { Obj** items; unsigned count; };
struct Entry { int type; char* text; unsigned length; };
struct Entries { Entry* items; unsigned count; };
int FUN_00985740(const char*, const char*, int);
// Applies normal or bold styling to each object in the list.
// FUNCTION: 0x009A9EF0
void __stdcall FUN_009A9EF0(List* list, Entries* entries) {
    unsigned index = 0;
    if (entries->items->type == 2) {
        index = 1;
        if (entries->count < 2) return;
    }
    Entry* entry = &entries->items[index];
    int type = entry->type;
    if (type != 0 && (type != 1 || entry->length <= 2)) return;
    unsigned length = entry->length;
    char* text = entry->text;
    if (type == 1) { ++text; length -= 2; }
    unsigned n = length < 6 ? length : 6;
    if (FUN_00985740(text, "normal", n) == 0) {
        for (unsigned i = 0; i < list->count; ++i) list->items[i]->FUN_009A0E20(0);
    } else {
        if (length >= 4) length = 4;
        if (FUN_00985740(text, "bold", length) == 0)
            for (unsigned i = 0; i < list->count; ++i) list->items[i]->FUN_009A0E20(1);
    }
}
