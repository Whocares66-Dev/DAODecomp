namespace GMemory
{
void __stdcall Free(void *);
}
typedef struct
{
    int count;
    char unk4;
} Ref;
__forceinline void Release(Ref *p)
{
    if (p && --p->count == 0)
        GMemory::Free(p);
}

typedef struct
{
    void(__thiscall *first)(void *);
    void(__fastcall *second)(void *, int);
} Ops;
typedef struct
{
    void **vtable;
    int unk4;
    Ops *unk8;
    char padC[0x18];
    int unk24;
} Object;
typedef struct
{
    char pad0[0xac4];
    Ref *unkAC4;
    Object *unkAC8;
    void FUN_00951460(Object *, int);
    void FUN_009534E0(Object *);
} Context;
// Updates the associated object and its references.
// FUNCTION: 0x009534E0
void Context::FUN_009534E0(Object *value)
{
    if (unkAC8 && !unkAC4->unk4)
    {
        Release(unkAC4);
        unkAC4 = 0;
        unkAC8 = 0;
    }
    Object *old = unkAC8;
    if (old)
    {
        old->unk8->first(old);
        old->unk8->first(old);
        old->unk8->second(old, 0);
    }
    if (old != value)
    {
        if (old && old->unk24 && !((bool(__thiscall *)(Object *, Object *, int))old->vtable[50])(old, value, 2))
        {
            old->unk8->second(old, 0);
            return;
        }
        FUN_00951460(value, 2);
        if (value)
            ((void(__thiscall *)(Object *))value->vtable[49])(value);
    }
    if (old)
        old->unk8->second(old, 0);
}
