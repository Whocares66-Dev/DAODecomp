#include <new>
struct Ctx;
struct GASValue;
void __fastcall FUN_00983360(GASValue*);
struct GASValue { unsigned char type; int pad[3]; GASValue(int*); ~GASValue() { if (type >= 5) FUN_00983360(this); } };
void __fastcall FUN_00983360(GASValue*);
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); virtual void vf00(); bool FUN_009202F0(Ctx*, const char*, const GASValue&, void*); };
class GASObject { public: virtual ~GASObject() throw(); virtual void vf00(); int pad0[3]; };
class GASFunctionObject : public GASObject, public GASObjectInterface { public: GASFunctionObject(int); virtual ~GASFunctionObject() throw(); int pad10[7]; };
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
        obj->FUN_009202F0(saved, DAT_00B52C70[i].name, GASValue(DAT_00B52C70[i].fn), &flag);
    }
}







