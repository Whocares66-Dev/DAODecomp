struct Ref;
struct RefOps { void (__fastcall *add)(Ref*); void (__fastcall *release)(Ref*, int); };
struct Ref { int unk0, unk4; RefOps* unk8; };
typedef struct {
    int unk0, unk4, unk8;
    Ref* unkC;
    void* FUN_00985D30(int a, int b, int c, Ref* p);
} Data;
// Copies three values and replaces a reference-counted pointer.
// FUNCTION: 0x00985D30
void* Data::FUN_00985D30(int a, int b, int c, Ref* p) {
    unk0 = a;
    unk4 = b;
    unk8 = c;
    if (p) p->unk8->add(p);
    if (unkC) unkC->unk8->release(unkC, 0);
    unkC = p;
    return this;
}
