struct GFxHolder;
struct RefObj
{
    char pad[12];
    int refs;
    void FUN_009802B0();
};
struct Value
{
    unsigned char type;
    int pad[3];
    void FUN_00983360();
    void FUN_009839A0(Value **, GFxHolder *);
    Value *FUN_00982A50(const Value *);
    int FUN_00983240(GFxHolder *);
};
struct PathData
{
    const char *path;
    int pad[3];
    unsigned flags;
};
struct PathRef
{
    PathData *data;
};
struct Handler
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void set(GFxHolder *, RefObj **, Value *, bool *);
};
struct Context
{
    char pad[16];
    RefObj *ref;
};
struct Params
{
    PathRef *path;
    Value *value;
    void *list;
    int unkC;
    Value *result;
    int unk14;
};
struct GFxHolder
{
    virtual void f0();
    virtual bool f1();
    char pad[0x74];
    Context *context;
    bool GetFlag();
    void FUN_00939AB0(PathRef *, Value *, void *);
    void FUN_0093D340(Params *, int, RefObj **);
    bool FUN_0093DA90(PathRef *, Value *, void *, bool);
};
bool FUN_00930D20(PathRef *);
void __cdecl FUN_009333D0(GFxHolder *, const char *, ...);
void __cdecl FUN_00933C70(GFxHolder *, const char *, ...);
Value *__fastcall FUN_00982A50(Value *, void *, const Value *);
int *__stdcall FUN_009839A0(int *, int *);
// Sets a variable by resolving its path and invoking the resulting handler.
// FUNCTION: 0x0093DA90
bool GFxHolder::FUN_0093DA90(PathRef *path, Value *value, void *list, bool report)
{
    struct Locals
    {
        Value result;
        Value tmp;
        Params params;
    } locals;
    Value *original;
    PathRef *savedPath;
    if (GetFlag() != false)
    {
        original = (Value *volatile &)value;
        savedPath = (PathRef *volatile &)path;
        locals.tmp.FUN_00982A50(original)->FUN_009839A0(&value, this);
        if (locals.tmp.type >= 5)
            locals.tmp.FUN_00983360();
        FUN_00933C70(this, "-------------- %s = %s\n", savedPath->data->path, *(int *)value);
        RefObj *ref = (RefObj *)value;
        if (--ref->refs == 0)
            ref->FUN_009802B0();
    }
    else
    {
        original = (Value *volatile &)value;
        savedPath = (PathRef *volatile &)path;
    }
    if (((unsigned char)(savedPath->data->flags >> 25) & 1) == 0 && FUN_00930D20(savedPath))
    {
        locals.result.type = 0;
        value = (Value *)context->ref;
        ++((RefObj *)value)->refs;
        locals.tmp.type = 0;
        locals.params.path = savedPath;
        locals.params.value = &locals.tmp;
        locals.params.list = list;
        locals.params.unkC = 0;
        locals.params.result = &locals.result;
        locals.params.unk14 = 0;
        FUN_0093D340(&locals.params, 0, (RefObj **)&value);
        if (locals.result.type)
        {
            Handler *__restrict handler = (Handler *)locals.result.FUN_00983240(this);
            if (handler)
            {
                report = false;
                handler->set(this, (RefObj **)&value, original, &report);
                if (locals.tmp.type >= 5)
                    locals.tmp.FUN_00983360();
                {
                    RefObj *ref = (RefObj *)value;
                    if (--ref->refs == 0)
                        ref->FUN_009802B0();
                }
                if (locals.result.type >= 5)
                    locals.result.FUN_00983360();
                return true;
            }
        }
        else if (report && f1())
            FUN_009333D0(this, "Error: SetVariable failed: can't resolve the path \"%s\"\n", savedPath->data->path);
        if (locals.tmp.type >= 5)
            locals.tmp.FUN_00983360();
        {
            RefObj *ref = (RefObj *)value;
            if (--ref->refs == 0)
                ref->FUN_009802B0();
        }
        if (locals.result.type >= 5)
            locals.result.FUN_00983360();
        return false;
    }
    FUN_00939AB0(savedPath, original, list);
    return true;
}
