#include <string.h>
struct RefObj { char pad[12]; int refs; void FUN_009802B0(); };
struct Value { unsigned char type; int data; int extra1, extra2;  void FUN_00983360(); };
struct Entry { const char* name; int value; };
extern Entry DAT_00B518A0[];
struct Manager { int pad[0x22c/4]; unsigned* table; };
struct Context { int pad[4]; Manager manager; };
struct Environment { Context* context; };
struct Table { RefObj* FUN_00980310(const char*, int, unsigned); };
__forceinline RefObj* Find(Manager* manager, const char* name) { return ((Table*)&manager->table)->FUN_00980310(name, strlen(name), 0); }
void FUN_009B8740();
class GASObjectInterface { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void vfunction13(Environment*, RefObj**, Value*, unsigned char*); };
class GASObject { public: virtual ~GASObject() throw(); int pad[3]; };
class GASFunctionObject : public GASObject, public GASObjectInterface { public: ~GASFunctionObject() throw(); int pad[7]; };
class GASCFunctionObject : public GASFunctionObject { public: ~GASCFunctionObject() throw(); GASCFunctionObject(int*); };
class GASArrayCtorFunction : public GASCFunctionObject { public: GASArrayCtorFunction(Environment*) throw(); virtual ~GASArrayCtorFunction() throw(); virtual void vfunction13(Environment*, RefObj**, Value*, unsigned char*); };
// Initializes array constructor properties from the static table.
// FUNCTION: 0x009B8E70
GASArrayCtorFunction::GASArrayCtorFunction(Environment* env) throw() : GASCFunctionObject((int*)FUN_009B8740) {
 unsigned i = 0;
 if (DAT_00B518A0[i].name) {
 Environment* context = env;
 do {
  unsigned char flags = 3;
  Value value; value.data = DAT_00B518A0[i].value; value.type = 4;
  const char* name = DAT_00B518A0[i].name;
  RefObj* ref = Find(&context->context->manager, name);
  ++ref->refs;
  ((GASObjectInterface*)this)->vfunction13(context, &ref, &value, &flags);
  RefObj* released = ref; --released->refs; int* count = &released->refs; if (*count == 0) released->FUN_009802B0();
  if (value.type >= 5) value.FUN_00983360();
  ++i;
 } while (DAT_00B518A0[i].name);
 }
}









