// Sets a tag and three named values on a Fesl object.
struct DaoObj {
    char pad0[0x18];
    int tag18;
    char pad1[0xc];
    int val28;
    void FUN_0041FE20();
    void FUN_00424580(const char* key, int value);
};

// FUNCTION: 0x0042DF60
void __stdcall FUN_0042DF60(DaoObj* param_1, int param_2, int param_3, int param_4)
{
    param_1->FUN_0041FE20();
    param_1->tag18 = 0x484c5354;
    param_1->val28 = 3;
    param_1->FUN_00424580("LID", param_2);
    param_1->FUN_00424580("GID", param_3);
    param_1->FUN_00424580("HPID", param_4);
}
