struct FeslBuf { int pad[6]; int unk18; void Reset(); };
struct FeslConfig : FeslBuf { void FUN_00424690(const char*, const char*); void FUN_00424580(const char*, unsigned); };
struct FeslHost {
    void FUN_0042B980(FeslConfig*, unsigned*, unsigned, const char*, const char*);
    void FUN_00425F90(FeslConfig*, const char**, unsigned, const char*);
    void FUN_0042BBF0(FeslConfig*, unsigned*, unsigned, const char**, unsigned, unsigned);
};
extern const char* DAT_00bf1610;
// Initializes the request buffer and writes its owner, names, and chunk size fields.
// FUNCTION: 0x0042BBF0
void FeslHost::FUN_0042BBF0(FeslConfig* cfg, unsigned* owners, unsigned ownerCount, const char** names, unsigned nameCount, unsigned chunkSize)
{
    const char* txn = DAT_00bf1610;
    cfg->Reset();
    cfg->unk18 = 0x61636869;
    cfg->FUN_00424690("TXN", txn);
    FUN_0042B980(cfg, owners, ownerCount, "ownerIds", "ownerType");
    FUN_00425F90(cfg, names, nameCount, "names");
    cfg->FUN_00424580("chunkSize", chunkSize);
}
