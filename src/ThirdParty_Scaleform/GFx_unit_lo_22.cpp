#include <intrin.h>
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include <new>
#include "GFxMeshSet.h" // verified class header (tools/adopt.py)

struct Obj;
struct Ops
{
    void(__thiscall *add)(Obj *);
    void(__fastcall *release)(Obj *, int);
};
struct Obj
{
    int pad[2];
    Ops *ops;
};
struct Key
{
    void *p;
};
struct Ptr
{
    Obj *p;
    Ptr() : p(0)
    {
    }
    Ptr(const Ptr &x) throw()
    {
        if (x.p)
            x.p->ops->add(x.p);
        p = x.p;
    }
    ~Ptr() throw()
    {
        if (p)
            p->ops->release(p, 0);
    }
};
struct Entry
{
    int pad;
    Ptr object;
    int other;
};
struct Table
{
    Entry *entries;
    int FUN_00918FC0(const unsigned *);
    __forceinline Ptr *Find(const unsigned *key)
    {
        int i = FUN_00918FC0(key);
        if (i < 0)
            return 0;
        Entry *e = (Entry *)((char *)entries + (i * 3 + 3) * 4);
        return e ? &e->object : 0;
    }
};
Obj *__fastcall FUN_00939590(void *, void *, const Key &);
// Looks up an object, creating it when absent, and returns a retained
// reference.
// From src/ThirdParty_Scaleform/0x00939640_FUN_00939640.cpp
// FUNCTION: 0x00939640
Ptr *__fastcall FUN_00939640(void *self, void *, Ptr *out, unsigned key)
{
    unsigned state = 0;
    volatile unsigned resultState = state;
    Table *t = (Table *)((char *)self + 0x270);
    Ptr *p = t->Find(&key);
    if (!p)
    {
        typedef Obj *(__thiscall * Create)(void *, const Key &);
        ((Create)FUN_00939590)(self, *(Key *)((char *)self + key * 4 + 0x10));
        p = t->Find(&key);
    }
    out->Ptr::Ptr(p ? *p : (state |= 1, key = 0, *(Ptr *)&key));
    if (state & 1)
        ((Ptr *)&key)->~Ptr();
    return out;
}

#pragma intrinsic(_WriteBarrier)

struct GASStringContext;
struct GASFunctionRef;
GASFunctionRef *FUN_009A8930(GASFunctionRef *, GASGlobalContext *);

struct GASStringNode
{
    int unk0[3];
    int refs;
    unsigned hash;
};
struct GASString
{
    GASStringNode *node;
};

typedef GASFunctionRef *(*Factory)(GASFunctionRef *, GASGlobalContext *);
struct Binding
{
    Factory create;
    GASObjectInterface::Data *owner;
};
struct Pair
{
    const GASString *key;
    const Binding *binding;
};
union Local {
    Pair pair;
    unsigned int valueStorage[sizeof(GASValue) / sizeof(unsigned int)];
};

struct GASObject : GRefCountBase<GASObject>, GASObjectInterface
{
};
struct FactoryTable
{
    void FUN_00927C90(const Pair &, unsigned);
};
// Registers the Rectangle factory and sets the class-name value on the package
// object.
// From src/ThirdParty_Scaleform/0x0093B960_FUN_0093B960.cpp
// FUNCTION: 0x0093B960
void __fastcall FUN_0093B960(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    const GASString *name = reinterpret_cast<const GASString *>(&context->pad14[0x4c - 0x14]);
    Local temp;
    GASValue &value = *new (temp.valueStorage) GASValue;
    Binding binding;
    binding.create = FUN_009A8930;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(&context->pad14[0x4c - 0x14]);
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    reinterpret_cast<FactoryTable *>(&context->m278)->FUN_00927C90(temp.pair, hash);
    if (binding.owner)
    {
        GASObjectInterface::Data *owner = binding.owner;
        owner->unk8->release(owner, 0);
    }

    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetMember)(GASObjectInterface *, GASStringContext *, const GASString *, const GASValue *,
                                         char *);
    GASObjectInterface *object =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    (*reinterpret_cast<SetMember **>(object))[12](object, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009CB160(GASFunctionRef *, GASGlobalContext *);

// Registers the factory for the class name at +0x68 and sets the class-name
// value on the package object.
// From src/ThirdParty_Scaleform/0x0093BB40_FUN_0093BB40.cpp
// FUNCTION: 0x0093BB40
void __fastcall FUN_0093BB40(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    const GASString *name = reinterpret_cast<const GASString *>(&context->pad14[0x68 - 0x14]);
    Local temp;
    GASValue &value = *new (temp.valueStorage) GASValue;
    Binding binding;
    binding.create = FUN_009CB160;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(&context->pad14[0x68 - 0x14]);
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    reinterpret_cast<FactoryTable *>(&context->m278)->FUN_00927C90(temp.pair, hash);
    if (binding.owner)
    {
        GASObjectInterface::Data *owner = binding.owner;
        owner->unk8->release(owner, 0);
    }

    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetMember)(GASObjectInterface *, GASStringContext *, const GASString *, const GASValue *,
                                         char *);
    GASObjectInterface *object =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    (*reinterpret_cast<SetMember **>(object))[12](object, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009A5DC0(GASFunctionRef *, GASGlobalContext *);

// Registers the BitmapData factory and sets the class-name value on the package
// object.
// From src/ThirdParty_Scaleform/0x0093BC80_FUN_0093BC80.cpp
// FUNCTION: 0x0093BC80
void __fastcall FUN_0093BC80(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    const GASString *name = reinterpret_cast<const GASString *>(&context->pad14[0x88 - 0x14]);
    Local temp;
    GASValue &value = *new (temp.valueStorage) GASValue;
    Binding binding;
    binding.create = FUN_009A5DC0;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(&context->pad14[0x88 - 0x14]);
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    reinterpret_cast<FactoryTable *>(&context->m278)->FUN_00927C90(temp.pair, hash);
    if (binding.owner)
    {
        GASObjectInterface::Data *owner = binding.owner;
        owner->unk8->release(owner, 0);
    }

    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetMember)(GASObjectInterface *, GASStringContext *, const GASString *, const GASValue *,
                                         char *);
    GASObjectInterface *object =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    (*reinterpret_cast<SetMember **>(object))[12](object, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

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
// From src/ThirdParty_Scaleform/0x0093DA90_FUN_0093DA90.cpp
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

void *__stdcall FUN_00419220(unsigned);
struct FUN_009D0C90
{
    void Dispose();
    int pad[5];
};
struct Object
{
    int pad[2];
    FUN_009D0C90 a;
    FUN_009D0C90 b;
    int rest[4];
    void FUN_009D5810(float);
    void FUN_009D59B0(float);
};
struct ScaleformSettings00947160
{
    Object object;
    int tail[3];
    unsigned char flag;
};
ScaleformSettings00947160 *__fastcall FUN_00947160(ScaleformSettings00947160 *);
void __fastcall FUN_009D5830(void *);
struct Storage
{
    int *FUN_00946E50(int);
    int pad[4];
};
struct ScaleformState
{
};
void __fastcall FUN_009D0B40(ScaleformState *, void *, float *, float);
struct Param
{
    char pad[0x18];
    float value;
    unsigned flags;
    int unk20;
    unsigned bits0 : 9;
    unsigned bits1 : 1;
    unsigned bits2 : 22;
    __forceinline bool HasFlag() const
    {
        return bits1 ? true : false;
    }
};
void __fastcall FUN_009D3B10(GFxMeshSet *, void *, Object *, char *, int, int, Param *);
struct ScaleformObject
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual char *vf28(int *);
    int unk04[4];
    int unk14;
    int unk18;
    Storage storage;
    unsigned char flags;
    char pad2D[0x37];
    void FUN_00947220(ScaleformObject *);
    void FUN_00946A30();
    void FUN_009475D0();
    void FUN_0094A210(Object *);
    void FUN_0094AA90(float, Param *, float);
};
// Builds and stores a mesh set from a shape and its settings.
// From src/ThirdParty_Scaleform/0x0094AA90_FUN_0094AA90.cpp
// FUNCTION: 0x0094AA90
void ScaleformObject::FUN_0094AA90(float scale, Param *param, float margin)
{
    bool b;
    unsigned key;
    union {
        float t;
        float inv;
        volatile float tolerance;
    } work;
    if ((param->flags & 0x10) && (param->bits0 & 0x100) && (param->HasFlag() || !(flags & 1)))
    {
        b = true;
        work.t = scale * 0.8410000205039978;
        work.t *= work.t;
        key = (*(unsigned *)&work.t >> 23) & 255;
    }
    else
    {
        b = false;
        work.t = scale;
        key = (*(unsigned *)&work.t >> 24) & 127;
    }
    work.inv = 20.0 / scale;
    unk14 = key;
    float val = work.inv * 0.75 * param->value;
    void *mem = FUN_00419220(0x68);
    GFxMeshSet *mesh = mem ? ::new (mem) GFxMeshSet(work.inv, val, !b, 0) : 0;
    ScaleformSettings00947160 settings;
    FUN_00947160(&settings);
    settings.object.FUN_009D5810(val);
    struct
    {
        int buffer[0x1d];
    } raw;
    ScaleformObject &iter = *(ScaleformObject *)&raw;
    settings.flag = (flags >> 3) & 1;
    if (flags & 0x10)
        ((void(__thiscall *)(ScaleformState *, float *, float))FUN_009D0B40)((ScaleformState *)mesh, (float *)unk04,
                                                                             margin);
    iter.FUN_00947220(this);
    int n = 0;
    char *p = vf28(&n);
    while (*((unsigned char *)&iter + 0x20) != 1)
    {
        if (*((unsigned char *)&iter + 0x20) == 2)
        {
            work.tolerance = val * 0.25;
            settings.object.FUN_009D59B0(work.tolerance);
            ((void(__thiscall *)(GFxMeshSet *, Object *, char *, int, int, Param *))FUN_009D3B10)(
                mesh, &settings.object, p, n, 0, param);
            FUN_009D5830(&settings.object);
            if (*((unsigned char *)&iter + 0x20) == 1)
                break;
            if (*((unsigned char *)&iter + 0x20) == 2)
                iter.FUN_00946A30();
            else
                iter.FUN_009475D0();
        }
        else
            iter.FUN_0094A210(&settings.object);
    }
    work.tolerance = val * 0.25;
    settings.object.FUN_009D59B0(work.tolerance);
    ((void(__thiscall *)(GFxMeshSet *, Object *, char *, int, int, Param *))FUN_009D3B10)(mesh, &settings.object, p, n,
                                                                                          0, param);
    *storage.FUN_00946E50(unk14) = (int)mesh;
    settings.object.b.Dispose();
    settings.object.a.Dispose();
}
