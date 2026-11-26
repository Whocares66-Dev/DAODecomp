#include <string.h>
#include "DirtySDK/ProtoHttp.h"

namespace DirtySDK {

struct ProtoHttpRef {
    char pad00[0x18];
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    char pad34[0x08];
    int unk3c;
    char pad40[0x08];
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    char pad58[0x10];
    char reqHeader[0x400];   // 0x68
    char respHeader[0x400];  // 0x468
    char pad868[0x500];
    unsigned char unkd68;    // 0xd68
    unsigned char unkd69;    // 0xd69
    unsigned char unkd6a;    // 0xd6a
};

// FUNCTION: 0x00446B90
static void ProtoHttpResetRequest(ProtoHttpRef* ref) {
    memset(ref->reqHeader, 0, sizeof(ref->reqHeader));
    memset(ref->respHeader, 0, sizeof(ref->respHeader));
    ref->unk18 = 0;
    ref->unk20 = 0;
    ref->unk2c = 0;
    ref->unk28 = 0;
    ref->unk30 = 0;
    ref->unk3c = 0;
    ref->unk48 = 0;
    ref->unk4c = 0;
    ref->unk54 = 0;
    ref->unkd68 = 0;
    ref->unkd69 = 0;
    ref->unkd6a = 0;
    ref->unk1c = -1;
}

void ProtoHttpAbort(ProtoHttpRef* ref) {
    ProtoHttpResetRequest(ref);
}

}
