#include <new>
#include "GASObjectInterface.h"
struct Ctx;
struct Value { unsigned char type; int pad[3]; Value(int*); ~Value() { if (type >= 5) FUN_00983360(); } void FUN_00983360(); };
struct Obj { bool FUN_009202F0(Ctx*, const char*, const Value&, void*); };
class GASObject { public: virtual ~GASObject() throw(); virtual void vf00(); int pad0[3]; };
class GASFunctionObject : public GASObject, public GASObjectInterface {
public:
    GASFunctionObject(int); virtual ~GASFunctionObject() throw();
    virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6();
    virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void vf11(); virtual void vf12();
    virtual bool vf13(GASEnvironment*, char*, GASValue*); virtual void vf15();
    int pad10[6];
};
class GASCFunctionObject : public GASFunctionObject { public: GASCFunctionObject(int*) throw(); virtual ~GASCFunctionObject() throw(); int* field30; };
class GASSelectionCtorFunction : public GASCFunctionObject { public: GASSelectionCtorFunction(Ctx*) throw(); virtual ~GASSelectionCtorFunction() throw(); };
void FUN_009BE430();
void FUN_009A4920(Ctx*, GASObjectInterface*);
struct Entry { const char* name; int* fn; };
extern Entry DAT_00B52C70[];

// FUNCTION: 0x009BE450
GASSelectionCtorFunction::GASSelectionCtorFunction(Ctx* ctx) throw() : GASCFunctionObject((int*)FUN_009BE430) {
    Ctx* __restrict saved = ctx;
    GASObjectInterface* __restrict obj = this;
    FUN_009A4920(ctx, obj);
    for (int i = 0; DAT_00B52C70[i].name; ++i) {
        unsigned char flag = 7;
        ((Obj*)obj)->FUN_009202F0(saved, DAT_00B52C70[i].name, Value(DAT_00B52C70[i].fn), &flag);
    }
}
