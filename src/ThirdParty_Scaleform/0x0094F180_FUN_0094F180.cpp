struct Object;
struct Ops { void (__fastcall *add)(Object*); void (__fastcall *release)(Object*, int); };
struct Object { int unk0, unk4; Ops* unk8; };
// Swaps two reference-counted object pointers.
// FUNCTION: 0x0094F180
void FUN_0094F180(Object** a, Object** b) {
    if (*a) (*a)->unk8->add(*a);
    Object* t = *a;
    if (*b) (*b)->unk8->add(*b);
    if (*a) (*a)->unk8->release(*a, 0);
    *a = *b;
    if (t) t->unk8->add(t);
    if (*b) (*b)->unk8->release(*b, 0);
    *b = t;
    if (t) t->unk8->release(t, 0);
}
