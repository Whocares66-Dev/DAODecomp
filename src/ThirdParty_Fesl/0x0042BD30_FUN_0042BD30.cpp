#include <stdio.h>
struct FeslBuf { void Reset(); };
struct FeslObject : FeslBuf { char pad[0x18]; unsigned unk18; void FUN_00424580(const char*, unsigned); void FUN_00424690(const char*, const char*); };
struct FeslRecord;
struct FeslConfig;


extern const char* DAT_00BF164C;
struct Owner { unsigned lo, hi, type; };
struct FeslContext { void FUN_00425F90(FeslConfig*, const char**, unsigned, const char*); void FUN_0042BA50(FeslObject*, FeslRecord*, const char*, const char*); void FUN_0042BD30(FeslObject*, Owner*, const char**, unsigned, FeslRecord*, unsigned); };
// Initializes a request with owner, names, dates, and chunk size.
// FUNCTION: 0x0042BD30
void FeslContext::FUN_0042BD30(FeslObject* obj, Owner* owner, const char** names, unsigned count, FeslRecord* record, unsigned chunk)
{
    struct { int data[8]; } buffer;
    const char* txn = DAT_00BF164C;
    obj->Reset();
    obj->unk18 = 0x61636869;
    obj->FUN_00424690("TXN", txn);
    if (owner) {
        obj->FUN_00424580("ownerType", owner->type);
        sprintf((char*)&buffer, "%I64d", owner->lo, owner->hi);
        obj->FUN_00424690("ownerId", (char*)&buffer);
    }
    FUN_00425F90((FeslConfig*)obj, names, count, "names");
    if (record) FUN_0042BA50(obj, record, "startdate", "enddate");
    obj->FUN_00424580("chunkSize", chunk);
}



