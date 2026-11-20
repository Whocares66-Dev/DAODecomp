#include <stdio.h>
struct FeslMessage {
    int pad[6];
    int unk18;
    int pad1[3];
    int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const char*, int);
    void FUN_00424690(const char*, const char*);
};
// Initializes a message and sets its identifiers and reason.
// FUNCTION: 0x004295E0
void __stdcall FUN_004295E0(FeslMessage* p, int lid, int gid, int pid, int reason) {
    int buffer[4];
    p->FUN_0041FE20();
    p->unk18 = 0x514b434b;
    p->unk28 = 3;
    p->FUN_00424580("LID", lid);
    p->FUN_00424580("GID", gid);
    p->FUN_00424580("PID", pid);
    sprintf((char*)buffer, "%d", reason);
    p->FUN_00424690("REASON", (char*)buffer);
}
