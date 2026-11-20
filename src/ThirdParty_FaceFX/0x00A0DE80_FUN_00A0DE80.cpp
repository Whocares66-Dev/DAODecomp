// Candidate for 0x00A0DE80 FUN_00A0DE80. Check: python tools/daocheck.py <this file>
// Sets a float at +0x30 and an int at +0x2C, only while the int at +4 is 0 or 1.

struct FaceFXStandIn_00A0DE80 {
    int unk0;
    int unk4;
    char pad8[0x24];
    int unk2C;
    float unk30;
    void FUN_00A0DE80(int a, float b);
};

// FUNCTION: 0x00A0DE80
void FaceFXStandIn_00A0DE80::FUN_00A0DE80(int a, float b) {
    if (unk4 == 0 || unk4 == 1) {
        unk2C = a;
        unk30 = b;
    }
}
