extern "C" double __cdecl wcstod(const wchar_t*, wchar_t**);
struct Value { int type; const wchar_t* text; int unk8; };
struct Args { Value* values; unsigned count; };
struct Item { char pad0[0x2c]; struct { char pad0[0x1a]; unsigned short unk1A; char pad1C[0xe]; unsigned short unk2A; __forceinline void Set(unsigned short n) { unk2A |= 0x10; unk1A = n; } } unk2C; };
struct Items { Item** values; unsigned count; };
// Applies a numeric argument to each item.
// FUNCTION: 0x009A9910
void __stdcall FUN_009A9910(Items* items, Args* args) {
    unsigned i = 0;
    if (args->values[0].type == 2) {
        i = 1;
        if (args->count < 2) return;
    }
    if (args->values[i].type != 3) return;
    wchar_t* end = 0;
    const wchar_t* text = args->values[i].text;
    *(float*)&args = (float)wcstod(text, &end);
    if (*(float*)&args != 0.0f) {
        
        unsigned j = 0; if (j >= items->count) return;
        union { unsigned short u; short s; } n; n.u = (unsigned short)*(float*)&args;
        do {
            Item* item = items->values[j];
            item->unk2C.Set(n.s);
            ++j;
        } while (j < items->count);
    }
}










