namespace Fesl {
class Allocator {
public:
    static Allocator* GetInstance();
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void Free(void*, int);
};
}
struct FeslObject { void FUN_00431710(int, int); };
struct FeslState { void FUN_00433890(); };
struct FeslInner { int unk0; FeslState state; };
struct FeslOuter { int unk0; FeslInner* unk4; };
struct FeslContext { char pad0[0x7c]; FeslOuter* unk7C; };
struct FeslUnk {
    int unk0; FeslContext* unk4; int unk8; int unkC; FeslObject* unk10;
    void FUN_00433D90(int);
};
// Releases the object at +0x10 and updates the associated state.
// FUNCTION: 0x00433D90
void FeslUnk::FUN_00433D90(int) {
    if (unk10) {
        unk10->FUN_00431710(0, 0);
        Fesl::Allocator::GetInstance()->Free(unk10, 0);
        unk10 = 0;
    }
    unk4->unk7C->unk4->state.FUN_00433890();
}

