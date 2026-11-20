extern const char DAT_00AE32B8[];
extern const char DAT_00AE32BC[];
extern const char DAT_00AE3FC4[];
struct FeslMessage {
    int pad0[6];
    int unk18;
    int pad1C[3];
    int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const char*, int);
};
// FUNCTION: 0x00429100
void __stdcall FUN_00429100(FeslMessage* message, int param2, int param3, char param4)
{
    message->FUN_0041FE20();
    message->unk18 = 0x55425241;
    message->unk28 = 3;
    message->FUN_00424580(DAT_00AE32BC, param2);
    message->FUN_00424580(DAT_00AE32B8, param3);
    message->FUN_00424580(DAT_00AE3FC4, param4 != 0);
}
