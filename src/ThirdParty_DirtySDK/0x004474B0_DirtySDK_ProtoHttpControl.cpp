#include <stddef.h>
namespace DirtySDK {
struct ProtoSSLRef;
struct ProtoHttpRef {
    ProtoSSLRef* ssl;
    char pad04[0x4c];
    int rmax;
    char pad54[4];
    int timeout;
    char pad5c[4];
    int keep;
    int keep2;
    char pad68[0x800];
    char append[0x400];
    char padc68[0x103];
    unsigned char disconnected;
    unsigned char spam;
    unsigned char version;
};
char* ds_strnzcpy(char*, const char*, size_t);
int ProtoSSLStat(ProtoSSLRef*, int, void*, int);
void ProtoSSLDisconnect(ProtoSSLRef*);
// FUNCTION: 0x004474B0
int ProtoHttpControl(ProtoHttpRef* ref, int select, int value, int value2, const char* ptr) {
    if (select == 'apnd') {
        ds_strnzcpy(ref->append, ptr, 0x400);
        return 0;
    }
    if (select == 'disc') {
        if (ProtoSSLStat(ref->ssl, 'stat', 0, 0) >= 0) {
            ProtoSSLDisconnect(ref->ssl);
            ref->disconnected = 0;
        }
        return 0;
    }
    if (select == 'hver') {
        ref->version = (unsigned char)value;
    } else if (select == 'keep') {
        ref->keep2 = value;
        ref->keep = value;
        return 0;
    } else if (select == 'rmax') {
        ref->rmax = value;
        return 0;
    } else if (select == 'spam') {
        ref->spam = (unsigned char)value;
        return 0;
    } else if (select == 'time') {
        ref->timeout = value;
        return 0;
    }
    return -1;
}
}
