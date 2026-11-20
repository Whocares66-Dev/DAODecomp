struct Ref;
struct RefOps { void (__thiscall *add)(Ref*); void (__fastcall *release)(Ref*, int); };
struct Ref { char pad[8]; RefOps* ops; };
struct Array { Ref** data; unsigned size; void FUN_00951840(unsigned); };
__forceinline Ref** append(Array* a) { unsigned size = a->size + 1; a->FUN_00951840(size); return &a->data[size - 1]; }
struct UnnamedObject { char pad[0xa80]; Array array; void FUN_00955B00(Ref*); };
// Adds a reference to the array if it is not already present.
// FUNCTION: 0x00955B00
void UnnamedObject::FUN_00955B00(Ref* p) {
    for (unsigned i = 0; i < array.size; ++i)
        if (array.data[i] == p) return;
    if (p) p->ops->add(p);
    Ref** slot = append(&array);
    if (p) p->ops->add(p);
    if (*slot) (*slot)->ops->release(*slot, 0);
    *slot = p;
    if (p) p->ops->release(p, 0);
}



