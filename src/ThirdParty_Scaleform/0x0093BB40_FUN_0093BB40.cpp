#include <intrin.h>
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#pragma intrinsic(_WriteBarrier)

struct GASStringContext;
struct GASFunctionRef;
GASFunctionRef *FUN_009CB160(GASFunctionRef *, GASGlobalContext *);

struct GASStringNode {
  int unk0[3];
  int refs;
  unsigned hash;
};
struct GASString {
  GASStringNode *node;
};

typedef GASFunctionRef *(*Factory)(GASFunctionRef *, GASGlobalContext *);
struct Binding {
  Factory create;
  GASObjectInterface::Data *owner;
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
// Registers the factory for the class name at +0x68 and sets the class-name
// value on the package object.
// FUNCTION: 0x0093BB40
void __fastcall FUN_0093BB40(GASGlobalContext *context, void *,
                             GASStringContext *sc, GASObject *package) {
  const GASString *name =
      reinterpret_cast<const GASString *>(&context->pad14[0x68 - 0x14]);
  Local temp;
  Binding binding;
  binding.create = FUN_009CB160;
  binding.owner = 0;
  temp.pair.key =
      reinterpret_cast<const GASString *>(&context->pad14[0x68 - 0x14]);
  const GASString *__restrict key = temp.pair.key;
  _WriteBarrier();
  temp.pair.binding = &binding;
  unsigned hash = key->node->hash;
  reinterpret_cast<FactoryTable *>(&context->m278)
      ->FUN_00927C90(temp.pair, hash);
  if (binding.owner) {
    GASObjectInterface::Data *owner = binding.owner;
    owner->unk8->release(owner, 0);
  }

  temp.value.data0 = reinterpret_cast<int>(name->node);
  char flags = 0;
  temp.value.type = 11;
  ++reinterpret_cast<GASStringNode *>(temp.value.data0)->refs;
  typedef void(__thiscall * SetMember)(GASObjectInterface *, GASStringContext *,
                                       const GASString *, const GASValue *,
                                       char *);
  GASObjectInterface *object = reinterpret_cast<GASObjectInterface *>(
      reinterpret_cast<char *>(package) + sizeof(GRefCountBase<GASObject>));
  (*reinterpret_cast<SetMember **>(object))[12](object, sc, name, &temp.value,
                                                &flags);
  if (temp.value.type >= 5)
    temp.value.FUN_00983360();
}
