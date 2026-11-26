#include <stdlib.h>
#include <string.h>
#include "DirtySDK/ProtoHttp.h"

namespace DirtySDK {

struct ProtoHttpRef {
    char pad00[0x18];
    int state;              // +0x18
    char pad1c[0x10];
    int bodySize;           // +0x2c
    int pad30;
    char* inpBuf;           // +0x34
    int inpMax;             // +0x38
    int inpOff;             // +0x3c
    int inpLen;             // +0x40
    int bodyRcvd;           // +0x44
    int chunkLen;           // +0x48
    char pad4c[0xd69 - 0x4c];
    unsigned char chunked;  // +0xd69
    unsigned char headOnly; // +0xd6a
    char padD6b[4];
    unsigned char compact;  // +0xd6f
};

// FUNCTION: 0x004471C0
static int ProtoHttpNextChunk(ProtoHttpRef* ref, int maxLen) {
    if (ref->inpLen == ref->inpOff) {
        return 0;
    }
    if (ref->chunkLen == 0) {
        char* start = ref->inpBuf + ref->inpOff;
        char* end = ref->inpBuf + ref->inpLen - 1;
        char* p;
        for (p = start; p < end; ++p) {
            if (p[0] == '\r' && p[1] == '\n') {
                break;
            }
        }
        if (p == end) {
            return 0;
        }
        ref->chunkLen = strtol(start, 0, 16);
        if (ref->chunkLen == 0) {
            ref->inpOff = ref->inpLen;
            return 0;
        }
        ref->inpOff += (int)(p - start) + 2;
    }
    int avail = ref->inpLen - ref->inpOff;
    if (avail > maxLen) {
        avail = maxLen;
    }
    if (avail >= ref->chunkLen) {
        if (avail >= ref->chunkLen + 2) {
            avail = ref->chunkLen;
            ref->chunkLen = 0;
        } else {
            if (ref->inpLen != ref->inpMax) {
                return 0;
            }
            avail /= 2;
            ref->compact = 1;
            ref->chunkLen -= avail;
        }
    } else {
        ref->chunkLen -= avail;
    }
    return avail;
}

int ProtoHttpRecv(ProtoHttpRef* ref, void* out, int min, int max) {
    if (ref->state == 7) return -2;
    if (ref->state != 5 && ref->state != 6) return -3;
    if (ref->headOnly == 1) return -4;
    if (max < 1) return 0;
    if (min < 1) min = 1;
    if (max < min) max = min;
    if (min > ref->inpMax) min = ref->inpMax;
    if (max > ref->inpMax) max = ref->inpMax;
    if (min > ref->inpMax - ref->inpOff || ref->compact == 1) {
        memmove(ref->inpBuf, ref->inpBuf + ref->inpOff, ref->inpLen - ref->inpOff);
        ref->inpLen -= ref->inpOff;
        ref->inpOff = 0;
        ref->compact = 0;
        ProtoHttpUpdate(ref);
    }
    int count;
    if (ref->chunked == 1) count = ProtoHttpNextChunk(ref, max);
    else { count = ref->inpLen - ref->inpOff; if (count > max) count = max; }
    if (count == 0 && ref->state == 6) return -1;
    if (count < min && ref->bodyRcvd != ref->bodySize) return 0;
    if (out) memcpy(out, ref->inpBuf + ref->inpOff, count);
    ref->inpOff += count;
    if (ref->chunked == 1 && ref->chunkLen == 0) ref->inpOff += 2;
    return count;
}

}
