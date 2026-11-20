extern const char DAT_00AE32B8[];
extern const char DAT_00AE32BC[];
struct FeslThing {
    void FUN_0041FE20();
    void FUN_00424580(const char* key, int value);
    int pad0[6];
    int unk18;
    int unk1C[3];
    int unk28;
};
// FUNCTION: 0x00428E50
void __stdcall FUN_00428E50(FeslThing* self, int param2, int param3)
{
    self->FUN_0041FE20();
    self->unk18 = 0x47444154;
    self->unk28 = 3;
    self->FUN_00424580(DAT_00AE32BC, param2);
    self->FUN_00424580(DAT_00AE32B8, param3);
}
