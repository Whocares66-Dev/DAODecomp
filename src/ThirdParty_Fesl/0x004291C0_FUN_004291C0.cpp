struct FeslMessage {
    int pad0[6]; int unk18; int pad1C[3]; int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const char*, int);
};
// FUNCTION: 0x004291C0
void __stdcall FUN_004291C0(FeslMessage* message, int param2, int param3)
{
    message->FUN_0041FE20();
    (message->unk18 = 0x45434E4C, message->unk28 = 3, message)->FUN_00424580("LID", param2);
    message->FUN_00424580("GID", param3);
}
