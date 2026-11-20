struct Ref { int pad[3]; volatile int count; void FUN_009802B0(); };
struct Value { unsigned char type; void FUN_00983360(); };
struct Embedded { int unk0; int unk4; int unk8; Value value; void FUN_00980BF0(); };
struct Owner { int unk0; Ref* ref; Embedded state; };
// For the object cleanup: destroys the embedded value, releases its ref, and marks it invalid.
// FUNCTION: 0x009252B0
void __fastcall FUN_009252B0(Owner* self)
{
    Embedded* p = &self->state;
    if (p->value.type >= 5)
        p->value.FUN_00983360();
    p->FUN_00980BF0();
    Ref* ref = self->ref;
    if (--ref->count == 0)
        ref->FUN_009802B0();
    self->unk0 = -2;
}
