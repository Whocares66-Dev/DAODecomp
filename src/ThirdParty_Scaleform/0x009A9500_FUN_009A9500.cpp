#include <stdlib.h>
struct ItemData { char pad0[0x1c]; unsigned short unk1C; char pad1e[0xc]; unsigned short unk2A; __forceinline void SetValue(unsigned short v) { unk2A |= 0x20; unk1C = v; } };
struct Item { char pad0[0x2c]; ItemData unk2C; };
struct Items { Item** data; unsigned count; };
struct Value { int type; const char* text; int unk8; __forceinline const char* GetText() const { return text; } };
struct Values { Value* data; unsigned count; };
// Applies a parsed numeric value to every item in the list.
// FUNCTION: 0x009A9500
void __stdcall FUN_009A9500(Items* items, Values* values) {
    unsigned index = 0;
    if (values->data[0].type == 2) {
        index = 1;
        if (values->count < 2) return;
    }
    if (values->data[index].type == 3) {
        char* end = 0;
        float value = (float)strtod(values->data[index].GetText(), &end);
        if (value != 0.0f) {
            for (unsigned i = 0; i < items->count; ++i) {
                Item* item = items->data[i];
                item->unk2C.SetValue((short)(int)value);
            }
        }
    }
}

