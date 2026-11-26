#include "DirtySDK/ProtoHttp.h"

namespace DirtySDK {

struct LockerFile {
    char name[0x80];
    char desc[0x80];
    char game[0x40];
    char type[0x10];
    char idnt[0x14];
    char pad164[0x14];
    int attr;
    int size;
    int locs;
    int perm;
    int vers;
    int date;
    int id;
};

struct LockerApi {
    ProtoHttpRef* http;         // 0x00000
    char pad04[0x62ccc - 0x4];
    LockerFile curFile;         // 0x62ccc
    int curFileId;              // 0x62e60
    char pad62e64[0x10];        // 0x62e64
    void (*eventCb)(LockerApi*, int, LockerFile*, void*); // 0x62e74
    void* eventUser;            // 0x62e78
    char pad62e7c[0xc];         // 0x62e7c
    int curPos;                 // 0x62e88
    int totalPos;               // 0x62e8c
    char pad62e90[0xc];         // 0x62e90
    int error;                  // 0x62e9c
    char pad62ea0[0x40];        // 0x62ea0
    int state;                  // 0x62ee0
};

// Polls an active LockerApi file transfer, dispatching progress events and handling HTTP completion/error codes.
// FUNCTION: 0x00A1D1C0
static int FUN_00A1D1C0(LockerApi* api) {
    int code = ProtoHttpStatus(api->http, 0x636f6465, 0, 0);
    if (code != -1) {
        if (code != 200) {
            switch (code) {
                case 401:
                    api->error = 8;
                    break;
                case 404:
                    api->error = 7;
                    break;
                default:
                    api->error = 1;
                    break;
            }
            return -1;
        }
        if (ProtoHttpStatus(api->http, 0x74696d65, 0, 0) != 0) {
            return 1;
        }
        if (api->curPos < api->totalPos) {
            api->eventCb(api, 3, &api->curFile, api->eventUser);
            return 0;
        }
        int done = ProtoHttpStatus(api->http, 0x646f6e65, 0, 0);
        if (done != 0) {
            if (done >= 0 && api->curPos == api->totalPos) {
                return 4;
            }
            api->error = 1;
            return -1;
        }
    }
    return 0;
}

void LockerApiUpdate_Caller(LockerApi* api) {
    if (api->state != 0) {
        ProtoHttpUpdate(api->http);
        if (ProtoHttpStatus(api->http, 0x74696d65, 0, 0) == 0) {
            int r = 0;
            if (api->state == 4) {
                r = FUN_00A1D1C0(api);
            }
            if (r != 0) {
                api->state = 0;
            }
        }
    }
}

}
