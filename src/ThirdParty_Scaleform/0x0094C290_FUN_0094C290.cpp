struct ScaleformObject {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    void FUN_0094C290(int first, int second);
};
void __stdcall FUN_0094BE20(int, int, int);
// Forwards a range relative to the object's two stored offsets.
// FUNCTION: 0x0094C290
void ScaleformObject::FUN_0094C290(int first, int second) {
    FUN_0094BE20(first - unk14, second - unk18, 0);
}
