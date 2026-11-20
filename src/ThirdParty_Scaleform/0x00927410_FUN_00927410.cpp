struct Inner { unsigned char unk0; void FUN_00983360(); };
struct Queue { unsigned current; unsigned limit; void FUN_00926290(); };
struct Owner { int pad0[2]; Queue queue; void FUN_00927410(); };
// FUNCTION: 0x00927410
void Owner::FUN_00927410() {
    Queue* p = &queue;
    if (*reinterpret_cast<unsigned char*>(p->current) >= 5)
        reinterpret_cast<Inner*>(p->current)->FUN_00983360();
    p->current -= 0x10;
    if (p->current < p->limit)
        p->FUN_00926290();
}
