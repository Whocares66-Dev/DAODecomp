#include <intrin.h>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#pragma intrinsic(_WriteBarrier)

struct GASGlobalContext;
struct GASStringContext;
struct GASFunctionRef;
GASFunctionRef *FUN_009CBBF0(GASFunctionRef *, GASGlobalContext *);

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

// Registers the factory for the class name at +0x80 and sets that name on the
// package object.
// FUNCTION: 0x0093BBE0
void __fastcall FUN_0093BBE0(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    const GASString *name = reinterpret_cast<const GASString *>(reinterpret_cast<char *>(context) + 0x80);
    Local temp;
    Binding binding;
    binding.create = FUN_009CBBF0;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(reinterpret_cast<char *>(context) + 0x80);
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    reinterpret_cast<FactoryTable *>(&context->m278)->FUN_00927C90(temp.pair, key->node->hash);
    if (binding.owner)
    {
        RefObject *owner = binding.owner;
        owner->ops->release(owner, 0);
    }

    temp.value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    temp.value.type = 11;
    ++reinterpret_cast<GASStringNode *>(temp.value.data0)->refs;
    __assume(package != 0);
    GASObjectInterface *object = package;
    // The verified interface leaves slot 12's arguments unspecified.
    reinterpret_cast<void(__thiscall **)(GASObjectInterface *, GASStringContext *, const GASString *, const GASValue *,
                                         char *)>(*reinterpret_cast<void ***>(object))[12](object, sc, name,
                                                                                           &temp.value, &flags);
    if (temp.value.type >= 5)
        temp.value.FUN_00983360();
}
