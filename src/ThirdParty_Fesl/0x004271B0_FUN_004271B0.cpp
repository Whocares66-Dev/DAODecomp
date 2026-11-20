struct FeslObject2 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual unsigned f12(); };
struct FeslObject1 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual FeslObject2* f5(); };
extern FeslObject1* DAT_00C1DA08;
extern char* DAT_00BF1844;
struct FeslBuf { void Reset(); };
struct FeslObject { char pad[0x18]; unsigned unk18; char pad1[12]; int unk28; void FUN_00424690(const char*, const char*); void FUN_00424580(const char*, unsigned); };
// Initializes a FESL request with client information.
// FUNCTION: 0x004271B0
void __stdcall FUN_004271B0(FeslObject* p, char* a, char* b, char* c, char* d, char* e, char* f, char* g) {
 unsigned n = DAT_00C1DA08->f5()->f12();
 char* s = DAT_00BF1844;
 ((FeslBuf*)p)->Reset();
 p->unk18 = 0x66737973;
 p->FUN_00424690("TXN", s);
 p->FUN_00424690("clientString", a);
 p->FUN_00424690("sku", b);
 p->FUN_00424690("locale", c);
 p->FUN_00424690("clientPlatform", f);
 p->FUN_00424690("clientVersion", d);
 p->FUN_00424690("SDKVersion", e);
 p->FUN_00424690("protocolVersion", "2.0");
 p->FUN_00424580("fragmentSize", n);
 p->unk28 = 3;
 if (g) p->FUN_00424690("clientType", g);
}
