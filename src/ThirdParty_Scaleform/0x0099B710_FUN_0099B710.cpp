struct RefBase { int unk0, unk4, unk8, refs; void FUN_009802B0(); };
struct Part2 { void FUN_00983480(void*); };
struct Part { char pad0[12]; Part2 part2; void FUN_00980E50(void*); };
struct Other { RefBase** value; char* unk4; };
struct Holder { RefBase* value; Part part; void FUN_0099B710(Other*); };
// Assigns the reference and copies two associated components.
// FUNCTION: 0x0099B710
void Holder::FUN_0099B710(Other* other) {
    RefBase* incoming = *other->value;
    ++incoming->refs;
    RefBase* old = value;
    if (--old->refs == 0) old->FUN_009802B0();
    value = incoming;
    char* p = other->unk4;
    Part* q = &part;
    q->FUN_00980E50(p);
    q->part2.FUN_00983480(p + 12);
}
