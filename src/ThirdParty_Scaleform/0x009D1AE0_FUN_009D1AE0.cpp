namespace GMemory
{
void __stdcall Free(void *);
}
struct Handler;
struct HandlerVTable
{
    void *slots[16];
    void(__thiscall *release)(Handler *, void *, int);
};
struct Handler
{
    HandlerVTable *vtable;
};
struct State
{
    int unk0, unk4, unk8, unkC, unk10;
    void *unk14;
    unsigned unk18, unk1C;
    Handler *unk20;
    int unk24;
};
__forceinline void clearPair(Handler **p)
{
    p[0] = 0;
    p[1] = 0;
}
// Clears the state and releases its associated storage.
// FUNCTION: 0x009D1AE0
void __fastcall FUN_009D1AE0(State *p)
{
    if (p->unk20)
        p->unk20->vtable->release(p->unk20, &p->unk20, 2);
    clearPair(&p->unk20);
    unsigned v = p->unk1C;
    p->unk18 = 0;
    unsigned flags = v >> 30;
    if (!flags || (!((unsigned char)(flags >> 1) & 1) || (v & 0x3fffffff) <= 0) && !(flags & 1))
    {
        p->unk1C = v & 0xc0000000;
        if (p->unk14)
            GMemory::Free(p->unk14);
        p->unk14 = 0;
    }
    p->unk0 = 0;
    p->unk10 = 0;
    p->unk4 = -1;
    p->unk8 = -1;
    p->unkC = -1;
}
