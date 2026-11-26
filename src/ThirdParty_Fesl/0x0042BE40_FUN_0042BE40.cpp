struct FeslConfig {
    int pad[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char* key, const char* value);
};

struct FeslOwner;

struct FeslTxn {
    void FUN_0042BAC0(FeslConfig* cfg, FeslOwner* owner, const char** values, unsigned count, const char* source);
    void FUN_0042BE40(FeslConfig* cfg, FeslOwner* owner, const char** values, unsigned count, const char* source);
};

extern const char* DAT_00BF1664;

// Resets a FESL packet, tags it as 'achi' with the TXN name at DAT_00BF1664, and populates owner/names/source.
// FUNCTION: 0x0042BE40
void FeslTxn::FUN_0042BE40(FeslConfig* cfg, FeslOwner* owner, const char** values, unsigned count, const char* source) {
    const char* txn = DAT_00BF1664;
    cfg->FUN_0041FE20();
    cfg->unk18 = 0x61636869;
    cfg->FUN_00424690("TXN", txn);
    FUN_0042BAC0(cfg, owner, values, count, source);
}
