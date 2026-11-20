namespace OC3Ent { namespace Face { void __cdecl FxFree(void*, unsigned); } }
struct Element { virtual void unk0(); virtual void unk4(); virtual void unk8(int); int unk4data[8]; };
struct Array { Element* data; unsigned capacity; unsigned size; };
// Destroys each element and frees the array storage.
// FUNCTION: 0x00A14080
void __fastcall FUN_00A14080(Array* a) {
    Element* p = a->data;
    Element* end = p + a->size;
    for (; p != end; ++p) {
        if (p) p->unk8(0);
    }
    OC3Ent::Face::FxFree(a->data, a->capacity * 36);
    a->data = 0;
    a->size = 0;
    a->capacity = 0;
}
