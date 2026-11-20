#include <stdio.h>
extern char* DAT_00BF1988;
class FeslBuf { public: void Reset(); };
class FeslObject : public FeslBuf { public: char pad[0x18]; unsigned unk18; void FUN_00424580(const char*, unsigned); void FUN_00424690(const char*, const char*); };
struct Owner { unsigned lo, hi, type; };
// Builds an achievement request in a Fesl object.
// FUNCTION: 0x0042C9B0
void __stdcall FUN_0042C9B0(FeslObject* obj, const char* session, Owner* owner, const char** achievements, unsigned count)
{
    int storage[16];
    char* buf = (char*)storage;
    char* txn = DAT_00BF1988;
    obj->Reset();
    obj->unk18 = 0x6773756d;
    obj->FUN_00424690("TXN", txn);
    obj->FUN_00424690("sessionId", session);
    obj->FUN_00424580("ownerType", owner->type);
    sprintf(buf, "%I64d", owner->lo, owner->hi);
    obj->FUN_00424690("ownerId", buf);
    obj->FUN_00424580("achievements.[]", count);
    for (unsigned i = 0; i < count; ++i) {
        sprintf(buf, "achievements.%d", i);
        obj->FUN_00424690(buf, achievements[i]);
    }
}

