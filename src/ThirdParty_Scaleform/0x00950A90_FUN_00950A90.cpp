struct ScaleformTarget;
struct Ref;
struct RefVTable
{
    void(__fastcall *add)(Ref *);
    void(__fastcall *release)(Ref *, int);
};
struct Ref
{
    char pad[8];
    RefVTable *table;
    char padC[4];
    char unk10[1];
};
struct ScaleformOwner
{
    Ref *Method(ScaleformTarget *);
};
struct GFxHolder
{
    char pad[8];
    int a, b;
    char pad10[12];
    int c;
};
struct TargetVTable
{
    void *slots[23];
    GFxHolder *(__thiscall *get)(void *);
};
struct Target
{
    TargetVTable *table;
};
struct GASValue
{
    unsigned char type;
    int data[3];
    void FUN_00983360();
};
struct FUN_00982C80
{
    void *Run(int *);
};
bool FUN_00934040(GASValue *, GASValue *, void *, GFxHolder *, int, int, int);
struct Args
{
    Ref *ref;
    ScaleformOwner *owner;
    int value;
};
struct ScaleformTarget
{
    char pad[0x24];
    Target *target;
    bool FUN_00950A90(int, Args *, GASValue *, int);
};
// Invokes a function value with its associated object and holder.
// FUNCTION: 0x00950A90
bool ScaleformTarget::FUN_00950A90(int a, Args *args, GASValue *result, int b)
{
    if (target)
    {
        if (args->ref)
            args->ref->table->add(args->ref);
        Ref *ref = args->ref;
        Ref *owner = 0;
        if (args->owner)
        {
            Ref *temp = args->owner->Method(this);
            if (temp)
                temp->table->add(temp);
            owner = temp;
        }
        void *object = ref ? (void *)ref->unk10 : owner ? (void *)((char *)owner + 0x6c) : 0;
        GFxHolder *holder = target->table->get(target);
        GASValue value;
        ((FUN_00982C80 *)&value)->Run(&args->value);
        int count = ((holder->a - holder->b) >> 4) + holder->c * 32 - 32;
        bool r = FUN_00934040(&value, result, object, holder, b, count, a);
        if (value.type >= 5)
            value.FUN_00983360();
        if (owner)
            owner->table->release(owner, 0);
        if (ref)
            ref->table->release(ref, 0);
        return r;
    }
    return false;
}
