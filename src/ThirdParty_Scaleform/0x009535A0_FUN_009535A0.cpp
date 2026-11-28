namespace GMemory
{
void __stdcall Free(void *);
}
struct Ref
{
    int count;
    char unk4;
};
__forceinline void Release(Ref *p)
{
    if (p && --p->count == 0)
        GMemory::Free(p);
}
struct Object;
struct Ops
{
    void(__thiscall *first)(Object *);
    void(__fastcall *second)(Object *, int);
};
struct Object
{
    void **vtable;
    int unk4;
    Ops *unk8;
    char padC[0x18];
    Object *unk24;
    Object *FUN_009AE890(void *, Object *, Object *, int);
};
struct Provider
{
    void **vtable;
};
struct Context
{
    char pad0[0x10];
    Provider provider;
    char pad14[0xaa0];
    bool unkAB4;
    char padAB5[0xf];
    Ref *unkAC4;
    Object *unkAC8;
    int unkACC;
    short unkAD0;
    void FUN_009534E0(Object *);
    void FUN_009535A0(Object *);
};
// Updates the selected object using a context lookup.
// FUNCTION: 0x009535A0
void Context::FUN_009535A0(Object *value)
{
    Object *found = ((Object * (__thiscall *)(Provider *, int)) provider.vtable[3])(&provider, 0x1a);
    if (found)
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
        value = found->FUN_009AE890(this, old, value, 0);
        if (old)
            old->unk8->second(old, 0);
    }
    if (value && ((int(__thiscall *)(Object *))value->vtable[37])(value) == 4)
        unkAB4 = false;
    else
        unkAB4 = true;
    unkAD0 = 0;
    FUN_009534E0(value);
    if (unkAB4)
    {
        Object *p = value;
        while (p && ((bool(__thiscall *)(Object *))p->vtable[3])(p))
            p = p->unk24;
        unkAB4 = p == 0;
    }
    if (found)
        found->unk8->second(found, 0);
}
