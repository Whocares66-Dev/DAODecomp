#include <stdio.h>
// Fills a Fesl SRTH request with LID/GID/PORT and, when the local address is known, INT-PORT/INT-IP.
struct DaoObj {
    char pad0[0x18];
    int tag18;
    char pad1[0xc];
    int val28;
    void FUN_0041FE20();
    void FUN_00424580(const char* key, int value);
    void FUN_00424690(const char* key, const char* value);
};
namespace DirtySDK {
int __cdecl NetConnStatus(int selector, int value, void* buffer, int length);
}

// FUNCTION: 0x0042E070
void __stdcall FUN_0042E070(DaoObj* object, int lid, int gid, int intPort, int port, int unused)
{
    int buf[16];
    object->FUN_0041FE20();
    object->tag18 = 0x48545253;
    object->val28 = 3;
    object->FUN_00424580("LID", lid);
    object->FUN_00424580("GID", gid);
    object->FUN_00424580("PORT", port);
    unsigned addr = DirtySDK::NetConnStatus(0x61646472, 0, 0, 0);
    if (addr != 0) {
        sprintf((char*)buf, "%hu.%hu.%hu.%hu", addr >> 24, (unsigned char)(addr >> 16), (unsigned char)(addr >> 8), (unsigned char)addr);
        object->FUN_00424580("INT-PORT", intPort);
        object->FUN_00424690("INT-IP", (char*)buf);
    }
}
