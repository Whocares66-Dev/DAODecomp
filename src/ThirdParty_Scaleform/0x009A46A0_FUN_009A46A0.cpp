struct Obj;
struct VTable
{
    void(__thiscall *add)(Obj *);
    void(__fastcall *release)(Obj *, int);
};
struct Obj
{
    int unk0, unk4;
    VTable *unk8;
};
struct Item;
struct ItemVTable
{
    void *unk0;
    void *unk4;
    int(__thiscall *type)(Item *);
    void *pad[15];
    bool(__thiscall *test)(Item *);
};
struct Item
{
    ItemVTable *vtable;
};
struct Target
{
    char unk0;
    void FUN_00983360();
    void FUN_00984200(Obj *);
};
struct Args
{
    int unk0;
    Target *unk4;
    Item *unk8;
};
// Checks the item and passes its associated object to the target.
// FUNCTION: 0x009A46A0
void FUN_009A46A0(Args *arg)
{
    if (arg->unk8 && arg->unk8->vtable->type(arg->unk8) == 0x23 && !arg->unk8->vtable->test(arg->unk8))
    {
        Obj *p = arg->unk8 ? (Obj *)((char *)arg->unk8 - 0x10) : 0;
        if (p)
            p->unk8->add(p);
        arg->unk4->FUN_00984200(p);
        if (p)
            p->unk8->release(p, 0);
    }
    else
    {
        Target *p = arg->unk4;
        p->FUN_00983360();
        p->unk0 = 1;
    }
}
