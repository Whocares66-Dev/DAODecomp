struct PathData
{
    const char *name;
    int unk04[3];
    unsigned unk10 : 25;
    unsigned flag : 1;
    unsigned unk1A : 6;
    __forceinline bool HasFlag()
    {
        return flag ? true : false;
    }
};
struct PathRef
{
    PathData *data;
};
struct Value
{
    unsigned char type;
    int pad[3];
    void FUN_00983360();
    void FUN_00983480(const Value *);
};
struct Args
{
    PathRef *path;
    int unk04;
    int unk08;
    int unk0C;
    Value *value;
    unsigned flags;
};
struct Four
{
    int a, b, c, d;
};
struct LocalArgs
{
    PathRef *path;
    int unk04;
    int unk08;
    int unk0C;
    Value *value;
    unsigned flags;
};
bool FUN_00930D20(PathRef *);
struct GFxHolder
{
    bool FUN_0093CD50(Args *);
    bool FUN_0093D340(LocalArgs *, bool, int *);
    bool FUN_00933650(Args *);
};
void __cdecl FUN_009333D0(GFxHolder *, const char *, ...);
void __fastcall FUN_00983480(Value *, void *, const Value *);
// Resolves a variable path and copies the resulting value when available.
// FUNCTION: 0x00933650
bool GFxHolder::FUN_00933650(Args *args)
{
    if (!args->path->data->HasFlag() && FUN_00930D20(args->path))
    {
        Value result;
        LocalArgs local;
        local.path = args->path;
        local.unk04 = args->unk04;
        local.unk08 = args->unk08;
        local.unk0C = args->unk0C;
        local.value = &result;
        result.type = 0;
        local.flags = args->flags;
        bool ok = FUN_0093D340(&local, false, 0);
        if (!result.type)
        {
            if (!(args->flags & 4))
                FUN_009333D0(this, "Error: GetVariable failed: can't resolve the path \"%s\"\n",
                             args->path->data->name);
            ok = false;
        }
        else if (args->value)
        {
            args->value->FUN_00983480(&result);
        }
        if (result.type >= 5)
            result.FUN_00983360();
        return ok;
    }
    return FUN_0093CD50(args);
}
