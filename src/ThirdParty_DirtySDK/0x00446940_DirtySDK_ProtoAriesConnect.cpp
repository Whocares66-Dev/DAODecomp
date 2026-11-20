#include <stddef.h>
#include <string.h>
namespace DirtySDK {
struct ProtoAriesRef { int unk0; int unk4; unsigned short family, port; unsigned int addr; int unk10, unk14; char pad18[8]; char name[64]; int state, unk64; char pad68[20]; int unk7c, unk80; char pad84[16]; unsigned short unk94, secure; unsigned int key[21]; unsigned int secureState[1]; };
unsigned int SocketHtonl(unsigned int);
unsigned short SocketHtons(unsigned short);
char* ds_strnzcpy(char*, const char*, size_t);
int ProtoAriesGetSecureState(const unsigned int*, unsigned int*, unsigned int*);
int ProtoAriesSecureInit(unsigned int*, const unsigned char*);
int ProtoAriesSend(ProtoAriesRef*, int, int, const void*, int);
// FUNCTION: 0x00446940
int ProtoAriesConnect(ProtoAriesRef* ref, const char* name, unsigned int addr, unsigned short port) {
    unsigned int key[8];
    unsigned int ticket[13];
    if (ref->unk0) return -1;
    ref->unk7c = 0; ref->unk80 = 0;
    memset(&ref->family, 0, 16);
    ref->family = 2;
    ref->addr = SocketHtonl(addr);
    ref->port = SocketHtons(port);
    if (name) ds_strnzcpy(ref->name, name, 64); else memset(ref->name, 0, 64);
    ref->state = 2; ref->unk64 = 0; ref->unk94 = 0;
    if (ref->secure) {
        if (ProtoAriesGetSecureState(ref->key, key, ticket) > 0) {
            ProtoAriesSend(ref, 0x3f746963, 0, ticket, 52);
            ProtoAriesSecureInit(ref->secureState, (const unsigned char*)key);
            return 0;
        }
        ref->secure = 0;
    }
    return 0;
}
}

