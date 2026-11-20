struct ScaleformData {
    void FUN_009E7FD0(int, int);
    void FUN_009EAC40();
    void FUN_009EAFF0(int, int);
};
void __fastcall FUN_009E4060(ScaleformData*);
// Resets ScaleformData, updates it with two values, then finalizes the update.
// FUNCTION: 0x009EAFF0
void ScaleformData::FUN_009EAFF0(int a, int b) {
    FUN_009E4060(this);
    FUN_009E7FD0(a, b);
    FUN_009EAC40();
}

