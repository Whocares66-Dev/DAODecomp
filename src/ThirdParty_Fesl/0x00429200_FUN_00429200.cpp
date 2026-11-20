#include <stdio.h>

struct FeslMsg {
    char pad0[0x18];
    int unk18;
    char pad1[0x28 - 0x1c];
    int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const char* key, int value);
    void FUN_00424690(const char* key, const char* value);
};

// Builds a request message with LID/GID/ALLOWED/PID and, if not allowed, REASON.
// FUNCTION: 0x00429200
void __stdcall FUN_00429200(FeslMsg* msg, int lid, int gid, bool allowed, int pid, int reason)
{
    int storage[7];
    char* buf = (char*)storage;
    msg->FUN_0041FE20();
    msg->unk18 = 0x45475253;
    msg->unk28 = 3;
    msg->FUN_00424580("LID", lid);
    msg->FUN_00424580("GID", gid);
    msg->FUN_00424580("ALLOWED", allowed ? 1 : 0);
    msg->FUN_00424580("PID", pid);
    sprintf(buf, "%d", reason);
    if (!allowed)
        msg->FUN_00424690("REASON", buf);
}
