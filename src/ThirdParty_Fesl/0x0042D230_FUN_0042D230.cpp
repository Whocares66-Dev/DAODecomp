struct Owner;
struct Entry;
struct FeslBuf {
    char pad0[0x18];
    unsigned unk18;
    void Reset();
    void FUN_00424690(const char*, const char*);
    void FUN_00424580(const char*, unsigned);
};
struct FeslContext {
    void FUN_0042CE70(FeslBuf*, Owner*, unsigned);
    void FUN_004285A0(FeslBuf*, Entry*, unsigned);
    void FUN_0042D230(FeslBuf*, Owner*, unsigned, Entry*, unsigned, unsigned);
};
extern const char* DAT_00BF1AD8;
int FUN_0041E160(unsigned);
// Resets the message and writes owners, period, and rank entries.
// FUNCTION: 0x0042D230
void FeslContext::FUN_0042D230(FeslBuf* msg, Owner* owners, unsigned count, Entry* entries, unsigned n, unsigned period)
{
    const char* txn = DAT_00BF1AD8;
    msg->Reset();
    msg->unk18 = 0x72616e6b;
    msg->FUN_00424690("TXN", txn);
    FUN_0042CE70(msg, owners, count);
    msg->FUN_00424580("periodId", FUN_0041E160(period));
    FUN_004285A0(msg, entries, n);
}
