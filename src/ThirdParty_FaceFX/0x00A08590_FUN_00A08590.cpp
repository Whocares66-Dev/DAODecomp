struct Node { void* unk0; unsigned unk4; char unk8, unk9; char padA[2]; Node* unkC; };
struct State { void* unk0; char unk4; char pad5[3]; Node* unk8; };
extern unsigned char DAT_00C3FC54;
extern State DAT_00C3FC68[];
void __fastcall FUN_00A084F0(State* state);

// Clears each of the sixteen FaceFX states when the subsystem is initialized.
// FUNCTION: 0x00A08590
void FUN_00A08590() {
    if (DAT_00C3FC54) {
        State* state = DAT_00C3FC68;
        for (int i = 16; i != 0; --i) {
            FUN_00A084F0(state);
            ++state;
        }
    }
}
