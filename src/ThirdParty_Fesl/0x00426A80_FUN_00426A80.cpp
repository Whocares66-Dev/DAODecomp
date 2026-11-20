namespace DirtySDK { void __cdecl ProtoAriesClose(void*); }
typedef struct {
    virtual void f0();
    virtual void f1();
    virtual void f2();
} Callback;
typedef struct {
    int unk0;
    Callback* unk4;
    void* unk8;
    int unkC;
    int unk10;
    int unk14;
    char unk18;
} State;
// Clears connection state and closes the Aries connection.
// FUNCTION: 0x00426A80
void __fastcall FUN_00426A80(State* state) {
    state->unkC = 0;
    state->unk14 = 0;
    if (state->unk18) {
        state->unk18 = 0;
        state->unk4->f2();
    }
    DirtySDK::ProtoAriesClose(state->unk8);
}
