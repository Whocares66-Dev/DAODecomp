// Forwards a callback registration: FUN_00438090 on the receiver (+0x70 if set, else the sub-object at +0x30), with FUN_004320a0 and a word from the +0x7c block.

void FUN_004320a0();

struct CallTarget {
    void FUN_00438090(void (*cb)(), int arg);
};

struct Holder7C {
    int unk0;
    int unk4;
    int unk8;
};

struct Mid {
    char pad0[0x30];
    char sub30[0x40];
    CallTarget* unk70;
    char pad74[0x8];
    Holder7C* unk7c;
};

struct Wrap {
    int pad0;
    Mid* mid;
};

// FUNCTION: 0x00432C50
void __fastcall FUN_00432c50(Wrap* p)
{
    Mid* m = p->mid;
    int v = m->unk7c->unk8;
    CallTarget* t = m->unk70;
    if (t == 0) {
        t = (CallTarget*)m->sub30;
    }
    t->FUN_00438090(FUN_004320a0, v);
}
