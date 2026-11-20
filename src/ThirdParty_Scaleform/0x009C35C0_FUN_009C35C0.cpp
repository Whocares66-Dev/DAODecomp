class Ctx;
class GASObjectInterface { public: virtual ~GASObjectInterface(); bool FUN_009202F0(Ctx*, const char*, void*, void*) throw(); };
class GASObject { public: virtual ~GASObject(); int pad[3]; };
class GASFunctionObject : public GASObject, public GASObjectInterface { public: int pad[7]; };
class GASCFunctionObject : public GASFunctionObject { public: GASCFunctionObject(int*) throw(); int* unk30; };
class GASValue { public: unsigned char type; int pad[3]; GASValue(int*) throw(); void FUN_00983360() throw(); ~GASValue() throw() { if (type >= 5) FUN_00983360(); } };
__forceinline GASValue* makeValue(GASValue* v, int* f) { v->GASValue::GASValue(f); return v; }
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
  *(unsigned char*)&ctx = 7;
  FUN_009202F0(saved, DAT_00B537B8[i].name, &GASValue(DAT_00B537B8[i].function), &ctx);
  ++i;
 } while (DAT_00B537B8[i].name);
 }
}



