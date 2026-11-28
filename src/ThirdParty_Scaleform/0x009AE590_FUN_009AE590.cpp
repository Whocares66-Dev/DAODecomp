__forceinline void *operator new(unsigned, void *p)
{
    return p;
}
namespace GMemory
{
void *__stdcall Alloc(unsigned) throw();
}
struct Object;
struct Ops
{
    void(__thiscall *add)(Object *);
    void(__fastcall *release)(Object *, int);
};
struct Object
{
    int unk0, unk4;
    Ops *ops;
};
struct Ptr
{
    Object *p;
    ~Ptr() throw()
    {
        if (p)
            p->ops->release(p, 0);
    }
};
struct GASValue
{
    Object *p;
    void *unk4;
    unsigned char flags;
    void FUN_00980E00(const GASValue *, unsigned char) throw();
};
struct Unknown980BD0
{
    void FUN_00980BD0(int, unsigned char);
};
struct State
{
    int a, b;
    unsigned char flags;
};
void __fastcall FUN_00980BF0(State *);
struct Value
{
    unsigned char type;
    char pad[15];
    void FUN_00983360();
};
struct FUN_00982C80
{
    int a, b, c, d;
    void *Run(int *);
};
__forceinline void *Allocate(unsigned n) throw()
{
    void *p = GMemory::Alloc(n);
    if (p)
    {
        ((int *)p)[1] = 0x56471e89;
        ((int *)p)[2] = 0x9fe1234a;
    }
    return p;
}
struct GASStyleSheetCtorFunction
{
    int pad[0x34 / 4];
    static void *operator new(unsigned n) throw()
    {
        return Allocate(n);
    }
    static void operator delete(void *) throw();
    GASStyleSheetCtorFunction(int) throw();
};
struct GASStyleSheetProto
{
    int pad[0x50 / 4];
    static void *operator new(unsigned n) throw()
    {
        return Allocate(n);
    }
    static void operator delete(void *) throw();
    GASStyleSheetProto(int *, int, int) throw();
};
Ptr *__fastcall FUN_00939640(void *, void *, Ptr *, unsigned);
void __fastcall FUN_00928250(void *, void *, void *);
struct Context
{
    char pad[0x94];
    int unk94;
    char pad98[0x1d8];
    int unk270;
    Ptr *FUN_00939640(Ptr *, unsigned) throw();
    __forceinline Object *Get(unsigned key, const Ptr &tmp = Ptr()) throw()
    {
        return FUN_00939640((Ptr *)&tmp, key)->p;
    }
};
struct Args
{
    int *a;
    Object **b;
};
struct Dispatch
{
    char pad[0x30];
    void(__thiscall *call)(void *, int *, int *, void *, bool *);
};
// Creates and registers the StyleSheet constructor and prototype.
// FUNCTION: 0x009AE590
Unknown980BD0 *__cdecl FUN_009AE590(Unknown980BD0 *out, Context *context)
{
    unsigned used = 0;
    struct Init
    {
        int context;
        unsigned char type;
    } init;
    init.context = (int)context;
    init.type = 8;
    GASStyleSheetCtorFunction *ctor = new GASStyleSheetCtorFunction((int)&init);
    out->FUN_00980BD0((int)ctor, 0);
    GASStyleSheetProto *proto = new GASStyleSheetProto((int *)&init, (int)context->Get(1), (int)out);
    Object *obj = (Object *)proto;
    if (obj)
        obj->ops->add(obj);
    Object *copy = obj;
    int key = 0x21;
    Args args = {&key, &copy};
    ((void(__thiscall *)(void *, void *))FUN_00928250)(&context->unk270, &args);
    if (copy)
        copy->ops->release(copy, 0);
    GASValue state;
    state.FUN_00980E00((GASValue *)((char *)context->Get(10) + 0x3c), 0);
    void *target = (char *)state.p + 0x10;
    bool flag = false;
    void(__thiscall * *slot)(void *, int *, int *, void *, bool *) = &(*(Dispatch *volatile *)target)->call;
    FUN_00982C80 tmp;
    (*slot)(target, (int *)&init, &context->unk94, tmp.Run((int *)out), &flag);
    if (((Value *)&tmp)->type >= 5)
        ((Value *)&tmp)->FUN_00983360();
    FUN_00980BF0((State *)&state);
    if (obj)
        obj->ops->release(obj, 0);
    return out;
}
