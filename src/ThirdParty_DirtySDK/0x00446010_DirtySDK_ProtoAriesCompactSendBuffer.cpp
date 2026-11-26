#include <string.h>
#include "DirtySDK/ProtoAries.h"

namespace DirtySDK {

struct ProtoAriesRef {
    char pad00[0x6c];
    int sendLen;                // +0x6c
    int sendOff;                // +0x70
    int sendMax;                // +0x74
    unsigned char* sendBuf;     // +0x78
    char pad7c[0x1a];
    short unk96;                // +0x96
    char pad98[0x54];
    ProtoAriesSecureState* secure; // +0xec (actually inline struct)
};

// FUNCTION: 0x00446010
static int ProtoAriesCompactSendBuffer(ProtoAriesRef* ref, int needed) {
    int off = 0;
    if (ref->sendLen == 0) {
        ref->sendOff = 0;
        return ref->sendMax;
    }
    int msgLen = 0;
    for (off = 0; off < ref->sendOff; off += msgLen) {
        unsigned char* p = ref->sendBuf + off;
        msgLen = (p[8] << 24) | (p[9] << 16) | (p[10] << 8) | p[11];
    }
    if (off > ref->sendOff) {
        off -= msgLen;
    }
    if (off > 0) {
        memcpy(ref->sendBuf, ref->sendBuf + off, ref->sendLen - off);
        ref->sendLen -= off;
        ref->sendOff -= off;
    }
    int avail = ref->sendMax - ref->sendLen;
    if (needed > avail) {
        avail = -1;
    }
    return avail;
}

int ProtoAriesSend(ProtoAriesRef* ref, int type, int subtype, const char* data, int length) {
    ProtoAriesUpdate(ref);
    if (length < 0) length = (int)strlen(data) + 1;
    int size = ProtoAriesSecureGrow((ProtoAriesSecureState*)&ref->secure, length + 12);
    if (ProtoAriesCompactSendBuffer(ref, size) < size) return -1;
    unsigned char* out = ref->sendBuf + ref->sendLen;
    if (length > 0) memcpy(out + 12, data, length);
    ref->sendLen += size;
    return 0;
}

}
