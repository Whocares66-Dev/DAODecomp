extern "C" double __cdecl wcstod(const wchar_t*, wchar_t**);
struct Value { int type; const wchar_t* text; int unk8; };
struct Args { Value* values; unsigned count; };
struct Sub { char pad[0x1c]; unsigned short unk1C; char pad1E[0xc]; unsigned short unk2A; };
struct Item { char pad0[0x2c]; Sub sub; };
struct Items { Item** values; unsigned count; };
// Parses a numeric argument and applies it to each item.
// FUNCTION: 0x009A99C0
void __stdcall FUN_009A99C0(Items* items, Args* args) {
    unsigned index = 0;
    if (args->values[0].type == 2) {
        index = 1;
        if (args->count < 2) return;
    }
    if (args->values[index].type != 3) return;
    wchar_t* end = 0;
    const wchar_t* text = args->values[index].text;
    float value = (float)wcstod(text, &end);
    if (value != 0.0f) {
        unsigned i = 0;
        if (i < items->count) {
        *(unsigned short*)&args = (unsigned short)value;
        do {
            Item* item = items->values[i];
            Sub* sub = &item->sub;
            sub->unk2A |= 0x20;
            ++i;
            sub->unk1C = *(unsigned short*)&args;
        } while (i < items->count);
        }
    }
}





