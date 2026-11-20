class Ctx;
class GASValue {
public:
 unsigned char type; char pad[15];
 GASValue(int*) throw();
 void FUN_00983360();
 ~GASValue() throw() { if (type >= 5) FUN_00983360(); }
};
class GASObjectInterface {
public:
 virtual ~GASObjectInterface() throw();
 virtual void vf00();
 bool FUN_009202F0(Ctx*, const char*, const GASValue&, int*);
};
class GASObject { public: virtual ~GASObject() throw(); virtual void vf00(); int pad[3]; };
class GASFunctionObject : public GASObject, public GASObjectInterface { public: GASFunctionObject(int); virtual ~GASFunctionObject() throw(); int pad[7]; };
class GASCFunctionObject : public GASFunctionObject { public: GASCFunctionObject(int*) throw(); int* field_30; virtual ~GASCFunctionObject() throw(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void* GetCurrentScene(); virtual void vf00(); };
class GASBitmapDataCtorFunction : public GASCFunctionObject { public: GASBitmapDataCtorFunction(Ctx*) throw(); virtual ~GASBitmapDataCtorFunction() throw(); };
extern int FUN_009A5380;
struct Entry { const char* name; int* function; };
extern Entry DAT_00B501B8[];
// Registers bitmap functions on the constructor object.
// FUNCTION: 0x009A5C90
GASBitmapDataCtorFunction::GASBitmapDataCtorFunction(Ctx* ctx) throw() : GASCFunctionObject(&FUN_009A5380) {
 int i = 0;
 if (DAT_00B501B8[i].name) {
 Ctx* saved = ctx;
 do {
  *(unsigned char*)&ctx = 7;

  GASObjectInterface::FUN_009202F0(saved, DAT_00B501B8[i].name, GASValue(DAT_00B501B8[i].function), (int*)&ctx);
 } while (DAT_00B501B8[++i].name);
 }
}




