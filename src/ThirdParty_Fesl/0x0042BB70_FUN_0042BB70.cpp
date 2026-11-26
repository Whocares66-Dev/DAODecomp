struct FeslUnknown_0041FE20 {
    int pad[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424580(const char*, unsigned);
    void FUN_00424690(const char*, const char*);
};

struct FeslUnknown_00425F90 {
    void FUN_00425F90(FeslUnknown_0041FE20*, const char**, unsigned, const char*);
    void FUN_0042B980(FeslUnknown_0041FE20*, unsigned*, unsigned, const char*, const char*);
    void FUN_0042BB70(FeslUnknown_0041FE20*, unsigned*, unsigned, const char**, unsigned, unsigned);
};

extern const char* DAT_00BF1604;

// Initializes a FESL request with TXN, ownerIds/ownerType, names, and chunkSize.
// FUNCTION: 0x0042BB70
void FeslUnknown_00425F90::FUN_0042BB70(FeslUnknown_0041FE20* cfg, unsigned* owners, unsigned ownerCount, const char** names, unsigned nameCount, unsigned chunkSize)
{
    const char* txn = DAT_00BF1604;
    cfg->FUN_0041FE20();
    cfg->unk18 = 0x61636869;
    cfg->FUN_00424690("TXN", txn);
    FUN_0042B980(cfg, owners, ownerCount, "ownerIds", "ownerType");
    FUN_00425F90(cfg, names, nameCount, "names");
    cfg->FUN_00424580("chunkSize", chunkSize);
}
