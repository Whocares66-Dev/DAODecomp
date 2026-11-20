extern struct {
    char pad0[0xd4];
    struct {
        struct {
            void* unk00;
            int (__thiscall *unk04)(void*, int, int, int);
        } *vtable;
    } *unkD4;
} *DAT_00C1D9E4;

template<class T> __forceinline int Forward(T* p, int a, int b, int c)
{
    if (p)
        return p->vtable->unk04(p, a, b, c);
    return -1;
}

// Forwards three arguments to the interface at offset 0xd4 when present.
// FUNCTION: 0x0041E7B0
int FUN_0041E7B0(int a, int b, int c)
{
    return Forward(DAT_00C1D9E4->unkD4, a, b, c);
}
