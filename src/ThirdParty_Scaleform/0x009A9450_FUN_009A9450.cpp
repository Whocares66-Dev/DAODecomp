extern "C" double __cdecl strtod(const char*, char**);
struct Value { int type; const char* text; int unk8; };
struct Args { Value* values; unsigned count; };
struct Sub { char pad[0x1a]; unsigned short unk1A; char pad1C[0xe]; unsigned short unk2A; };
struct Item { char pad0[0x2c]; Sub sub; };
struct Items { Item** values; unsigned count; };
// Parses a numeric argument and applies it to each item.
// FUNCTION: 0x009A9450
void __stdcall FUN_009A9450(Items* items, Args* args) {
    unsigned index = 0;
    if (args->values[0].type == 2) {
        index = 1;
        if (args->count < 2) return;
    }
    if (args->values[index].type != 3) return;
    char* end = 0;
    const char* text = args->values[index].text;
    float value = (float)strtod(text, &end);
    if (value != 0.0f) {
        unsigned i = 0;
        if (i < items->count) {
        *(unsigned short*)&args = (unsigned short)value;
        do {
            Item* item = items->values[i];
            Sub* sub = &item->sub;
            sub->unk2A |= 0x10;
            ++i;
            sub->unk1A = *(unsigned short*)&args;
        } while (i < items->count);
        }
    }
}
