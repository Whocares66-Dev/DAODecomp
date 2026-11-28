#include <string.h>
#include <intrin.h>
struct Q;
struct Dispatch
{
    void(__fastcall *acquire)(void *);
    void(__fastcall *release)(void *, int);
};
struct Q
{
    int unk0, unk4;
    Dispatch *table;
};
struct RefHolder
{
    int unk0;
    Q *obj;
    Q **FUN_00980F50(Q **);
};
struct ScaleformOwner
{
    Q *FUN_0097B360(Q *);
};
struct Value
{
    Q *FUN_00983120(void *);
};
struct GMatrix2D
{
    float v0, v1, v2, v3, v4, v5;
};
struct Outer
{
    GMatrix2D *FUN_009C4CB0(GMatrix2D *, void *);
};
struct Data
{
    int words[8];
};
float FUN_00920110(float);
namespace Renderer
{
struct ScaleformRenderer
{
    void FUN_0096EB80(const float *);
    void FUN_0096EBB0(const Data &);
};
} // namespace Renderer
struct GASObject
{
    bool vfunction5(void *, void *, Value *, void *);
};
struct GASTransformObject : GASObject
{
    char pad0[0x20];
    RefHolder holder;
    ScaleformOwner *owner;
    bool FUN_009C3950(void *, const char ***, Value *, void *);
};
struct TypeTable
{
    int(__thiscall *f0)(void *);
    int(__thiscall *f1)(void *);
    int(__thiscall *type)(void *);
};
struct Obj
{
    void **vtable;
    int unk4;
    Dispatch *table;
    int unkC;
    TypeTable *type;
    int pad[7];
    Data data;
};
static __forceinline void Acquire(Q *p)
{
    p->table->acquire(p);
}
static __forceinline void Release(Q *p)
{
    p->table->release(p, 0);
}
// Sets the color transform or matrix, or forwards the property to GASObject.
// FUNCTION: 0x009C3950
bool GASTransformObject::FUN_009C3950(void *ctx, const char ***name, Value *value, void *arg4)
{
    const char *s = **name;
    if (!strcmp(s, "pixelBounds"))
        return true;
    if (!strcmp(s, "colorTransform"))
    {
        Q *out;
        holder.FUN_00980F50(&out);
        Q *p = out;
        _ReadWriteBarrier();
        if (p)
        {
            Acquire(p);
            Release(p);
            Q *target = owner->FUN_0097B360(p);
            if (target)
            {
                target->table->acquire(target);
                Obj *obj = (Obj *)value->FUN_00983120(ctx);
                if (obj)
                {
                    obj->table->acquire(obj);
                    if (obj->type->type(&obj->type) == 0x12)
                    {
                        ((Renderer::ScaleformRenderer *)target)->FUN_0096EBB0(obj->data);
                        ((void(__thiscall *)(Q *, int))((void **)target->unk0)[6])(target, 0);
                    }
                    obj->table->release(obj, 0);
                }
                target->table->release(target, 0);
            }
            Release(p);
        }
        return true;
    }
    if (!strcmp(s, "matrix"))
    {
        Q *out;
        holder.FUN_00980F50(&out);
        Q *p = out;
        _ReadWriteBarrier();
        if (p)
            do
            {
                Acquire(p);
                Release(p);
                Q *target = owner->FUN_0097B360(p);
                if (!target)
                {
                    Release(p);
                    break;
                }
                {
                    target->table->acquire(target);
                    Obj *obj = (Obj *)value->FUN_00983120(ctx);
                    if (obj)
                    {
                        obj->table->acquire(obj);
                        if (obj->type->type(&obj->type) == 15)
                        {
                            GMatrix2D m;
                            ((Outer *)obj)->FUN_009C4CB0(&m, ctx);
                            m.v2 = FUN_00920110(m.v2);
                            m.v5 = FUN_00920110(m.v5);
                            ((Renderer::ScaleformRenderer *)target)->FUN_0096EB80(&m.v0);
                        }
                        _ReadWriteBarrier();
                        obj->table->release(obj, 0);
                    }
                    target->table->release(target, 0);
                    _ReadWriteBarrier();
                }
                Release(p);
            } while (false);
        return true;
    }
    return GASObject::vfunction5(ctx, name, value, arg4);
}
