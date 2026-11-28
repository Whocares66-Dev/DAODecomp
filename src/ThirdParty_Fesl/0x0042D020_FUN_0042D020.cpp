#include <stdio.h>
struct FeslBuf
{
    void Reset();
};
struct FeslObject
{
    char pad0[0x18];
    unsigned unk18;
    void FUN_00424690(const char *, const char *);
    void FUN_00424580(const char *, unsigned);
    void FUN_00428530(FeslObject *, const char **, unsigned);
    void FUN_0042D020(FeslObject *, const void *, unsigned, const char **, unsigned, unsigned);
};
extern const char *DAT_00BF1ACC;
int FUN_0041E160(unsigned);
struct Owner
{
    __int64 id;
    unsigned type;
    unsigned unkC;
};
// Writes owner IDs, types and period into a FESL request.
// FUNCTION: 0x0042D020
void FeslObject::FUN_0042D020(FeslObject *object, const void *data, unsigned count, const char **values, unsigned n,
                              unsigned period)
{
    const char *txn = DAT_00BF1ACC;
    ((FeslBuf *)object)->Reset();
    object->unk18 = 0x72616e6b;
    object->FUN_00424690("TXN", txn);
    object->FUN_00424580("owners.[]", count);
    if (data)
    {
        const Owner *owners = (const Owner *)data;
        for (unsigned i = 0; i < count; ++i)
        {
            int keyStorage[8];
            int valueStorage[8];
            char *key = (char *)keyStorage;
            char *value = (char *)valueStorage;
            sprintf(key, "owners.%d.ownerId", i);
            sprintf(value, "%I64d", owners[i].id);
            object->FUN_00424690(key, value);
            sprintf(key, "owners.%d.ownerType", i);
            object->FUN_00424580(key, owners[i].type);
        }
    }
    object->FUN_00424580("periodId", FUN_0041E160(period));
    FUN_00428530(object, values, n);
}
