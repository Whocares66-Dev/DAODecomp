struct Obj { void FUN_009A0E80(unsigned char); };
struct Items { Obj** data; unsigned count; };
struct Value { int type; const wchar_t* text; unsigned length; };
struct Values { Value* data; unsigned count; };
int __cdecl FUN_00985880(const wchar_t*, const char*, int);
// Applies normal or italic mode to each object based on the first value.
// FUNCTION: 0x009AA400
void __stdcall FUN_009AA400(Items* items, Values* values)
{
    unsigned index = 0;
    if (values->data[0].type == 2) {
        index = 1;
        if (values->count < 2) return;
    }
    Value* v = &values->data[index];
    if (v->type != 0 && (v->type != 1 || v->length <= 2)) return;
    unsigned length = v->length;
    const wchar_t* text = v->text;
    if (v->type == 1) { text += 1; length -= 2; }
    unsigned n = length < 6 ? length : 6;
    if (FUN_00985880(text, "normal", n) == 0) {
        for (unsigned i = 0; i < items->count; ++i) items->data[i]->FUN_009A0E80(0);
    } else if (FUN_00985880(text, "italic", length < 6 ? length : 6) == 0) {
        for (unsigned i = 0; i < items->count; ++i) items->data[i]->FUN_009A0E80(1);
    }
}

