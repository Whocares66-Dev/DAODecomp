#include <stdlib.h>
struct Fields;
void __fastcall FUN_00985A80(Fields*, float);
struct Value { unsigned type; const wchar_t* text; int unk8; };
struct Values { Value* data; unsigned size; };
struct FieldList { Fields** data; unsigned size; };
// Parses a numeric string and applies its nonzero value to each field.
// FUNCTION: 0x009A97F0
void __stdcall FUN_009A97F0(FieldList* fields, Values* values) {
    unsigned i = 0;
    unsigned index = 0;
    if (values->data[0].type == 2) {
        index = 1;
        if (values->size < 2) return;
    }
    if (values->data[index].type == 3) {
        wchar_t* end = 0;
        const wchar_t* text = values->data[index].text;
        float value = (float)wcstod(text, &end);
        if (value != 0.0f) {
            for (i = 0; i < fields->size; ++i)
                FUN_00985A80(fields->data[i], value);
        }
    }
}


