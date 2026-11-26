// Dispatches FUN_00431FC0 or FUN_00432090 via FUN_00438090 based on the byte flag at +0x18.

void FUN_00431FC0();
void FUN_00432090();

struct CallTarget {
    void FUN_00438090(void (*cb)(), int arg);
};

struct Holder7C {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
};

struct Mid {
    char pad0[0x30];
    char sub30[0x40];
    CallTarget* unk70;
    char pad74[0x8];
    Holder7C* unk7c;
    __forceinline CallTarget* GetTarget() {
        return unk70 ? unk70 : (CallTarget*)sub30;
    }
};

struct Wrap {
    int pad0;
    Mid* mid;
    char pad8[0x10];
    unsigned char flag18;
};

// FUNCTION: 0x00432C10
void __fastcall FUN_00432C10(Wrap* p)
{
    Mid* m = p->mid;
    int v = m->unk7c->unkc;
    if (p->flag18 != 0) {
        m->GetTarget()->FUN_00438090(FUN_00431FC0, v);
    } else {
        m->GetTarget()->FUN_00438090(FUN_00432090, v);
    }
}
