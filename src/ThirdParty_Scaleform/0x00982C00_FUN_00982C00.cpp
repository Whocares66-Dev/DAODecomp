struct RefCount { int count; RefCount* FUN_0097DC20(); };
struct RefThingCtor { unsigned char tag; unsigned char pad1, pad2, pad3; RefCount* value; RefThingCtor* FUN_00982C00(RefCount*); };
// FUNCTION: 0x00982C00
RefThingCtor* RefThingCtor::FUN_00982C00(RefCount* p) {
    tag = 7;
    if (!p) { value = 0; return this; }
    RefCount* q = p->FUN_0097DC20();
    value = q;
    if (q) ++q->count;
    return this;
}
