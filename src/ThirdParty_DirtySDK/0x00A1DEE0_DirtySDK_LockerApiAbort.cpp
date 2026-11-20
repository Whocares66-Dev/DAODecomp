#include <string.h>
namespace DirtySDK {
struct ProtoHttp;
struct LockerApi {
    ProtoHttp* http;
    void* unk4;
    char pad8[0x62cc4];
    char unk62CCC[0x194];
    int unk62E60;
    char pad62E64[0xc];
    int unk62E70;
    char pad62E74[0xc];
    int unk62E80, unk62E84, unk62E88, unk62E8C;
    char pad62E90[0x50];
    int unk62EE0;
};
void ProtoHttpAbort(ProtoHttp*);
}
void FUN_00A1E150(void*, int);
namespace DirtySDK {
// FUNCTION: 0x00A1DEE0
void LockerApiAbort(LockerApi* p) {
    if (p->unk62EE0 == 6 || p->unk62EE0 == 3)
        FUN_00A1E150(p->unk4, p->unk62E70);
    ProtoHttpAbort(p->http);
    p->unk62EE0 = 0;
    memset(p->unk62CCC, 0, 0x194);
    p->unk62E80 = 0;
    p->unk62E84 = 0;
    p->unk62E88 = 0;
    p->unk62E8C = 0;
    p->unk62E60 = -1;
}
}
