// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ. NAME: 0x00C1DA18 library name is empty and cannot be declared in C++; compiler-generated function-local static has a nonempty name. Renaming static did not fix checker reference error. Volatile field access and cached interface produced identical instructions; barrier fixed store order.
#include <intrin.h>
struct Request { int pad[7]; volatile int unk1C; int unk20, unk24; int unk28; };
struct InterfaceA { virtual void f0(); virtual int f1(); };
struct InterfaceB { virtual void f0(); virtual void f1(Request*, int); virtual void f2(); virtual void f3(); virtual void f4(); virtual int f5(int, Request*); virtual int f6(Request*, int, int); };
struct InterfaceC { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual int f9(Request*, int); };
struct Context { int pad[8]; int unk20; int pad24; InterfaceB* unk28; int pad2c[(0x33c0-0x2c)/4]; InterfaceA* unk33C0; int FUN_0042FB90(Request*, const char*); int FUN_00430A30(Request*); };
extern InterfaceC* DAT_00BF1DEC;
extern int DAT_00C1D9E4;
struct StaticObject { virtual ~StaticObject(); };
// Checks and registers a request.
// FUNCTION: 0x00430A30
int Context::FUN_00430A30(Request* request) {
 if (request->unk20) return -103;
 InterfaceA* a = unk33C0;
 Request* r = request;
 int id = r->unk28;
 int actual = a->f1();
 if (id != actual) return -105;
 unk28->f1(request, request->unk24);
 request->unk1C = unk28->f6(request, 0, 0);
 _ReadWriteBarrier();
 Request* saved = request;
 (Request* volatile&)request = 0;
 static StaticObject obj;
 InterfaceC* c = DAT_00BF1DEC;
 if (!c->f9(saved, unk28->f5(DAT_00C1D9E4, saved))) return FUN_0042FB90(saved, "->R");
 ++unk20;
 return (int)request;
}





