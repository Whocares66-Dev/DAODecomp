#include <intrin.h>
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#pragma intrinsic(_WriteBarrier)

struct GASGlobalContext;
struct GASStringContext;
struct GASFunctionRef;
GASFunctionRef *FUN_009C0A90(GASFunctionRef *, GASGlobalContext *);

struct GASStringNode {
  int unk0[3];
  int refs;
  unsigned hash;
};
struct GASString {
  GASStringNode *node;
};

struct RefObject;
struct RefOps {
  void(__thiscall *addRef)(RefObject *);
  void(__fastcall *release)(RefObject *, int);
};
struct RefObject {
  int unk0[2];
  RefOps *ops;
};

typedef GASFunctionRef *(*Factory)(GASFunctionRef *, GASGlobalContext *);
struct Binding {
  Factory create;
  RefObject *owner;
};
struct Pair {
  const GASString *key;
  const Binding *binding;
};
union Local {
  Pair pair;
  GASValue value;
};

struct GASObject : GRefCountBase<GASObject>, GASObjectInterface {};
struct FactoryTable {
  void FUN_00927C90(const Pair &, unsigned);
};
struct GASGlobalContextImpl : GASGlobalContext {
  void FUN_0093B500(GASStringContext *, GASObject *);
};

// Registers the factory for the class name at +0x7c and sets the class-name
// value on the package object.
// FUNCTION: 0x0093B500
void GASGlobalContextImpl::FUN_0093B500(GASStringContext *sc,
                                        GASObject *package) {
  const GASString *name = reinterpret_cast<const GASString *>(
      reinterpret_cast<char *>(this) + 0x7c);
  Local temp;
  Binding binding;
  binding.create = FUN_009C0A90;
  binding.owner = 0;
  temp.pair.key = reinterpret_cast<const GASString *>(
      reinterpret_cast<char *>(this) + 0x7c);
  const GASString *__restrict key = temp.pair.key;
  _WriteBarrier();
  temp.pair.binding = &binding;
  unsigned hash = key->node->hash;
  reinterpret_cast<FactoryTable *>(&m278)->FUN_00927C90(temp.pair, hash);
  if (binding.owner) {
    RefObject *owner = binding.owner;
    owner->ops->release(owner, 0);
  }

  reinterpret_cast<GASStringNode *&>(temp.value.data0) = name->node;
  char flags = 0;
  temp.value.type = 11;
  ++reinterpret_cast<GASStringNode *&>(temp.value.data0)->refs;
  typedef void(__thiscall * SetValue)(GASObjectInterface *, GASStringContext *,
                                      const GASString *, const GASValue *,
                                      char *);
  // vf12 occupies slot 12; this call site uses its full argument signature.
  GASObjectInterface *iface = reinterpret_cast<GASObjectInterface *>(
      reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
  reinterpret_cast<SetValue>((*reinterpret_cast<void ***>(iface))[12])(
      iface, sc, name, &temp.value, &flags);
  if (temp.value.type >= 5)
    temp.value.FUN_00983360();
}
