#include "GASEnvironment.h" // verified class header (tools/adopt.py)
void *__stdcall FUN_00419220(unsigned int);
double __fastcall FUN_00983A20(const Value *, void *, int);
struct ArrayElementValue : Value {
  ArrayElementValue() { type = 0; }
  void *operator new(unsigned int size) { return FUN_00419220(size); }
};

struct GASStringNode {
  const char *text;
  void *manager;
  GASStringNode *lower;
};
struct GASString {
  GASStringNode *node;
};
struct GASContext {
  char pad0[0x238];
  GASString length;
};
void __fastcall FUN_009808A0(int *);
void __fastcall FUN_00983480(Value *, void *, const Value *);
int FUN_009B5DE0(char ***);

struct Object {
  void FUN_009B67F0(int);
};

struct GASObject {
  char pad0[0x24];
  Value **elements;
  int count;
  bool vfunction5(GASEnvironment *, const GASString &, const Value &, void *);
};

struct GASArrayObject : GASObject {
  bool FUN_009B6C50(GASEnvironment *, const GASString &, const Value &, void *);
};

__forceinline bool assignArrayProperty(GASEnvironment *env,
                                       const GASString &name,
                                       const Value &value,
                                       GASArrayObject *array, void *flags) {
  const GASString &length = (*reinterpret_cast<GASContext *const *>(
                                 reinterpret_cast<const char *>(env) + 0x78))
                                ->length;
  bool equal;
  if (*reinterpret_cast<const unsigned char *>(
          reinterpret_cast<const char *>(env) + 0x7c) > 6) {
    equal = length.node == name.node;
  } else {
    if (!name.node->lower)
      FUN_009808A0((int *)name.node);
    equal = length.node->lower == name.node->lower;
  }

  if (equal) {
    int n = (int)reinterpret_cast<double(__thiscall *)(const Value *, int)>(
        &FUN_00983A20)(&value, 0);
    ((Object *)((char *)array - 0x10))->FUN_009B67F0(n < 0 ? 0 : n);
    return array->GASObject::vfunction5(env, name, value, flags);
  }

  int index = FUN_009B5DE0((char ***)&name);
  if (index >= 0) {
    if (index >= array->count)
      ((Object *)((char *)array - 0x10))->FUN_009B67F0(index + 1);
    if (!array->elements[index]) {
      Value *p = new ArrayElementValue;
      array->elements[index] = p;
    }
    // The copy consumes ecx and one stack argument. Its fastcall stand-in
    // ignores edx.
    typedef void(__thiscall * CopyValueFn)(Value *, const Value *);
    reinterpret_cast<CopyValueFn>(&FUN_00983480)(array->elements[index],
                                                 &value);
    return true;
  }
  return array->GASObject::vfunction5(env, name, value, flags);
}

// Assigns the array length or an indexed element and forwards other property
// writes.
// FUNCTION: 0x009B6C50
bool GASArrayObject::FUN_009B6C50(GASEnvironment *env, const GASString &name,
                                  const Value &value, void *flags) {
  return assignArrayProperty(env, name, value, this, flags);
}
