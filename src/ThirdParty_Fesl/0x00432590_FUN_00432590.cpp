typedef struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(int, int, int, int);
} Interface;
typedef struct { int pad[9]; Interface* unk24; } Data;
typedef struct { int unk0; Data* unk4; } Context;
// Forwards arguments to the associated interface when present.
// FUNCTION: 0x00432590
void __fastcall FUN_00432590(Context* self, void*, int a, int b, int c) {
    Data* p = self->unk4;
    if (p) p->unk24->f38(a, b, 0, c);
}
