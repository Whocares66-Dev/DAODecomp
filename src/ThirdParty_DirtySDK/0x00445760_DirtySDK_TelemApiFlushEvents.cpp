#include <string.h>
#include "DirtySDK/TelemApi.h"
#include "DirtySDK/TagField.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/Util.h"

namespace DirtySDK {

struct ProtoAriesRef;
int __cdecl ProtoAriesStatus(ProtoAriesRef* ref, int select, void* buffer, int length);
int __cdecl ProtoAriesSend(ProtoAriesRef* ref, int type, int subtype, const char* data, int length);
int __cdecl ProtoAriesConnect(ProtoAriesRef* ref, const char* name, unsigned int address, int port);

struct TelemRecord {
    unsigned int module;
    unsigned int group;
    unsigned int time;
    unsigned int text[4];
};

struct TelemApiRef {
    ProtoAriesRef* proto;       // 0x000
    char pad04[4];              // 0x004
    char auth[128];             // 0x008
    unsigned int addr;          // 0x088
    int port;                   // 0x08c
    int active;                 // 0x090
    char pad94[0x41c];          // 0x094
    unsigned int startTime;     // 0x4b0
    unsigned int lastFlush;     // 0x4b4
    char* formatBuf;            // 0x4b8
    int formatBufSize;          // 0x4bc
    char* sendBuf;              // 0x4c0
    int sendBufSize;            // 0x4c4
    char region;                // 0x4c8
    char anonymous;             // 0x4c9
};

static void TelemApiSend(TelemApiRef* ref, int type) {
    if (ProtoAriesStatus(ref->proto, 'stat', 0, 0) != 3) {
        TagFieldSetString(ref->sendBuf, ref->sendBufSize, "AUTH", ref->auth);
        ProtoAriesConnect(ref->proto, 0, ref->addr, ref->port);
    }
    ProtoAriesSend(ref->proto, type, 0, ref->sendBuf, -1);
}

// FUNCTION: 0x00445760
static void TelemApiFlushEvents(TelemApiRef* ref) {
    if (ref != 0 && (ref->auth[0] != 0 || ref->anonymous != 0)) {
        unsigned int now = NetTick();
        if (TelemApiEventCount((TelemRing*)ref) == 0) {
            ref->lastFlush = now;
            return;
        }
        if (ref->addr != 0 && ref->port != 0 && ref->active != 0 && ref->proto != 0) {
            char* out = ref->formatBuf;
            TelemRecord rec;
            for (unsigned int i = 0; i < 0x15; ++i) {
                unsigned int baseSec = ref->startTime / 1000;
                NetTick();
                if (TelemApiRingPop((TelemRing*)ref, &rec) == 0) {
                    break;
                }
                rec.time -= baseSec;
                const char* text = strlen((char*)rec.text) == 0 ? "-" : (char*)rec.text;
                int regionChar = ref->region == 0 ? 0x2d : (int)ref->region;
                out += ds_snzprintf(
                    out, 0x26, "%08X/%c/%c%c%c%c/%c%c%c%c/%s",
                    rec.time,
                    regionChar,
                    (char)(rec.module >> 24), (char)(rec.module >> 16), (char)(rec.module >> 8), (char)rec.module,
                    (char)(rec.group >> 24), (char)(rec.group >> 16), (char)(rec.group >> 8), (char)rec.group,
                    text);
                *out++ = ',';
            }
            out[-1] = 0;
            ref->sendBuf[0] = 0;
            TagFieldSetString(ref->sendBuf, ref->sendBufSize, "STR", ref->formatBuf);
            TelemApiSend(ref, '&lgr');
            ref->lastFlush = now;
        }
    }
}

void TelemApiUpdate(TelemApiRef* ref) {
    if (ref != 0) {
        TelemApiFlushEvents(ref);
        TelemApiSend(ref, 0);
    }
}

}
