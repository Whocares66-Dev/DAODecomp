typedef struct {
    int unk0[30];
    void FUN_00438FB0();
} FeslValue;
extern int (__cdecl *PTR_FUN_00BF1E00)(FeslValue*, FeslValue*);
// Compares two values and releases their contents.
// FUNCTION: 0x004395A0
bool FUN_004395A0(FeslValue a, FeslValue b) {
    bool result = PTR_FUN_00BF1E00(&a, &b) < 0;
    a.FUN_00438FB0();
    b.FUN_00438FB0();
    return result;
}

