// best attempt, score 8 (0 = match), GPT-6.1 Sol (Codex): Score 8, 0 bytes differ, all 81 bytes and EH handler match. Inline ctor if(!this) throw 0 retains EH frame while placement-new null guard eliminates throw. 38 further variants confirmed; return pointer worsens to 99 bytes, C linkage removes frame, array adds iterator call. TOOL BUG: daodb.names_agree regex finds embedded FUN_00A1AAB0 in generated __ehhandler and __ehfuncinfo names and wrongly requires their addresses equal 0x00A1AAB0 instead of 0x00AC98F1 and 0x00BE4F7C; both target rows unnamed. Keep function name; exempt generated EH names in checker, then recheck. See scratch/0x00A1AAB0/findings.md. No supported name proposal.
#include <new>

struct FaceFXOutput {
    int unk0, unk4, unk8, unkC, unk10;

    __forceinline FaceFXOutput() {
        // This guard retains VC8's EH frame and is removed inside placement new.
        if (!this)
            throw 0;
        unk0 = -1;
        unk4 = -1;
        unk8 = 0;
        unkC = 0;
        unk10 = 0;
    }
};

// Initializes a five-word FaceFX structure in supplied storage.
// FUNCTION: 0x00A1AAB0
void FUN_00A1AAB0(void* p) {
    new (p) FaceFXOutput;
}
