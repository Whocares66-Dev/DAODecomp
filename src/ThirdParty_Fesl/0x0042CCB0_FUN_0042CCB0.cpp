#include <stdio.h>

struct FeslMsg {
    char pad0[0x18];
    int type;
    void FUN_0041FE20();
    void FUN_00424690(const char* key, const char* value);
    void FUN_00424580(const char* key, int value);
};

extern char* DAT_00BF19B8;

// Builds a Fesl request message: TXN, gameId, userId (64-bit as text), includeStats.
// FUNCTION: 0x0042CCB0
void __stdcall FUN_0042CCB0(FeslMsg* msg, const char* gameId, __int64 userId, bool includeStats)
{
    int b[8];
    char* buf = (char*)b;
    char* txn = DAT_00BF19B8;
    msg->FUN_0041FE20();
    msg->type = 0x6773756d;
    msg->FUN_00424690("TXN", txn);
    msg->FUN_00424690("gameId", gameId);
    sprintf(buf, "%I64d", userId);
    msg->FUN_00424690("userId", buf);
    msg->FUN_00424580("includeStats", includeStats ? 1 : 0);
}
