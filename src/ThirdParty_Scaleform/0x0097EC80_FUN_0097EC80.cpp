struct Tail { int a, b, c; void FUN_00924FF0(const Tail& other); };
struct CopyData { int a, b, c, d, e; Tail tail; CopyData* FUN_0097EC80(const CopyData& other); };
// FUNCTION: 0x0097EC80
CopyData* CopyData::FUN_0097EC80(const CopyData& other) {
    a=other.a; b=other.b; c=other.c; d=other.d; e=other.e;
    Tail* p = &tail;
    p->a=0; p->b=0; p->c=0;
    p->FUN_00924FF0(other.tail);
    return this;
}
