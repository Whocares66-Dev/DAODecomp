#include <stdio.h>

struct FeslUnknown_0041FE20 {
    int pad[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424580(const char*, unsigned);
    void FUN_00424690(const char*, const char*);
};

struct FeslOwner {
    __int64 id;
    unsigned int type;
};

struct FeslUnknown_00425F90 {
    void FUN_00425F90(FeslUnknown_0041FE20*, const char**, unsigned int, const char*);
    void FUN_0042BF20(FeslUnknown_0041FE20*, FeslOwner*, const char**, unsigned int);
};

extern const char* DAT_00BF167C;

// Initializes a FESL TXN request with an optional owner and names list.
// FUNCTION: 0x0042BF20
void FeslUnknown_00425F90::FUN_0042BF20(FeslUnknown_0041FE20* cfg, FeslOwner* owner, const char** values, unsigned int count)
{
    int buf[8];
    const char* txn = DAT_00BF167C;
    cfg->FUN_0041FE20();
    cfg->unk18 = 0x61636869;
    cfg->FUN_00424690("TXN", txn);
    if (owner) {
        cfg->FUN_00424580("ownerType", owner->type);
        sprintf((char*)buf, "%I64d", owner->id);
        cfg->FUN_00424690("ownerId", (char*)buf);
    }
    FUN_00425F90(cfg, values, count, "names");
}
