extern "C" int __cdecl printf(const char*, ...);
struct Node { int unk0; int unk4; Node* unk8; };
struct Allocator {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void Free(Node*, int);
};
extern Allocator* DAT_00c1d9e0;
struct FeslData { char pad0[12]; int unkC; char pad10[32]; Node* unk30; int unk34; int unk38; char unk3C; };
// Frees linked nodes when owned and clears the list state.
// FUNCTION: 0x0041F960
void __fastcall FUN_0041F960(FeslData* self) {
    Node* p = self->unk30;
    if (p) {
        if (self->unk3C == 1) {
            do {
                Node* next = p->unk8;
                if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
                DAT_00c1d9e0->Free(p, 3);
                p = next;
            } while (p);
        }
        self->unk38 = 0;
        self->unkC = 0;
        self->unk34 = 0;
        self->unk30 = 0;
        self->unk3C = 0;
    }
}
