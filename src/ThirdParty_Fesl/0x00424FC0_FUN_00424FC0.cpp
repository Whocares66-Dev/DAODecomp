struct FUN_00424FC0_Type {
    int unk00, unk04, unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24, unk28;
};
class FUN_00424FC0_Class {
public:
    FUN_00424FC0_Type* FUN_004209A0(int* value);
    FUN_00424FC0_Type* FUN_00420960();
    void FUN_00424FC0(int* param1, int* param2, int param3);
};
// Copies two packed records into a record, allocating one when needed.
// FUNCTION: 0x00424FC0
void FUN_00424FC0_Class::FUN_00424FC0(int* param1, int* param2, int param3) {
    FUN_00424FC0_Type* result = FUN_004209A0(param1);
    if (!result) result = FUN_00420960();
    result->unk04 = param1[0];
    result->unk08 = param1[1];
    result->unk0C = param1[2];
    result->unk10 = param2[0];
    result->unk14 = param2[1];
    result->unk18 = param2[2];
    result->unk1C = param2[3];
    result->unk20 = param2[4];
    result->unk24 = param2[5];
    result->unk28 = param3;
}
