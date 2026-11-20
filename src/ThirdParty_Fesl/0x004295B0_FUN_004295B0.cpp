struct FeslPacket {
    int pad0[6];
    unsigned int unk18;
    int pad1[3];
    int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const wchar_t* name, int value);
};
extern const wchar_t DAT_00AE32BC[];
// FUNCTION: 0x004295B0
void __stdcall FUN_004295B0(FeslPacket* packet, int value) {
    packet->FUN_0041FE20();
    packet->unk18 = 0x50434e54;
    packet->unk28 = 3;
    packet->FUN_00424580(DAT_00AE32BC, value);
}
