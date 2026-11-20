#include <windows.h>
#include <nb30.h>
#include <string.h>
#pragma pack(push, 1)
struct NetbiosBlock {
    unsigned char command, retcode, lsn, num;
    unsigned char* buffer;
    unsigned short length;

    int callname[4];
    int name[4];
    unsigned char rto, sto;

    void* post;
    unsigned char lana, cmd_cplt;

    int reserved[2];
    unsigned short reservedTail;
    void* event;
};
#pragma pack(pop)
namespace DirtySDK {
// FUNCTION: 0x00444CC0
int NetConnGetMacAddressNetbios(unsigned char* buffer) {
    NetbiosBlock ncb;
    memset(&ncb, 0, 0x40);
    ncb.command = 0x32;
    ncb.lana = 0;
    while (Netbios((NCB*)&ncb) != 0 && ++ncb.lana < 10) {}
    if (ncb.lana < 10) {
        int lana = ncb.lana;
        memset(&ncb, 0, 0x40);
        ncb.command = 0x33;
        ncb.lana = (unsigned char)lana;
        strcpy((char*)ncb.callname, "*               ");
        ncb.buffer = buffer;
        ncb.length = 0xf0;
        if (Netbios((NCB*)&ncb) == 0) return 0;
    }
    return -1;
}
}




