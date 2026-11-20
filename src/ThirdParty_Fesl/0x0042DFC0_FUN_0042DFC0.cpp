// Sets a tag and two named values on an object (the LID and GID slots).
// Candidate for 0x0042DFC0 FUN_0042DFC0.

struct DaoObj {
    char pad0[0x18];
    int tag18;
    char pad1[0xc];
    int val28;
    void FUN_0041FE20();
    void FUN_00424580(const char* key, int value);
};

// FUNCTION: 0x0042DFC0
void __stdcall FUN_0042DFC0(DaoObj* param_1, int param_2, int param_3)
{
    param_1->FUN_0041FE20();
    param_1->tag18 = 0x4841434b;
    param_1->val28 = 3;
    param_1->FUN_00424580("LID", param_2);
    param_1->FUN_00424580("GID", param_3);
}
