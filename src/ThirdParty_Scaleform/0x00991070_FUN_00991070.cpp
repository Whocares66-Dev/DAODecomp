struct Object;
struct VTable { void* unk0; void (__fastcall *release)(Object*, int); };
struct Object { int unk0, unk4; VTable* unk8; };
struct Inner { int unk0; unsigned unk4; int pad8[27]; volatile unsigned char unk74 : 1; void FUN_009B27E0(int, unsigned); __forceinline void reset() { unk74 = 1; FUN_009B27E0(0, (volatile unsigned&)unk4); } };
struct State { int pad0[4]; Object* unk10; int unk14; Object* unk18; int pad1c[4]; Inner unk2c; int padA4[30]; Object* unk11c; };
// Releases three objects and resets the embedded state.
// FUNCTION: 0x00991070
void __fastcall FUN_00991070(State* p) {
    if (p->unk10) {
        Object* a = (Object* volatile&)p->unk10; if (a) a->unk8->release(a, 0);
        (Object* volatile&)p->unk10 = 0;
        Object* b = (Object* volatile&)p->unk18; if (b) b->unk8->release(b, 0);
        (Object* volatile&)p->unk18 = 0;
        Object* c = (Object* volatile&)p->unk11c; if (c) c->unk8->release(c, 0);
        (Object* volatile&)p->unk11c = 0;
        
        p->unk2c.reset();
    }
}




