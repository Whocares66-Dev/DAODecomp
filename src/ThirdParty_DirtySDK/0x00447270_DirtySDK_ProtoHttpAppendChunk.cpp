#include <string.h>
#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/Util.h"

namespace DirtySDK {

struct ProtoHttpRef {
    void* ssl;                  // +0x00
    char pad04[0x14];
    int state;                  // +0x18
    char pad1c[8];
    int postSize;               // +0x24
    char pad28[0x0c];
    char* inpBuf;               // +0x34
    int inpMax;                 // +0x38
    int inpOff;                 // +0x3c
    int inpLen;                 // +0x40
};

// FUNCTION: 0x00447270
static int ProtoHttpAppendChunk(ProtoHttpRef* ref, const char* data, int size) {
    char* inpBuf = ref->inpBuf + ref->inpLen;
    int inpMax = ref->inpMax - ref->inpLen;
    int sendSize, sentSize;

    inpMax = ref->inpMax - ref->inpLen;

    if ((sendSize = size) > 0) {
        if (sendSize > (inpMax - (6 + 2 + 2 + 1 + 2 + 2))) {
            sendSize = (inpMax - (6 + 2 + 2 + 1 + 2 + 2));
        }
        if (sendSize <= 0) {
            memmove(ref->inpBuf, ref->inpBuf + ref->inpOff, ref->inpLen - ref->inpOff);
            ref->inpLen -= ref->inpOff;
            ref->inpOff = 0;
            return ProtoHttpAppendChunk(ref, data, size);
        }
    } else {
        ref->postSize = 0;
    }

    sentSize = ds_snzprintf(inpBuf, inpMax, "%x\r\n", sendSize);
    if (sendSize > 0) {
        memcpy(inpBuf + sentSize, data, sendSize);
        sentSize += sendSize;
    }
    sentSize += ds_snzprintf(inpBuf + sentSize, inpMax, "\r\n");
    ref->inpLen += sentSize;
    return sendSize;
}

int ProtoHttpSend(ProtoHttpRef* ref, const char* data, int size) {
    if (ref->postSize >= 0 || ref->state != 2) {
        if (ref->state < 3) return 0;
        if (ref->state != 3) return -1;
    }
    if (size > ref->inpMax) size = ref->inpMax;
    if (ref->postSize < 0) return ProtoHttpAppendChunk(ref, data, size);
    return 0;
}

}
