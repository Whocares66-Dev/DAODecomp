namespace GMemory { void __stdcall Free(void*); }
struct FUN_009D0C90 { void Dispose(); char data[0x14]; };
struct FUN_009D78F0 { void Dispose(); };
struct Ref { void* pad[2]; void (__fastcall **vtable)(Ref*, int); };
struct Object {
 char pad0[0x18]; Ref* a; Ref* b; Ref* c; char pad24[0x14];
 FUN_009D0C90 d38, d4c, d60, d74, d88; char pad9c[0x10]; void* ac;
 FUN_009D0C90 b0; char padc4[8]; void* cc; char padd0[8]; void* d8;
 char paddc[0x38]; FUN_009D0C90 d114, d128; char pad13c[0x20]; FUN_009D78F0 d15c;
};
// Releases the object's embedded containers, allocations, and references.
// FUNCTION: 0x0097A200
void __fastcall FUN_0097A200(Object* p) {
 p->d15c.Dispose(); p->d128.Dispose(); p->d114.Dispose();
 if (p->d8) GMemory::Free(p->d8);
 if (p->cc) GMemory::Free(p->cc);
 p->b0.Dispose();
 if (p->ac) GMemory::Free(p->ac);
 p->d88.Dispose(); p->d74.Dispose(); p->d60.Dispose(); p->d4c.Dispose(); p->d38.Dispose();
 Ref* c = p->c; if (c) c->vtable[1](c,0);
 Ref* b = p->b; if (b) b->vtable[1](b,0);
 Ref* a = p->a; if (a) a->vtable[1](a,0);
}

