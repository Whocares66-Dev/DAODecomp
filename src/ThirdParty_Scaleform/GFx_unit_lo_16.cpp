#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"
#include <intrin.h>
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "GFxMeshSet.h"         // verified class header (tools/adopt.py)

class FreeListOwner;
struct RefObj
{
    void *unk0;
    FreeListOwner *unk4;
    RefObj *unk8;
    int unkC;
    unsigned unk10;
    unsigned unk14;
    void FUN_009802B0();
};

struct Entry
{
    int value;
    RefObj *obj;
};

struct ArrayData
{
    Entry *data;
    unsigned size;
    unsigned capacity;
    Entry initial;
    __forceinline void ReserveZero(unsigned requested)
    {
        unsigned mode = capacity >> 30;
        if (mode)
        {
            if ((unsigned char)(mode >> 1) & 1)
            {
                if (requested < (capacity & 0x3fffffff))
                    return;
            }
            if (mode & 1)
                return;
        }
        static_cast<volatile unsigned &>(capacity) = capacity & 0xc0000000;
        Entry *ptr = static_cast<Entry *volatile &>(data);
        if (ptr)
            GMemory::Free(ptr);
        data = 0;
    }
    void FUN_00934CD0(unsigned);
    void FUN_00933B10(unsigned);
};

// Resizes the array, releasing removed references and copying the default entry
// into new slots.
// From src/ThirdParty_Scaleform/0x00934CD0_FUN_00934CD0.cpp
// FUNCTION: 0x00934CD0
void ArrayData::FUN_00934CD0(unsigned n)
{
    unsigned old = size;
    size = n;
    for (unsigned i = n; i < old; ++i)
    {
        RefObj *p = data[i].obj;
        if (--p->unkC == 0)
            p->FUN_009802B0();
    }

    unsigned c = capacity & 0x3fffffff;
    if (!n)
    {
        ReserveZero(n);
    }
    else if (size > c || size <= (c >> 1))
    {
        FUN_00933B10((size >> 2) + size);
    }

    for (unsigned i = old; i < n; ++i)
    {
        Entry *p = &data[i];
        if (p)
        {
            p->value = initial.value;
            p->obj = initial.obj;
            ++p->obj->unkC;
        }
    }
}

#pragma intrinsic(_WriteBarrier)

struct GASGlobalContext;
struct GASStringContext;
struct GASFunctionRef;
GASFunctionRef *FUN_009B8FB0(GASFunctionRef *, GASGlobalContext *);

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
    unsigned int valueStorage[sizeof(GASValue) / sizeof(unsigned int)];
};

struct GASObject : GRefCountBase<GASObject>, GASObjectInterface
{
};
struct FactoryTable
{
    void FUN_00927C90(const Pair &, unsigned);
};

// Registers the Array factory and sets the class-name value on the package
// object.
// From src/ThirdParty_Scaleform/0x0093AD80_FUN_0093AD80.cpp
// FUNCTION: 0x0093AD80
void __fastcall FUN_0093AD80(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    FactoryTable &factories = *reinterpret_cast<FactoryTable *>(&context->m278);
    const GASString *name = reinterpret_cast<const GASString *>(context->pad14 + (0x18 - 0x14));
    Local temp;
    Binding binding;
    binding.create = FUN_009B8FB0;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(context->pad14 + (0x18 - 0x14));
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

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetClassName)(GASObjectInterface *, GASStringContext *, const GASString *,
                                            const GASValue *, char *);
    GASObjectInterface *iface =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    SetClassName setClassName = (*reinterpret_cast<SetClassName **>(iface))[12]; // GASObjectInterface::vf12
    setClassName(iface, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009B3880(GASFunctionRef *, GASGlobalContext *);

struct FactoryLocalValue
{
    unsigned char type;
    GASStringNode *node;
    int unk8, unkC;
};
union FactoryValueLocal {
    Pair pair;
    FactoryLocalValue value;
};

// Registers the factory for the class name at +0x20 and sets that name on the
// package object.
// From src/ThirdParty_Scaleform/0x0093AE20_FUN_0093AE20.cpp
// FUNCTION: 0x0093AE20
void __fastcall FUN_0093AE20(GASGlobalContext *__restrict context, void *, GASStringContext *sc, GASObject *package)
{
    const GASString *name = reinterpret_cast<GASString *>(&context->pad14[0x20 - 0x14]);
    FactoryValueLocal temp;
    Binding binding;
    binding.create = FUN_009B3880;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<GASString *>(&context->pad14[0x20 - 0x14]);
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    reinterpret_cast<FactoryTable *>(&context->m278)->FUN_00927C90(temp.pair, hash);
    if (binding.owner)
    {
        RefObject *owner = binding.owner;
        owner->ops->release(owner, 0);
    }

    temp.value.node = name->node;
    char flags = 0;
    temp.value.type = 11;
    ++temp.value.node->refs;
    typedef void(__thiscall * SetMember)(GASObjectInterface *, GASStringContext *, const GASString *, const GASValue *,
                                         char *);
    GASObjectInterface *receiver =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    (*reinterpret_cast<SetMember **>(receiver))[12](receiver, sc, name, reinterpret_cast<GASValue *>(&temp.value),
                                                    &flags);
    if (temp.value.type >= 5)
        reinterpret_cast<GASValue *>(&temp.value)->FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009B5AB0(GASFunctionRef *, GASGlobalContext *);

// Registers the factory for the class name at +0x1c and sets that name on the
// package object.
// From src/ThirdParty_Scaleform/0x0093AEC0_FUN_0093AEC0.cpp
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

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetClassName)(GASObjectInterface *, GASStringContext *, const GASString *,
                                            const GASValue *, char *);
    GASObjectInterface *interface =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    SetClassName setClassName = (*reinterpret_cast<SetClassName **>(interface))[12]; // GASObjectInterface::vf12
    setClassName(interface, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009B9870(GASFunctionRef *, GASGlobalContext *);

// Registers the factory for the class name at +0x24 and sets that name on the
// package object.
// From src/ThirdParty_Scaleform/0x0093AF60_FUN_0093AF60.cpp
// FUNCTION: 0x0093AF60
void __fastcall FUN_0093AF60(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    FactoryTable &factories = *reinterpret_cast<FactoryTable *>(&context->m278);
    const GASString *name = reinterpret_cast<const GASString *>(context->pad14 + 0x10);
    Local temp;
    Binding binding;
    binding.create = FUN_009B9870;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(context->pad14 + 0x10);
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

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetClassName)(GASObjectInterface *, GASStringContext *, const GASString *,
                                            const GASValue *, char *);
    GASObjectInterface *interface =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    SetClassName setClassName = (*reinterpret_cast<SetClassName **>(interface))[12]; // GASObjectInterface::vf12
    setClassName(interface, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009B9CE0(GASFunctionRef *, GASGlobalContext *);

// Registers the Sound factory and sets the class-name value on the package
// object.
// From src/ThirdParty_Scaleform/0x0093B000_FUN_0093B000.cpp
// FUNCTION: 0x0093B000
void __fastcall FUN_0093B000(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    FactoryTable &factories = *reinterpret_cast<FactoryTable *>(&context->m278);
    const GASString *name = reinterpret_cast<const GASString *>(context->pad14 + 0x1c);
    Local temp;
    Binding binding;
    binding.create = FUN_009B9CE0;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(context->pad14 + 0x1c);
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

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetClassName)(GASObjectInterface *, GASStringContext *, const GASString *,
                                            const GASValue *, char *);
    GASObjectInterface *interface =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    SetClassName setClassName = (*reinterpret_cast<SetClassName **>(interface))[12]; // GASObjectInterface::vf12
    setClassName(interface, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009BABA0(GASFunctionRef *, GASGlobalContext *);

struct GlobalContextMethods : GASGlobalContext
{
    void FUN_0093B0A0(GASStringContext *, GASObject *);
};

// Registers the factory for the class name at +0x3c and sets that name on the
// package object.
// From src/ThirdParty_Scaleform/0x0093B0A0_FUN_0093B0A0.cpp
// FUNCTION: 0x0093B0A0
void GlobalContextMethods::FUN_0093B0A0(GASStringContext *sc, GASObject *package)
{
    const GASString *name = reinterpret_cast<const GASString *>(reinterpret_cast<const char *>(this) + 0x3c);
    Local temp;
    Binding binding;
    binding.create = FUN_009BABA0;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(reinterpret_cast<const char *>(this) + 0x3c);
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    reinterpret_cast<FactoryTable *>(&m278)->FUN_00927C90(temp.pair, hash);
    if (binding.owner)
    {
        RefObject *owner = binding.owner;
        owner->ops->release(owner, 0);
    }

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    GASObjectInterface *iface =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    typedef void(__thiscall * SetName)(GASObjectInterface *, GASStringContext *, const GASString *, const GASValue *,
                                       char *);
    reinterpret_cast<SetName>((*reinterpret_cast<void ***>(iface))[12])(iface, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_00972340(GASFunctionRef *, GASGlobalContext *);

// Registers the Button factory and sets the class-name value on the package
// object.
// From src/ThirdParty_Scaleform/0x0093B140_FUN_0093B140.cpp
// FUNCTION: 0x0093B140
void __fastcall FUN_0093B140(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    FactoryTable &factories = *reinterpret_cast<FactoryTable *>(&context->m278);
    const GASString *name = reinterpret_cast<const GASString *>(context->pad14 + 0x20);
    Local temp;
    Binding binding;
    binding.create = FUN_00972340;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(context->pad14 + 0x20);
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

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetClassName)(GASObjectInterface *, GASStringContext *, const GASString *,
                                            const GASValue *, char *);
    GASObjectInterface *interface =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    SetClassName setClassName = (*reinterpret_cast<SetClassName **>(interface))[12]; // GASObjectInterface::vf12
    setClassName(interface, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009BC050(GASFunctionRef *, GASGlobalContext *);

// Registers the factory for the class name at +0x84 and sets that name on the
// package object.
// From src/ThirdParty_Scaleform/0x0093B1E0_FUN_0093B1E0.cpp
// FUNCTION: 0x0093B1E0
void __fastcall FUN_0093B1E0(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    FactoryTable &factories = *reinterpret_cast<FactoryTable *>(&context->m278);
    const GASString *name = reinterpret_cast<const GASString *>(context->pad14 + 0x70);
    Local temp;
    Binding binding;
    binding.create = FUN_009BC050;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(context->pad14 + 0x70);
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

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetClassName)(GASObjectInterface *, GASStringContext *, const GASString *,
                                            const GASValue *, char *);
    GASObjectInterface *interface =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    SetClassName setClassName = (*reinterpret_cast<SetClassName **>(interface))[12]; // GASObjectInterface::vf12
    setClassName(interface, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009BD150(GASFunctionRef *, GASGlobalContext *);

// Registers the factory for the class name at +0x8c and sets that name on the
// package object.
// From src/ThirdParty_Scaleform/0x0093B280_FUN_0093B280.cpp
// FUNCTION: 0x0093B280
void __fastcall FUN_0093B280(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    FactoryTable &factories = *reinterpret_cast<FactoryTable *>(&context->m278);
    const GASString *name = reinterpret_cast<const GASString *>(context->pad14 + 0x78);
    Local temp;
    Binding binding;
    binding.create = FUN_009BD150;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(context->pad14 + 0x78);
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

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetClassName)(GASObjectInterface *, GASStringContext *, const GASString *,
                                            const GASValue *, char *);
    GASObjectInterface *interface =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    SetClassName setClassName = (*reinterpret_cast<SetClassName **>(interface))[12]; // GASObjectInterface::vf12
    setClassName(interface, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009BE0C0(GASFunctionRef *, GASGlobalContext *);

// Registers the Stage constructor callback and publishes its built-in name on
// the package object.
// From src/ThirdParty_Scaleform/0x0093B320_FUN_0093B320.cpp
// FUNCTION: 0x0093B320
void __fastcall FUN_0093B320(GASGlobalContext *self, void *, GASStringContext *sc, GASObject *package)
{
    const GASString *name = reinterpret_cast<const GASString *>(reinterpret_cast<char *>(self) + 0x58);
    Local temp;
    Binding binding;
    binding.create = FUN_009BE0C0;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(reinterpret_cast<char *>(self) + 0x58);
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    reinterpret_cast<FactoryTable *>(&self->m278)->FUN_00927C90(temp.pair, hash);
    if (binding.owner)
    {
        RefObject *owner = binding.owner;
        owner->ops->release(owner, 0);
    }

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetMember)(GASObjectInterface *, GASStringContext *, const GASString *, const GASValue *,
                                         char *);
    reinterpret_cast<SetMember>(
        (*reinterpret_cast<void ***>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>)))[12])(
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>)),
        sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009BF360(GASFunctionRef *, GASGlobalContext *);

// Registers the factory and sets the class-name value on the package object.
// From src/ThirdParty_Scaleform/0x0093B3C0_FUN_0093B3C0.cpp
// FUNCTION: 0x0093B3C0
void __fastcall FUN_0093B3C0(GASGlobalContext *self, void *, GASStringContext *sc, GASObject *package)
{
    const GASString *name = reinterpret_cast<const GASString *>(self->pad14 + (0x64 - 0x14));
    Local temp;
    Binding binding;
    binding.create = FUN_009BF360;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(self->pad14 + (0x64 - 0x14));
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    reinterpret_cast<FactoryTable *>(&self->m278)->FUN_00927C90(temp.pair, hash);
    if (binding.owner)
    {
        RefObject *owner = binding.owner;
        owner->ops->release(owner, 0);
    }

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    // Slot 12 is declared without arguments in the shared header.
    typedef void(__thiscall * SetMember)(GASObjectInterface *, GASStringContext *, const GASString *, const GASValue *,
                                         char *);
    GASObjectInterface *receiver =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    (*reinterpret_cast<SetMember **>(receiver))[12](receiver, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009A4D40(GASFunctionRef *, GASGlobalContext *);

// Registers the factory for the stored class name and sets the class-name value
// on the package object.
// From src/ThirdParty_Scaleform/0x0093B460_FUN_0093B460.cpp
// FUNCTION: 0x0093B460
void __fastcall FUN_0093B460(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    FactoryTable &factories = *reinterpret_cast<FactoryTable *>(&context->m278);
    const GASString *name = reinterpret_cast<const GASString *>(context->pad14 + 0x48);
    Local temp;
    Binding binding;
    binding.create = FUN_009A4D40;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(context->pad14 + 0x48);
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

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetClassName)(GASObjectInterface *, GASStringContext *, const GASString *,
                                            const GASValue *, char *);
    GASObjectInterface *interface =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    SetClassName setClassName = (*reinterpret_cast<SetClassName **>(interface))[12]; // GASObjectInterface::vf12
    setClassName(interface, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009C0A90(GASFunctionRef *, GASGlobalContext *);

struct GASGlobalContextImpl : GASGlobalContext
{
    void FUN_0093B500(GASStringContext *, GASObject *);
};

// Registers the factory for the class name at +0x7c and sets the class-name
// value on the package object.
// From src/ThirdParty_Scaleform/0x0093B500_FUN_0093B500.cpp
// FUNCTION: 0x0093B500
void GASGlobalContextImpl::FUN_0093B500(GASStringContext *sc, GASObject *package)
{
    const GASString *name = reinterpret_cast<const GASString *>(reinterpret_cast<char *>(this) + 0x7c);
    Local temp;
    Binding binding;
    binding.create = FUN_009C0A90;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(reinterpret_cast<char *>(this) + 0x7c);
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    reinterpret_cast<FactoryTable *>(&m278)->FUN_00927C90(temp.pair, hash);
    if (binding.owner)
    {
        RefObject *owner = binding.owner;
        owner->ops->release(owner, 0);
    }

    GASValue &value = *new (temp.valueStorage) GASValue;
    reinterpret_cast<GASStringNode *&>(value.data0) = name->node;
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *&>(value.data0)->refs;
    typedef void(__thiscall * SetValue)(GASObjectInterface *, GASStringContext *, const GASString *, const GASValue *,
                                        char *);
    // vf12 occupies slot 12; this call site uses its full argument signature.
    GASObjectInterface *iface =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    reinterpret_cast<SetValue>((*reinterpret_cast<void ***>(iface))[12])(iface, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_00929F30(GASFunctionRef *, GASGlobalContext *);

// Registers the TextField factory and sets the class-name value on the package
// object.
// From src/ThirdParty_Scaleform/0x0093B5A0_FUN_0093B5A0.cpp
// FUNCTION: 0x0093B5A0
void __fastcall FUN_0093B5A0(GASGlobalContext *__restrict context, void *, GASStringContext *sc, GASObject *package)
{
    const GASString *name = reinterpret_cast<GASString *>(&context->pad14[0x38 - 0x14]);
    FactoryValueLocal temp;
    Binding binding;
    binding.create = FUN_00929F30;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<GASString *>(&context->pad14[0x38 - 0x14]);
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    reinterpret_cast<FactoryTable *>(&context->m278)->FUN_00927C90(temp.pair, hash);
    if (binding.owner)
    {
        RefObject *owner = binding.owner;
        owner->ops->release(owner, 0);
    }

    temp.value.node = name->node;
    char flags = 0;
    temp.value.type = 11;
    ++temp.value.node->refs;
    typedef void(__thiscall * SetMember)(GASObjectInterface *, GASStringContext *, const GASString *, const GASValue *,
                                         char *);
    GASObjectInterface *receiver =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    (*reinterpret_cast<SetMember **>(receiver))[12](receiver, sc, name, reinterpret_cast<GASValue *>(&temp.value),
                                                    &flags);
    if (temp.value.type >= 5)
        reinterpret_cast<GASValue *>(&temp.value)->FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009A3FA0(GASFunctionRef *, GASGlobalContext *);

// Registers the factory for the class name at +0x90 and sets that name on the
// package object.
// From src/ThirdParty_Scaleform/0x0093B640_FUN_0093B640.cpp
// FUNCTION: 0x0093B640
void __fastcall FUN_0093B640(GASGlobalContext *__restrict context, void *, GASStringContext *sc, GASObject *package)
{
    const GASString *name = reinterpret_cast<GASString *>(&context->pad14[0x90 - 0x14]);
    FactoryValueLocal temp;
    Binding binding;
    binding.create = FUN_009A3FA0;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<GASString *>(&context->pad14[0x90 - 0x14]);
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    reinterpret_cast<FactoryTable *>(&context->m278)->FUN_00927C90(temp.pair, hash);
    if (binding.owner)
    {
        RefObject *owner = binding.owner;
        owner->ops->release(owner, 0);
    }

    temp.value.node = name->node;
    char flags = 0;
    temp.value.type = 11;
    ++temp.value.node->refs;
    typedef void(__thiscall * SetMember)(GASObjectInterface *, GASStringContext *, const GASString *, const GASValue *,
                                         char *);
    GASObjectInterface *receiver =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    (*reinterpret_cast<SetMember **>(receiver))[12](receiver, sc, name, reinterpret_cast<GASValue *>(&temp.value),
                                                    &flags);
    if (temp.value.type >= 5)
        reinterpret_cast<GASValue *>(&temp.value)->FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009C36A0(GASFunctionRef *, GASGlobalContext *);

// Registers the factory for the class name at +0x60 and sets that name on the
// package object.
// From src/ThirdParty_Scaleform/0x0093B6E0_FUN_0093B6E0.cpp
// FUNCTION: 0x0093B6E0
void __fastcall FUN_0093B6E0(GASGlobalContext *self, void *, GASStringContext *sc, GASObject *package)
{
    const GASString *name = reinterpret_cast<const GASString *>(reinterpret_cast<char *>(self) + 0x60);
    Local temp;
    Binding binding;
    binding.create = FUN_009C36A0;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(reinterpret_cast<char *>(self) + 0x60);
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    reinterpret_cast<FactoryTable *>(&self->m278)->FUN_00927C90(temp.pair, hash);
    if (binding.owner)
    {
        RefObject *owner = binding.owner;
        owner->ops->release(owner, 0);
    }

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetMember)(GASObjectInterface *, GASStringContext *, const GASString *, const GASValue *,
                                         char *);
    reinterpret_cast<SetMember>(
        (*reinterpret_cast<void ***>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>)))[12])(
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>)),
        sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009C49B0(GASFunctionRef *, GASGlobalContext *);

// Registers the factory for the class name at +0x40 and sets that name on the
// package object.
// From src/ThirdParty_Scaleform/0x0093B780_FUN_0093B780.cpp
// FUNCTION: 0x0093B780
void __fastcall FUN_0093B780(GASGlobalContext *self, void *, GASStringContext *sc, GASObject *package)
{
    const GASString *name = reinterpret_cast<const GASString *>(reinterpret_cast<char *>(self) + 0x40);
    Local temp;
    Binding binding;
    binding.create = FUN_009C49B0;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(reinterpret_cast<char *>(self) + 0x40);
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    reinterpret_cast<FactoryTable *>(&self->m278)->FUN_00927C90(temp.pair, hash);
    if (binding.owner)
    {
        RefObject *owner = binding.owner;
        owner->ops->release(owner, 0);
    }

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetMember)(GASObjectInterface *, GASStringContext *, const GASString *, const GASValue *,
                                         char *);
    reinterpret_cast<SetMember>(
        (*reinterpret_cast<void ***>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>)))[12])(
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>)),
        sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009C6570(GASFunctionRef *, GASGlobalContext *);

void __fastcall FUN_00927C90(M278 *, unsigned, const Pair &, unsigned);
// Registers the Matrix factory and sets the class-name value on the package
// object.
// From src/ThirdParty_Scaleform/0x0093B820_FUN_0093B820.cpp
// FUNCTION: 0x0093B820
void __fastcall FUN_0093B820(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    const GASString *name = reinterpret_cast<const GASString *>(reinterpret_cast<const char *>(context) + 0x44);
    Local temp;
    Binding binding;
    binding.create = FUN_009C6570;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(reinterpret_cast<const char *>(context) + 0x44);
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    FUN_00927C90(&context->m278, hash, temp.pair, hash);
    if (binding.owner)
    {
        RefObject *owner = binding.owner;
        owner->ops->release(owner, 0);
    }

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetName)(GASObjectInterface *, GASStringContext *, const GASString *, const GASValue *,
                                       char *);
    __assume(package != 0);
    GASObjectInterface *interface = package;
    (*reinterpret_cast<SetName **>(interface))[12](interface, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009C7C90(GASFunctionRef *, GASGlobalContext *);

// Registers the factory for the class name at +0x48 and sets that name on the
// package object.
// From src/ThirdParty_Scaleform/0x0093B8C0_FUN_0093B8C0.cpp
// FUNCTION: 0x0093B8C0
void __fastcall FUN_0093B8C0(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    const GASString *name = reinterpret_cast<const GASString *>(&context->pad14[0x48 - 0x14]);
    Local temp;
    Binding binding;
    binding.create = FUN_009C7C90;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(&context->pad14[0x48 - 0x14]);
    const GASString *__restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    reinterpret_cast<FactoryTable *>(&context->m278)->FUN_00927C90(temp.pair, hash);
    if (binding.owner)
    {
        RefObject *owner = binding.owner;
        owner->ops->release(owner, 0);
    }

    GASValue &value = *new (temp.valueStorage) GASValue;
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

GASFunctionRef *FUN_009C95B0(GASFunctionRef *, GASGlobalContext *);

// Registers the ColorTransform factory and sets its class name on the package
// object.
// From src/ThirdParty_Scaleform/0x0093BA00_FUN_0093BA00.cpp
// FUNCTION: 0x0093BA00
void __fastcall FUN_0093BA00(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    FactoryTable &factories = *reinterpret_cast<FactoryTable *>(&context->m278);
    const GASString *name = reinterpret_cast<const GASString *>(context->pad14 + 0x3c);
    Local temp;
    Binding binding;
    binding.create = FUN_009C95B0;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(context->pad14 + 0x3c);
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

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetClassName)(GASObjectInterface *, GASStringContext *, const GASString *,
                                            const GASValue *, char *);
    GASObjectInterface *interface =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    SetClassName setClassName = (*reinterpret_cast<SetClassName **>(interface))[12]; // GASObjectInterface::vf12
    setClassName(interface, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009CA9B0(GASFunctionRef *, GASGlobalContext *);

// Registers the factory for the class name at +0x54 and sets the class-name
// value on the package object.
// From src/ThirdParty_Scaleform/0x0093BAA0_FUN_0093BAA0.cpp
// FUNCTION: 0x0093BAA0
void __fastcall FUN_0093BAA0(GASGlobalContext *context, void *, GASStringContext *sc, GASObject *package)
{
    FactoryTable &factories = *reinterpret_cast<FactoryTable *>(&context->m278);
    const GASString *name = reinterpret_cast<const GASString *>(context->pad14 + 0x40);
    Local temp;
    Binding binding;
    binding.create = FUN_009CA9B0;
    binding.owner = 0;
    temp.pair.key = reinterpret_cast<const GASString *>(context->pad14 + 0x40);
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

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    typedef void(__thiscall * SetClassName)(GASObjectInterface *, GASStringContext *, const GASString *,
                                            const GASValue *, char *);
    GASObjectInterface *interface =
        reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
    SetClassName setClassName = (*reinterpret_cast<SetClassName **>(interface))[12]; // GASObjectInterface::vf12
    setClassName(interface, sc, name, &value, &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

#pragma intrinsic(_WriteBarrier)

GASFunctionRef *FUN_009CBBF0(GASFunctionRef *, GASGlobalContext *);

// Registers the factory for the class name at +0x80 and sets that name on the
// package object.
// From src/ThirdParty_Scaleform/0x0093BBE0_FUN_0093BBE0.cpp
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

    GASValue &value = *new (temp.valueStorage) GASValue;
    value.data0 = reinterpret_cast<int>(name->node);
    char flags = 0;
    value.type = 11;
    ++reinterpret_cast<GASStringNode *>(value.data0)->refs;
    __assume(package != 0);
    GASObjectInterface *object = package;
    // The verified interface leaves slot 12's arguments unspecified.
    reinterpret_cast<void(__thiscall **)(GASObjectInterface *, GASStringContext *, const GASString *, const GASValue *,
                                         char *)>(*reinterpret_cast<void ***>(object))[12](object, sc, name, &value,
                                                                                           &flags);
    if (value.type >= 5)
        value.FUN_00983360();
}

struct ScaleformSettings00947160
{
    int data[0x13];
    unsigned char flag;
};
struct ScaleformValue
{
    void FUN_009D5810(float);
};
struct FUN_009D0C90
{
    void Dispose();
};
struct PointArray
{
};
struct Object
{
};
struct Source
{
};
struct ScaleformState
{
    char pad[0x168];
    Source source;
    int unk16c;
    void FUN_009D43F0();
    void FUN_009D4D50();
    float *FUN_009D4EB0(float *, const float *);
};
void __fastcall FUN_009D3710(GFxMeshSet *, void *, Source *);
struct Obj
{
    char pad[4];
    float bounds[4];
    char pad14[0x18];
    unsigned char flags;
    void FUN_009489C0(GFxMeshSet *, PointArray *, int *, ScaleformState *);
    void FUN_0094A480(GFxMeshSet *, float, int *, ScaleformState *, float);
};
struct ScaleformObject
{
    int pad[8];
    unsigned char state;
    void FUN_00947220(Obj *);
    void FUN_00946A30();
    void FUN_009475D0();
    void FUN_0094A210(Object *);
};
ScaleformSettings00947160 *__fastcall FUN_00947160(ScaleformSettings00947160 *);
void __fastcall FUN_009D0B40(ScaleformState *, void *, float *, float);
void __fastcall FUN_009D5830(void *);
// Builds and processes the object's mesh using the supplied state.
// From src/ThirdParty_Scaleform/0x0094A480_FUN_0094A480.cpp
// FUNCTION: 0x0094A480
void Obj::FUN_0094A480(GFxMeshSet *mesh, float value, int *param, ScaleformState *state, float margin)
{
    struct Locals
    {
        ScaleformSettings00947160 settings;
        float bounds[4];
        ScaleformObject iter;
        int rest[0x14];
    } v;
    FUN_00947160(&v.settings);
    ((ScaleformValue *)&v.settings)->FUN_009D5810(value);
    v.settings.flag = (flags >> 3) & 1;
    if (flags & 0x10)
        ((void(__thiscall *)(GFxMeshSet *, float *, float))FUN_009D0B40)(mesh, bounds, margin);
    if (state)
    {
        state->FUN_009D43F0();
        if (flags & 0x10)
            ((void(__thiscall *)(GFxMeshSet *, float *, float))FUN_009D0B40)(
                mesh, state->FUN_009D4EB0(v.bounds, bounds), margin);
    }
    v.iter.FUN_00947220(this);
    while (v.iter.state != 1)
    {
        if (v.iter.state == 2)
        {
            FUN_009489C0(mesh, (PointArray *)&v.settings, param, state);
            FUN_009D5830(&v.settings);
            if (v.iter.state == 1)
                break;
            if (v.iter.state == 2)
                v.iter.FUN_00946A30();
            else
                v.iter.FUN_009475D0();
        }
        else
            v.iter.FUN_0094A210((Object *)&v.settings);
    }
    FUN_009489C0(mesh, (PointArray *)&v.settings, param, state);
    if (state && state->unk16c)
    {
        state->FUN_009D4D50();
        ((void(__thiscall *)(GFxMeshSet *, Source *))FUN_009D3710)(mesh, &state->source);
    }
    ((FUN_009D0C90 *)((char *)&v.settings + 0x1c))->Dispose();
    ((FUN_009D0C90 *)((char *)&v.settings + 8))->Dispose();
}
