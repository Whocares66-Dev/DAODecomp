#include "GASObjectInterface.h"
class Ctx;
extern "C" {
void __fastcall FUN_009202F0(GASObjectInterface*, void*, Ctx*, const char*, GASValue*, void*) throw();
GASValue* __fastcall FUN_00982C30(GASValue*, void*, int*) throw();
void __fastcall FUN_00983360(GASValue*) throw();
typedef GASValue* (__thiscall *ValueConstructor)(GASValue*, int*);
typedef void (__thiscall *MemberSetter)(GASObjectInterface*, Ctx*, const char*, GASValue*, void*);
}
class GASObject { public: virtual ~GASObject(); int pad[3]; };
class GASFunctionObject : public GASObject, public GASObjectInterface {
public:
 virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6();
 virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
 virtual void vf11(); virtual void vf12();
 virtual bool vf13(GASEnvironment*, char*, GASValue*); virtual void vf15();
 int pad[6];
};
class GASCFunctionObject : public GASFunctionObject { public: GASCFunctionObject(int*) throw(); int* unk30; };
struct Entry { const char* name; int* function; };
extern Entry DAT_00B537B8[];
void FUN_009C2D20();
class GASDateCtorFunction : public GASCFunctionObject { public: GASDateCtorFunction(Ctx*) throw(); virtual ~GASDateCtorFunction(); };
// Initializes the Date constructor and installs its functions.
// FUNCTION: 0x009C35C0
GASDateCtorFunction::GASDateCtorFunction(Ctx* ctx) throw() : GASCFunctionObject((int*)FUN_009C2D20) {
 int i = 0;
 if (DAT_00B537B8[i].name) {
 Ctx* saved = ctx;
 do {
  int storage[4];
  GASValue* value = (GASValue*)storage;
  *(unsigned char*)&ctx = 7;
  ((MemberSetter)FUN_009202F0)(this, saved, DAT_00B537B8[i].name, ((ValueConstructor)FUN_00982C30)(value, DAT_00B537B8[i].function), &ctx);
  if (value->type >= 5) FUN_00983360(value);
  ++i;
 } while (DAT_00B537B8[i].name);
 }
}
