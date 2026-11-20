struct FUN_0092AB50_Data {
    unsigned short pad0[0x14a / 2];
    unsigned short value;
};
void FUN_00915B20(float param_1);

// Reads a 16-bit field at +0x14a, converts it to float, and forwards it.
// FUNCTION: 0x0092AB50
void __fastcall FUN_0092AB50(FUN_0092AB50_Data* param_1) {
    FUN_00915B20((float)param_1->value);
}
