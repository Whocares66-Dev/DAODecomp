// Fills a Fesl TAGD-style message: UID (64-bit decimal) and TYPE ("G" or "P").
#include <stdio.h>

struct FeslMsg {
    char pad0[0x18];
    int tag;
    char pad1[0x4];
    int unk20;
    int unk24;
    int kind;
    void FUN_0041FE20();
    void FUN_00424690(const char* key, const char* value);
};

// FUNCTION: 0x0042D670
void __stdcall FUN_0042D670(FeslMsg* msg, __int64 uid, int type)
{
    int buf[8];
    msg->FUN_0041FE20();
    msg->tag = 0x47444154;
    msg->kind = 3;
    sprintf((char*)buf, "%I64d", uid);
    msg->FUN_00424690("UID", (char*)buf);
    switch (type) {
    case 0:
        msg->FUN_00424690("TYPE", "G");
        break;
    case 1:
        msg->FUN_00424690("TYPE", "P");
        break;
    }
}
