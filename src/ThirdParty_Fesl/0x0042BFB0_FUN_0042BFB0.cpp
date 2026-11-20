#include <stdio.h>

struct FeslConfig {
    void Reset();
    void FUN_00424580(const char* name, unsigned int count);
    void FUN_00424690(const char* name, const char* value);
    char pad[0x18];
    int tag;
};

struct FeslOwner {
    __int64 id;
    unsigned int type;
};

struct FeslTxn {
    void FUN_00425F90(FeslConfig* cfg, const char** values, unsigned int count, const char* name);
    void FUN_0042BFB0(FeslConfig* cfg, FeslOwner* owner, const char** values, unsigned int count);
};

extern const char* DAT_00BF1688;

// Starts a "TXN" config message, with an optional owner, then writes the "names" list.
// FUNCTION: 0x0042BFB0
void FeslTxn::FUN_0042BFB0(FeslConfig* cfg, FeslOwner* owner, const char** values, unsigned int count)
{
    int buf[8];
    const char* txn = DAT_00BF1688;
    cfg->Reset();
    cfg->tag = 0x61636869;
    cfg->FUN_00424690("TXN", txn);
    if (owner) {
        cfg->FUN_00424580("ownerType", owner->type);
        sprintf((char*)buf, "%I64d", owner->id);
        cfg->FUN_00424690("ownerId", (char*)buf);
    }
    FUN_00425F90(cfg, values, count, "names");
}

