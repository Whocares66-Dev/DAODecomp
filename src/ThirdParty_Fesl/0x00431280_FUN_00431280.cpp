struct FUN_0041FDE0_context {
    bool FUN_0041FDE0(const char*, char*, int);
    __int64 FUN_00424630(const char*, int, int);
};
struct FUN_00431280_context {
    FUN_0041FDE0_context* unk0;
    char unk4[128];
    int unk84;
    __int64 unk88;
    char unk90[1024];
    char unk490[128];
    FUN_00431280_context(FUN_0041FDE0_context*);
};
// Reads login-related fields from the supplied message.
// FUNCTION: 0x00431280
FUN_00431280_context::FUN_00431280_context(FUN_0041FDE0_context* p) {
    unk0 = p;
    unk0->FUN_0041FDE0("lkey", unk4, 128);
    unk88 = unk0->FUN_00424630("userId", 0, 0);
    if (!unk0->FUN_0041FDE0("encryptedLoginInfo", unk90, 1024)) unk90[0] = 0;
    unk0->FUN_0041FDE0("nuid", unk490, 128);
}
