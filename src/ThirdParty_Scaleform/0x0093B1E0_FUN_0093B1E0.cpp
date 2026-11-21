#include <intrin.h>
#pragma intrinsic(_WriteBarrier)

struct GASGlobalContext;
struct GASStringContext;
struct GASFunctionRef;
GASFunctionRef* FUN_009BC050(GASFunctionRef*, GASGlobalContext*);

struct GASStringNode {
    int unk0[3];
    int refs;
    unsigned hash;
};
struct GASString { GASStringNode* node; };

struct RefObject;
struct RefOps {
    void (__thiscall *addRef)(RefObject*);
    void (__fastcall *release)(RefObject*, int);
};
struct RefObject { int unk0[2]; RefOps* ops; };

typedef GASFunctionRef* (*Factory)(GASFunctionRef*, GASGlobalContext*);
struct Binding { Factory create; RefObject* owner; };
struct Pair { const GASString* key; const Binding* binding; };
struct Value {
    unsigned char type;
    GASStringNode* node;
    int unk8, unkC;
    void FUN_00983360();
};
union Local { Pair pair; Value value; };

struct GASObjectInterface {
    virtual ~GASObjectInterface() throw();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30(GASStringContext*, const GASString*, const Value*, char*);
};
template<class T> struct GRefCountBase {
    virtual ~GRefCountBase() throw();
    int unk4;
    RefOps* ops;
    int unkC;
};
struct GASObject : GRefCountBase<GASObject>, GASObjectInterface {};
struct FactoryTable { void FUN_00927C90(const Pair&, unsigned); };
struct GASGlobalContext {
    char pad0[0x84];
    GASString movieClipLoader;
    char pad88[0x1f0];
    FactoryTable factories;
    void FUN_0093B1E0(GASStringContext*, GASObject*);
};

// Registers the factory for the class name at +0x84 and sets that name on the package object.
// FUNCTION: 0x0093B1E0
void GASGlobalContext::FUN_0093B1E0(GASStringContext* sc, GASObject* package) {
    const GASString* name = &movieClipLoader;
    Local temp;
    Binding binding;
    binding.create = FUN_009BC050;
    binding.owner = 0;
    temp.pair.key = &movieClipLoader;
    const GASString* __restrict key = temp.pair.key;
    _WriteBarrier();
    temp.pair.binding = &binding;
    unsigned hash = key->node->hash;
    factories.FUN_00927C90(temp.pair, hash);
    if (binding.owner) {
        RefObject* owner = binding.owner;
        owner->ops->release(owner, 0);
    }

    temp.value.node = name->node;
    char flags = 0;
    temp.value.type = 11;
    ++temp.value.node->refs;
    package->vf30(sc, name, &temp.value, &flags);
    if (temp.value.type >= 5)
        temp.value.FUN_00983360();
}

