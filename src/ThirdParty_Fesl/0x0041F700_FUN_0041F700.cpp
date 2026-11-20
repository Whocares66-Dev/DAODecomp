struct FeslObject { virtual ~FeslObject(); };
struct FeslRes { virtual void v0(); virtual void v1(); virtual void Release(int flag); };
struct FeslMgr {
    char pad0[0x6c];
    FeslRes* unk6C;
    char pad70[0xc];
    FeslRes* unk7C;
    char pad80[4];
    FeslRes* unk84;
    char pad88[0x44];
    FeslObject* unkCC;
    void FUN_0041E330();
};
extern FeslMgr* DAT_00C1D9E4;

static __forceinline void FreeRes(FeslRes*& p) {
    if (p) p->Release(1);
    p = 0;
}

// Tears down the global Fesl manager's owned objects.
// FUNCTION: 0x0041F700
void FUN_0041F700() {
    DAT_00C1D9E4->FUN_0041E330();
    FeslObject*& a = DAT_00C1D9E4->unkCC;
    if (a) delete a;
    a = 0;
    FreeRes(DAT_00C1D9E4->unk6C);
    FreeRes(DAT_00C1D9E4->unk7C);
    FreeRes(DAT_00C1D9E4->unk84);
}
