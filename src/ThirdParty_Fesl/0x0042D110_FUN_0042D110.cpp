#include <stdio.h>
struct FeslBuf
{
    char pad0[0x18];
    int unk18;
    void Reset();
};
struct FeslObject : FeslBuf
{
    void FUN_00424690(const char *, const char *);
    void FUN_00424580(const char *, unsigned);
};
struct Entry;
struct Owner
{
    __int64 id;
    unsigned type;
};
extern const char *DAT_00BF1AC0;
int FUN_0041E160(unsigned);
struct FeslContext
{
    void FUN_004285A0(FeslObject *, Entry *, unsigned);
    void FUN_0042D110(FeslObject *, Owner *, Entry *, unsigned, unsigned, unsigned);
};
// Builds a rank request with an optional owner and period fields.
// FUNCTION: 0x0042D110
void FeslContext::FUN_0042D110(FeslObject *object, Owner *owner, Entry *entries, unsigned count, unsigned period,
                               unsigned past)
{
    int storage[8];
    const char *txn = DAT_00BF1AC0;
    object->Reset();
    object->unk18 = 0x72616e6b;
    object->FUN_00424690("TXN", txn);
    if (owner)
    {
        sprintf((char *)storage, "%I64d", owner->id);
        object->FUN_00424690("owner", (char *)storage);
        object->FUN_00424580("ownerType", owner->type);
    }
    object->FUN_00424580("periodId", FUN_0041E160(period));
    object->FUN_00424580("periodPast", past);
    FUN_004285A0(object, entries, count);
}
