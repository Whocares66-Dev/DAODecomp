#include <intrin.h>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#pragma intrinsic(_WriteBarrier)

struct GASGlobalContext;
struct GASStringContext;
struct GASFunctionRef;
GASFunctionRef *FUN_009BE0C0(GASFunctionRef *, GASGlobalContext *);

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

// Registers the Stage constructor callback and publishes its built-in name on
// the package object.
// FUNCTION: 0x0093B320
void __fastcall FUN_0093B320(GASGlobalContext *self, void *,
                             GASStringContext *sc, GASObject *package) {
  const GASString *name = reinterpret_cast<const GASString *>(
      reinterpret_cast<char *>(self) + 0x58);
  Local temp;
  Binding binding;
  binding.create = FUN_009BE0C0;
  binding.owner = 0;
  temp.pair.key = reinterpret_cast<const GASString *>(
      reinterpret_cast<char *>(self) + 0x58);
  const GASString *__restrict key = temp.pair.key;
  _WriteBarrier();
  temp.pair.binding = &binding;
  unsigned hash = key->node->hash;
  reinterpret_cast<FactoryTable *>(&self->m278)->FUN_00927C90(temp.pair, hash);
  if (binding.owner) {
    RefObject *owner = binding.owner;
    owner->ops->release(owner, 0);
  }

  temp.value.data0 = reinterpret_cast<int>(name->node);
  char flags = 0;
  temp.value.type = 11;
  ++reinterpret_cast<GASStringNode *>(temp.value.data0)->refs;
  typedef void(__thiscall * SetMember)(GASObjectInterface *, GASStringContext *,
                                       const GASString *, const GASValue *,
                                       char *);
  reinterpret_cast<SetMember>(
      (*reinterpret_cast<void ***>(reinterpret_cast<char *>(package) +
                                   sizeof(GRefCountBase<GASObject>)))[12])(
      reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(package) +
                                             sizeof(GRefCountBase<GASObject>)),
      sc, name, &temp.value, &flags);
  if (temp.value.type >= 5)
    temp.value.FUN_00983360();
}
