#pragma pointers_to_members(full_generality, multiple_inheritance)
extern int DAT_00AE19D0;
typedef struct {
    void* unk00; int unk04; short unk08; short pad0a; unsigned char* unk0c; int unk10; int unk14; int unk18; int unk1c; int unk20; int unk24; int unk28; unsigned char unk2c; char pad2d, pad2e, pad2f; int unk30; int unk34; int unk38; unsigned char unk3c;
    void* FUN_00424460(unsigned char* p, int value);
    void FUN_004244C0();
} FeslFields;

struct Mgr;
typedef void (Mgr::*Callback)();
struct Res { void FUN_00433700(FeslFields* obj, void* self, Callback cb, int b, int c); };
struct Sink { virtual Res* Run(); };
struct Mid { virtual void v0(); virtual Sink* GetSink(); };
struct Slot { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
  virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
  virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void Put(FeslFields* o, int p); };
struct Holder : Mid { char pad[0x6c - 4]; Slot* slot; char pad2[0x80 - 0x70]; };
struct Mgr2 { int unk00; struct Mgr3* hd; };
struct Mgr3 { char pad[0x80]; Holder* h; };
struct Mgr { int unk00; Mgr3* owner; int unk08; int unk0c; int unk10; int unk14; int unk18; int unk1c;
  void FUN_004358F0(int param);
  void FUN_00434A70();

};

struct B16 { int a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p; };
struct B64 { B16 a, b, c, d; };
struct Buf { B64 x; };

// Initializes request fields, dispatches the request, and saves its handle.
// FUNCTION: 0x004358F0
void Mgr::FUN_004358F0(int param)
{
    if (unk1c == 0) {
        FeslFields f;
        Buf buf;
        f.FUN_00424460((unsigned char*)&buf, 0x100);
        owner->h->slot->Put(&f, param);
        Callback cb = &Mgr::FUN_00434A70;
        int zero = 0;
        Sink* s = owner->h->GetSink();
        s->Run()->FUN_00433700(&f, this, cb, zero, 10000);
        unk1c = f.unk24;
        f.FUN_004244C0();
    }
}
