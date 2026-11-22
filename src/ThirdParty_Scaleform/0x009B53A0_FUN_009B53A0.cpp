#include "GASObjectInterface.h"
class Ctx;
struct FunctionValue : GASValue {
 FunctionValue(int*) throw();
 ~FunctionValue() throw() { if (type >= 5) FUN_00983360(); }
};
struct ObjectCalls { bool FUN_009202F0(Ctx*, const char*, const GASValue&, int*); };
class GASObject { public: virtual ~GASObject() throw(); virtual void vf00(); int pad[3]; };
class GASFunctionObject : public GASObject, public GASObjectInterface { public: GASFunctionObject(int); virtual ~GASFunctionObject() throw(); int pad[6]; virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual bool vf13(GASEnvironment*, char*, GASValue*); virtual void vf15(); };
class GASCFunctionObject : public GASFunctionObject { public: GASCFunctionObject(int*) throw(); int* field_30; virtual ~GASCFunctionObject() throw(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void* GetCurrentScene(); virtual void vf00(); };
class GASStringCtorFunction : public GASCFunctionObject { public: GASStringCtorFunction(Ctx*) throw(); virtual ~GASStringCtorFunction() throw(); };
extern int FUN_009B4AB0;
struct Entry { const char* name; int* function; };
extern Entry DAT_00B5116C[];
// Registers string functions on the constructor object.
// FUNCTION: 0x009B53A0
GASStringCtorFunction::GASStringCtorFunction(Ctx* ctx) throw() : GASCFunctionObject(&FUN_009B4AB0) {
 int i = 0;
 if (DAT_00B5116C[i].name) {
 Ctx* saved = ctx;
 do {
  *(unsigned char*)&ctx = 7;
  reinterpret_cast<ObjectCalls*>(static_cast<GASObjectInterface*>(this))->FUN_009202F0(saved, DAT_00B5116C[i].name, FunctionValue(DAT_00B5116C[i].function), (int*)&ctx);
 } while (DAT_00B5116C[++i].name);
 }
}
