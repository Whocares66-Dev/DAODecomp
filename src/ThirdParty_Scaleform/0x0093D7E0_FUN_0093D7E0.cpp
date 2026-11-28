#include "GASFnCall.h" // verified class header (tools/adopt.py)
struct GFxHolder;
struct Value;
struct PathData
{
    int pad[3];
    int refs;
};
struct PathRef
{
    PathData *data;
};
struct Vtable
{
    void(__fastcall *add)(void *);
    void(__fastcall *release)(void *, void *);
};
struct Ref
{
    int pad[2];
    Vtable *table;
    char padc[0x60];
};
struct Value
{
    unsigned char type;
    int pad[3];
    void FUN_00983360();
    int FUN_00983120(GFxHolder *);
    int FUN_00982CA0(GFxHolder *);
    void FUN_00982CD0(Value *);
    void FUN_00980CD0(void *, int) throw();
    bool FUN_00983070(GFxHolder *, void *, Value *);
};
struct Args
{
    PathRef *path;
    Value *value;
    int a, b, c, d;
};
struct Stack
{
    Value *top;
    Value *base;
    Value *end;
    int pad[2];
    int index;
    void FUN_00925520();
    void FUN_00926290();
};
struct Root
{
    char pad[0xe0];
    PathRef path;
};
struct GFxHolder
{
    char pad[8];
    Stack stack;
    char pad20[0x54];
    Ref *ref;
    Root *root;
    bool FUN_00933650(Args *);
    bool FUN_0093CD50(Args *);
    bool FUN_0093D7E0(PathRef *, Value &, int, int, int, int);
};
void __fastcall FUN_00980BA0(State *, void *, void *, unsigned char) throw();
void __fastcall FUN_00980BF0(State *) throw();
void __fastcall FUN_00980CD0(Value *, void *, void *, int) throw();
bool __fastcall FUN_00983070(Value *, void *, GFxHolder *, void *, Value *);
inline GASFnCall::GASFnCall(int a, int b, int c, int d, int e) : unk04(a), unk08(b)
{
    unk0C.FUN_00980BA0(0, 0);
    unk18 = c;
    unk1C = d;
    unk20 = e;
}
inline GASFnCall::~GASFnCall()
{
    FUN_00980BF0(&unk0C);
}
__forceinline Ref *Retain(Ref *p)
{
    if (p)
        p->table->add(p);
    return p;
}
// Resolves a value and invokes its accessor when necessary.
// FUNCTION: 0x0093D7E0
bool GFxHolder::FUN_0093D7E0(PathRef *path, Value &value, int a, int b, int c, int d)
{
    Args args;
    Value temp;
    void *context;
    Ref *obj;
    args.path = path;
    args.value = &value;
    args.a = a;
    args.b = b;
    args.c = c;
    args.d = d;
    bool result = FUN_00933650(&args);
    if (result && value.type == 9)
    {
        context = 0;
        temp.type = 0;
        args.path = &root->path;
        args.value = &temp;
        args.a = a;
        args.b = 0;
        args.c = 0;
        args.d = 0;
        if (FUN_0093CD50(&args))
        {
            int p = temp.FUN_00983120(this);
            context = p ? (void *)(p + 16) : 0;
            obj = Retain((Ref *)temp.FUN_00982CA0(this));
        }
        else
            obj = Retain(ref);
        void *target = obj ? (char *)obj + 0x6c : context;
        Value *output = (&value);
        output->FUN_00983070(this, target, output);
        if (temp.type >= 5)
            temp.FUN_00983360();
        if (obj)
            obj->table->release(obj, 0);
    }
    else if (value.type == 12)
    {
        Value &local = *(Value *)&args;
        PathRef *rootPath = &root->path;
        b = 0;
        local.type = 0;
        if (FUN_0093D7E0(rootPath, local, a, 0, 0, 0))
        {
            int p = local.FUN_00983120(this);
            b = p ? p + 16 : 0;
            obj = Retain((Ref *)local.FUN_00982CA0(this));
        }
        else
            obj = Retain(ref);
        value.FUN_00982CD0(&temp);
        Stack &st = stack;
        ++st.top;
        if (st.top >= st.end)
            st.FUN_00925520();
        Value *top = st.top;
        if (top)
        {
            top->type = 5;
            PathData *data = path->data;
            *(PathData **)&top->pad[0] = data;
            ++data->refs;
        }
        value.FUN_00983360();
        value.type = 0;
        context = obj ? (char *)obj + 0x6c : (void *)b;
        int index = (st.top - st.base) + st.index * 32 - 32;
        {
            GASFnCall call((int)&value, (int)context, (int)this, 1, index);
            temp.FUN_00980CD0(&call, 0);
        }
        if (st.top->type >= 5)
            st.top->FUN_00983360();
        --st.top;
        if (st.top < st.base)
            st.FUN_00926290();
        FUN_00980BF0((State *)&temp);
        if (local.type >= 5)
            local.FUN_00983360();
        if (obj)
            obj->table->release(obj, 0);
    }
    return result;
}
