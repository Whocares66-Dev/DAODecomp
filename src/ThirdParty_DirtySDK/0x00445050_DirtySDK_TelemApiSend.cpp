#include "DirtySDK/TelemApi.h"
#include "DirtySDK/TagField.h"

namespace DirtySDK {

struct ProtoAriesRef;
int __cdecl ProtoAriesStatus(ProtoAriesRef* ref, int select, void* buffer, int length);
int __cdecl ProtoAriesSend(ProtoAriesRef* ref, int type, int subtype, const char* data, int length);
int __cdecl ProtoAriesConnect(ProtoAriesRef* ref, const char* name, unsigned int address, int port);

struct TelemApiRef {
    ProtoAriesRef* proto;
    char pad04[4];
    char auth[128];
    unsigned int addr;
    int port;
    char pad90[0x430];
    char* sendBuf;
    int sendBufSize;
};

// FUNCTION: 0x00445050
static void TelemApiSend(TelemApiRef* ref, int type) {
    if (ProtoAriesStatus(ref->proto, 'stat', 0, 0) != 3) {
        TagFieldSetString(ref->sendBuf, ref->sendBufSize, "AUTH", ref->auth);
        ProtoAriesConnect(ref->proto, 0, ref->addr, ref->port);
    }
    ProtoAriesSend(ref->proto, type, 0, ref->sendBuf, -1);
}

void TelemApiEvent(TelemApiRef* ref, int type, int value, const char* text) {
    TelemApiSend(ref, type);
    TelemApiSend(ref, value);
}

}
