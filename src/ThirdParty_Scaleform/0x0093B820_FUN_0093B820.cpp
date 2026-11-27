#include <intrin.h>
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#pragma intrinsic(_WriteBarrier)

struct GASGlobalContext;
struct GASStringContext;
struct GASFunctionRef;
GASFunctionRef *FUN_009C6570(GASFunctionRef *, GASGlobalContext *);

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
void __fastcall FUN_00927C90(M278 *, unsigned, const Pair &, unsigned);
// Registers the Matrix factory and sets the class-name value on the package
// object.
// FUNCTION: 0x0093B820
void __fastcall FUN_0093B820(GASGlobalContext *context, void *,
                             GASStringContext *sc, GASObject *package) {
  const GASString *name = reinterpret_cast<const GASString *>(
      reinterpret_cast<const char *>(context) + 0x44);
  Local temp;
  Binding binding;
  binding.create = FUN_009C6570;
  binding.owner = 0;
  temp.pair.key = reinterpret_cast<const GASString *>(
      reinterpret_cast<const char *>(context) + 0x44);
  const GASString *__restrict key = temp.pair.key;
  _WriteBarrier();
  temp.pair.binding = &binding;
  unsigned hash = key->node->hash;
  FUN_00927C90(&context->m278, hash, temp.pair, hash);
  if (binding.owner) {
    RefObject *owner = binding.owner;
    owner->ops->release(owner, 0);
  }

  temp.value.data0 = reinterpret_cast<int>(name->node);
  char flags = 0;
  temp.value.type = 11;
  ++reinterpret_cast<GASStringNode *>(temp.value.data0)->refs;
  typedef void(__thiscall * SetName)(GASObjectInterface *, GASStringContext *,
                                     const GASString *, const GASValue *,
                                     char *);
  __assume(package != 0);
  GASObjectInterface *interface = package;
  (*reinterpret_cast<SetName **>(interface))[12](interface, sc, name,
                                                 &temp.value, &flags);
  if (temp.value.type >= 5)
    temp.value.FUN_00983360();
}
