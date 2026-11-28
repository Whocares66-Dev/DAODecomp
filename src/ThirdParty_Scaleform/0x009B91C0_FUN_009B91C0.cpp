struct RefObj
{
    int unk0[3];
    int refs;
    void FUN_009802B0();
};
struct GASValue
{
    int type;
    RefObj *value;
    int unk8, unkC;
    void FUN_00983360();
    RefObj **FUN_00983980(RefObj **, void *, int);
};
struct FUN_00982E40
{
    void Run(const char *, int, int);
};
struct FUN_00982E20
{
    bool Run(int);
};
struct Args
{
    int unk0;
    GASValue *result;
    char *object;
    int unkC[3];
    void *context;
};
typedef GASValue *(__thiscall *VirtualFn)(void *, GASValue *);
__forceinline void Release(RefObj *p)
{
    --p->refs;
    if (p->refs == 0)
        p->FUN_009802B0();
}
// Converts a Boolean receiver into a string value.
// FUNCTION: 0x009B91C0
void FUN_009B91C0(Args *args)
{
    if (!((FUN_00982E20 *)args)->Run(10))
    {
        ((FUN_00982E40 *)args)->Run("Boolean", 0, 0);
        return;
    }
    void *object = args->object ? args->object - 16 : 0;
    GASValue temp;
    RefObj *ref;
    RefObj **value = (*(VirtualFn **)object)[2](object, &temp)->FUN_00983980(&ref, args->context, -1);
    GASValue *result = args->result;
    if ((unsigned char)result->type >= 5)
        result->FUN_00983360();
    *(unsigned char *)&result->type = 5;
    result->value = *value;
    ++result->value->refs;
    Release(ref);
    if ((unsigned char)temp.type >= 5)
        temp.FUN_00983360();
}
