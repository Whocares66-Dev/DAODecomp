#include <intrin.h>
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#pragma intrinsic(_WriteBarrier)

struct GASGlobalContext;
struct GASStringContext;
struct GASFunctionRef;
GASFunctionRef *FUN_009B5AB0(GASFunctionRef *, GASGlobalContext *);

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

struct RefObject;
struct RefOps
{
    void(__thiscall *addRef)(RefObject *);
    void(__fastcall *release)(RefObject *, int);
};
struct RefObject
{
    int unk0[2];
    RefOps *ops;
};

typedef GASFunctionRef *(*Factory)(GASFunctionRef *, GASGlobalContext *);
struct Binding
{
    Factory create;
    RefObject *owner;
};
struct Pair
{
    const GASString *key;
    const Binding *binding;
};
union Local {
    Pair pair;
    GASValue value;
};

struct GASObject : GRefCountBase<GASObject>, GASObjectInterface
{
};
struct FactoryTable
{
    void FUN_00927C90(const Pair &, unsigned);
};

// Registers the factory for the class name at +0x1c and sets that name on the
// package object.
// FUNCTION: 0x0093AEC0
void __fastcall FUN_0093AEC0(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    FactoryTable &factories = *reinterpret_cast<FactoryTable *>(&context->m278);
    const GASString *name = reinterpret_cast<const GASString *>(context->pad14 + (0x1c - 0x14));
    Local temp;
    Binding binding;
    binding.create = FUN_009B5AB0;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(context->pad14 + (0x1c - 0x14));
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    factories.FUN_00927C90(temp.pair, hash);
    if (binding.owner)
    {
        RefObject *owner = binding.owner;
        owner->ops->release(owner, 0);
    }

    temp.value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    temp.value.type = 11;
    ++reinterpret_cast<GASStringNode *>(temp.value.data0)->refs;
    typedef void(__thiscall * SetClassName)(GASObjectInterface *, GASStringContext *, const GASString *,
                                            const GASValue *, char *);
    GASObjectInterface *interface =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    SetClassName setClassName = (*reinterpret_cast<SetClassName **>(interface))[12]; // GASObjectInterface::vf12
    setClassName(interface, sc, name, &temp.value, &flags);
    if (temp.value.type >= 5)
        temp.value.FUN_00983360();
}
